# [Alien pure view (python) | 218 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Walk every form for an `int`, `num` or `number` symbol outside call-head and quoted positions,
# returning `(values uses-int uses-num)` straight from the AST (comments and strings never count).
def xar_num_type_uses(forms):
    return xar_num_uses_loop(forms, None, None)

# Worklist walk of `xar-num-type-uses`.
# local
def xar_num_uses_loop(todo, ui, un):
    if (todo is None):
        return (ui, un)
    elif (not pairp(todo)):
        return (ui, un)
    else:
        x = head(todo)
        if symbolp(x):
            k = xar_num_kind_of_type(x)
            return xar_num_uses_loop(tail(todo), (ui if al_truthy(ui) else al_eq(k, sym("int"))), (un if al_truthy(un) else al_eq(k, sym("num"))))
        elif (pairp(x) and symbolp(head(x)) and al_truthy(xar_str_eq2(str(head(x)), "quote", "quasiquote"))):
            return xar_num_uses_loop(tail(todo), ui, un)
        elif (pairp(x) and symbolp(head(x))):
            return xar_num_uses_loop(xar_append_fast(xar_strip_nonlist0(tail(x)), tail(todo)), ui, un)
        elif pairp(x):
            return xar_num_uses_loop(xar_append_fast(xar_strip_nonlist0(x), tail(todo)), ui, un)
        else:
            return xar_num_uses_loop(tail(todo), ui, un)

# Proper-list prefix of a possibly dotted list.
# local
def xar_strip_nonlist0(xs):
    if pairp(xs):
        return cons(head(xs), xar_strip_nonlist0(tail(xs)))
    else:
        return None

# Header name of a definition form, lowercased, or `""`.
# local
def xar_np_def_name(f) -> str:
    h = head(tail(f))
    if symbolp(h):
        return string_downcase(str(h))
    elif (pairp(h) and symbolp(head(h))):
        return string_downcase(str(head(h)))
    else:
        return ""

# True for a `def`/`def-`/`defun`/`defun-local` form with a parameter list.
# local
def xar_np_def_p(f) -> bool:
    return (
        (
            (
                (pairp(tail(f)) and pairp(tail(tail(f))))
                if al_truthy(al_or(
                    xar_str_eq2(str(head(f)), "def", "def-"),
                    lambda: xar_str_eq2(str(head(f)), "defun", "defun-local")
                ))
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Return kind and per-parameter kinds of a definition, the call-site facts the pass needs.
# local
def xar_np_sig(f):
    params = head(tail(tail(f)))
    rest = tail(tail(tail(f)))
    rk = (
        xar_num_kind_of_type(head(tail(rest)))
        if (pairp(rest) and
            symbolp(head(rest)) and
            al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")) and
            pairp(tail(rest)))
        else None
    )
    return [rk, xar_np_param_kinds(params, None)]

# Kinds of a parameter list (stopping at `&rest`, whose collected list is never numeric).
# local
def xar_np_param_kinds(params, acc):
    if (not pairp(params)):
        return reverse(acc)
    elif (symbolp(head(params)) and al_equal(string_downcase(str(head(params))), "&rest")):
        return reverse(acc)
    elif (pairp(head(params)) and pairp(tail(head(params)))):
        return xar_np_param_kinds(tail(params), cons(xar_num_kind_of_type(head(tail(head(params)))), acc))
    else:
        return xar_np_param_kinds(tail(params), cons(None, acc))

# Collect `fn-low -> #(ret-kind param-kinds)` for every definition (top level and in modules).
# local
def xar_np_ftbl(forms, tbl):
    if (not pairp(forms)):
        return tbl
    elif al_truthy(xar_np_def_p(head(forms))):
        return xar_np_ftbl(tail(forms), map_put(tbl, xar_np_def_name(head(forms)), xar_np_sig(head(forms))))
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(str(head(head(forms))), "module")):
        return xar_np_ftbl(tail(forms), xar_np_ftbl(tail(tail(head(forms))), tbl))
    else:
        return xar_np_ftbl(tail(forms), tbl)

# Bind typed parameters to their numeric kinds and shadow untyped ones.
# local
def xar_np_bind_params(params, env):
    if (not pairp(params)):
        return env
    elif symbolp(head(params)):
        return xar_np_bind_params(tail(params), map_del(env, string_downcase(str(head(params)))))
    elif (pairp(head(params)) and symbolp(head(head(params))) and pairp(tail(head(params)))):
        k = xar_num_kind_of_type(head(tail(head(params))))
        nm = string_downcase(str(head(head(params))))
        return xar_np_bind_params(tail(params), (map_del(env, nm) if (k is None) else map_put(env, nm, k)))
    else:
        return xar_np_bind_params(tail(params), env)

# Helper symbol for one checked operation (`al-int-add`, `al-num-mul`, ...).
# local
def xar_np_op_sym(kind: str, op: str):
    return string_to_symbol(("al-" + kind + "-" + xar_np_op_name(op)))

# Name of an arithmetic operator inside a helper symbol.
# local
def xar_np_op_name(op: str) -> str:
    if al_equal(op, "+"):
        return "add"
    elif al_equal(op, "-"):
        return "sub"
    else:
        return "mul"

# Fold operands left-associatively into nested binary helper calls.
# local
def xar_np_fold(hs, args):
    if (tail(args) is None):
        return head(args)
    else:
        return xar_np_fold(hs, cons([hs, head(args), head(tail(args))], tail(tail(args))))

# Wrap a Rust value bound for a `num` slot in `al-num-from` unless it is already a `num`.
# local
def xar_np_num_arg(e, k, lang: str):
    if (al_equal(lang, "rust") and (not al_eq(k, sym("num")))):
        return [string_to_symbol("al-num-from"), e]
    else:
        return e

# Rewrite a list of expressions, returning `(values exprs kinds)`.
# local
def xar_np_list(xs, env, ftbl, lang: str, acc_e, acc_k):
    if (not pairp(xs)):
        return (reverse(acc_e), reverse(acc_k))
    else:
        e, k = xar_np_expr(head(xs), env, ftbl, lang)
        return xar_np_list(tail(xs), env, ftbl, lang, cons(e, acc_e), cons(k, acc_k))

# Rewrite call arguments for a callee whose parameters have numeric kinds (Rust `num` slots).
# local
def xar_np_call_args(es, ks, pks, lang: str, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xar_np_call_args(tail(es), tail(ks), (tail(pks) if pairp(pks) else None), lang, cons(
            (
                xar_np_num_arg(head(es), head(ks), lang)
                if (pairp(pks) and al_eq(head(pks), sym("num")))
                else head(es)
            ),
            acc
        ))

# Rewrite `let`/`let*`/`par-let` bindings, threading numeric kinds into the body environment.
# local
def xar_np_bindings(bs, env0, env, ftbl, lang: str, seq: bool, acc):
    if (not pairp(bs)):
        return (reverse(acc), env)
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)))):
            return xar_np_bindings(tail(bs), env0, env, ftbl, lang, seq, cons(b, acc))
        else:
            lhs = head(b)
            typed = (pairp(lhs) and (symbolp(head(lhs)) and pairp(tail(lhs))))
            nm = (string_downcase(str(head(lhs))) if al_truthy(typed) else (string_downcase(str(lhs)) if symbolp(lhs) else ""))
            dk = (xar_num_kind_of_type(head(tail(lhs))) if al_truthy(typed) else None)
            ie, ik = xar_np_expr(head(tail(b)), (env if al_truthy(seq) else env0), ftbl, lang)
            k = (dk if al_truthy(typed) else ik)
            ie2 = (xar_np_num_arg(ie, ik, lang) if al_eq(dk, sym("num")) else ie)
            env2 = (env if al_equal(nm, "") else (map_del(env, nm) if (k is None) else map_put(env, nm, k)))
            return xar_np_bindings(tail(bs), env0, env2, ftbl, lang, seq, cons(cons(lhs, cons(ie2, tail(tail(b)))), acc))

# Rewrite one expression, returning `(values expr kind)`: arithmetic touching a `num` operand calls
# the checked `al-num-*` helpers in every non-JS target, arithmetic touching an `int` operand calls the
# checked `al-int-*` helpers in the fixed-width targets (Rust, Go, C++20), and Rust `num` slots get
# explicit conversions. JavaScript and TypeScript need none: BigInt and Number already behave so.
def xar_np_expr(e, env, ftbl, lang: str):
    if (symbolp(e) and (not (e is None)) and (not al_eq(e, True))):
        return (e, al_map_get_or(env, string_downcase(str(e)), None))
    elif (not pairp(e)):
        return (e, None)
    elif (not symbolp(head(e))):
        es, _ks = xar_np_list(e, env, ftbl, lang, None, None)
        return (es, None)
    else:
        hn = string_downcase(str(head(e)))
        if al_truthy(xar_str_eq2(hn, "quote", "quasiquote")):
            return (e, None)
        elif ((al_equal(hn, "+") or al_equal(hn, "-") or al_equal(hn, "*")) and
            pairp(tail(e)) and
            al_truthy(xar_proper_list_p(e))):
            es, ks = xar_np_list(tail(e), env, ftbl, lang, None, None)
            has_num = xar_str_in_list_p("num", xar_map_list(ks, (lambda k: ("" if (k is None) else str(k)))))
            has_int = xar_str_in_list_p("int", xar_map_list(ks, (lambda k: ("" if (k is None) else str(k)))))
            fixed = xar_str_eq2(lang, "rust", "go")
            int_ok = (fixed if al_truthy(fixed) else al_equal(lang, "cpp"))
            args = (cons(0, es) if (al_equal(hn, "-") and (tail(es) is None)) else es)
            if al_truthy(has_num):
                return (xar_np_fold(xar_np_op_sym("num", hn), args), sym("num"))
            elif (al_truthy(has_int) and al_truthy(int_ok)):
                return (xar_np_fold(xar_np_op_sym("int", hn), args), sym("int"))
            elif al_truthy(has_int):
                return (cons(head(e), es), sym("int"))
            else:
                return (cons(head(e), es), None)
        elif (al_equal(lang, "go") and
            (al_truthy(xar_str_eq2(hn, "<", ">")) or al_truthy(xar_str_eq2(hn, "<=", ">="))) and
            pairp(tail(e)) and
            pairp(tail(tail(e))) and
            (tail(tail(tail(e))) is None)):
            es, ks = xar_np_list(tail(e), env, ftbl, lang, None, None)
            if (al_eq(head(ks), sym("num")) or al_eq(head(tail(ks)), sym("num"))):
                return (cons(
                    string_to_symbol(("al-num-" + ("lt" if al_equal(hn, "<") else ("gt" if al_equal(hn, ">") else ("le" if al_equal(hn, "<=") else "ge"))))),
                    es
                ), None)
            else:
                return (cons(head(e), es), None)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
            pairp(tail(e)) and
            al_truthy(xar_proper_list_p(head(tail(e))))):
            bs, env2 = xar_np_bindings(head(tail(e)), env, env, ftbl, lang, al_equal(hn, "let*"), None)
            body, ks = xar_np_list(tail(tail(e)), env2, ftbl, lang, None, None)
            return (cons(head(e), cons(bs, body)), (None if (ks is None) else xar_list_last(ks)))
        elif (al_equal(hn, "lambda") and pairp(tail(e))):
            body, _ks = xar_np_list(tail(tail(e)), xar_np_bind_params(head(tail(e)), env), ftbl, lang, None, None)
            return (cons(head(e), cons(head(tail(e)), body)), None)
        elif al_truthy(xar_np_def_p(e)):
            return (xar_np_def(e, env, ftbl, lang), None)
        elif (al_equal(hn, "if") and pairp(tail(e))):
            es, ks = xar_np_list(tail(e), env, ftbl, lang, None, None)
            return (cons(head(e), es), (
                al_or(head(tail(ks)), lambda: (head(tail(tail(ks))) if pairp(tail(tail(ks))) else None))
                if pairp(tail(ks))
                else None
            ))
        elif al_equal(hn, "progn"):
            es, ks = xar_np_list(tail(e), env, ftbl, lang, None, None)
            return (cons(head(e), es), (None if (ks is None) else xar_list_last(ks)))
        elif (hn in ftbl):
            es, ks = xar_np_list(tail(e), env, ftbl, lang, None, None)
            sig = ftbl.get(hn)
            return (cons(head(e), xar_np_call_args(es, ks, al_at(sig, 1), lang, None)), al_at(sig, 0))
        elif al_truthy(xar_proper_list_p(e)):
            es, _ks = xar_np_list(tail(e), env, ftbl, lang, None, None)
            return (cons(head(e), es), None)
        else:
            return (e, None)

# Rewrite one definition's body under its typed parameters, converting a Rust `num` function's
# non-`num` tail value with `al-num-from`.
def xar_np_def(f, env, ftbl, lang: str):
    params = head(tail(tail(f)))
    rest = tail(tail(tail(f)))
    has_ret = (
        (
            (pairp(tail(rest)) if al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")) else None)
            if symbolp(head(rest))
            else None
        )
        if pairp(rest)
        else None
    )
    rk = (xar_num_kind_of_type(head(tail(rest))) if al_truthy(has_ret) else None)
    pre = ([head(rest), head(tail(rest))] if al_truthy(has_ret) else None)
    tail_2 = (tail(tail(rest)) if al_truthy(has_ret) else rest)
    env2 = xar_np_bind_params(params, env)
    es, ks = xar_np_list(tail_2, env2, ftbl, lang, None, None)
    es2 = (
        xar_append_fast(xar_np_butlast(es, None), [[string_to_symbol("al-num-from"), xar_list_last(es)]])
        if (al_eq(rk, sym("num")) and
            al_equal(lang, "rust") and
            pairp(es) and
            (not al_eq(xar_list_last(ks), sym("num"))))
        else es
    )
    return cons(head(f), cons(head(tail(f)), cons(params, xar_append_fast(pre, es2))))

# All elements of a proper list except its last.
# local
def xar_np_butlast(xs, acc):
    if ((xs is None) or (tail(xs) is None)):
        return reverse(acc)
    else:
        return xar_np_butlast(tail(xs), cons(head(xs), acc))

# Rewrite the definitions of one scope: top-level and module definitions, impl members and trait
# default bodies.
# local
def xar_np_forms(forms, ftbl, lang: str):
    return xar_map_list(
        forms,
        (lambda f: (xar_np_def(f, {}, ftbl, lang) if al_truthy(xar_np_def_p(f)) else (cons(
            head(f),
            cons(
                head(tail(f)),
                xar_map_list(
                    tail(tail(f)),
                    (lambda d: (xar_np_def(d, {}, ftbl, lang) if al_truthy(xar_np_def_p(d)) else d))
                )
            )
        ) if (pairp(f) and
            symbolp(head(f)) and
            al_truthy(xar_str_eq2(str(head(f)), "impl", "trait")) and
            pairp(tail(f)) and
            al_truthy(xar_proper_list_p(tail(tail(f))))) else (cons(head(f), cons(head(tail(f)), xar_np_forms(tail(tail(f)), ftbl, lang))) if (pairp(f) and
            symbolp(head(f)) and
            al_equal(str(head(f)), "module") and
            pairp(tail(f)) and
            al_truthy(xar_proper_list_p(tail(tail(f))))) else f))))
    )

# Wave-T11 numeric pass: route arithmetic on `int` / `num` values through checked helpers so no
# target silently wraps or mixes an exact integer with an f64 (only when the program uses them).
def xar_t11_num_pass(forms, lang: str):
    if al_truthy(xar_str_eq2(lang, "js", "ts")):
        return forms
    else:
        ui, un = xar_num_type_uses(forms)
        if (not (al_truthy(ui) or al_truthy(un))):
            return forms
        else:
            return xar_np_forms(forms, xar_np_ftbl(forms, {}), lang)

# Stable reorder moving dispatch entries whose head label (read by `label-of`) is `num`/`number`
# after all others, so the any-number impl never shadows an `int`, `i64` or `f64` impl.
def xar_num_impls_last(xs, label_of):
    return xar_append_fast(
        xar_filter(xs, (lambda x: al_bool((not al_truthy(xar_str_eq2(label_of(x), "num", "number")))))),
        xar_filter(xs, (lambda x: xar_str_eq2(label_of(x), "num", "number")))
    )

# Prepare a program for one target: desugar default methods, route `int`/`num` arithmetic through
# checked helpers, and return `(values forms info)`, where `info` maps `norms` (user names), `ui` /
# `un` (whether `int` / `num` types appear) and `helpers` (checked helpers called) read off the AST.
def xar_t11_prepare(forms, lang: str):
    norms = xar_user_norms(forms)
    pre = xar_t18b_prepare_pre(forms, lang)
    ui, un = xar_num_type_uses(pre)
    out = xar_t21_prepare_vecops(
        xar_t15_prepare(
            xar_t18b_prepare_dyn(xar_t11_num_pass(xar_t11_desugar(pre, lang), lang), lang),
            lang
        ),
        lang
    )
    return (out, map_put(map_put(map_put(map_put({}, "norms", norms), "ui", ui), "un", un), "helpers", xar_t11_helper_uses(out, {})))

# Set of checked-helper stems (`int_add`, `num_from`, ...) called anywhere in the prepared forms,
# read from call heads only, so a string or comment naming a helper never emits it.
# local
def xar_t11_helper_uses(todo, acc):
    if (not pairp(todo)):
        return acc
    elif (not pairp(head(todo))):
        return xar_t11_helper_uses(tail(todo), acc)
    else:
        x = head(todo)
        hd = head(x)
        acc2 = (
            map_put(acc, xar_t11_helper_stem(str(hd)), True)
            if (symbolp(hd) and (not (xar_t11_helper_op(str(hd)) is None)))
            else acc
        )
        if (symbolp(hd) and al_truthy(xar_str_eq2(str(hd), "quote", "quasiquote"))):
            return xar_t11_helper_uses(tail(todo), acc2)
        else:
            return xar_t11_helper_uses(xar_append_fast(xar_strip_nonlist0(x), tail(todo)), acc2)

# Helper stem of a checked helper symbol (`al-int-add` -> `int_add`).
# local
def xar_t11_helper_stem(nm: str) -> str:
    rest = al_sub(nm, 3, al_len(nm))
    d = string_find(rest, "-", 0)
    return (al_sub(rest, 0, d) + "_" + al_sub(rest, al_wrap((d + 1)), al_len(rest)))

# Record the user-name set, the AST facts and the collision-free numeric type names of one target.
def xar_t11_stbl(stbl, info, lang: str):
    norms = info.get("norms")
    s0 = map_put(map_put(map_put(map_put(({} if (stbl is None) else stbl), "__user_norms", norms), "__t11_uses_int", info.get("ui")), "__t11_uses_num", info.get("un")), "__t11_helpers", info.get("helpers"))
    int_base = ("AlienInt" if al_equal(lang, "rust") else "AlInt")
    return map_put(map_put(s0, "__t11_int_name", xar_fresh_name(int_base, norms)), "__t11_num_name", xar_fresh_name("AlienNum", norms))

# Collision-free spelling of a synthesized top-level name in the target (`OrdDefaults`, `Ord_i64`).
def xar_t11_fresh(base: str, stbl) -> str:
    return xar_fresh_name(base, (None if (stbl is None) else stbl.get("__user_norms")))

# Rendered name of the exact-integer type alias in Rust, Go and C++20.
def xar_t11_int_name(stbl, lang: str) -> str:
    return al_map_get_or(({} if (stbl is None) else stbl), "__t11_int_name", ("AlienInt" if al_equal(lang, "rust") else "AlInt"))

# Rendered name of the Rust any-number type.
def xar_t11_num_name(stbl) -> str:
    return al_map_get_or(({} if (stbl is None) else stbl), "__t11_num_name", "AlienNum")

# Exact-numeric preamble of one target: the `int`/`num` type aliases the program's types use and the
# checked helpers the prepared AST calls, each stating the target's limit so no answer is silently wrong.
def xar_t11_num_prelude(lang: str, stbl) -> str:
    used = al_map_get_or(({} if (stbl is None) else stbl), "__t11_helpers", {})
    any_num = (
        al_bool(("num_add" in used)) or
        (
            al_bool(("num_sub" in used)) or
            (
                al_bool(("num_mul" in used)) or
                (
                    al_bool(("num_from" in used)) or
                    (
                        al_bool(("num_lt" in used)) or
                        (al_bool(("num_gt" in used)) or (al_bool(("num_le" in used)) or al_bool(("num_ge" in used))))
                    )
                )
            )
        )
    )
    any_int = (al_bool(("int_add" in used)) or (al_bool(("int_sub" in used)) or al_bool(("int_mul" in used))))
    ui = (
        any_int
        if al_truthy(any_int)
        else (
            any_num
            if al_truthy(any_num)
            else (stbl.get("__t11_uses_int") if (not (stbl is None)) else None)
        )
    )
    un = (
        any_num
        if al_truthy(any_num)
        else (stbl.get("__t11_uses_num") if (not (stbl is None)) else None)
    )
    if al_equal(lang, "rust"):
        return xar_t11_rust_prelude(stbl, ui, un, any_int, any_num)
    elif al_equal(lang, "cpp"):
        return xar_t11_cpp_prelude(stbl, ui, any_int, any_num)
    elif al_equal(lang, "go"):
        return xar_t11_go_prelude(stbl, ui, any_int, any_num, used)
    elif al_equal(lang, "py"):
        if al_truthy(any_num):
            return xar_t11_py_num_helpers()
        else:
            return ""
    else:
        return ""

# Rust `int`/`num` aliases and checked helpers: `int` is `i128`, `num` an enum of exact integer or f64.
# local
def xar_t11_rust_prelude(stbl, ui, un, any_int, any_num) -> str:
    iname = xar_t11_int_name(stbl, "rust")
    nname = xar_t11_num_name(stbl)
    return ((
        ("// Alien `int` is an exact integer; this Rust view spells it i128 (" + iname + "): int arithmetic is checked and\n" + "// panics past the i128 range, and an integer literal outside it is a compile error.\n" + "pub type " + iname + " = i128;\n")
        if (al_truthy(ui) or al_truthy(un))
        else ""
    ) + (
        (xar_t11_rust_int_fn("add", "checked_add", iname) + xar_t11_rust_int_fn("sub", "checked_sub", iname) + xar_t11_rust_int_fn("mul", "checked_mul", iname))
        if (al_truthy(any_int) or al_truthy(any_num) or al_truthy(un))
        else ""
    ) + (
        ("// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,\n" + "// as Alien raises a type error.\n" + "#[derive(Debug, Clone, Copy, PartialEq)]\n" + "pub enum " + nname + " {\n    Int(" + iname + "),\n    F64(f64),\n}\n" + xar_t11_rust_from(nname, "i32", ("Int(x as " + iname + ")")) + xar_t11_rust_from(nname, "i64", ("Int(x as " + iname + ")")) + xar_t11_rust_from(nname, "i128", "Int(x)") + xar_t11_rust_from(nname, "f64", "F64(x)") + "impl PartialOrd for " + nname + " {\n" + "    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {\n" + "        match (self, o) {\n" + "            (" + nname + "::Int(a), " + nname + "::Int(b)) => a.partial_cmp(b),\n" + "            (" + nname + "::F64(a), " + nname + "::F64(b)) => a.partial_cmp(b),\n" + "            _ => panic!(\"Alien num comparison: cannot mix int and f64\"),\n" + "        }\n    }\n}\n" + "impl std::fmt::Display for " + nname + " {\n" + "    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {\n" + "        match self {\n            " + nname + "::Int(v) => write!(f, \"{}\", v),\n            " + nname + "::F64(v) => write!(f, \"{:?}\", v),\n        }\n    }\n}\n" + "pub fn al_num_from<T: Into<" + nname + ">>(x: T) -> " + nname + " {\n    x.into()\n}\n" + "pub fn al_num_arith(a: " + nname + ", b: " + nname + ", op: char) -> " + nname + " {\n" + "    match (a, b) {\n" + "        (" + nname + "::Int(x), " + nname + "::Int(y)) => " + nname + "::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),\n" + "        (" + nname + "::F64(x), " + nname + "::F64(y)) => " + nname + "::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),\n" + "        _ => panic!(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\"),\n" + "    }\n}\n" + xar_t11_rust_num_fn("add", "+", "Add", nname) + xar_t11_rust_num_fn("sub", "-", "Sub", nname) + xar_t11_rust_num_fn("mul", "*", "Mul", nname))
        if al_truthy(un)
        else ""
    ) + ("\n" if (al_truthy(ui) or al_truthy(un)) else ""))

# One checked Rust `int` helper.
# local
def xar_t11_rust_int_fn(op: str, chk: str, iname: str) -> str:
    return ("pub fn al_int_" + op + "(a: impl Into<" + iname + ">, b: impl Into<" + iname + ">) -> " + iname + " {\n" + "    a.into()." + chk + "(b.into()).expect(\"Alien int overflow: exceeds the Rust view's i128 range\")\n}\n")

# One `From` conversion into the Rust `num` enum.
# local
def xar_t11_rust_from(nname: str, src: str, a: str) -> str:
    return ("impl From<" + src + "> for " + nname + " {\n    fn from(x: " + src + ") -> Self {\n        " + nname + "::" + a + "\n    }\n}\n")

# One Rust `num` helper plus its operator impl.
# local
def xar_t11_rust_num_fn(op: str, sym_op: str, tr: str, nname: str) -> str:
    return ("pub fn al_num_" + op + "(a: impl Into<" + nname + ">, b: impl Into<" + nname + ">) -> " + nname + " {\n" + "    al_num_arith(a.into(), b.into(), '" + sym_op + "')\n}\n" + "impl std::ops::" + tr + " for " + nname + " {\n    type Output = " + nname + ";\n" + "    fn " + op + "(self, o: " + nname + ") -> " + nname + " {\n        al_num_arith(self, o, '" + sym_op + "')\n    }\n}\n")

# C++20 `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `AlVal`.
# local
def xar_t11_cpp_prelude(stbl, ui, any_int, any_num) -> str:
    iname = xar_t11_int_name(stbl, "cpp")
    return ((
        ("// Alien `int` is an exact integer; this C++20 view spells it as 64-bit " + iname + ": int arithmetic is checked and\n" + "// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.\n" + "using " + iname + " = int64_t;\n")
        if al_truthy(ui)
        else ""
    ) + (
        (xar_t11_cpp_int_fn("add", iname) + xar_t11_cpp_int_fn("sub", iname) + xar_t11_cpp_int_fn("mul", iname))
        if (al_truthy(any_int) or al_truthy(any_num))
        else ""
    ) + (
        ("// Alien `num` (any number) is an AlVal holding an int64_t or a double; mixing the two in arithmetic\n" + "// throws std::domain_error, as Alien raises a type error.\n" + "[[nodiscard]] inline AlVal al_num_arith(const AlVal& a, const AlVal& b, char op) {\n" + "  if (a.is_int() && b.is_int()) return AlVal(op == '+' ? al_int_add(a.iv, b.iv) : op == '-' ? al_int_sub(a.iv, b.iv) : al_int_mul(a.iv, b.iv));\n" + "  if (a.is_f64() && b.is_f64()) return AlVal(op == '+' ? a.fv + b.fv : op == '-' ? a.fv - b.fv : a.fv * b.fv);\n" + "  throw std::domain_error(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n" + "}\n" + "[[nodiscard]] inline AlVal al_num_add(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '+'); }\n" + "[[nodiscard]] inline AlVal al_num_sub(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '-'); }\n" + "[[nodiscard]] inline AlVal al_num_mul(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '*'); }\n")
        if al_truthy(any_num)
        else ""
    ) + ("\n" if al_truthy(ui) else ""))

# One checked C++20 `int` helper.
# local
def xar_t11_cpp_int_fn(op: str, iname: str) -> str:
    return ("[[nodiscard]] inline " + iname + " al_int_" + op + "(" + iname + " a, " + iname + " b) {\n" + "  " + iname + " r;\n" + "  if (__builtin_" + op + "_overflow(a, b, &r)) throw std::overflow_error(\"Alien int overflow: exceeds the C++20 view's 64-bit range\");\n" + "  return r;\n}\n")

# Go `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `any`.
# local
def xar_t11_go_prelude(stbl, ui, any_int, any_num, used) -> str:
    iname = xar_t11_int_name(stbl, "go")
    return ((
        ("// Alien `int` is an exact integer; this Go view spells it as 64-bit " + iname + ": int arithmetic is checked and\n" + "// panics past the int64 range, and an integer literal beyond it is a compile error.\n" + "type " + iname + " = int64\n\n")
        if al_truthy(ui)
        else ""
    ) + (
        ("func alIntAdd(a, b " + iname + ") " + iname + " {\n\tr := a + b\n\tif (b > 0 && r < a) || (b < 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n" + "func alIntSub(a, b " + iname + ") " + iname + " {\n\tr := a - b\n\tif (b < 0 && r < a) || (b > 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n" + "func alIntMul(a, b " + iname + ") " + iname + " {\n\tif a == 0 || b == 0 {\n\t\treturn 0\n\t}\n\tr := a * b\n" + "\tif r/b != a || (a == -1 && b == -1<<63) || (b == -1 && a == -1<<63) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n")
        if (al_truthy(any_int) or al_truthy(any_num))
        else ""
    ) + (
        ("// Alien `num` (any number) is an any holding an int64 or a float64; mixing the two panics, as Alien raises a type error.\n" + "func alNumInt(x any) (" + iname + ", bool) {\n\tswitch v := x.(type) {\n\tcase int64:\n\t\treturn v, true\n\tcase int:\n\t\treturn " + iname + "(v), true\n\t}\n\treturn 0, false\n}\n\n" + "func alNumArith(a, b any, op byte) any {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn alIntAdd(ai, bi)\n\t\tcase '-':\n\t\t\treturn alIntSub(ai, bi)\n\t\t}\n\t\treturn alIntMul(ai, bi)\n\t}\n" + "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn af + bf\n\t\tcase '-':\n\t\t\treturn af - bf\n\t\t}\n\t\treturn af * bf\n\t}\n" + "\tpanic(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\")\n}\n\n" + "func alNumAdd(a, b any) any { return alNumArith(a, b, '+') }\n\n" + "func alNumSub(a, b any) any { return alNumArith(a, b, '-') }\n\n" + "func alNumMul(a, b any) any { return alNumArith(a, b, '*') }\n\n")
        if al_truthy(any_num)
        else ""
    ) + (
        ("func alNumCmp(a, b any) int {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tif ai < bi {\n\t\t\treturn -1\n\t\t} else if ai > bi {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n" + "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tif af < bf {\n\t\t\treturn -1\n\t\t} else if af > bf {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n" + "\tpanic(\"Alien num comparison: cannot mix int and f64\")\n}\n\n" + "func alNumLt(a, b any) bool { return alNumCmp(a, b) < 0 }\n\n" + "func alNumGt(a, b any) bool { return alNumCmp(a, b) > 0 }\n\n" + "func alNumLe(a, b any) bool { return alNumCmp(a, b) <= 0 }\n\n" + "func alNumGe(a, b any) bool { return alNumCmp(a, b) >= 0 }\n\n")
        if (("num_lt" in used) or ("num_gt" in used) or ("num_le" in used) or ("num_ge" in used))
        else ""
    ))

# Python checked `num` helpers: mixing an int with a float raises TypeError, as Alien does.
# local
def xar_t11_py_num_helpers() -> str:
    return ("def _al_num_chk(a, b):  # Alien `num`: an exact int or a float; mixing the two is a type error as in Alien\n" + "    if isinstance(a, bool) or isinstance(b, bool) or (type(a) is float) != (type(b) is float):\n" + "        raise TypeError(\"Alien num arithmetic: cannot mix int and f64\")\n" + "def al_num_add(a, b): _al_num_chk(a, b); return a + b\n" + "def al_num_sub(a, b): _al_num_chk(a, b); return a - b\n" + "def al_num_mul(a, b): _al_num_chk(a, b); return a * b\n")

# Erlang checked `num` helpers appended after the module's functions when the prepared AST calls them.
def xar_t11_erl_num_helpers(info) -> str:
    if (not al_truthy((
        lambda h:
            (al_bool(("num_add" in h)) or (al_bool(("num_sub" in h)) or al_bool(("num_mul" in h))))
    )(info.get("helpers")))):
        return ""
    else:
        return ("%% Alien `num`: an exact integer or a float; mixing the two is a type error as in Alien\n" + "al_num_add(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A + B;\n" + "al_num_add(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n" + "al_num_sub(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A - B;\n" + "al_num_sub(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n" + "al_num_mul(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A * B;\n" + "al_num_mul(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n")

# Parameter list, return marker and return type of a definition, the pieces a generated forwarder or
# interface method reuses verbatim.
def xar_def_sig_parts(d):
    params = xar_strip_rest_marker(head(tail(tail(d))), None)
    rest = tail(tail(tail(d)))
    has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _body = xar_split_defun_parts_ev(rest, None)
    return (params, has_ret, raw_ret)

# Recognize a `!`-prefixed symbol in a type-argument position (a static capability `!io`, a declared
# `!e` effect variable, or a `!Type` uniqueness sigil), which is the only shape an effect argument takes.
def xar_bang_sym_p(x) -> bool:
    return (
        (lambda s: (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Lowercased name of a `!`-prefixed symbol with the sigil removed (`!fs-ro` -> `fs-ro`).
def xar_bang_sym_name(x) -> str:
    s = str(x)
    return string_downcase(al_sub(s, 1, al_len(s)))

# Recognize a static capability argument (`!io`, `!fs-ro`, ...) applied to an effect-parameterized type.
def xar_cap_type_arg_p(x) -> bool:
    return (xar_cap_name_valid_p(xar_bang_sym_name(x)) if al_truthy(xar_bang_sym_p(x)) else None)

# Recognize an effect argument filling a slot the applied header does not resolve: when the type constructor is
# imported or otherwise unknown, a `!`-symbol naming one of the enclosing function's declared effect variables is
# an effect argument, never a value type (a `!Node` uniqueness sigil names no effect variable and stays a value).
def xar_evset_eff_arg_p(a, tp, evset) -> bool:
    return (
        (
            (al_bool((string_downcase(str(a)) in evset)) if al_truthy(xar_bang_sym_p(a)) else None)
            if (not (evset is None))
            else None
        )
        if al_equal(tp, "")
        else None
    )

# Recognize built-in Alien type constructors whose arguments must never be stripped as user effect arguments.
def xar_builtin_type_ctor_p(hn: str) -> bool:
    return (
        True
        if al_equal(hn, "?")
        else (
            True
            if al_equal(hn, "or")
            else (
                True
                if al_equal(hn, "tuple")
                else (
                    True
                    if al_equal(hn, "values")
                    else (
                        True
                        if al_equal(hn, "future")
                        else (
                            True
                            if al_equal(hn, "pid")
                            else (
                                True
                                if al_equal(hn, "list")
                                else (
                                    True
                                    if al_equal(hn, "vec")
                                    else (
                                        True
                                        if al_equal(hn, "pvec")
                                        else (
                                            True
                                            if al_equal(hn, "map")
                                            else (
                                                True
                                                if al_equal(hn, "pair")
                                                else (
                                                    True
                                                    if al_equal(hn, "fn")
                                                    else (
                                                        True
                                                        if al_equal(hn, "function")
                                                        else (True if al_equal(hn, "struct") else xar_prim_vec_head_p(hn))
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

# Recognize one erased effect argument of a type application: a capability (`!io`), a capability set
# (`(!io !fs)`), the pure spec `()` (on declared effect slots or unresolved constructors), any `!`-symbol
# filling a declared `!e` slot of the applied header, or a declared effect variable applied to an unresolved constructor.
def xar_eff_type_arg_p(a, tp, evset) -> bool:
    tp_eff = (xar_eff_var_str_p(tp) if stringp(tp) else None)
    if al_truthy(xar_bang_sym_p(a)):
        return al_or(
            xar_cap_type_arg_p(a),
            lambda: (tp_eff if al_truthy(tp_eff) else xar_evset_eff_arg_p(a, tp, evset))
        )
    elif (a is None):
        return (tp_eff if al_truthy(tp_eff) else al_equal(tp, ""))
    elif (pairp(a) and al_truthy(xar_proper_list_p(a)) and al_truthy(xar_all_p(a, xar_eff_sym_valid_p))):
        return True
    else:
        return None

# Walk a type application's arguments against the applied declaration's header parameters in
# lockstep, dropping every argument that fills an `!e` effect slot (or names a capability directly).
def xar_strip_eff_args_loop(args, tps, evset, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        tp = (head(tps) if pairp(tps) else "")
        rem_tps = (tail(tps) if pairp(tps) else None)
        if al_truthy(xar_eff_type_arg_p(a, tp, evset)):
            return xar_strip_eff_args_loop(tail(args), rem_tps, evset, acc)
        else:
            return xar_strip_eff_args_loop(tail(args), rem_tps, evset, cons(a, acc))

# Cheap guard: could any argument be an effect spec at all (so the applied header is resolved only
# for the rare effect-parameterized application)?
def xar_any_eff_shaped_arg_p(args) -> bool:
    if (not pairp(args)):
        return None
    elif ((head(args) is None) or
        al_truthy(xar_bang_sym_p(head(args))) or
        (pairp(head(args)) and
            al_truthy(xar_proper_list_p(head(args))) and
            al_truthy(xar_all_p(head(args), xar_eff_sym_valid_p)))):
        return True
    else:
        return xar_any_eff_shaped_arg_p(tail(args))

# Erase effect arguments from `(Router !io)` / `(Route str i64 !io)` / `(Router ())` so every target's
# type parameter list carries value types only; built-in constructors, uniqueness sigils (`!vec`, `!Node`),
# and the `compact` view are untouched.
def xar_strip_eff_type_args(args, hn, stbl, mod_ctx):
    if (al_truthy(xar_builtin_type_ctor_p(hn)) or (not al_truthy(xar_any_eff_shaped_arg_p(args)))):
        return args
    else:
        return xar_strip_eff_args_loop(args, xar_resolve_type_tparams(hn, stbl, mod_ctx), xar_cur_evset(stbl), None)

# Literal natural-number length of a length-indexed vector annotation, or -1 when the argument is
# missing, is not an integer literal, is negative, or exceeds i64 (`(vec T n)` with a symbolic `n`
# stays unindexed).
def xar_vec_len_lit(x) -> int:
    if (numberp(x) and (not f64p(x)) and (x >= 0) and (x <= 9223372036854775807)):
        return x
    else:
        return -1

# Declared length of `(vec T N)` / `(pvec T N)`, or -1 for a plain one-argument vector annotation.
def xar_vec_tail_len(args) -> int:
    if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        return xar_vec_len_lit(head(tail(args)))
    else:
        return -1

# Declared length of a primitive `(f64-vec N)`-style annotation, or -1 when it carries no literal length.
def xar_prim_vec_len(args) -> int:
    if (pairp(args) and (tail(args) is None)):
        return xar_vec_len_lit(head(args))
    else:
        return -1

# Recognize the five length-indexable primitive vector heads (`f64-vec`, `i64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
def xar_prim_vec_head_p(nm: str) -> bool:
    return (
        al_equal(nm, "f64-vec") or
        (
            al_equal(nm, "i64-vec") or
            (al_equal(nm, "f32-vec") or (al_equal(nm, "i32-vec") or al_equal(nm, "u8-vec")))
        )
    )

# `/* len=N */` provenance comment appended to targets whose type system cannot carry the length itself.
def xar_len_cmt(n: int) -> str:
    return (" /* len=" + str(n) + " */")

# Element type of a primitive length-indexed vector in Python, JS/TS, or Rust (Rust uses it to build `[T; N]`).
def xar_prim_vec_elem(nm: str, lang: str) -> str:
    if al_equal(nm, "f64-vec"):
        return xar_lang_case(lang, "float", "number", "f64")
    elif al_equal(nm, "f32-vec"):
        return xar_lang_case(lang, "float", "number", "f32")
    elif al_equal(nm, "i64-vec"):
        return xar_lang_case(lang, "int", "bigint", "i64")
    elif al_equal(nm, "i32-vec"):
        return xar_lang_case(lang, "int", "number", "i32")
    else:
        return xar_lang_case(lang, "int", "number", "u8")

# Go element type of a primitive length-indexed vector, used to build `[]T /* len=N */`.
def xar_go_prim_vec_elem(nm: str) -> str:
    if al_equal(nm, "f64-vec"):
        return "float64"
    elif al_equal(nm, "f32-vec"):
        return "float32"
    elif al_equal(nm, "i64-vec"):
        return "int64"
    elif al_equal(nm, "i32-vec"):
        return "int32"
    else:
        return "uint8"

# C++20 element type of a primitive length-indexed vector, used to build `std::vector<T> /* len=N */`.
def xar_cpp_prim_vec_elem(nm: str) -> str:
    if al_equal(nm, "f64-vec"):
        return "double"
    elif al_equal(nm, "f32-vec"):
        return "float"
    elif al_equal(nm, "i64-vec"):
        return "int64_t"
    elif al_equal(nm, "i32-vec"):
        return "int32_t"
    else:
        return "uint8_t"

# Erlang element type of a primitive length-indexed vector: Erlang lists carry no length, so
# `(f64-vec N)` is the same `list(float())` its unindexed spelling renders as.
def xar_erl_prim_vec_elem(nm: str) -> str:
    if (al_equal(nm, "f64-vec") or al_equal(nm, "f32-vec")):
        return "float()"
    else:
        return "integer()"

# Convert a declaration's generic type parameters (excluding `!`-prefixed effect variables) into collision-free target identifiers and a scoped lookup map.
def xar_disambig_tparams(tps, kw, is_go):
    vtps, _evs = xar_partition_tparams(tps)
    if (vtps is None):
        return (None, None)
    else:
        return xar_disambig_tparams_loop(vtps, kw, is_go, {}, None, {})

# Recognize Alien's built-in primitive and container type names (ignoring any leading `!` uniqueness
# sigil).
def xar_known_prim_type_p(nm0):
    _ub, nm = xar_strip_bang(nm0)
    return (
        al_equal(nm, "i64") or
        (
            al_equal(nm, "int") or
            (
                al_equal(nm, "fixnum") or
                (
                    al_equal(nm, "num") or
                    (
                        al_equal(nm, "number") or
                        (
                            al_equal(nm, "f64") or
                            (
                                al_equal(nm, "float") or
                                (
                                    al_equal(nm, "bool") or
                                    (
                                        al_equal(nm, "boolean") or
                                        (
                                            al_equal(nm, "str") or
                                            (
                                                al_equal(nm, "string") or
                                                (
                                                    al_equal(nm, "sym") or
                                                    (
                                                        al_equal(nm, "symbol") or
                                                        (
                                                            al_equal(nm, "slice") or
                                                            (
                                                                al_equal(nm, "f64-vec") or
                                                                (
                                                                    al_equal(nm, "i64-vec") or
                                                                    (
                                                                        al_equal(nm, "f32-vec") or
                                                                        (
                                                                            al_equal(nm, "i32-vec") or
                                                                            (
                                                                                al_equal(nm, "u8-vec") or
                                                                                (
                                                                                    al_equal(nm, "vec") or
                                                                                    (
                                                                                        al_equal(nm, "vector") or
                                                                                        (
                                                                                            al_equal(nm, "pvec") or
                                                                                            (
                                                                                                al_equal(nm, "map") or
                                                                                                (
                                                                                                    al_equal(nm, "pid") or
                                                                                                    (
                                                                                                        al_equal(nm, "any") or
                                                                                                        (
                                                                                                            al_equal(nm, "val") or
                                                                                                            (
                                                                                                                al_equal(nm, "list") or
                                                                                                                (
                                                                                                                    al_equal(nm, "pair") or
                                                                                                                    (
                                                                                                                        al_equal(nm, "tuple") or
                                                                                                                        (
                                                                                                                            al_equal(nm, "future") or
                                                                                                                            (
                                                                                                                                al_equal(nm, "fn") or
                                                                                                                                (al_equal(nm, "function") or (al_equal(nm, "values") or al_equal(nm, "struct")))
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

# Check whether a lowercased symbol was declared as a generic type parameter anywhere in the file.
def xar_all_tparams_has_p(nm, stbl):
    return (
        (lambda atp: (al_bool((not (atp is None))) and al_bool((nm in atp))))(stbl.get("__all_tparams"))
        if (not (stbl is None))
        else None
    )

# Look up the declared type-parameter list for a generic type across qualified, module-local,
# imported, and top-level scopes.
def xar_resolve_type_tparams(hn, stbl, mod_ctx):
    if (stbl is None):
        return None
    else:
        sl = xar_last_slash_loop(hn, 0, al_len(hn), -1)
        if ((sl > 0) and (al_wrap((sl + 1)) < al_len(hn))):
            pfx = al_sub(hn, 0, sl)
            mem = al_sub(hn, al_wrap((sl + 1)), al_len(hn))
            al = (None if (mod_ctx is None) else mod_ctx.get(("__al_" + pfx)))
            tm = (pfx if (al is None) else al)
            return stbl.get(("__type_tparams_" + tm + "/" + mem))
        else:
            hit_cm = (
                None
                if (mod_ctx is None)
                else (
                    lambda cm:
                        (None if (cm is None) else stbl.get(("__type_tparams_" + cm + "/" + hn)))
                )(mod_ctx.get("__curmod"))
            )
            if (not (hit_cm is None)):
                return hit_cm
            else:
                uq = (None if (mod_ctx is None) else mod_ctx.get(("__uq_" + hn)))
                hit_uq = (None if (uq is None) else stbl.get(("__type_tparams_" + uq + "/" + hn)))
                if (not (hit_uq is None)):
                    return hit_uq
                else:
                    return stbl.get(("__type_tparams_" + hn))

# Check whether a type name resolves to a known non-generic (0-arity) struct or ADT in the current
# module context.
def xar_has_zero_type_in_ctx_p(nm, stbl, mod_ctx):
    if (stbl is None):
        return None
    else:
        sl = xar_last_slash_loop(nm, 0, al_len(nm), -1)
        if ((sl > 0) and (al_wrap((sl + 1)) < al_len(nm))):
            pfx = al_sub(nm, 0, sl)
            mem = al_sub(nm, al_wrap((sl + 1)), al_len(nm))
            al = (None if (mod_ctx is None) else mod_ctx.get(("__al_" + pfx)))
            tm = (pfx if (al is None) else al)
            return (
                al_bool((("__type_" + tm + "/" + mem) in stbl)) and
                al_bool((stbl.get(("__type_tparams_" + tm + "/" + mem)) is None))
            )
        else:
            hit_cm = (
                None
                if (mod_ctx is None)
                else (
                    lambda cm:
                        (
                            al_bool((not (cm is None))) and
                            (
                                al_bool((("__type_" + cm + "/" + nm) in stbl)) and
                                al_bool((stbl.get(("__type_tparams_" + cm + "/" + nm)) is None))
                            )
                        )
                )(mod_ctx.get("__curmod"))
            )
            if al_truthy(hit_cm):
                return True
            else:
                uq = (None if (mod_ctx is None) else mod_ctx.get(("__uq_" + nm)))
                if ((not (uq is None)) and
                    (("__type_" + uq + "/" + nm) in stbl) and
                    (stbl.get(("__type_tparams_" + uq + "/" + nm)) is None)):
                    return True
                else:
                    return (
                        (al_bool((nm in stbl)) or al_bool((("__type_" + nm) in stbl))) and
                        al_bool((stbl.get(("__type_tparams_" + nm)) is None))
                    )

# Return true when every element of a list is a valid Alien type expression in the current module
# context.
def xar_is_type_expr_list_ctx_p(xs, stbl, tpset, mod_ctx):
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xar_is_type_expr_ctx_p(head(xs), stbl, tpset, mod_ctx))):
        return xar_is_type_expr_list_ctx_p(tail(xs), stbl, tpset, mod_ctx)
    else:
        return None

# Validate whether an S-expression is a well-formed Alien type annotation (primitive, generic param,
# compound, or user type).
def xar_is_type_expr_ctx_p(ty, stbl, tpset, mod_ctx):
    if (al_truthy(xar_t15_record_p(ty)) or
        al_truthy(xar_t15_projection_trait(ty, stbl)) or
        al_truthy(xar_t18b_dyn_type_p(ty))):
        return True
    elif al_truthy(xar_t12_sym_lit_p(ty)):
        return True
    elif al_truthy(xar_t12_refine_p(ty, stbl, mod_ctx)):
        return True
    elif symbolp(ty):
        isb, nm = xar_strip_bang(string_downcase(str(ty)))
        if al_truthy(isb):
            return al_or(
                xar_known_prim_type_p(nm),
                lambda: (True if ((not (tpset is None)) and (nm in tpset)) else xar_all_tparams_has_p(nm, stbl))
            )
        else:
            return al_or(
                xar_known_prim_type_p(nm),
                lambda: (
                    True
                    if ((not (tpset is None)) and (nm in tpset))
                    else al_or(xar_all_tparams_has_p(nm, stbl), lambda: xar_has_zero_type_in_ctx_p(nm, stbl, mod_ctx))
                )
            )
    elif (pairp(ty) and
        al_truthy(xar_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        (not al_eq(head(ty), True))):
        isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        args = tail(ty)
        n = xar_proper_list_len(args)
        if (al_truthy(isb) and al_equal(hn, "vec")):
            return (
                xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx)
                if al_truthy((
                    True
                    if al_num_eq(n, 1)
                    else (
                        (
                            True
                            if (xar_vec_tail_len(args) >= 0)
                            else al_or(
                                xar_t12_len_var_p(head(tail(args)), stbl, tpset),
                                lambda: xar_t21_compound_len_p(head(tail(args)), stbl, tpset)
                            )
                        )
                        if al_num_eq(n, 2)
                        else None
                    )
                ))
                else None
            )
        elif (al_truthy(isb) and al_equal(hn, "map")):
            return (xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx) if al_num_eq(n, 2) else None)
        elif al_truthy(xar_prim_vec_head_p(hn)):
            return (
                (
                    True
                    if (xar_prim_vec_len(args) >= 0)
                    else al_or(
                        xar_t12_len_var_p(head(args), stbl, tpset),
                        lambda: xar_t21_compound_len_p(head(args), stbl, tpset)
                    )
                )
                if al_num_eq(n, 1)
                else None
            )
        elif al_truthy(isb):
            return None
        elif (al_equal(hn, "vec") or al_equal(hn, "pvec")):
            return (
                xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx)
                if al_truthy((
                    True
                    if al_num_eq(n, 1)
                    else (
                        (
                            True
                            if (xar_vec_tail_len(args) >= 0)
                            else al_or(
                                xar_t12_len_var_p(head(tail(args)), stbl, tpset),
                                lambda: xar_t21_compound_len_p(head(tail(args)), stbl, tpset)
                            )
                        )
                        if al_num_eq(n, 2)
                        else None
                    )
                ))
                else None
            )
        elif (al_equal(hn, "list") or al_equal(hn, "?") or al_equal(hn, "future")):
            return (xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx) if al_num_eq(n, 1) else None)
        elif al_truthy(xar_str_eq2(hn, "map", "pair")):
            return (xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx) if al_num_eq(n, 2) else None)
        elif al_truthy(xar_str_eq2(hn, "values", "tuple")):
            return xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx)
        elif al_equal(hn, "struct"):
            return (xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx) if al_num_eq(n, 1) else None)
        elif al_equal(hn, "or"):
            return (xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx) if (n >= 2) else None)
        elif al_equal(hn, "pid"):
            return (xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx) if al_num_eq(n, 1) else None)
        elif al_truthy(xar_str_eq2(hn, "fn", "function")):
            return (
                (
                    (
                        xar_is_type_expr_ctx_p(head(tail(args)), stbl, tpset, mod_ctx)
                        if al_truthy(xar_is_type_expr_list_ctx_p(head(args), stbl, tpset, mod_ctx))
                        else None
                    )
                    if al_truthy(xar_proper_list_p(head(args)))
                    else None
                )
                if al_truthy((
                    True
                    if al_num_eq(n, 2)
                    else (xar_eff_spec_valid_p(head(tail(tail(args)))) if al_num_eq(n, 3) else None)
                ))
                else None
            )
        else:
            lowhd = string_downcase(str(head(ty)))
            tps = xar_resolve_type_tparams(lowhd, stbl, mod_ctx)
            vargs = xar_strip_eff_type_args(args, lowhd, stbl, mod_ctx)
            return (
                (
                    xar_is_type_expr_list_ctx_p(vargs, stbl, tpset, mod_ctx)
                    if al_num_eq(xar_proper_list_len(vargs), xar_proper_list_len(xar_value_tparams(tps)))
                    else None
                )
                if (not (tps is None))
                else None
            )
    else:
        return None

# Convenience wrapper validating a type expression with local type parameters and no module context.
def xar_is_type_expr_in_p(ty, stbl, tpset):
    return xar_is_type_expr_ctx_p(ty, stbl, tpset, None)

# Convenience wrapper validating a type expression against the top-level symbol table.
def xar_is_type_expr_p(ty, stbl):
    return xar_is_type_expr_ctx_p(ty, stbl, None, None)

# Destructure a parameter or field item into `(values sym has-ty ty has-pred pred)` supporting `(x
# T)` and `(x T pred)` refinements.
def xar_split_typed_param(item):
    if (pairp(item) and symbolp(head(item)) and pairp(tail(item))):
        if (tail(tail(item)) is None):
            return (head(item), True, head(tail(item)), None, None)
        elif (pairp(tail(tail(item))) and (tail(tail(tail(item))) is None)):
            return (head(item), True, head(tail(item)), True, head(tail(tail(item))))
        else:
            return (sym("_"), None, None, None, None)
    elif symbolp(item):
        return (item, None, None, None, None)
    else:
        return (sym("_"), None, None, None, None)

# Destructure a possibly typed field/parameter `(name Type)` into `(values sym has-ty ty)`.
def xar_split_typed_item(item):
    sym_2, has_ty, ty, _hp, _p = xar_split_typed_param(item)
    return (sym_2, has_ty, ty)

# Split a `let` binder into `(values lhs has-ty ty)` when written with a gradual type annotation `(x
# Type)`.
def xar_split_let_lhs(lhs):
    if (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs)) and (tail(tail(lhs)) is None)):
        return (head(lhs), True, head(tail(lhs)))
    else:
        return (lhs, None, None)

# Find the index closing the parenthesis opened at index 0, or -1 when it is never closed.
def xar_paren_close_idx(s, i, n, depth):
    if (i >= n):
        return -1
    elif al_num_eq(al_at(s, i), 40):
        return xar_paren_close_idx(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
    elif al_num_eq(al_at(s, i), 41):
        if (depth <= 1):
            return i
        else:
            return xar_paren_close_idx(s, al_wrap((i + 1)), n, al_wrap((depth - 1)))
    else:
        return xar_paren_close_idx(s, al_wrap((i + 1)), n, depth)

# True only when a rendered type string is wrapped in ONE outer parenthesis pair, so a union of two
# parenthesized function types is still parenthesized before `[]` or `| null` is appended.
def xar_paren_wrapped_p(s):
    n = al_len(s)
    return (
        al_bool((n >= 2)) and
        (
            al_bool(al_num_eq(al_at(s, 0), 40)) and
            al_bool(al_num_eq(xar_paren_close_idx(s, 0, n, 0), al_wrap((n - 1))))
        )
    )

# Splice a nested closed union's members into its parent so `(or i64 (or str bool))` renders as one
# flat set of alternatives on every target (unions are associative, and Go block comments cannot
# nest).
def xar_flatten_or_args_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(head(xs)) and
        symbolp(head(head(xs))) and
        al_truthy(xar_proper_list_p(head(xs))) and
        al_equal(string_downcase(str(head(head(xs)))), "or")):
        return xar_flatten_or_args_loop(tail(xs), xar_rev_append(xar_flatten_or_args(tail(head(xs))), acc))
    else:
        return xar_flatten_or_args_loop(tail(xs), cons(head(xs), acc))

# Flatten the member list of a closed union, recursively splicing nested `(or ...)` members.
def xar_flatten_or_args(xs):
    if al_truthy(xar_proper_list_p(xs)):
        return xar_flatten_or_args_loop(xs, None)
    else:
        return xs

# Recognize the `nil` member of a closed union, written either as the empty list or as the bare
# symbol `nil`, so `(or T nil)` can be hoisted into the nullable wrapper every target spells itself.
def xar_ty_nil_member_p(x):
    return (al_bool((x is None)) or (symbolp(x) and al_equal(string_downcase(str(x)), "nil")))

# Partition a flattened union member list into "saw a nil member" plus the surviving members.
def xar_or_split_nil_loop(xs, has, acc):
    if (not pairp(xs)):
        return (has, reverse(acc))
    elif al_truthy(xar_ty_nil_member_p(head(xs))):
        return xar_or_split_nil_loop(tail(xs), True, acc)
    else:
        return xar_or_split_nil_loop(tail(xs), has, cons(head(xs), acc))

# Recognize the nullable wrapper `(? T)` so a canonicalized union never nests two of them.
def xar_ty_opt_p(ty):
    return (
        pairp(ty) and
        (
            symbolp(head(ty)) and
            (al_bool((not (head(ty) is None))) and (al_equal(str(head(ty)), "?") and pairp(tail(ty))))
        )
    )

# Canonicalize a closed union that lists `nil` among its members into the nullable wrapper `(? T)`,
# so every target emits its own idiomatic nullable spelling instead of falling back to the dynamic
# `Any`/`unknown`/`AlienVal`/`any` type that a literal `nil` alternative would otherwise force.
def xar_canon_or_nil_ty(ty):
    if (not (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xar_proper_list_p(ty)))):
        return ty
    else:
        hn = string_downcase(str(head(ty)))
        if al_equal(hn, "or"):
            has_nil, mems = xar_or_split_nil_loop(xar_flatten_or_args(tail(ty)), None, None)
            if (not al_truthy(has_nil)):
                return ty
            else:
                base = (None if (mems is None) else (head(mems) if (tail(mems) is None) else cons(sym("or"), mems)))
                if (base is None):
                    return None
                else:
                    return [sym("?"), xar_canon_or_nil_ty(base)]
        elif (al_equal(hn, "?") and pairp(tail(ty))):
            inner = xar_canon_or_nil_ty(head(tail(ty)))
            if al_truthy(xar_ty_opt_p(inner)):
                return inner
            elif al_eq(inner, head(tail(ty))):
                return ty
            else:
                return [sym("?"), inner]
        else:
            return ty

# Resolve a bare, non-generic type-alias name to the type expression it was declared with, honoring
# module-qualified names, the enclosing module, and unqualified imports; nil when it names no alias.
def xar_type_alias_target(ty, env, stbl):
    if ((stbl is None) or (ty is None) or (not symbolp(ty))):
        return None
    else:
        raw = str(ty)
        n = al_len(raw)
        sl = xar_last_slash_loop(raw, 0, n, -1)
        if ((sl > 0) and (al_wrap((sl + 1)) < n)):
            pfx = string_downcase(al_sub(raw, 0, sl))
            meml = string_downcase(al_sub(raw, al_wrap((sl + 1)), n))
            al = (None if (env is None) else xar_env_aliases(env))
            tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
            return stbl.get(("__type_target_" + tm + "/" + meml))
        else:
            low = string_downcase(raw)
            cm = (None if (env is None) else xar_env_curmod(env))
            hit_cm = (None if (cm is None) else stbl.get(("__type_target_" + cm + "/" + low)))
            if (not (hit_cm is None)):
                return hit_cm
            else:
                uq = (None if (env is None) else xar_env_unqual(env))
                tm = (None if (uq is None) else uq.get(low))
                hit_uq = (None if (tm is None) else stbl.get(("__type_target_" + tm + "/" + low)))
                if (not (hit_uq is None)):
                    return hit_uq
                else:
                    return stbl.get(("__type_target_" + low))

# Follow a chain of bare type aliases to the underlying type expression, bounded so a cyclic
# declaration can never spin, and returning the original expression when nothing resolves.
def xar_expand_ty_alias(ty, env, stbl, depth):
    if (depth <= 0):
        return ty
    else:
        tgt = xar_type_alias_target(ty, env, stbl)
        if (tgt is None):
            return ty
        else:
            return xar_expand_ty_alias(tgt, env, stbl, al_wrap((depth - 1)))

# Drop duplicate rendered union alternatives, preserving first-occurrence order, so targets that
# collapse several Alien types onto one spelling (`sym` and `str` both become `str` in Python) do
# not print that spelling twice.
def xar_dedup_strs_loop(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    elif (head(xs) in seen):
        return xar_dedup_strs_loop(tail(xs), seen, acc)
    else:
        return xar_dedup_strs_loop(tail(xs), map_put(seen, head(xs), True), cons(head(xs), acc))

# Deduplicate a list of rendered type strings in declaration order.
def xar_dedup_strs(xs):
    return xar_dedup_strs_loop(xs, {}, None)

# Skip ASCII spaces and tabs forward from `i` inside `s[0..end)` for O(N) block-comment stripping.
# local
def xar_strip_ws_fwd(s: str, i: int, end: int) -> int:
    if ((i < end) and
        al_truthy((
            lambda c:
                (
                    al_bool(al_num_eq(c, 32)) or
                    (al_bool(al_num_eq(c, 9)) or (al_bool(al_num_eq(c, 10)) or al_bool(al_num_eq(c, 13))))
                )
        )(al_at(s, i)))):
        return xar_strip_ws_fwd(s, al_wrap((i + 1)), end)
    else:
        return i

# Skip ASCII spaces and tabs backward from `end` inside `s[lo..end)` for O(N) block-comment stripping.
# local
def xar_strip_ws_bwd(s: str, lo: int, end: int) -> int:
    if ((end > lo) and
        al_truthy((
            lambda c:
                (
                    al_bool(al_num_eq(c, 32)) or
                    (al_bool(al_num_eq(c, 9)) or (al_bool(al_num_eq(c, 10)) or al_bool(al_num_eq(c, 13))))
                )
        )(al_at(s, al_wrap((end - 1)))))):
        return xar_strip_ws_bwd(s, lo, al_wrap((end - 1)))
    else:
        return end

# Single-pass O(N) scanner stripping every closed `/* ... */` span while matching iterative prefix trimming.
# local
def xar_strip_blk_cmts_loop(s: str, pos: int, n: int, have_text: bool, acc) -> str:
    i = string_find(s, "/*", pos)
    if (i < 0):
        if ((acc is None) and al_num_eq(pos, 0)):
            return s
        else:
            return bytes_concat(reverse((cons(al_sub(s, pos, n), acc) if (pos < n) else acc)))
    else:
        e = string_find(s, "*/", al_wrap((i + 2)))
        if (e < 0):
            if ((acc is None) and al_num_eq(pos, 0)):
                return s
            else:
                return bytes_concat(reverse((cons(al_sub(s, pos, n), acc) if (pos < n) else acc)))
        else:
            lo = (pos if al_truthy(have_text) else xar_strip_ws_fwd(s, pos, i))
            hi = xar_strip_ws_bwd(s, lo, i)
            acc1 = (cons(al_sub(s, lo, hi), acc) if (lo < hi) else acc)
            return xar_strip_blk_cmts_loop(s, al_wrap((e + 2)), n, (have_text if al_truthy(have_text) else al_bool((lo < hi))), acc1)

# Remove `/* ... */` spans from a rendered type string so a nested union comment never lands inside
# an enclosing union comment (block comments nest in neither Go nor C++).
def xar_strip_blk_cmts(s):
    return xar_strip_blk_cmts_loop(s, 0, al_len(s), None, None)

# Strip embedded block comments from every rendered union alternative in order.
def xar_strip_blk_cmts_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xar_strip_blk_cmts_list(tail(xs), cons(xar_strip_blk_cmts(head(xs)), acc))

# Render a list of Alien type expressions into target-language type strings in order.
def xar_render_type_list_in(tys, lang, kw, env, stbl, acc):
    if (not pairp(tys)):
        return reverse(acc)
    else:
        return xar_render_type_list_in(tail(tys), lang, kw, env, stbl, cons(xar_render_type_in(head(tys), lang, kw, env, stbl), acc))

# Render a list of Alien type expressions without a lexical/module scope environment.
def xar_render_type_list(tys, lang, kw, stbl, acc):
    return xar_render_type_list_in(tys, lang, kw, None, stbl, acc)

# Synthesize positional TypeScript function-type parameter lists (`a0: T0, a1: T1`).
def xar_ts_fn_args_loop(tys, idx, acc):
    if (tys is None):
        return string_join(reverse(acc), ", ")
    else:
        return xar_ts_fn_args_loop(tail(tys), al_wrap((idx + 1)), cons(("a" + str(idx) + ": " + head(tys)), acc))

# Render atomic types, resolving type parameters before primitive and scoped names.
# local
def xar_render_type_symbol(ty, lang: str, kw, env, stbl) -> str:
    is_js = xar_str_eq2(lang, "js", "ts")
    isb, nm0 = xar_strip_bang(string_downcase(str(ty)))
    nm = nm0
    raw_sym = (al_sub(str(ty), 1, al_len(str(ty))) if al_truthy(isb) else str(ty))
    eff_tp = xar_eff_tpset(None, stbl)
    if ((not (eff_tp is None)) and (nm in eff_tp)):
        hit = eff_tp.get(nm)
        if stringp(hit):
            return hit
        else:
            return xar_pascal_ident(nm, kw)
    elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return xar_lang_case(lang, "int", "bigint", "i64")
    elif al_equal(nm, "int"):
        return xar_lang_case(lang, "int", "bigint", xar_t11_int_name(stbl, "rust"))
    elif al_truthy(xar_str_eq2(nm, "num", "number")):
        return xar_lang_case(lang, "int | float", "(bigint | number)", xar_t11_num_name(stbl))
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return xar_lang_case(lang, "float", "number", "f64")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        if al_truthy(is_js):
            return "boolean"
        else:
            return "bool"
    elif al_truthy(xar_str_eq2(nm, "str", "string")):
        return xar_lang_case(lang, "str", "string", "String")
    elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
        return xar_lang_case(lang, "str", "string", "Symbol")
    elif al_equal(nm, "slice"):
        return xar_lang_case(lang, "str", "string", "&str")
    elif al_equal(nm, "f64-vec"):
        return xar_lang_case(lang, "list[float]", "Float64Array", "Vec<f64>")
    elif al_equal(nm, "i64-vec"):
        return xar_lang_case(lang, "list[int]", "bigint[]", "Vec<i64>")
    elif al_equal(nm, "f32-vec"):
        return xar_lang_case(lang, "list[float]", "Float32Array", "Vec<f32>")
    elif al_equal(nm, "i32-vec"):
        return xar_lang_case(lang, "list[int]", "Int32Array", "Vec<i32>")
    elif al_equal(nm, "u8-vec"):
        return xar_lang_case(lang, "list[int]", "Uint8Array", "Vec<u8>")
    elif al_equal(nm, "pid"):
        return "Pid"
    elif (al_equal(nm, "any") or al_equal(nm, "val") or al_equal(nm, "t")):
        return xar_lang_case(lang, "Any", "unknown", "Val")
    elif (al_equal(nm, "list") or al_equal(nm, "vec") or al_equal(nm, "vector") or al_equal(nm, "pvec")):
        return xar_lang_case(lang, "list[Any]", "readonly unknown[]", "Vec<Val>")
    elif al_equal(nm, "map"):
        return xar_lang_case(lang, "dict[Any, Any]", "ReadonlyMap<unknown, unknown>", "HashMap<Val, Val>")
    elif al_equal(nm, "pair"):
        return xar_lang_case(lang, "tuple[Any, Any]", "[unknown, unknown]", "(Val, Val)")
    elif al_equal(nm, "future"):
        return xar_lang_case(lang, "Future[Any]", "Promise<any>", "Future<Value>")
    elif al_equal(nm, "tuple"):
        return xar_lang_case(lang, "tuple[Any, ...]", "readonly unknown[]", "Vec<Val>")
    elif (env is None):
        return xar_lookup_pascal(raw_sym, stbl, kw)
    else:
        return xar_lookup_pascal_in(raw_sym, env, stbl, kw, lang)

# Render a normalized type application with effect arguments erased.
# local
def xar_render_type_application(ty, lang: str, kw, env, stbl) -> str:
    _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
    args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env))
    stbl_sub = xar_stbl_rust_dyn(stbl, lang)
    if al_equal(hn, "?"):
        inner = (
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
            if pairp(args)
            else xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        )
        if al_equal(lang, "py"):
            return (inner + " | None")
        elif al_equal(lang, "js"):
            return ("(" + inner + " | null)")
        elif al_equal(lang, "ts"):
            if (al_truthy(xar_str_contains_p(inner, "=>")) and (not al_truthy(xar_paren_wrapped_p(inner)))):
                return ("(" + inner + ") | null")
            else:
                return (inner + " | null")
        else:
            return ("Option<" + inner + ">")
    elif al_equal(hn, "tuple"):
        ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, None)
        return xar_lang_case(
            lang,
            ("tuple[()]" if (ts is None) else ("tuple[" + string_join(ts, ", ") + "]")),
            ("[" + string_join(ts, ", ") + "]"),
            ("()" if (ts is None) else (("(" + head(ts) + ",)") if (tail(ts) is None) else ("(" + string_join(ts, ", ") + ")")))
        )
    elif al_equal(hn, "future"):
        elem = (
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
            if pairp(args)
            else xar_lang_case(lang, "Any", "any", "Value")
        )
        return xar_lang_case(lang, ("Future[" + elem + "]"), ("Promise<" + elem + ">"), ("Future<" + elem + ">"))
    elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec")):
        elem = (
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
            if pairp(args)
            else xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        )
        vlen = (-1 if al_equal(hn, "list") else xar_vec_tail_len(args))
        slen = xar_t12_len_ident(
            (
                ""
                if al_equal(hn, "list")
                else xar_t12_vec_tail_len_sym(args, stbl, xar_eff_tpset(None, stbl))
            ),
            kw
        )
        ts_arr = (
            ("readonly (" + elem + ")[]")
            if ((al_truthy(xar_str_contains_p(elem, "=>")) or
                    al_truthy(xar_str_contains_p(elem, " | ")) or
                    al_truthy(xar_str_contains_p(elem, "/*")) or
                    ((al_len(elem) >= 9) and al_equal(al_sub(elem, 0, 9), "readonly "))) and
                (not al_truthy(xar_paren_wrapped_p(elem))))
            else ("readonly " + elem + "[]")
        )
        if (al_len(slen) > 0):
            return xar_t12_sym_len_str("", elem, ts_arr, slen, lang, None)
        elif (vlen < 0):
            return xar_lang_case(lang, ("list[" + elem + "]"), ts_arr, ("Vec<" + elem + ">"))
        elif al_equal(lang, "py"):
            return ("Annotated[list[" + elem + "], " + str(vlen) + "]")
        elif al_equal(lang, "js"):
            return ("Array<" + elem + ">")
        elif al_equal(lang, "ts"):
            return (ts_arr + xar_len_cmt(vlen))
        else:
            return ("[" + elem + "; " + str(vlen) + "]")
    elif al_truthy(xar_prim_vec_head_p(hn)):
        vlen = xar_prim_vec_len(args)
        slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, xar_eff_tpset(None, stbl)), kw)
        base = xar_render_type_in(head(ty), lang, kw, env, stbl)
        if (al_len(slen) > 0):
            return xar_t12_sym_len_str(base, "", "", slen, lang, True)
        elif (vlen < 0):
            return base
        elif al_equal(lang, "py"):
            return ("Annotated[" + base + ", " + str(vlen) + "]")
        elif al_equal(lang, "js"):
            return base
        elif al_equal(lang, "ts"):
            return (base + xar_len_cmt(vlen))
        else:
            return ("[" + xar_prim_vec_elem(hn, lang) + "; " + str(vlen) + "]")
    elif al_equal(hn, "map"):
        kt = (
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
            if pairp(args)
            else xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        )
        vt = (
            xar_render_type_in(head(tail(args)), lang, kw, env, stbl_sub)
            if (pairp(args) and pairp(tail(args)))
            else xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        )
        return xar_lang_case(
            lang,
            ("dict[" + kt + ", " + vt + "]"),
            ("ReadonlyMap<" + kt + ", " + vt + ">"),
            ("HashMap<" + kt + ", " + vt + ">")
        )
    elif al_equal(hn, "pair"):
        at = (
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
            if pairp(args)
            else xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        )
        bt = (
            xar_render_type_in(head(tail(args)), lang, kw, env, stbl_sub)
            if (pairp(args) and pairp(tail(args)))
            else xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        )
        return xar_lang_case(
            lang,
            ("tuple[" + at + ", " + bt + "]"),
            ("[" + at + ", " + bt + "]"),
            ("(" + at + ", " + bt + ")")
        )
    elif al_equal(hn, "values"):
        ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, None)
        return xar_lang_case(
            lang,
            ("tuple[()]" if (ts is None) else (head(ts) if (tail(ts) is None) else ("tuple[" + string_join(ts, ", ") + "]"))),
            (head(ts) if (pairp(ts) and (tail(ts) is None)) else ("[" + string_join(ts, ", ") + "]")),
            ("()" if (ts is None) else (head(ts) if (tail(ts) is None) else ("(" + string_join(ts, ", ") + ")")))
        )
    elif al_truthy(xar_str_eq2(hn, "fn", "function")):
        ps = (
            xar_render_type_list_in(head(args), lang, kw, env, stbl_sub, None)
            if (pairp(args) and al_truthy(xar_proper_list_p(head(args))))
            else None
        )
        rt = (
            xar_render_type_in(head(tail(args)), lang, kw, env, stbl_sub)
            if (pairp(args) and pairp(tail(args)))
            else xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        )
        rs_dyn = (
            al_equal(lang, "rust") and
            (al_bool((not (stbl is None))) and al_bool(("__rust_dyn_fn" in stbl)))
        )
        return xar_lang_case(
            lang,
            ("Callable[[" + string_join(ps, ", ") + "], " + rt + "]"),
            ("((" + xar_ts_fn_args_loop(ps, 0, None) + ") => " + rt + ")"),
            (
                ("Box<dyn Fn(" + string_join(ps, ", ") + ") -> " + rt + ">")
                if al_truthy(rs_dyn)
                else ("impl Fn(" + string_join(ps, ", ") + ") -> " + rt)
            )
        )
    elif al_equal(hn, "struct"):
        if (pairp(args) and (tail(args) is None)):
            return xar_render_type_in(head(args), lang, kw, env, stbl)
        else:
            return xar_render_type_in(sym("any"), lang, kw, env, stbl)
    elif al_equal(hn, "or"):
        return xar_t12_or_str(args, lang, kw, env, stbl_sub)
    elif al_equal(hn, "pid"):
        if pairp(args):
            m = xar_render_type_in(head(args), lang, kw, env, stbl_sub)
            if al_equal(lang, "py"):
                return ("Pid[" + m + "]")
            else:
                return ("Pid<" + m + ">")
        else:
            return "Pid"
    else:
        cname = (
            xar_lookup_pascal(str(head(ty)), stbl, kw)
            if (env is None)
            else xar_lookup_pascal_in(str(head(ty)), env, stbl, kw, lang)
        )
        ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, None)
        if (ts is None):
            return cname
        elif al_equal(lang, "py"):
            return (cname + "[" + string_join(ts, ", ") + "]")
        else:
            return (cname + "<" + string_join(ts, ", ") + ">")

# Normalize Alien type syntax and select the shared target's atomic or applied type renderer.
def xar_render_type_in(ty0, lang, kw, env, stbl):
    ty = xar_canon_or_nil_ty(ty0)
    if al_truthy(xar_t15_record_p(ty)):
        return xar_t15_render_record(ty, lang, kw, env, stbl, None)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return xar_t18b_render_dyn_type(ty, lang, kw, env, stbl, None)
    elif al_truthy(xar_t15_projection_trait(ty, stbl)):
        return xar_t15_render_projection(ty, lang, kw, env, stbl)
    elif al_truthy(xar_t12_sym_lit_p(ty)):
        return xar_t12_sym_union_str([xar_t12_sym_lit_name(ty)], lang)
    elif al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env))):
        return xar_t12_refine_decorate(
            xar_render_type_in(xar_t12_refine_base(ty), lang, kw, env, stbl),
            xar_t12_refine_note(ty),
            lang
        )
    elif symbolp(ty):
        return xar_render_type_symbol(ty, lang, kw, env, stbl)
    elif (pairp(ty) and symbolp(head(ty))):
        return xar_render_type_application(ty, lang, kw, env, stbl)
    else:
        return xar_render_type_in(sym("any"), lang, kw, env, stbl)

# Translate an Alien type expression into target syntax without an active module scope.
def xar_render_type(ty, lang, kw, stbl):
    return xar_render_type_in(ty, lang, kw, None, stbl)

# Insert a list of generic type-parameter names into a lookup set.
def xar_tparam_strs_to_set(tps: XarStrlist, m: XarStrset) -> XarStrset:
    if (tps is None):
        return m
    else:
        return xar_tparam_strs_to_set(tail(tps), map_put(m, head(tps), True))

# Check whether a compound type application carries a module-qualified constructor or an effect-shaped argument
# (e.g. `(ExtRouter !e)`, `(ExtRouter !io)`, `(ExtRouter ())`, `(m/ExtBox i64)`) so single-field structs using
# imported/external parameterized types are never split into two untyped fields.
def xar_ext_type_app_p(ty, evset) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda hs:
                                    (True if (string_find(hs, "/", 0) >= 0) else xar_any_eff_arg_for_evset_p(tail(ty), evset))
                            )(str(head(ty)))
                            if pairp(tail(ty))
                            else None
                        )
                        if al_truthy(xar_proper_list_p(ty))
                        else None
                    )
                    if (not al_eq(head(ty), True))
                    else None
                )
                if (not (head(ty) is None))
                else None
            )
            if symbolp(head(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# True when any argument of a type application is a concrete capability, `()`, capability list, or active `!e`.
def xar_any_eff_arg_for_evset_p(args, evset) -> bool:
    if (not pairp(args)):
        return None
    elif al_truthy((
        lambda a:
            (
                True
                if (a is None)
                else al_or(
                    xar_cap_type_arg_p(a),
                    lambda: al_or(
                        xar_evset_eff_arg_p(a, "", evset),
                        lambda: (
                            (xar_all_p(a, xar_eff_sym_valid_p) if al_truthy(xar_proper_list_p(a)) else None)
                            if pairp(a)
                            else None
                        )
                    )
                )
            )
    )(head(args))):
        return True
    else:
        return xar_any_eff_arg_for_evset_p(tail(args), evset)

# Stats vec: (vec defuns structs eff-fns sys-exec jit spawn pmap stbl io)
# Normalize both `(struct S f1 f2)` and `(struct S (f1 f2))` field syntax, distinguishing a single
# typed field `(x i64)` (including imported effect-parameterized types) from a field list.
def xar_struct_fields_ctx(form, stbl, tpset, mod_ctx):
    r2 = tail(tail(form))
    if (r2 is None):
        return None
    elif pairp(tail(r2)):
        return r2
    else:
        f0 = head(r2)
        if (f0 is None):
            return None
        elif symbolp(f0):
            return r2
        elif pairp(f0):
            if (symbolp(head(f0)) and
                pairp(tail(f0)) and
                (tail(tail(f0)) is None) and
                (al_truthy(xar_is_type_expr_ctx_p(head(tail(f0)), stbl, tpset, mod_ctx)) or
                    al_truthy(xar_ext_type_app_p(head(tail(f0)), xar_cur_evset(stbl))))):
                return r2
            else:
                return f0
        else:
            return r2

# Extract normalized struct field specs using a local type-parameter set and no module context.
def xar_struct_fields_with(form, stbl, tpset):
    return xar_struct_fields_ctx(form, stbl, tpset, None)

# Extract normalized struct field specs by deriving the type- and effect-parameter sets from the struct header.
def xar_struct_fields(form, stbl):
    _sym, _raw, tps = xar_split_type_hdr(head(tail(form)))
    tpset = xar_tparam_strs_to_set(xar_value_tparams(tps), {})
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tps)
    return xar_struct_fields_with(form, stbl_tp, tpset)

# Strip optional type annotations from struct/variant field specs, returning bare field name symbols.
def xar_field_names_loop(fields, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        fnm, _has, _ty = xar_split_typed_item(head(fields))
        return xar_field_names_loop(tail(fields), cons(fnm, acc))

# Extract raw field type expressions (`nil` for untyped or type-parameterized fields) from struct/variant specs.
def xar_field_tys_loop(fields, tpset, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        _fnm, has_ty, ty = xar_split_typed_item(head(fields))
        keep = (
            (
                True
                if (not symbolp(ty))
                else (
                    True
                    if (tpset is None)
                    else (lambda _isb, nm: al_bool((not (nm in tpset))))(*(xar_strip_bang(string_downcase(str(ty)))))
                )
            )
            if al_truthy(has_ty)
            else None
        )
        return xar_field_tys_loop(tail(fields), tpset, cons((ty if al_truthy(keep) else None), acc))

# Peel leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` contract clauses off a
# function body.
def xar_split_contracts_loop(forms, reqs_rev, ens_rev, decs_rev):
    if (pairp(forms) and
        pairp(tail(forms)) and
        pairp(head(forms)) and
        al_truthy(xar_proper_list_p(head(forms))) and
        symbolp(head(head(forms)))):
        hn = string_downcase(str(head(head(forms))))
        if al_equal(hn, "requires"):
            return xar_split_contracts_loop(tail(forms), xar_rev_append(tail(head(forms)), reqs_rev), ens_rev, decs_rev)
        elif al_equal(hn, "ensures"):
            return xar_split_contracts_loop(tail(forms), reqs_rev, xar_rev_append(tail(head(forms)), ens_rev), decs_rev)
        elif al_equal(hn, "decreases"):
            return xar_split_contracts_loop(tail(forms), reqs_rev, ens_rev, xar_rev_append(tail(head(forms)), decs_rev))
        else:
            return (reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms)
    else:
        return (reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), ([None] if (forms is None) else forms))

# Recognize the twelve static capability/effect names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`,
# `actors`, `jit`, `try`, `dyn`, `ffi`, `pure`).
def xar_cap_name_valid_p(low):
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
                                    (
                                        al_equal(low, "try") or
                                        (al_equal(low, "dyn") or (al_equal(low, "ffi") or al_equal(low, "pure")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Validate a single static `!cap` capability annotation symbol.
def xar_cap_sym_valid_p(x):
    return (
        (
            lambda s:
                (
                    (
                        xar_cap_name_valid_p(string_downcase(al_sub(s, 1, al_len(s))))
                        if al_num_eq(al_at(s, 0), 33)
                        else None
                    )
                    if (al_len(s) > 1)
                    else None
                )
        )(str(x))
        if symbolp(x)
        else None
    )

# Validate a single `!`-prefixed capability or declared effect-variable symbol in a `def` header.
def xar_cap_sym_valid_ev_p(x, evset):
    return al_or(
        xar_cap_sym_valid_p(x),
        lambda: (
            al_bool((not (evset is None))) and
            (symbolp(x) and al_bool((string_downcase(str(x)) in evset)))
        )
    )

# Validate that every element of a capability list `(!io !fs ...)` is a valid static capability symbol.
def xar_cap_list_valid_p(xs) -> bool:
    return (xar_all_p(xs, xar_cap_sym_valid_p) if al_truthy(xar_proper_list_p(xs)) else None)

# Validate that every element of a capability/effect list is a static capability or declared effect variable.
def xar_cap_list_valid_ev_p(xs, evset) -> bool:
    return (
        xar_all_p(xs, (lambda x: xar_cap_sym_valid_ev_p(x, evset)))
        if al_truthy(xar_proper_list_p(xs))
        else None
    )

# Check whether a form is a valid static capability spec (`!cap` or non-empty proper list `(!cap ...)`).
def xar_cap_spec_valid_p(c0):
    return al_or(
        xar_cap_sym_valid_p(c0),
        lambda: (
            (xar_cap_list_valid_p(c0) if al_truthy(xar_proper_list_p(c0)) else None)
            if pairp(c0)
            else None
        )
    )

# Check whether a form is a valid `def` capability/effect spec under the function's declared effect-variable set.
def xar_cap_spec_valid_ev_p(c0, evset):
    return al_or(
        xar_cap_sym_valid_ev_p(c0, evset),
        lambda: (
            (xar_cap_list_valid_ev_p(c0, evset) if al_truthy(xar_proper_list_p(c0)) else None)
            if pairp(c0)
            else None
        )
    )

# Validate a single `!`-prefixed effect/capability symbol in `(fn (A ...) R eff)` type position.
def xar_eff_sym_valid_p(x):
    return (
        (lambda s: (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Check whether a form is a valid 3rd-argument `(fn ...)` effect spec (`()`, `!pure`, `!cap`, `!e`, or `(!cap !e ...)`).
def xar_eff_spec_valid_p(c0):
    return (
        True
        if (c0 is None)
        else al_or(
            xar_eff_sym_valid_p(c0),
            lambda: (
                (xar_all_p(c0, xar_eff_sym_valid_p) if al_truthy(xar_proper_list_p(c0)) else None)
                if pairp(c0)
                else None
            )
        )
    )

# Return true if a capability spec denotes pure-only (`!pure` or `(!pure ...)`).
def xar_cap_spec_pure_p(c0):
    if symbolp(c0):
        return al_equal(string_downcase(str(c0)), "!pure")
    elif (pairp(c0) and al_truthy(xar_proper_list_p(c0))):
        return xar_all_p(c0, (lambda x: (symbolp(x) and al_equal(string_downcase(str(x)), "!pure"))))
    else:
        return None

# Peel an optional static capability or declared effect-variable spec from a function header when followed by a body.
def xar_split_defun_cap_ev(rest, evset):
    if (pairp(rest) and pairp(tail(rest))):
        c0 = head(rest)
        if al_truthy(xar_cap_spec_valid_ev_p(c0, evset)):
            return (True, c0, tail(rest))
        else:
            return (None, None, rest)
    else:
        return (None, None, rest)

# Peel an optional static capability annotation (`!io` or `(!io !fs)`) from a function's header when
# followed by a body.
def xar_split_defun_cap(rest):
    return xar_split_defun_cap_ev(rest, None)

# Format a multi-capability spec list back into `(!a !b)` text for rendered doc comments.
def xar_fmt_cap_spec_list(xs, acc):
    if (xs is None):
        return ("(" + string_join(reverse(acc), " ") + ")")
    else:
        return xar_fmt_cap_spec_list(tail(xs), cons(str(head(xs)), acc))

# Render a single or list capability spec as readable Alien text for header comments.
def xar_fmt_cap_spec(c0):
    if symbolp(c0):
        return str(c0)
    elif pairp(c0):
        return xar_fmt_cap_spec_list(c0, None)
    else:
        return ""

# Split a refined return type `(T pred)` from a compound type expression while honoring local type parameters.
def xar_split_ret_refinement_tp(rawret, stbl, tpset, mod_ctx):
    if (pairp(rawret) and
        al_truthy(xar_proper_list_p(rawret)) and
        pairp(tail(rawret)) and
        (tail(tail(rawret)) is None)):
        t0 = head(rawret)
        p0 = head(tail(rawret))
        if al_eq(p0, sym("result")):
            return (t0, True, p0)
        elif ((not pairp(p0)) or al_truthy(xar_is_type_expr_ctx_p(rawret, stbl, tpset, mod_ctx))):
            return (rawret, None, None)
        else:
            return (t0, True, p0)
    else:
        return (rawret, None, None)

# Split a refined return type `(T pred)` from a compound type expression (such as `(list i64)`) in
# function signatures.
def xar_split_ret_refinement_ctx(rawret, stbl, mod_ctx):
    return xar_split_ret_refinement_tp(rawret, stbl, None, mod_ctx)

# Top-level wrapper splitting a refined return type `(T pred)` without a module context.
def xar_split_ret_refinement(rawret, stbl):
    return xar_split_ret_refinement_ctx(rawret, stbl, None)

# Peel an optional `-> RetType` annotation off the start of a function's body forms.
def xar_split_defun_body(rest):
    if (pairp(rest) and
        symbolp(head(rest)) and
        al_eq(head(rest), sym("->")) and
        pairp(tail(rest)) and
        pairp(tail(tail(rest)))):
        return (True, head(tail(rest)), tail(tail(rest)))
    else:
        return (None, None, ([None] if (rest is None) else rest))

# Parse a function header's optional return type, capability/effect spec (honoring declared `evset`), contract clauses, and body.
def xar_split_defun_parts_ev(rest, evset):
    has_ret, ret_ty, after_ret = xar_split_defun_body(rest)
    has_cap, cap_spec, rem = xar_split_defun_cap_ev(after_ret, evset)
    reqs, ens, decs, body = xar_split_contracts_loop(rem, None, None, None)
    return (has_ret, ret_ty, has_cap, cap_spec, reqs, ens, decs, body)

# Parse a function header's optional return type, static capability spec, contract clauses
# (`requires`/`ensures`/`decreases`), and body.
def xar_split_defun_parts_ex(rest):
    return xar_split_defun_parts_ev(rest, None)

# Parse a function's return type, contracts, and body while ignoring its capability annotation.
def xar_split_defun_parts(rest):
    has_ret, ret_ty, _hc, _cs, reqs, ens, decs, body = xar_split_defun_parts_ex(rest)
    return (has_ret, ret_ty, reqs, ens, decs, body)

# Push elements of a (possibly dotted) S-expression onto an explicit worklist stack for
# tail-recursive traversal.
def xar_push_list_rev(xs, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xar_push_list_rev(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# Test whether a callee name is an mmap, Unix-socket, or streaming subprocess pipe I/O primitive
# counted in the render summary banner.
def xar_is_io_builtin_p(hn):
    return (
        al_equal(hn, "mmap-file") or
        (
            al_equal(hn, "unix-listen") or
            (
                al_equal(hn, "unix-accept") or
                (
                    al_equal(hn, "unix-connect") or
                    (
                        al_equal(hn, "unix-read-line") or
                        (
                            al_equal(hn, "unix-write") or
                            (
                                al_equal(hn, "unix-close") or
                                (
                                    al_equal(hn, "proc-spawn") or
                                    (al_equal(hn, "proc-write") or (al_equal(hn, "proc-read-line") or al_equal(hn, "proc-wait")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Tail-recursive AST walk counting effectful primitives (`sys-exec`, JIT, `spawn`, `pmap`,
# mmap/socket I/O) outside quotes.
def xar_prescan_expr_loop(stk, sx, jt, sp, pm, io):
    if (stk is None):
        return (sx, jt, sp, pm, io)
    else:
        e = head(stk)
        rem = tail(stk)
        if (not pairp(e)):
            return xar_prescan_expr_loop(rem, sx, jt, sp, pm, io)
        else:
            hd = head(e)
            if (not symbolp(hd)):
                return xar_prescan_expr_loop(xar_push_list_rev(e, rem), sx, jt, sp, pm, io)
            else:
                hn = str(hd)
                if al_truthy(xar_str_eq2(hn, "quote", "__xa_vec_lit")):
                    return xar_prescan_expr_loop(rem, sx, jt, sp, pm, io)
                else:
                    nsx = (al_wrap((sx + 1)) if al_equal(hn, "sys-exec") else sx)
                    njt = (
                        al_wrap((jt + 1))
                        if (al_equal(hn, "xa-jit-call") or
                            al_equal(hn, "xa-jit-sandbox") or
                            al_equal(hn, "xa-jit-sandbox-stats") or
                            al_equal(hn, "xa-jit-sandbox-isolated"))
                        else jt
                    )
                    nsp = (al_wrap((sp + 1)) if al_equal(hn, "spawn") else sp)
                    npm = (al_wrap((pm + 1)) if al_equal(hn, "pmap") else pm)
                    nio = (al_wrap((io + 1)) if al_truthy(xar_is_io_builtin_p(hn)) else io)
                    return xar_prescan_expr_loop(xar_push_list_rev(tail(e), rem), nsx, njt, nsp, npm, nio)

# Check whether any field of a `data` variant sanitizes to a candidate JS/TS discriminant property
# name.
def xar_data_fields_have_name_p(fields, target, kw):
    if (not pairp(fields)):
        return None
    else:
        fsym, _has, _ty = xar_split_typed_item(head(fields))
        fnm = xar_sanitize_ident(str(fsym), "js", kw)
        if al_equal(fnm, target):
            return True
        else:
            return xar_data_fields_have_name_p(tail(fields), target, kw)

# Check whether any variant of an ADT already uses a candidate discriminant property name.
def xar_data_variants_have_field_p(variants, target, kw):
    if (not pairp(variants)):
        return None
    else:
        v = head(variants)
        if (pairp(v) and al_truthy(xar_data_fields_have_name_p(tail(v), target, kw))):
            return True
        else:
            return xar_data_variants_have_field_p(tail(variants), target, kw)

# Prepend `_` to the JS/TS ADT discriminant tag (`tag`, `_tag`, ...) until it avoids every variant
# field name.
def xar_data_pick_dtag_loop(variants, cand, kw):
    if al_truthy(xar_data_variants_have_field_p(variants, cand, kw)):
        return xar_data_pick_dtag_loop(variants, ("_" + cand), kw)
    else:
        return cand

# Choose a collision-free discriminant property name (`tag` by default) for a JS/TS tagged-union ADT.
def xar_data_pick_dtag(variants):
    return xar_data_pick_dtag_loop(variants, "tag", xar_kw_js())

# Mark which variant fields recursively reference the enclosing ADT so Rust rendering wraps them in
# `Box<T>`.
def xar_data_self_flags(fields, tlow, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        _fsym, has_ty, ty = xar_split_typed_item(head(fields))
        is_self = (
            (
                (symbolp(ty) and al_equal(string_downcase(str(ty)), tlow)) or
                (pairp(ty) and (symbolp(head(ty)) and al_equal(string_downcase(str(head(ty))), tlow)))
            )
            if al_truthy(has_ty)
            else None
        )
        return xar_data_self_flags(tail(fields), tlow, cons(is_self, acc))

# Record the original spelling only for tokens that contribute to the casing map.
# local
def xar_decl_case_put(src: str, start: int, end: int, cases: dict[Any, Any]) -> dict[Any, Any]:
    tok = al_sub(src, start, end)
    return map_put(cases, string_downcase(tok), tok)

# Single-pass raw-source scanner capturing original declaration casing of `data`, `struct`, and
# variant names before reader case-folding.
# local
def xar_scan_decl_cases_loop(src: str, idx: int, n: int, depth: int, kind: int, inmod: bool, quoted: bool, cases: dict[Any, Any]) -> dict[Any, Any]:
    p = xar_skip_ws(src, idx, n)
    if (p >= n):
        return cases
    else:
        cc = al_at(src, p)
        d_top = (2 if al_truthy(inmod) else 1)
        d_hdr = (3 if al_truthy(inmod) else 2)
        if al_num_eq(cc, 39):
            return xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, depth, kind, inmod, (True if al_num_eq(depth, 0) else quoted), cases)
        elif al_num_eq(cc, 34):
            end = xar_cs_skip_str(src, al_wrap((p + 1)), n)
            nkind = (
                0
                if (al_num_eq(depth, d_top) and (al_num_eq(kind, 1) or al_num_eq(kind, 2) or al_num_eq(kind, 3)))
                else kind
            )
            return xar_scan_decl_cases_loop(src, end, n, depth, nkind, inmod, None, cases)
        elif (al_num_eq(cc, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
            if al_num_eq(depth, 0):
                return xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, 1), n, 0, 0, None, None, cases)
            else:
                nkind = (6 if (al_num_eq(depth, d_top) and al_num_eq(kind, 4)) else (0 if (al_num_eq(depth, d_top) and (al_num_eq(kind, 1) or al_num_eq(kind, 2) or al_num_eq(kind, 3))) else kind))
                return xar_scan_decl_cases_loop(src, al_wrap((p + 2)), n, al_wrap((depth + 1)), nkind, inmod, None, cases)
        elif al_num_eq(cc, 40):
            if (al_num_eq(depth, 0) and al_truthy(quoted)):
                return xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, 1), n, 0, 0, None, None, cases)
            else:
                nkind = (1 if al_num_eq(depth, 0) else (1 if (al_num_eq(depth, 1) and al_num_eq(kind, 11)) else (7 if (al_num_eq(depth, d_top) and al_num_eq(kind, 2)) else (8 if (al_num_eq(depth, d_top) and al_num_eq(kind, 3)) else (5 if (al_num_eq(depth, d_top) and al_num_eq(kind, 4)) else (0 if (al_num_eq(depth, d_top) and (al_num_eq(kind, 1) or al_num_eq(kind, 2) or al_num_eq(kind, 3))) else (6 if (al_num_eq(depth, d_hdr) and al_num_eq(kind, 5)) else kind)))))))
                return xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, al_wrap((depth + 1)), nkind, inmod, None, cases)
        elif al_num_eq(cc, 41):
            if (depth <= 0):
                return xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, 0, 0, None, None, cases)
            else:
                nd = al_wrap((depth - 1))
                ninmod = (None if al_num_eq(nd, 0) else inmod)
                nd_top = (2 if al_truthy(ninmod) else 1)
                nkind = (0 if al_num_eq(nd, 0) else (11 if (al_truthy(ninmod) and al_num_eq(nd, 1)) else (4 if (al_num_eq(nd, nd_top) and
                    (al_num_eq(kind, 5) or al_num_eq(kind, 6) or al_num_eq(kind, 7) or al_num_eq(kind, 9))) else kind)))
                return xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, nd, nkind, ninmod, None, cases)
        else:
            end0 = xar_atom_end(src, p, n, p)
            end = (al_wrap((p + 1)) if (end0 <= p) else end0)
            if (al_num_eq(depth, d_top) and al_num_eq(kind, 1)):
                low = string_downcase(al_sub(src, p, end))
                nk = (2 if al_equal(low, "data") else (3 if (al_equal(low, "struct") or
                    al_equal(low, "defstruct") or
                    al_equal(low, "type") or
                    al_equal(low, "newtype") or
                    al_equal(low, "trait")) else (10 if (al_num_eq(depth, 1) and al_equal(low, "module")) else 0)))
                if al_num_eq(nk, 0):
                    return xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, end, n, 1), n, (1 if al_truthy(inmod) else 0), (11 if al_truthy(inmod) else 0), inmod, None, cases)
                else:
                    return xar_scan_decl_cases_loop(src, end, n, depth, nk, inmod, None, cases)
            elif (al_num_eq(depth, 1) and al_num_eq(kind, 10)):
                return xar_scan_decl_cases_loop(src, end, n, depth, 11, True, None, cases)
            elif (al_num_eq(depth, d_top) and al_num_eq(kind, 2)):
                return xar_scan_decl_cases_loop(src, end, n, depth, 4, inmod, None, xar_decl_case_put(src, p, end, cases))
            elif (al_num_eq(depth, d_top) and al_num_eq(kind, 3)):
                return xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, end, n, 1), n, (1 if al_truthy(inmod) else 0), (11 if al_truthy(inmod) else 0), inmod, None, xar_decl_case_put(src, p, end, cases))
            elif (al_num_eq(depth, d_hdr) and al_num_eq(kind, 7)):
                return xar_scan_decl_cases_loop(src, end, n, depth, 9, inmod, None, xar_decl_case_put(src, p, end, cases))
            elif (al_num_eq(depth, d_hdr) and al_num_eq(kind, 8)):
                return xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, end, n, 2), n, (1 if al_truthy(inmod) else 0), (11 if al_truthy(inmod) else 0), inmod, None, xar_decl_case_put(src, p, end, cases))
            elif (al_num_eq(depth, d_top) and al_num_eq(kind, 4)):
                return xar_scan_decl_cases_loop(src, end, n, depth, 4, inmod, None, xar_decl_case_put(src, p, end, cases))
            elif (al_num_eq(depth, d_hdr) and al_num_eq(kind, 5)):
                return xar_scan_decl_cases_loop(src, end, n, depth, 6, inmod, None, xar_decl_case_put(src, p, end, cases))
            else:
                return xar_scan_decl_cases_loop(src, end, n, depth, kind, inmod, None, cases)

# Build a lowercased-to-original-case map for type and variant declarations from raw Alien source
# text.
def xar_scan_decl_cases(src):
    if ((src is None) or (not stringp(src))):
        return {}
    else:
        n = al_len(src)
        return xar_scan_decl_cases_loop(src, xar_skip_shebang(src, n), n, 0, 0, None, None, {})

# Advance past leading `;` comment delimiters so extracted docblock text begins at the comment body.
def xar_doc_strip_semi(s, i, end):
    if ((i < end) and al_num_eq(al_at(s, i), 59)):
        return xar_doc_strip_semi(s, al_wrap((i + 1)), end)
    else:
        return i

# Trim trailing CR bytes from CRLF comment lines so scanned docblocks stay LF-normalized.
def xar_doc_strip_cr(s, i, end):
    if ((end > i) and al_num_eq(al_at(s, al_wrap((end - 1))), 13)):
        return xar_doc_strip_cr(s, i, al_wrap((end - 1)))
    else:
        return end

# Detect decorative divider lines (`===`, `---`, `***`, etc.) so section rules never attach as docblocks.
def xar_doc_divider_loop(s, i, n, cnt):
    if (i >= n):
        return al_bool((cnt >= 3))
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 9)):
            return xar_doc_divider_loop(s, al_wrap((i + 1)), n, cnt)
        elif (al_num_eq(c, 61) or
            al_num_eq(c, 45) or
            al_num_eq(c, 95) or
            al_num_eq(c, 42) or
            al_num_eq(c, 126) or
            al_num_eq(c, 35)):
            return xar_doc_divider_loop(s, al_wrap((i + 1)), n, al_wrap((cnt + 1)))
        else:
            return None

# Strip comment delimiters and one optional space from a comment line, resetting pending lines on divider banners.
def xar_doc_add_comment_line(src, i, end, pending):
    e = xar_doc_strip_cr(src, i, end)
    s0 = xar_doc_strip_semi(src, i, e)
    s1 = (al_wrap((s0 + 1)) if ((s0 < e) and al_num_eq(al_at(src, s0), 32)) else s0)
    line = al_sub(src, s1, e)
    if al_truthy(xar_doc_divider_loop(line, 0, al_len(line), 0)):
        return None
    else:
        return cons(line, pending)

# Tail-recursively check whether a slice contains only spaces, tabs, or CR bytes for docblock trimming.
def xar_doc_blank_loop(s, i, n):
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xar_doc_blank_loop(s, al_wrap((i + 1)), n)
        else:
            return None

# Check whether a scanned docblock line is whitespace-only so outer blank lines can be stripped.
def xar_doc_blank_line_p(s):
    return xar_doc_blank_loop(s, 0, al_len(s))

# Drop leading blank lines from an accumulated docblock line list before finalizing it.
def xar_doc_trim_head(xs):
    if (xs is None):
        return None
    elif al_truthy(xar_doc_blank_line_p(head(xs))):
        return xar_doc_trim_head(tail(xs))
    else:
        return xs

# Trim outer blank lines and restore top-to-bottom order for a collected docblock, returning nil if empty.
def xar_doc_finalize(pending):
    t1 = xar_doc_trim_head(pending)
    if (t1 is None):
        return None
    else:
        return xar_doc_trim_head(reverse(t1))

# Finalize pending docblock lines and store them under a form's positional key when non-empty.
def xar_doc_put(docmap, key, pending):
    lines = xar_doc_finalize(pending)
    if (lines is None):
        return docmap
    else:
        return map_put(docmap, key, lines)

# Advance past whitespace and comments at docblock-eligible depths, collecting contiguous comment lines and resetting on blank lines.
def xar_doc_skip_ws(src, i, n, at_bol, pending):
    if (i >= n):
        return (n, pending)
    else:
        cc = al_at(src, i)
        if (al_num_eq(cc, 32) or
            al_num_eq(cc, 9) or
            al_num_eq(cc, 13) or
            al_num_eq(cc, 11) or
            al_num_eq(cc, 12)):
            return xar_doc_skip_ws(src, al_wrap((i + 1)), n, at_bol, pending)
        elif al_num_eq(cc, 10):
            return xar_doc_skip_ws(src, al_wrap((i + 1)), n, True, (None if al_truthy(at_bol) else pending))
        elif al_num_eq(cc, 59):
            nl = bytes_find_byte(src, al_wrap((i + 1)), 10)
            end = (n if (nl < 0) else nl)
            nxt = (n if (nl < 0) else al_wrap((nl + 1)))
            npend = (xar_doc_add_comment_line(src, i, end, pending) if al_truthy(at_bol) else pending)
            return xar_doc_skip_ws(src, nxt, n, True, npend)
        else:
            return (i, pending)

# Walk raw Alien source tracking paren depth and top-level `(module ...)` state to index contiguous docblocks
# under `t:<idx>` (top-level) and `m:<mod>:<subidx>` (module-level) positional keys.
def xar_scan_docblocks_loop(src, idx, n, depth, mod_st, top_idx, sub_idx, quoted, at_bol, pending, docmap):
    collect_p = (
        al_bool((not al_truthy(quoted))) and
        (
            al_bool(al_num_eq(depth, 0)) or
            (al_bool(al_num_eq(depth, 1)) and al_bool(al_num_eq(mod_st, 3)))
        )
    )
    p, pend = (
    xar_doc_skip_ws(src, idx, n, at_bol, pending)
    if al_truthy(collect_p)
    else (xar_skip_ws(src, idx, n), None)
)
    if (p >= n):
        return docmap
    else:
        cc = al_at(src, p)
        if (al_num_eq(cc, 39) or al_num_eq(cc, 96) or al_num_eq(cc, 44)):
            step = (
                2
                if (al_num_eq(cc, 44) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 64))
                else 1
            )
            nmod = (0 if (al_num_eq(depth, 1) and (al_num_eq(mod_st, 1) or al_num_eq(mod_st, 2))) else mod_st)
            nq = (True if (al_num_eq(depth, 0) or (al_num_eq(depth, 1) and al_num_eq(mod_st, 3))) else quoted)
            return xar_scan_docblocks_loop(src, al_wrap((p + step)), n, depth, nmod, top_idx, sub_idx, nq, None, None, docmap)
        elif al_num_eq(cc, 34):
            nxt = xar_cs_skip_str(src, al_wrap((p + 1)), n)
            nmod = (0 if (al_num_eq(depth, 1) and (al_num_eq(mod_st, 1) or al_num_eq(mod_st, 2))) else mod_st)
            ntop = (al_wrap((top_idx + 1)) if al_num_eq(depth, 0) else top_idx)
            nsub = (al_wrap((sub_idx + 1)) if (al_num_eq(depth, 1) and al_num_eq(mod_st, 3)) else sub_idx)
            return xar_scan_docblocks_loop(src, nxt, n, depth, nmod, ntop, nsub, None, None, None, docmap)
        elif (al_num_eq(cc, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
            if al_num_eq(depth, 0):
                return xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, 1), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
            elif (al_num_eq(depth, 1) and al_num_eq(mod_st, 3)):
                return xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, 1), n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, docmap)
            else:
                nmod = (0 if (al_num_eq(depth, 1) and (al_num_eq(mod_st, 1) or al_num_eq(mod_st, 2))) else mod_st)
                return xar_scan_docblocks_loop(src, al_wrap((p + 2)), n, al_wrap((depth + 1)), nmod, top_idx, sub_idx, None, None, None, docmap)
        elif al_num_eq(cc, 40):
            if al_num_eq(depth, 0):
                if al_truthy(quoted):
                    return xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, 1), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
                else:
                    dm2 = xar_doc_put(docmap, ("t:" + str(top_idx)), pend)
                    return xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 1, 1, top_idx, 0, None, None, None, dm2)
            elif (al_num_eq(depth, 1) and al_num_eq(mod_st, 3)):
                dm2 = (
                    docmap
                    if al_truthy(quoted)
                    else xar_doc_put(docmap, ("m:" + str(top_idx) + ":" + str(sub_idx)), pend)
                )
                return xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, 1), n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, dm2)
            else:
                nmod = (0 if (al_num_eq(depth, 1) and (al_num_eq(mod_st, 1) or al_num_eq(mod_st, 2))) else mod_st)
                return xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, al_wrap((depth + 1)), nmod, top_idx, sub_idx, None, None, None, docmap)
        elif al_num_eq(cc, 41):
            if (depth <= 0):
                return xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 0, 0, top_idx, 0, None, None, None, docmap)
            elif al_num_eq(depth, 1):
                return xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
            elif (al_num_eq(depth, 2) and al_num_eq(mod_st, 3)):
                return xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, docmap)
            else:
                return xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, al_wrap((depth - 1)), mod_st, top_idx, sub_idx, None, None, None, docmap)
        else:
            end0 = xar_atom_end(src, p, n, p)
            end = (al_wrap((p + 1)) if (end0 <= p) else end0)
            if al_num_eq(depth, 0):
                return xar_scan_docblocks_loop(src, end, n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
            elif (al_num_eq(depth, 1) and al_num_eq(mod_st, 1)):
                tok = al_sub(src, p, end)
                low = string_downcase(tok)
                if (al_equal(low, "module") or al_equal(tok, "|module|")):
                    return xar_scan_docblocks_loop(src, end, n, 1, 2, top_idx, 0, None, None, None, docmap)
                else:
                    return xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, end, n, 1), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
            elif (al_num_eq(depth, 1) and al_num_eq(mod_st, 2)):
                return xar_scan_docblocks_loop(src, end, n, 1, 3, top_idx, 0, None, None, None, docmap)
            elif (al_num_eq(depth, 1) and al_num_eq(mod_st, 3)):
                return xar_scan_docblocks_loop(src, end, n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, docmap)
            else:
                return xar_scan_docblocks_loop(src, end, n, depth, mod_st, top_idx, sub_idx, None, None, None, docmap)

# Build a positional docblock map from raw Alien source text, returning an empty map for non-string or nil input.
def xar_scan_docblocks(src):
    if ((src is None) or (not stringp(src))):
        return {}
    else:
        n = al_len(src)
        return xar_scan_docblocks_loop(src, xar_skip_shebang(src, n), n, 0, 0, 0, 0, None, True, None, {})

# Compute the base PascalCase identifier for a type or variant, honoring original source casing when
# scanned.
def xar_pascal_base_for(raw, cases):
    low = string_downcase(raw)
    orig = (lambda c: (raw if (c is None) else c))((None if (cases is None) else cases.get(low)))
    return xar_pascal_loop(orig, 0, al_len(orig), True, None)

# Record declared generic value type parameters (excluding `!e` effect vars) and their Python TypeVar names in the symbol table.
def xar_add_tparams_map(tps, stbl):
    vtps, _evs = xar_partition_tparams(tps)
    if (vtps is None):
        return stbl
    else:
        tvars, _tpm = xar_disambig_tparams(vtps, xar_kw_py(), None)
        old = stbl.get("__all_tparams")
        m0 = ({} if (old is None) else old)
        m1 = xar_tparam_strs_to_set(vtps, m0)
        oldv = stbl.get("__all_tvar_names")
        v0 = ({} if (oldv is None) else oldv)
        v1 = xar_tparam_strs_to_set(tvars, v0)
        return map_put(map_put(map_put(stbl, "__all_tparams", m1), "__all_tvar_names", v1), "__has_generics", True)

# Register generated `<struct>-<field>` getters and `<struct>-with-<field>` updaters in an inline
# module's definition set.
def xar_mod_add_struct_def_names(mdefs, slow, fnames):
    if (fnames is None):
        return mdefs
    else:
        fn = string_downcase(str(head(fnames)))
        d1 = map_put(map_put(mdefs, (slow + "-" + fn), True), (slow + "-with-" + fn), True)
        return xar_mod_add_struct_def_names(d1, slow, tail(fnames))

# Register ADT variant constructors, `-p` predicates, and `<variant>-<field>` accessors in an inline
# module's definition set.
def xar_mod_add_data_var_defs(mdefs, variants):
    if (not pairp(variants)):
        return mdefs
    else:
        v = head(variants)
        if symbolp(v):
            vlow = string_downcase(str(v))
            return xar_mod_add_data_var_defs(map_put(map_put(mdefs, vlow, True), (vlow + "-p"), True), tail(variants))
        elif (pairp(v) and symbolp(head(v))):
            vlow = string_downcase(str(head(v)))
            fnames = xar_field_names_loop(tail(v), None)
            d0 = map_put(map_put(mdefs, vlow, True), (vlow + "-p"), True)
            d1 = xar_mod_add_variant_field_defs(d0, vlow, fnames)
            return xar_mod_add_data_var_defs(d1, tail(variants))
        else:
            return xar_mod_add_data_var_defs(mdefs, tail(variants))

# Register `<variant>-<field>` accessor names for one ADT variant in an inline module's definition
# set.
def xar_mod_add_variant_field_defs(mdefs, vlow, fnames):
    if (fnames is None):
        return mdefs
    else:
        fn = string_downcase(str(head(fnames)))
        return xar_mod_add_variant_field_defs(map_put(mdefs, (vlow + "-" + fn), True), vlow, tail(fnames))

# Record an inline module's `(export ...)` symbols (or `*`/`:all` wildcard export) in the symbol
# table.
def xar_prescan_mod_exps(args, stbl, mlow):
    if (args is None):
        return stbl
    else:
        a = head(args)
        if symbolp(a):
            low = string_downcase(str(a))
            if al_truthy(xar_str_eq2(low, "*", ":all")):
                return xar_prescan_mod_exps(tail(args), map_put(stbl, ("__mod_exp_all_" + mlow), True), mlow)
            else:
                cur = stbl.get(("__mod_exps_" + mlow))
                m1 = map_put(({} if (cur is None) else cur), low, True)
                return xar_prescan_mod_exps(tail(args), map_put(stbl, ("__mod_exps_" + mlow), m1), mlow)
        else:
            return xar_prescan_mod_exps(tail(args), stbl, mlow)

# Add a lowercased value/function name to an inline module's `__mod_defs_<mod>` registry when inside
# a module.
def xar_mod_put_def(stbl, mod_pfx, sym_low):
    if (mod_pfx is None):
        return stbl
    else:
        cur = stbl.get(("__mod_defs_" + mod_pfx))
        return map_put(stbl, ("__mod_defs_" + mod_pfx), map_put(({} if (cur is None) else cur), sym_low, True))

# Collect raw variant names of a `(data ...)` declaration in source order so renderers can emit
# tag/class runtime dispatch checks across multi-impl trait forwarders.
def xar_data_var_raws(vs, acc):
    if (not pairp(vs)):
        return reverse(acc)
    else:
        v = head(vs)
        return xar_data_var_raws(tail(vs), (cons(str(v), acc) if symbolp(v) else (cons(str(head(v)), acc) if (pairp(v) and symbolp(head(v))) else acc)))

# Register every variant of a `data` ADT in the symbol table with its fields, owning ADT, recursion
# flags, and PascalCase base.
def xar_prescan_data_variants(tlow, variants, stbl, cases, mod_pfx):
    if (not pairp(variants)):
        return stbl
    else:
        v = head(variants)
        if symbolp(v):
            vraw = str(v)
            vlow = string_downcase(vraw)
            pbase = xar_pascal_base_for(vraw, cases)
            key = (vlow if (mod_pfx is None) else (mod_pfx + "/" + vlow))
            st00 = map_put(map_put(map_put(map_put(stbl, key, None), ("__adt_" + key), tlow), ("__adt_self_" + key), None), ("__pascal_" + key), pbase)
            st0 = map_put(st00, (("__top_type_" if (mod_pfx is None) else "__mod_type_") + key), True)
            return xar_prescan_data_variants(tlow, tail(variants), st0, cases, mod_pfx)
        elif (pairp(v) and symbolp(head(v))):
            vraw = str(head(v))
            vlow = string_downcase(vraw)
            pbase = xar_pascal_base_for(vraw, cases)
            fnames = xar_field_names_loop(tail(v), None)
            tkey = (tlow if (mod_pfx is None) else (mod_pfx + "/" + tlow))
            ttps = stbl.get(("__type_tparams_" + tkey))
            ttpset = (None if (ttps is None) else xar_tparam_strs_to_set(ttps, {}))
            ftys = xar_field_tys_loop(tail(v), ttpset, None)
            sflags = xar_data_self_flags(tail(v), tlow, None)
            key = (vlow if (mod_pfx is None) else (mod_pfx + "/" + vlow))
            st00 = map_put(map_put(map_put(map_put(map_put(stbl, key, fnames), ("__ftys_" + key), ftys), ("__adt_" + key), tlow), ("__adt_self_" + key), sflags), ("__pascal_" + key), pbase)
            st0 = map_put(st00, (("__top_type_" if (mod_pfx is None) else "__mod_type_") + key), True)
            return xar_prescan_data_variants(tlow, tail(variants), st0, cases, mod_pfx)
        else:
            return xar_prescan_data_variants(tlow, tail(variants), stbl, cases, mod_pfx)

# Extract the `(impl ...)` form from a prescanned impl record vector `#(form impl-mod aliases unqual)`.
def xar_impl_rec_form(r):
    if vecp(r):
        return al_at(r, 0)
    else:
        return r

# Extract the enclosing inline module name (or `nil`) from a prescanned impl record.
def xar_impl_rec_mod(r):
    if vecp(r):
        return al_at(r, 1)
    else:
        return None

# Extract the import-alias map from a prescanned impl record.
def xar_impl_rec_al(r):
    if vecp(r):
        return al_at(r, 2)
    else:
        return {}

# Extract the unqualified-import map from a prescanned impl record.
def xar_impl_rec_uq(r):
    if vecp(r):
        return al_at(r, 3)
    else:
        return {}

# Rebuild a scope env matching the module and import scope where impl record `r` was written.
def xar_impl_rec_env(r, env):
    return [{}, {}, xar_env_kw(env), xar_impl_rec_mod(r), xar_impl_rec_al(r), xar_impl_rec_uq(r)]

# Extract alias (`__al_*`) or unqualified-import (`__uq_*`) submaps from a prescan `mod-ctx` map.
def xar_ctx_extract_pfx_loop(ks, mod_ctx, pfx: str, plen: int, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xar_ctx_extract_pfx_loop(tail(ks), mod_ctx, pfx, plen, (
            map_put(acc, al_sub(k, plen, al_len(k)), mod_ctx.get(k))
            if ((al_len(k) > plen) and al_equal(al_sub(k, 0, plen), pfx))
            else acc
        ))

# Extract the alias map (`alias -> mod`) from a prescan `mod-ctx`.
def xar_ctx_aliases(mod_ctx):
    if (mod_ctx is None):
        return {}
    else:
        return xar_ctx_extract_pfx_loop(map_keys(mod_ctx), mod_ctx, "__al_", 5, {})

# Extract the unqualified-import map (`sym -> mod`) from a prescan `mod-ctx`.
def xar_ctx_unqual(mod_ctx):
    if (mod_ctx is None):
        return {}
    else:
        return xar_ctx_extract_pfx_loop(map_keys(mod_ctx), mod_ctx, "__uq_", 5, {})

# Resolve a surface trait name (`Ord`, `m/Ord`, `o/Ord`, or a bare slash-containing trait `|S/a|`) to its canonical key.
def xar_resolve_trait_key_raw(traw: str, curmod, aliases, unqual, stbl) -> str:
    low = string_downcase(traw)
    uq_m = (None if (unqual is None) else unqual.get(low))
    if ((not (curmod is None)) and
        (not (stbl is None)) and
        (("__trait_" + curmod + "/" + low) in stbl)):
        return (curmod + "/" + low)
    elif ((not (uq_m is None)) and (not (stbl is None)) and (("__trait_" + uq_m + "/" + low) in stbl)):
        return (uq_m + "/" + low)
    elif ((not (stbl is None)) and (("__trait_" + low) in stbl)):
        return low
    else:
        n = al_len(traw)
        fsl = bytes_find_byte(traw, 0, 47)
        sl = xar_last_slash_loop(traw, 0, n, -1)
        if ((fsl > 0) and
            (al_wrap((fsl + 1)) < n) and
            (not (stbl is None)) and
            al_truthy((
                lambda pfx0:
                    (
                        lambda mem0:
                            (
                                lambda tm0:
                                    al_bool((("__trait_" + tm0 + "/" + mem0) in stbl))
                            )((pfx0 if (aliases is None) else al_map_get_or(aliases, pfx0, pfx0)))
                    )(string_downcase(al_sub(traw, al_wrap((fsl + 1)), n)))
            )(string_downcase(al_sub(traw, 0, fsl))))):
            pfx0 = string_downcase(al_sub(traw, 0, fsl))
            mem0 = string_downcase(al_sub(traw, al_wrap((fsl + 1)), n))
            tm0 = (pfx0 if (aliases is None) else al_map_get_or(aliases, pfx0, pfx0))
            return (tm0 + "/" + mem0)
        elif ((sl > 0) and (al_wrap((sl + 1)) < n)):
            pfx = string_downcase(al_sub(traw, 0, sl))
            mem = string_downcase(al_sub(traw, al_wrap((sl + 1)), n))
            tm = (pfx if (aliases is None) else al_map_get_or(aliases, pfx, pfx))
            return (tm + "/" + mem)
        elif ((not (uq_m is None)) and (not (stbl is None)) and al_truthy(xar_inline_mod_p(uq_m, stbl))):
            return (uq_m + "/" + low)
        else:
            return low

# Resolve a surface trait name in a rendering scope `env` to its canonical trait key.
def xar_resolve_trait_key_env(traw: str, env, stbl) -> str:
    if (env is None):
        return xar_resolve_trait_key_raw(traw, None, None, None, stbl)
    else:
        return xar_resolve_trait_key_raw(traw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env), stbl)

# Resolve a surface trait name in a prescan `mod-ctx` to its canonical trait key.
def xar_resolve_trait_key_ctx(traw: str, mod_ctx, stbl) -> str:
    if (mod_ctx is None):
        return xar_resolve_trait_key_raw(traw, None, None, None, stbl)
    else:
        low = string_downcase(traw)
        cm = mod_ctx.get("__curmod")
        uq_m = mod_ctx.get(("__uq_" + low))
        if ((not (cm is None)) and (not (stbl is None)) and (("__trait_" + cm + "/" + low) in stbl)):
            return (cm + "/" + low)
        elif ((not (uq_m is None)) and (not (stbl is None)) and (("__trait_" + uq_m + "/" + low) in stbl)):
            return (uq_m + "/" + low)
        elif ((not (stbl is None)) and (("__trait_" + low) in stbl)):
            return low
        else:
            n = al_len(traw)
            fsl = bytes_find_byte(traw, 0, 47)
            sl = xar_last_slash_loop(traw, 0, n, -1)
            if ((fsl > 0) and
                (al_wrap((fsl + 1)) < n) and
                (not (stbl is None)) and
                al_truthy((
                    lambda pfx0:
                        (
                            lambda mem0:
                                (
                                    lambda tm0:
                                        al_bool((("__trait_" + tm0 + "/" + mem0) in stbl))
                                )(al_map_get_or(mod_ctx, ("__al_" + pfx0), pfx0))
                        )(string_downcase(al_sub(traw, al_wrap((fsl + 1)), n)))
                )(string_downcase(al_sub(traw, 0, fsl))))):
                pfx0 = string_downcase(al_sub(traw, 0, fsl))
                mem0 = string_downcase(al_sub(traw, al_wrap((fsl + 1)), n))
                tm0 = al_map_get_or(mod_ctx, ("__al_" + pfx0), pfx0)
                return (tm0 + "/" + mem0)
            elif ((sl > 0) and (al_wrap((sl + 1)) < n)):
                pfx = string_downcase(al_sub(traw, 0, sl))
                mem = string_downcase(al_sub(traw, al_wrap((sl + 1)), n))
                tm = al_map_get_or(mod_ctx, ("__al_" + pfx), pfx)
                return (tm + "/" + mem)
            elif ((not (uq_m is None)) and (not (stbl is None)) and al_truthy(xar_inline_mod_p(uq_m, stbl))):
                return (uq_m + "/" + low)
            else:
                return low

# Resolve a surface method call head (`cmp`, `m/cmp`, `o/cmp`, or a bare slash method) to `(values canonical-trait-key bare-method-low)`.
def xar_method_trait_in(raw: str, env, stbl):
    if (stbl is None):
        return (None, string_downcase(raw))
    else:
        low = string_downcase(raw)
        cm = (None if (env is None) else xar_env_curmod(env))
        uq = (None if (env is None) else xar_env_unqual(env))
        tm_uq = (None if (uq is None) else uq.get(low))
        hit_cm = (None if (cm is None) else stbl.get(("__trait_of_" + cm + "/" + low)))
        hit_uq = (None if (tm_uq is None) else stbl.get(("__trait_of_" + tm_uq + "/" + low)))
        hit_top = stbl.get(("__trait_of_" + low))
        if (not (hit_cm is None)):
            return (hit_cm, low)
        elif (not (hit_uq is None)):
            return (hit_uq, low)
        elif (not (hit_top is None)):
            return (hit_top, low)
        else:
            n = al_len(raw)
            fsl = (
                -1
                if (al_equal(raw, "/") or al_equal(raw, "fx/") or al_equal(raw, "f64/"))
                else bytes_find_byte(raw, 0, 47)
            )
            sl = (
                -1
                if (al_equal(raw, "/") or al_equal(raw, "fx/") or al_equal(raw, "f64/"))
                else xar_last_slash_loop(raw, 0, n, -1)
            )
            al = (None if (env is None) else xar_env_aliases(env))
            if ((fsl > 0) and
                (al_wrap((fsl + 1)) < n) and
                al_truthy((
                    lambda pfx0:
                        (
                            lambda mem0:
                                (
                                    lambda tm0:
                                        al_bool((not (stbl.get(("__trait_of_" + tm0 + "/" + mem0)) is None)))
                                )((pfx0 if (al is None) else al_map_get_or(al, pfx0, pfx0)))
                        )(string_downcase(al_sub(raw, al_wrap((fsl + 1)), n)))
                )(string_downcase(al_sub(raw, 0, fsl))))):
                pfx0 = string_downcase(al_sub(raw, 0, fsl))
                mem0 = string_downcase(al_sub(raw, al_wrap((fsl + 1)), n))
                tm0 = (pfx0 if (al is None) else al_map_get_or(al, pfx0, pfx0))
                return (stbl.get(("__trait_of_" + tm0 + "/" + mem0)), mem0)
            elif ((sl > 0) and (al_wrap((sl + 1)) < n)):
                pfx = string_downcase(al_sub(raw, 0, sl))
                mem = string_downcase(al_sub(raw, al_wrap((sl + 1)), n))
                tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
                return (stbl.get(("__trait_of_" + tm + "/" + mem)), mem)
            else:
                return (None, low)

# Record each trait method's owning canonical trait key, module def entry, and lowercased name list.
def xar_prescan_trait_methods(tkey: str, mod_pfx, ms, stbl, macc):
    if (ms is None):
        return map_put(stbl, ("__trait_methods_" + tkey), reverse(macc))
    else:
        mlow = string_downcase(str(head(head(ms))))
        mkey = (mlow if (mod_pfx is None) else (mod_pfx + "/" + mlow))
        k = ("__trait_of_" + mkey)
        s1 = (stbl if (k in stbl) else map_put(stbl, k, tkey))
        s2 = xar_mod_put_def(s1, mod_pfx, mlow)
        return xar_prescan_trait_methods(tkey, mod_pfx, tail(ms), s2, cons(mlow, macc))

# Register a Wave-T9C `trait` declaration under its canonical key (`ord` or `m/ord`), its PascalCase
# base, its method index, and its enclosing module's definition table.
def xar_prescan_trait(f, stbl, cases, mod_pfx):
    traw, _tv = xar_trait_hdr(f)
    tlow = string_downcase(traw)
    tkey = (tlow if (mod_pfx is None) else (mod_pfx + "/" + tlow))
    s0 = map_put(map_put(map_put(map_put(map_put(map_put(xar_mod_put_def(stbl, mod_pfx, tlow), ("__trait_" + tkey), f), ("__trait_pascal_" + tkey), xar_pascal_base_for(traw, cases)), ("__trait_mod_" + tkey), ("" if (mod_pfx is None) else mod_pfx)), ("__trait_base_" + tkey), tlow), "__has_traits", True), "__has_trait_decl", True)
    syn = xar_trait_synth_names(f)
    s1 = (
        s0
        if (syn is None)
        else map_put(s0, "__synth_defs", xar_rev_set_add(syn, al_map_get_or(s0, "__synth_defs", {})))
    )
    return xar_prescan_trait_methods(tkey, mod_pfx, xar_trait_methods(f), xar_t15_register_projections(f, tkey, s1), None)

# Add every string of a list to a set map, the shape `__synth_defs` keeps its names in.
# local
def xar_rev_set_add(xs, m):
    if (xs is None):
        return m
    else:
        return xar_rev_set_add(tail(xs), map_put(m, head(xs), True))

# Add a list of lowercased method names into an inline module's export map `exps`.
def xar_put_exp_list(ms, exps):
    if (ms is None):
        return exps
    else:
        return xar_put_exp_list(tail(ms), map_put(exps, head(ms), True))

# Extend `__mod_exps_<mpfx>` with the methods of every exported trait declared in `mpfx`, matching
# the compiler rule that `(export Ord)` exports `Ord`'s methods with it.
def xar_prescan_expand_trait_exps_loop(ks, mpfx: str, stbl, exps):
    if (ks is None):
        return exps
    else:
        ms = stbl.get(("__trait_methods_" + mpfx + "/" + head(ks)))
        return xar_prescan_expand_trait_exps_loop(tail(ks), mpfx, stbl, (exps if (ms is None) else xar_put_exp_list(ms, exps)))

# Apply trait-method export expansion to `__mod_exps_<mpfx>` after a module body finishes Pass 1.
def xar_prescan_expand_trait_exps(stbl, mpfx: str):
    exps = stbl.get(("__mod_exps_" + mpfx))
    if (exps is None):
        return stbl
    else:
        return map_put(stbl, ("__mod_exps_" + mpfx), xar_prescan_expand_trait_exps_loop(map_keys(exps), mpfx, stbl, exps))

# Register the per-impl function names an impl expands into, so module-scope resolution and name
# mangling treat them exactly like hand-written top-level definitions.
def xar_prescan_impl_names(ds, stbl, mod_pfx):
    if (ds is None):
        return stbl
    else:
        _fs, fraw, _tps = xar_split_fn_hdr(head(tail(head(ds))))
        return xar_prescan_impl_names(tail(ds), xar_mod_put_def(stbl, mod_pfx, string_downcase(fraw)), mod_pfx)

# Append one `impl` record (carrying its source module and import context) to its canonical trait's
# implementation list, mark the synthesized default stubs it inherits, and register its expanded
# member names in `mod-pfx`.
def xar_prescan_impl_ctx(f, stbl, mod_ctx, mod_pfx):
    traw, ty = xar_impl_hdr(f)
    tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl)
    k = ("__impls_" + tkey)
    prev = al_map_get_or(stbl, k, None)
    rec = [f, mod_pfx, xar_ctx_aliases(mod_ctx), xar_ctx_unqual(mod_ctx)]
    s0 = map_put(map_put(stbl, k, xar_append_fast(prev, [rec])), "__has_traits", True)
    s1 = xar_mark_stub_defs(xar_impl_default_stub_lows(f), xar_impl_base_raw_in(tkey, mod_pfx, ty), s0)
    return xar_prescan_impl_names(xar_impl_renamed_members_in(f, tkey, mod_pfx), s1, mod_pfx)

# Record the expanded names of an impl's synthesized default stubs (`ord-i64-le`) under
# `__stub_def_<name>`, so annotations can leave them out.
# local
def xar_mark_stub_defs(lows, base: str, stbl):
    if (lows is None):
        return stbl
    else:
        return xar_mark_stub_defs(tail(lows), base, map_put(stbl, ("__stub_def_" + base + "-" + head(lows)), True))

# Trait declaration form registered under a canonical trait key (`"ord"` or `"m/ord"`), or `nil`.
def xar_trait_form_of(tkey, stbl):
    if (stbl is None):
        return None
    else:
        return stbl.get(("__trait_" + tkey))

# Impl records `#(form impl-mod aliases unqual)` registered for a canonical trait key, in source order.
def xar_trait_impl_recs(tkey, stbl):
    if (stbl is None):
        return None
    else:
        return al_map_get_or(stbl, ("__impls_" + tkey), None)

# Impl AST forms registered for a canonical trait key, in source order.
def xar_trait_impls(tkey, stbl):
    return xar_map_list(xar_trait_impl_recs(tkey, stbl), (lambda r: xar_impl_rec_form(r)))

# True when `(f, impl-mod)` is the last registered impl record in `recs`.
def xar_impl_is_last_rec_p(f, impl_mod, recs) -> bool:
    if (recs is None):
        return True
    elif (tail(recs) is None):
        return (
            al_equal(f, xar_impl_rec_form(head(recs))) and
            al_equal(impl_mod, xar_impl_rec_mod(head(recs)))
        )
    else:
        return xar_impl_is_last_rec_p(f, impl_mod, tail(recs))

# Accept a `struct`/`type`/`data` header that is a bare name symbol or a `(Name tparam ...)` list.
# local
def xar_core_m_type_hdr_p(hdr) -> bool:
    return (symbolp(hdr) or (pairp(hdr) and symbolp(head(hdr))))

# True when `(f, impl-mod)` is the last impl record in `recs` that belongs to module `want-mod`.
def xar_impl_is_last_in_mod_p(f, impl_mod, want_mod, recs) -> bool:
    in_mod = xar_filter(recs, (lambda r: al_equal(xar_impl_rec_mod(r), want_mod)))
    return (xar_impl_is_last_rec_p(f, impl_mod, in_mod) if (not (in_mod is None)) else None)

# True when `recs` contains at least one impl record written inside `want-mod`.
def xar_trait_has_impl_in_mod_p(want_mod, recs) -> bool:
    return al_bool((not (xar_filter(recs, (lambda r: al_equal(xar_impl_rec_mod(r), want_mod))) is None)))

# Lowercased canonical trait key declaring a method key (`"cmp"` or `"m/cmp"`), or `nil`.
def xar_method_trait(mkey, stbl):
    if (stbl is None):
        return None
    else:
        return stbl.get(("__trait_of_" + mkey))

# Enclosing inline module of canonical trait key `tkey` (nil for top-level traits, even when the trait name contains `/`).
def xar_trait_key_mod(tkey: str, stbl):
    if ((not (stbl is None)) and (("__trait_mod_" + tkey) in stbl)):
        m = stbl.get(("__trait_mod_" + tkey))
        if al_equal(m, ""):
            return None
        else:
            return m
    else:
        return xar_key_mod(tkey)

# Unqualified base name of canonical trait key `tkey`, preserving literal `/` inside a declared trait name.
def xar_trait_key_base(tkey: str, stbl) -> str:
    if ((not (stbl is None)) and (("__trait_base_" + tkey) in stbl)):
        return stbl.get(("__trait_base_" + tkey))
    else:
        return xar_key_base(tkey)

# True when a trait `tkey` may own the monomorphic forwarder of method `mlow` in its declaring module:
# that module must not define `mlow` as an ordinary function, and no earlier trait in that module
# may declare the same method.
def xar_trait_owns_method_p(tkey: str, mlow: str, stbl) -> bool:
    tmod = xar_trait_key_mod(tkey, stbl)
    mkey = (mlow if (tmod is None) else (tmod + "/" + mlow))
    return (
        (
            lambda owner:
                (al_bool((owner is None)) or al_equal(owner, tkey))
        )(xar_method_trait(mkey, stbl))
        if (not (("__def_name_" + mkey) in stbl))
        else None
    )

# Rendered trait name for a target identifier namespace, honoring module qualification in Py/JS
# (`M__Ord`), TS (`Ord` / `m.Ord`), and Rust (`Ord` / `crate::m::Ord` / `crate::Ord`).
def xar_trait_pascal_in(traw: str, env, stbl, kw, lang: str) -> str:
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tmod = xar_trait_key_mod(tkey, stbl)
    tbase = xar_trait_key_base(tkey, stbl)
    hit = (None if (stbl is None) else stbl.get(("__trait_pascal_" + tkey)))
    pbase = xar_fix_ident_head(
        (xar_pascal_loop(tbase, 0, al_len(tbase), True, None) if (hit is None) else hit),
        kw
    )
    cm = (None if (env is None) else xar_env_curmod(env))
    if ((tmod is None) and al_equal(lang, "rust") and (not (cm is None))):
        return ("crate::" + pbase)
    elif (tmod is None):
        return pbase
    elif al_truthy(xar_str_eq2(lang, "py", "js")):
        return xar_fix_ident_head((xar_mod_pascal_pfx(tmod, kw) + "__" + pbase), kw)
    elif al_equal(lang, "ts"):
        if al_equal(cm, tmod):
            return pbase
        else:
            return (xar_fmt_mod_path(tmod, "ts", kw) + "." + pbase)
    elif al_equal(lang, "rust"):
        if al_equal(cm, tmod):
            return pbase
        else:
            return ("crate::" + xar_fmt_mod_path(tmod, "rust", kw) + "::" + pbase)
    else:
        return pbase

# Rendered trait name without module scope (falls back to raw spelling for external traits).
def xar_trait_pascal(traw, stbl, kw) -> str:
    tlow = string_downcase(traw)
    hit = (None if (stbl is None) else stbl.get(("__trait_pascal_" + tlow)))
    return xar_fix_ident_head(
        (xar_pascal_loop(traw, 0, al_len(traw), True, None) if (hit is None) else hit),
        kw
    )

# First pre-scan pass registering inline modules, exports, defs, `struct`/`data` headers, type
# parameters, and ADT variants.
def xar_prescan_type_hdrs_loop(forms, stbl, cases, mod_pfx):
    if (not pairp(forms)):
        return stbl
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_prescan_type_hdrs_loop(rem, stbl, cases, mod_pfx)
        else:
            hn = str(head(f))
            if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))):
                mpfx = string_downcase(str(head(tail(f))))
                mroot = head(xar_split_dot_loop(mpfx, 0, al_len(mpfx), 0, None))
                s0 = map_put(map_put(stbl, ("__inline_mod_" + mpfx), True), ("__inline_mod_root_" + mroot), True)
                s1 = xar_prescan_type_hdrs_loop(tail(tail(f)), s0, cases, mpfx)
                s2 = xar_prescan_expand_trait_exps(s1, mpfx)
                return xar_prescan_type_hdrs_loop(rem, s2, cases, mod_pfx)
            elif (al_equal(hn, "export") and (not (mod_pfx is None))):
                return xar_prescan_type_hdrs_loop(rem, xar_prescan_mod_exps(tail(f), stbl, mod_pfx), cases, mod_pfx)
            elif al_truthy(xar_trait_form_p(f)):
                return xar_prescan_type_hdrs_loop(rem, xar_prescan_trait(f, stbl, cases, mod_pfx), cases, mod_pfx)
            elif al_truthy(xar_impl_form_p(f)):
                return xar_prescan_type_hdrs_loop(rem, map_put(stbl, "__has_traits", True), cases, mod_pfx)
            elif ((al_equal(hn, "defun") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "def") or
                    al_equal(hn, "def-")) and
                pairp(tail(f)) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
                low = string_downcase(fraw)
                dkey = (low if (mod_pfx is None) else (mod_pfx + "/" + low))
                return xar_prescan_type_hdrs_loop(rem, map_put(xar_mod_put_def(stbl, mod_pfx, low), ("__def_name_" + dkey), True), cases, mod_pfx)
            elif (al_equal(hn, "type") and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                al_truthy(xar_core_m_type_hdr_p(head(tail(f))))):
                _tsym, traw, tps = xar_split_type_hdr(head(tail(f)))
                tlow = string_downcase(traw)
                tpbase = xar_pascal_base_for(traw, cases)
                key = (tlow if (mod_pfx is None) else (mod_pfx + "/" + tlow))
                st00 = map_put(map_put(map_put(stbl, ("__type_" + key), True), ("__pascal_" + key), tpbase), "__has_type_alias", True)
                st0a = map_put(st00, (("__top_type_" if (mod_pfx is None) else "__mod_type_") + key), True)
                st0 = (map_put(st0a, ("__type_target_" + key), head(tail(tail(f)))) if (tps is None) else st0a)
                st1 = (st0 if (tps is None) else map_put(st0, ("__type_tparams_" + key), tps))
                st2 = xar_mod_put_def(st1, mod_pfx, tlow)
                return xar_prescan_type_hdrs_loop(rem, st2, cases, mod_pfx)
            elif al_truthy(xar_t21a_newtype_form_p(f)):
                return xar_prescan_type_hdrs_loop(rem, xar_t21a_prescan_newtype(f, stbl, cases, mod_pfx), cases, mod_pfx)
            elif (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) and
                pairp(tail(f)) and
                al_truthy(xar_core_m_type_hdr_p(head(tail(f))))):
                _ssym, sname, tps = xar_split_type_hdr(head(tail(f)))
                slow = string_downcase(sname)
                pbase = xar_pascal_base_for(sname, cases)
                key = (slow if (mod_pfx is None) else (mod_pfx + "/" + slow))
                st00 = map_put(map_put(map_put(stbl, ("__type_" + key), True), ("__is_struct_" + key), True), ("__pascal_" + key), pbase)
                st0 = map_put(st00, (("__top_type_" if (mod_pfx is None) else "__mod_type_") + key), True)
                st1 = (
                    st0
                    if (tps is None)
                    else xar_add_tparams_map(tps, map_put(st0, ("__type_tparams_" + key), tps))
                )
                st2 = xar_mod_put_def(xar_mod_put_def(xar_mod_put_def(st1, mod_pfx, slow), mod_pfx, ("make-" + slow)), mod_pfx, (slow + "-p"))
                return xar_prescan_type_hdrs_loop(rem, st2, cases, mod_pfx)
            elif (al_equal(hn, "data") and pairp(tail(f)) and al_truthy(xar_core_m_type_hdr_p(head(tail(f))))):
                _tsym, traw, tps = xar_split_type_hdr(head(tail(f)))
                tlow = string_downcase(traw)
                tpbase = xar_pascal_base_for(traw, cases)
                dtag = xar_data_pick_dtag(tail(tail(f)))
                vraws = xar_data_var_raws(tail(tail(f)), None)
                key = (tlow if (mod_pfx is None) else (mod_pfx + "/" + tlow))
                st00 = map_put(map_put(map_put(map_put(stbl, ("__type_" + key), True), ("__adt_dtag_" + key), dtag), ("__adt_vraws_" + key), vraws), ("__pascal_" + key), tpbase)
                st0 = map_put(st00, (("__top_type_" if (mod_pfx is None) else "__mod_type_") + key), True)
                st1 = (
                    st0
                    if (tps is None)
                    else xar_add_tparams_map(tps, map_put(st0, ("__type_tparams_" + key), tps))
                )
                st2 = xar_mod_put_def(xar_mod_put_def(st1, mod_pfx, tlow), mod_pfx, (tlow + "-p"))
                md0 = ({} if (mod_pfx is None) else al_map_get_or(st2, ("__mod_defs_" + mod_pfx), {}))
                md1 = xar_mod_add_data_var_defs(md0, tail(tail(f)))
                st3 = (st2 if (mod_pfx is None) else map_put(st2, ("__mod_defs_" + mod_pfx), md1))
                st4 = xar_prescan_data_variants(tlow, tail(tail(f)), st3, cases, mod_pfx)
                return xar_prescan_type_hdrs_loop(rem, map_put(st4, "__has_adt", True), cases, mod_pfx)
            else:
                return xar_prescan_type_hdrs_loop(rem, stbl, cases, mod_pfx)

# Create a module-resolution context map seeded with the current inline module name (if any).
def xar_mod_ctx_empty(curmod):
    if (curmod is None):
        return {}
    else:
        return map_put({}, "__curmod", curmod)

# Bind explicitly listed `:only` imported symbols to their source module in a pre-scan module
# context.
def xar_mod_ctx_add_only(ctx, tm, xs):
    if (xs is None):
        return ctx
    elif pairp(xs):
        return xar_mod_ctx_add_only(map_put(ctx, ("__uq_" + string_downcase(str(head(xs)))), tm), tm, tail(xs))
    else:
        return ctx

# Bind all exported or defined symbols of an imported inline module into a pre-scan module context.
def xar_mod_ctx_add_all_mod(ctx, tm, mdefs):
    if (mdefs is None):
        return ctx
    else:
        return xar_mod_ctx_add_only_keys(ctx, tm, map_keys(mdefs))

# Tail-recursively register a list of lowercased member keys as unqualified imports from a target
# module.
def xar_mod_ctx_add_only_keys(ctx, tm, ks):
    if (ks is None):
        return ctx
    else:
        return xar_mod_ctx_add_only_keys(map_put(ctx, ("__uq_" + head(ks)), tm), tm, tail(ks))

# Update a pre-scan module context with an `(import ...)` form's alias (`:as`), `:only` filter, or
# whole-module exports.
def xar_mod_ctx_apply_import(ctx, f, stbl):
    if (not (pairp(tail(f)) and symbolp(head(tail(f))))):
        return ctx
    else:
        tm = string_downcase(str(head(tail(f))))
        has_al, alias, has_on, onlys = xar_parse_import_opts(tail(tail(f)), None, None, None, None)
        apfx = (string_downcase(str(alias)) if al_truthy(has_al) else tm)
        c1 = map_put(ctx, ("__al_" + apfx), tm)
        if al_truthy(has_al):
            return c1
        elif (al_truthy(has_on) and al_truthy(xar_proper_list_p(onlys))):
            return xar_mod_ctx_add_only(c1, tm, onlys)
        else:
            exps = (None if (stbl is None) else stbl.get(("__mod_exps_" + tm)))
            if (not (exps is None)):
                return xar_mod_ctx_add_all_mod(c1, tm, exps)
            else:
                return xar_mod_ctx_add_all_mod(c1, tm, (None if (stbl is None) else stbl.get(("__mod_defs_" + tm))))

# Second pre-scan pass resolving `struct` field lists (now that all type headers are known) and
# registering struct accessors.
def xar_prescan_type_fields_loop(forms, stbl, mod_ctx, mod_pfx):
    if (not pairp(forms)):
        return stbl
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_prescan_type_fields_loop(rem, stbl, mod_ctx, mod_pfx)
        else:
            hn = str(head(f))
            if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))):
                mpfx = string_downcase(str(head(tail(f))))
                s1 = xar_prescan_type_fields_loop(tail(tail(f)), stbl, xar_mod_ctx_empty(mpfx), mpfx)
                return xar_prescan_type_fields_loop(rem, s1, mod_ctx, mod_pfx)
            elif al_equal(hn, "import"):
                return xar_prescan_type_fields_loop(rem, stbl, xar_mod_ctx_apply_import(mod_ctx, f, stbl), mod_pfx)
            elif al_truthy(xar_impl_form_p(f)):
                return xar_prescan_type_fields_loop(rem, xar_prescan_impl_ctx(f, stbl, mod_ctx, mod_pfx), mod_ctx, mod_pfx)
            elif (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) and
                pairp(tail(f)) and
                al_truthy(xar_core_m_type_hdr_p(head(tail(f))))):
                _ssym, sname, tps = xar_split_type_hdr(head(tail(f)))
                slow = string_downcase(sname)
                tpset = xar_tparam_strs_to_set(xar_value_tparams(tps), {})
                stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tps)
                fields = xar_struct_fields_ctx(f, stbl_tp, tpset, mod_ctx)
                fnames = xar_field_names_loop(fields, None)
                ftys = xar_field_tys_loop(fields, tpset, None)
                st0 = (
                    map_put(map_put(map_put(stbl, sname, fnames), slow, fnames), ("__ftys_" + slow), ftys)
                    if (mod_pfx is None)
                    else (
                        lambda qlow:
                            (
                                lambda md0:
                                    map_put(map_put(map_put(map_put(stbl, (mod_pfx + "/" + sname), fnames), qlow, fnames), ("__ftys_" + qlow), ftys), ("__mod_defs_" + mod_pfx), xar_mod_add_struct_def_names(md0, slow, fnames))
                            )(al_map_get_or(stbl, ("__mod_defs_" + mod_pfx), {}))
                    )((mod_pfx + "/" + slow))
                )
                return xar_prescan_type_fields_loop(rem, st0, mod_ctx, mod_pfx)
            else:
                return xar_prescan_type_fields_loop(rem, stbl, mod_ctx, mod_pfx)

# Extract refinement predicate expressions from typed function parameters so effect pre-scanning
# inspects them too.
def xar_prescan_param_preds(ps, acc):
    if (ps is None):
        return reverse(acc)
    elif pairp(ps):
        _sym, _ht, _ty, hp, pred = xar_split_typed_param(head(ps))
        return xar_prescan_param_preds(tail(ps), (cons(pred, acc) if al_truthy(hp) else acc))
    else:
        return reverse(acc)

# Third pre-scan pass counting functions, types, effectful definitions, and effectful primitives
# across top-level and module bodies.
def xar_prescan_top_loop_mod(forms, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx):
    if (not pairp(forms)):
        return [df, st, ef, sx, jt, sp, pm, stbl, io]
    else:
        f = head(forms)
        rem = tail(forms)
        if (not pairp(f)):
            return xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
        else:
            hd = head(f)
            if (not symbolp(hd)):
                nsx, njt, nsp, npm, nio = xar_prescan_expr_loop([f], sx, jt, sp, pm, io)
                return xar_prescan_top_loop_mod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, mod_ctx, mod_pfx)
            else:
                hn = str(hd)
                if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))):
                    mpfx = string_downcase(str(head(tail(f))))
                    mres = xar_prescan_top_loop_mod(tail(tail(f)), df, st, ef, sx, jt, sp, pm, io, stbl, cases, xar_mod_ctx_empty(mpfx), mpfx)
                    return xar_core_m_prescan_resume(rem, mres, cases, mod_ctx, mod_pfx)
                elif al_equal(hn, "import"):
                    return xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, xar_mod_ctx_apply_import(mod_ctx, f, stbl), mod_pfx)
                elif al_equal(hn, "export"):
                    return xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                elif al_truthy(xar_trait_form_p(f)):
                    return xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                elif al_truthy(xar_impl_form_p(f)):
                    traw, _ty = xar_impl_hdr(f)
                    tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl)
                    mres = xar_prescan_top_loop_mod(xar_impl_renamed_members_in(f, tkey, mod_pfx), df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                    return xar_core_m_prescan_resume(rem, mres, cases, mod_ctx, mod_pfx)
                elif (al_equal(hn, "defun") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "def") or
                    al_equal(hn, "def-")):
                    tps0 = (
                        (lambda _fs, _fr, ts: ts)(*(xar_split_fn_hdr(head(tail(f)))))
                        if (pairp(tail(f)) and al_truthy(xar_fn_hdr_p(head(tail(f)))))
                        else None
                    )
                    tps, evars = xar_partition_tparams(tps0)
                    tpset = (None if (tps is None) else xar_tparam_strs_to_set(tps, {}))
                    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
                    rest = (tail(tail(tail(f))) if (pairp(tail(f)) and pairp(tail(tail(f)))) else None)
                    ppreds = (
                        xar_prescan_param_preds(head(tail(tail(f))), None)
                        if (pairp(tail(f)) and pairp(tail(tail(f))))
                        else None
                    )
                    hr, rty, hc, cs, reqs, ens, decs, body = xar_split_defun_parts_ev(rest, evset)
                    _rbase, hrp, rpred = (
    xar_split_ret_refinement_tp(rty, stbl, tpset, mod_ctx)
    if al_truthy(hr)
    else (None, None, None)
)
                    e0 = xar_push_list_rev(ppreds, xar_push_list_rev(reqs, xar_push_list_rev(ens, xar_push_list_rev(decs, xar_push_list_rev(body, None)))))
                    all_e = (cons(rpred, e0) if al_truthy(hrp) else e0)
                    is_eff = (al_bool((not al_truthy(xar_cap_spec_pure_p(cs)))) if al_truthy(hc) else None)
                    nsx, njt, nsp, npm, nio = xar_prescan_expr_loop(all_e, sx, jt, sp, pm, io)
                    return xar_prescan_top_loop_mod(rem, al_wrap((df + 1)), st, (al_wrap((ef + 1)) if al_truthy(is_eff) else ef), nsx, njt, nsp, npm, nio, xar_t15_register_record_return(f, rty, stbl), cases, mod_ctx, mod_pfx)
                elif (al_equal(hn, "type") and pairp(tail(f)) and pairp(tail(tail(f)))):
                    return xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                elif (al_equal(hn, "defstruct") or al_equal(hn, "struct") or al_equal(hn, "data")):
                    if (pairp(tail(f)) and al_truthy(xar_core_m_type_hdr_p(head(tail(f))))):
                        return xar_prescan_top_loop_mod(rem, df, al_wrap((st + 1)), ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                    else:
                        return xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                else:
                    nsx, njt, nsp, npm, nio = xar_prescan_expr_loop([f], sx, jt, sp, pm, io)
                    return xar_prescan_top_loop_mod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, mod_ctx, mod_pfx)

# Continue the top-level pre-scan over REM from the counters and symbol table a nested module or
# impl-body pre-scan returned as #(df st ef sx jt sp pm stbl io).
# local
def xar_core_m_prescan_resume(rem, mres, cases, mod_ctx, mod_pfx):
    return xar_prescan_top_loop_mod(rem, al_at(mres, 0), al_at(mres, 1), al_at(mres, 2), al_at(mres, 3), al_at(mres, 4), al_at(mres, 5), al_at(mres, 6), al_at(mres, 8), al_at(mres, 7), cases, mod_ctx, mod_pfx)

# Record every variadic `&rest` function as `__varfn_<key>` -> fixed leading parameter count, so a
# target without variadics (Rust) can pack a call's trailing arguments into the single tail argument
# its rendered parameter list declares.
def xar_prescan_varfns_loop(forms, stbl, mod_pfx):
    if (not pairp(forms)):
        return stbl
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_prescan_varfns_loop(rem, stbl, mod_pfx)
        else:
            hn = string_downcase(str(head(f)))
            flen = xar_proper_list_len(f)
            if (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                return xar_prescan_varfns_loop(rem, xar_prescan_varfns_loop(tail(tail(f)), stbl, string_downcase(str(head(tail(f))))), mod_pfx)
            elif ((flen >= 3) and
                (al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
                k = xar_fn_fixed_arity(head(tail(tail(f))), None, 0)
                low = string_downcase(fraw)
                key = (low if (mod_pfx is None) else (mod_pfx + "/" + low))
                return xar_prescan_varfns_loop(rem, (map_put(stbl, ("__varfn_" + key), k) if (k >= 0) else stbl), mod_pfx)
            else:
                return xar_prescan_varfns_loop(rem, stbl, mod_pfx)

# Fixed leading parameter count of a `(lambda (... &rest tail) ...)` form, or -1 when the
# expression is not a variadic lambda, so a target without variadic closures can pack its tail.
def xar_lambda_rest_k(e):
    if (pairp(e) and
        symbolp(head(e)) and
        (not (head(e) is None)) and
        al_equal(string_downcase(str(head(e))), "lambda") and
        pairp(tail(e)) and
        pairp(head(tail(e)))):
        return xar_fn_fixed_arity(head(tail(e)), None, 0)
    else:
        return -1

# Record one local binder in the `__lamvar_` table, poisoning the entry to -1 as soon as the same
# name is bound twice with different shapes so no call site is ever packed on a guess.
def xar_prescan_lamvars_put(stbl, nm, k):
    key = ("__lamvar_" + string_downcase(nm))
    prev = stbl.get(key)
    if (prev is None):
        return map_put(stbl, key, k)
    elif al_num_eq(prev, k):
        return stbl
    else:
        return map_put(stbl, key, -1)

# Record every `let`/`let*`/`bind` binder, mapping a name bound to a variadic `&rest` lambda to its
# fixed arity and poisoning every other binder of that name.
def xar_prescan_lamvars_binds(bs, stbl):
    if (not pairp(bs)):
        return stbl
    else:
        b = head(bs)
        s1 = (xar_prescan_lamvars_put(stbl, str(head(b)), xar_lambda_rest_k(head(tail(b)))) if (pairp(b) and symbolp(head(b)) and (not (head(b) is None)) and pairp(tail(b))) else (xar_prescan_lamvars_put(stbl, str(b), -1) if (symbolp(b) and (not (b is None))) else stbl))
        return xar_prescan_lamvars_binds(tail(bs), s1)

# Poison every function or lambda parameter name, since a parameter holding a closure carries no
# statically known rest arity.
def xar_prescan_lamvars_params(ps, stbl):
    if (not pairp(ps)):
        if (symbolp(ps) and (not (ps is None))):
            return xar_prescan_lamvars_put(stbl, str(ps), -1)
        else:
            return stbl
    else:
        p = head(ps)
        nm = (str(p) if (symbolp(p) and (not (p is None))) else (str(head(p)) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else None))
        s1 = (stbl if (nm is None) else xar_prescan_lamvars_put(stbl, nm, -1))
        return xar_prescan_lamvars_params(tail(ps), s1)

# Push a form's children onto the pre-scan work list, skipping the improper lists the typed
# append rejects (quoted dotted pairs reach this walk as ordinary data).
def xar_prescan_lamvars_push(xs, rem):
    if al_truthy(xar_proper_list_p(xs)):
        return xar_append_fast(xs, rem)
    else:
        return rem

# Walk every form recording which local names always hold a variadic `&rest` lambda, so Rust, C++20
# and Erlang can pack the trailing arguments of a `funcall` on such a name into the single list or
# vector parameter their rendered closure signature declares.
def xar_prescan_lamvars_loop(stk, stbl):
    if (not pairp(stk)):
        return stbl
    else:
        f = head(stk)
        rem = tail(stk)
        if (not pairp(f)):
            return xar_prescan_lamvars_loop(rem, stbl)
        elif (not (symbolp(head(f)) and (not (head(f) is None)))):
            return xar_prescan_lamvars_loop(xar_prescan_lamvars_push(f, rem), stbl)
        else:
            hn = string_downcase(str(head(f)))
            if (pairp(tail(f)) and
                (al_equal(hn, "let") or
                    al_equal(hn, "let*") or
                    al_equal(hn, "par-let") or
                    al_equal(hn, "bind") or
                    al_equal(hn, "mv-let"))):
                return xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(tail(f)), rem), xar_prescan_lamvars_binds(head(tail(f)), stbl))
            elif (al_equal(hn, "lambda") and pairp(tail(f))):
                return xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(tail(f)), rem), xar_prescan_lamvars_params(head(tail(f)), stbl))
            elif (pairp(tail(f)) and
                pairp(tail(tail(f))) and
                (al_equal(hn, "def") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "defmacro"))):
                return xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(tail(tail(f))), rem), xar_prescan_lamvars_params(head(tail(tail(f))), stbl))
            elif al_truthy(xar_str_eq2(hn, "quote", "quasiquote")):
                return xar_prescan_lamvars_loop(rem, stbl)
            else:
                return xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(f), rem), stbl)

# Fixed leading parameter count of the variadic `&rest` lambda a `funcall` targets, whether written
# inline or named by a local binding the pre-scan proved always holds one; -1 when neither applies.
def xar_lamvar_call_k(callee, stbl):
    k = xar_lambda_rest_k(callee)
    if (k >= 0):
        return k
    elif ((stbl is None) or (callee is None) or (not symbolp(callee))):
        return -1
    else:
        hit = stbl.get(("__lamvar_" + string_downcase(str(callee))))
        if (hit is None):
            return -1
        else:
            return hit

# Push every element of a form onto the length-indexed-vector scan worklist paired with its active type-param set.
def xar_sized_vec_push(f, tpset, stk):
    if (not pairp(f)):
        return stk
    else:
        return xar_sized_vec_push(tail(f), tpset, cons(cons(head(f), tpset), stk))

# Extract the enclosing declaration's value type-parameter set when a form introduces a generic header,
# so `(vec a 4)` inside `(def (f a) ...)` / `(struct (S a) ...)` / `(data (D a) ...)` / `(type (T a) ...)`
# is recognized as a length-indexed vector and emits Python's `from typing import Annotated`.
def xar_sized_vec_child_tpset(f, cur_tpset):
    if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
        hn = string_downcase(str(head(f)))
        if (al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun") or
            al_equal(hn, "defun-local")):
            if al_truthy(xar_fn_hdr_p(head(tail(f)))):
                _fs, _fr, tps = xar_split_fn_hdr(head(tail(f)))
                vtps = xar_value_tparams(tps)
                if (vtps is None):
                    return cur_tpset
                else:
                    return xar_tparam_strs_to_set(vtps, ({} if (cur_tpset is None) else cur_tpset))
            else:
                return cur_tpset
        elif (al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "type")):
            if pairp(head(tail(f))):
                _ts, _tr, tps = xar_split_type_hdr(head(tail(f)))
                vtps = xar_value_tparams(tps)
                if (vtps is None):
                    return cur_tpset
                else:
                    return xar_tparam_strs_to_set(vtps, ({} if (cur_tpset is None) else cur_tpset))
            else:
                return cur_tpset
        else:
            return cur_tpset
    else:
        return cur_tpset

# Recognize a length-indexed vector annotation (`(vec T N)`, `(pvec T N)`, `(f64-vec N)`, ...), using
# the element type (under the active generic `tpset`) to reject value forms such as `(vec 1 2)`.
def xar_sized_vec_form_p(f, stbl, tpset):
    return (
        (
            (
                (
                    (
                        (
                            lambda _isb, hn:
                                (
                                    lambda args:
                                        ((
                                            al_bool((xar_prim_vec_len(args) >= 0)) or
                                            al_bool((al_len(xar_t12_prim_vec_len_sym(args, stbl, tpset)) > 0))
                                        ) if al_truthy(xar_prim_vec_head_p(hn)) else ((
                                            xar_is_type_expr_ctx_p(head(args), stbl, ({} if (tpset is None) else tpset), None)
                                            if ((xar_vec_tail_len(args) >= 0) or (al_len(xar_t12_vec_tail_len_sym(args, stbl, tpset)) > 0))
                                            else None
                                        ) if (al_equal(hn, "vec") or al_equal(hn, "pvec")) else None))
                                )(tail(f))
                        )(*(xar_strip_bang(string_downcase(str(head(f))))))
                        if al_truthy(xar_proper_list_p(f))
                        else None
                    )
                    if (not al_eq(head(f), True))
                    else None
                )
                if (not (head(f) is None))
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Flag programs that annotate a length-indexed vector anywhere, so the Python view imports
# `Annotated` exactly when its `Annotated[list[T], N]` annotations need the name.
def xar_prescan_sized_vec_loop(stk, stbl):
    if (not pairp(stk)):
        return stbl
    else:
        it = head(stk)
        f = head(it)
        tpset = tail(it)
        rem = tail(stk)
        if (not pairp(f)):
            return xar_prescan_sized_vec_loop(rem, stbl)
        elif al_truthy(xar_sized_vec_form_p(f, stbl, tpset)):
            return map_put(stbl, "__has_sized_vec", True)
        else:
            return xar_prescan_sized_vec_loop(xar_sized_vec_push(f, xar_sized_vec_child_tpset(f, tpset), rem), stbl)

# Run the four-phase pre-scan (type headers, struct fields, variadic functions, effect/def counts)
# and return the summary stats vector.
def xar_prescan_top_loop(forms, df, st, ef, sx, jt, sp, pm, io, stbl, cases):
    s1 = xar_prescan_type_hdrs_loop(forms, stbl, cases, None)
    s1b = (s1 if ("__has_adt" in s1) else map_put(s1, "__no_adt", True))
    s2 = xar_prescan_type_fields_loop(forms, s1b, {}, None)
    s3 = xar_prescan_varfns_loop(forms, s2, None)
    s4 = xar_prescan_lamvars_loop(forms, s3)
    s5 = xar_prescan_sized_vec_loop([cons(forms, None)], s4)
    s6 = xar_t12_prescan_flags(forms, s5)
    return xar_prescan_top_loop_mod(forms, df, st, ef, sx, jt, sp, pm, io, s6, cases, {}, None)

# Pre-scan parsed forms using a pre-extracted raw-source declaration casing table.
def xar_prescan_with_cases(forms, cases):
    return xar_prescan_top_loop(forms, 0, 0, 0, 0, 0, 0, 0, 0, {}, cases)

# Pre-scan parsed forms with an empty casing table when original source text is unavailable.
def xar_prescan(forms):
    return xar_prescan_with_cases(forms, {})

# Format non-zero effect counts (`sys-exec`, `xa-jit-call`, `spawn`, `pmap`, `io`) into a
# comma-separated banner summary.
def xar_format_effects(stats: list[Any]):
    sx = al_at(stats, 3)
    jt = al_at(stats, 4)
    sp = al_at(stats, 5)
    pm = al_at(stats, 6)
    io = al_vec_get_or(stats, 8, 0)
    p5 = ([("io=" + str(io))] if (io > 0) else None)
    p4 = (cons(("pmap=" + str(pm)), p5) if (pm > 0) else p5)
    p3 = (cons(("spawn=" + str(sp)), p4) if (sp > 0) else p4)
    p2 = (cons(("xa-jit-call=" + str(jt)), p3) if (jt > 0) else p3)
    p1 = (cons(("sys-exec=" + str(sx)), p2) if (sx > 0) else p2)
    if (p1 is None):
        return None
    else:
        return string_join(p1, ", ")

# Emit deduplicated `T = TypeVar("T")` declarations for all generic TypeVar names used in a Python rendering.
def xar_render_py_tvar_names(vs: XarStrlist, acc: XarStrlist) -> str:
    if (vs is None):
        return bytes_concat(reverse(acc))
    else:
        tv = head(vs)
        return xar_render_py_tvar_names(tail(vs), cons((tv + " = TypeVar(\"" + tv + "\")\n"), acc))

# Emit the target-language file header banner (summary stats, effects, JS BigInt note, and Python
# dataclass/typing imports).
def xar_render_banner(stats, lang):
    df = al_at(stats, 0)
    st = al_at(stats, 1)
    ef = al_at(stats, 2)
    stbl = al_at(stats, 7)
    has_gen = (al_bool((not (stbl is None))) and al_bool(("__has_generics" in stbl)))
    cmt = ("# " if al_equal(lang, "py") else "// ")
    lname = ("python" if al_equal(lang, "py") else lang)
    head_2 = (cmt + "[Alien pure view (" + lname + ") | " + str(df) + " fns, " + str(st) + " structs | " + str(ef) + " effectful]\n")
    eff = xar_format_effects(stats)
    eff_line = ("" if (eff is None) else (cmt + "effects: " + eff + "\n"))
    int_line = (
        (cmt + "integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;\n" + cmt + "mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.\n")
        if (al_equal(lang, "js") or al_equal(lang, "ts"))
        else ""
    )
    py_dc = (
        "from __future__ import annotations\nfrom dataclasses import dataclass\n"
        if (al_equal(lang, "py") and (st > 0))
        else ""
    )
    py_gen = (
        (
            lambda atv:
                (
                    lambda vs:
                        (("" if (st > 0) else "from __future__ import annotations\n") + "from typing import Generic, TypeVar\n" + xar_render_py_tvar_names(vs, None))
                )((None if (atv is None) else map_keys(atv)))
        )(stbl.get("__all_tvar_names"))
        if (al_equal(lang, "py") and al_truthy(has_gen))
        else ""
    )
    py_ann = (
        (("" if ((st > 0) or al_truthy(has_gen)) else "from __future__ import annotations\n") + "from typing import Annotated\n")
        if (al_equal(lang, "py") and
            (not (stbl is None)) and
            (("__has_sized_vec" in stbl) or ("__has_refine" in stbl)))
        else ""
    )
    py_lit = (
        ((
            ""
            if ((st > 0) or al_truthy(has_gen) or (al_len(py_ann) > 0))
            else "from __future__ import annotations\n"
        ) + "from typing import Literal\n")
        if (al_equal(lang, "py") and (not (stbl is None)) and ("__has_sym_lit" in stbl))
        else ""
    )
    py_tr = (
        ((
            ""
            if ((st > 0) or al_truthy(has_gen) or (al_len(py_ann) > 0) or (al_len(py_lit) > 0))
            else "from __future__ import annotations\n"
        ) + "from typing import Protocol\n")
        if (al_equal(lang, "py") and (not (stbl is None)) and ("__has_trait_decl" in stbl))
        else ""
    )
    py_nt = (
        ((
            ""
            if ((st > 0) or
                al_truthy(has_gen) or
                (al_len(py_ann) > 0) or
                (al_len(py_lit) > 0) or
                (al_len(py_tr) > 0))
            else "from __future__ import annotations\n"
        ) + "from typing import Any, NewType\n")
        if (al_equal(lang, "py") and (not (stbl is None)) and ("__has_newtype" in stbl))
        else ""
    )
    return (head_2 + eff_line + int_line + py_dc + py_gen + py_ann + py_lit + py_tr + py_nt)

