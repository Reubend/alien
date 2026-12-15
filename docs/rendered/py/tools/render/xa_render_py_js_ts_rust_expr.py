# [Alien pure view (python) | 178 fns, 0 structs | 0 effectful]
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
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

# Return true when `x` equals any of the given string literals (evaluating `x` once).
# macro
def xar_pjtr_m_str_in(x, *strs):
    go = (lambda self, v, xs, acc: (
        reverse(acc)
        if (xs is None)
        else self(self, v, tail(xs), cons([sym("equal"), v, head(xs)], acc))
    ))
    return [sym("let"), [[sym("x#"), x]], [sym("or"), *(go(go, sym("x#"), strs, None))]]

# Dispatch string `x` against `((s1 s2 ...) body...)`, `(s body...)`, or `(else body...)` clauses.
# macro
def xar_pjtr_m_str_case(x, *clauses):
    mk_test = (lambda self, v, ks, acc: (
        (lambda rs: (head(rs) if (tail(rs) is None) else [sym("or"), *rs]))(reverse(acc))
        if (ks is None)
        else self(self, v, tail(ks), cons([sym("equal"), v, head(ks)], acc))
    ))
    go = (lambda self, v, cls, acc: (
        reverse(acc)
        if (cls is None)
        else (
            lambda cl:
                (
                    lambda k:
                        (
                            lambda body:
                                (
                                    lambda tst:
                                        self(self, v, tail(cls), cons([tst, *body], acc))
                                )((True if al_eq(k, sym("else")) else (mk_test(mk_test, v, k, None) if pairp(k) else [sym("equal"), v, k])))
                        )(tail(cl))
                )(head(cl))
        )(head(cls))
    ))
    return [sym("let"), [[sym("x#"), x]], [sym("cond"), *(go(go, sym("x#"), clauses, None))]]

# Concatenate prelude snippets for each `(key code-expr)` whose `key` is present in `used`.
# macro
def xar_pjtr_m_prelude(used, *pairs):
    go = (lambda self, u, ps, acc: (
        reverse(acc)
        if (ps is None)
        else (
            lambda p:
                self(self, u, tail(ps), cons([sym("if"), [sym("has"), u, head(p)], head(tail(p)), ""], acc))
        )(head(ps))
    ))
    return [sym("let"), [[sym("u#"), used]], [sym("cat"), *(go(go, sym("u#"), pairs, None))]]

# Render Alien `nil` as `null` in JS/TS and `None` in Python/Rust.
def xar_lit_nil(lang):
    if al_truthy(xar_str_eq2(lang, "js", "ts")):
        return "null"
    else:
        return "None"

# Render Alien `t` as `True` in Python and `true` in JS/TS/Rust.
def xar_lit_true(lang):
    if al_equal(lang, "py"):
        return "True"
    else:
        return "true"

# Render boolean false as `False` in Python and `false` in JS/TS/Rust.
def xar_lit_false(lang):
    if al_equal(lang, "py"):
        return "False"
    else:
        return "false"

# Integer literal: exact in every target.  In JS/TS every Alien integer is a BigInt (`123n`) so arithmetic
# never silently loses precision; in Rust a literal beyond i64 is an `i128` literal and one beyond i128 is a
# `compile_error!`, so a too-wide literal never compiles to a wrong value.
def xar_render_int_lit(q, lang):
    if al_truthy(xar_str_eq2(lang, "js", "ts")):
        return (str(q) + "n")
    elif al_equal(lang, "rust"):
        if ((q > 170141183460469231731687303715884105727) or
            (q < -170141183460469231731687303715884105728)):
            return ("compile_error!(\"Alien integer literal " + str(q) + " exceeds the Rust view's i128 range\")")
        elif ((q > 9223372036854775807) or (q < -9223372036854775808)):
            return (str(q) + "i128")
        else:
            return str(q)
    else:
        return str(q)

# Identify Alien primitive heads guaranteed to yield booleans (`t`/`nil`) so `and`/`or` rendering can emit native boolean operators safely.
def xar_bool_head_p(hn):
    return xar_pjtr_m_str_in(hn, "<", "<=", ">", ">=", "=", "fx<", "fx<=", "fx>", "fx>=", "fx=", "f64<", "f64>", "f64<=", "f64>=", "f64=", "f64p", "f64-vecp", "f32-vecp", "eq", "equal", "null", "not", "numberp", "pairp", "symbolp", "stringp", "vecp", "mapp", "map-has", "has", "i64-vecp", "i32-vecp", "u8-vecp")

# True when EXPR statically yields t/nil only (so host truthiness is faithful).
def xar_static_bool_p(expr, env):
    if al_eq(expr, True):
        return al_bool((xar_env_rmap(env).get("t") is None))
    elif (not pairp(expr)):
        return None
    elif (not symbolp(head(expr))):
        return None
    else:
        hn = str(head(expr))
        if (not (xar_env_rmap(env).get(hn) is None)):
            return None
        elif al_truthy(xar_str_eq2(hn, "and", "or")):
            return (xar_all_static_bool_p(tail(expr), env) if al_truthy(xar_proper_list_p(tail(expr))) else None)
        else:
            return xar_bool_head_p(hn)

# Wrap a rendered expression in `al_truthy(...)` to enforce Alien truthiness (only `nil` is false;
# `0`, `""`, `[]` are truthy). Rust takes it by reference so the operand stays usable afterwards.
def xar_truthy_call(s, lang):
    if al_equal(lang, "rust"):
        return ("al_truthy(&(" + s + "))")
    else:
        return ("al_truthy(" + s + ")")

# Negate a rendered boolean condition using Python `not` or JS/TS/Rust `!`.
def xar_not_str(s, lang):
    if al_equal(lang, "py"):
        return ("(not " + s + ")")
    else:
        return ("(!" + xar_wrap_recv(s) + ")")

# Map logical `and`/`or` to `and`/`or` in Python and `&&`/`||` in JS/TS/Rust.
def xar_cond_op(hn, lang):
    if al_equal(hn, "and"):
        if al_equal(lang, "py"):
            return "and"
        else:
            return "&&"
    elif al_equal(lang, "py"):
        return "or"
    else:
        return "||"

# Render a list of operand expressions as host boolean conditions for short-circuit `and`/`or`.
def xar_render_cond_list(xs, env, stbl, lang, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xar_render_cond_list(tail(xs), env, stbl, lang, cons(xar_render_cond(head(xs), env, stbl, lang), acc))

# Return true when `hn` is a numeric/fixnum/f64 comparison operator.
def xar_cmp_head_p(hn):
    return xar_pjtr_m_str_in(hn, "=", "fx=", "f64=", "<", "fx<", "f64<", "<=", "fx<=", "f64<=", ">", "fx>", "f64>", ">=", "fx>=", "f64>=")

# Wrap a native boolean expression in `al_bool(...)` for Python/JS/TS so Alien predicates yield `True`/`None` or `true`/`null`.
def xar_wrap_al_bool(s, lang):
    if (al_equal(lang, "py") or al_truthy(xar_str_eq2(lang, "js", "ts"))):
        return ("al_bool(" + s + ")")
    else:
        return s

# Return true when `(hn ...)` with arity `n` renders directly as a host boolean expression.
def xar_raw_bool_call_p(hn, n):
    return al_or(
        (al_bool(al_num_eq(n, 1)) if al_truthy(xar_str_eq2(hn, "not", "null")) else None),
        lambda: al_or(
            (al_bool(al_num_eq(n, 2)) if al_truthy(xar_str_eq2(hn, "map-has", "has")) else None),
            lambda: al_or(
                (
                    al_bool(al_num_eq(n, 1))
                    if al_truthy(xar_pjtr_m_str_in(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"))
                    else None
                ),
                lambda: (al_bool((n >= 2)) if al_truthy(xar_cmp_head_p(hn)) else None)
            )
        )
    )

def xar_py_num_eq_chain(vals, acc):
    if ((vals is None) or (tail(vals) is None)):
        if (acc is None):
            return "True"
        elif (tail(acc) is None):
            return head(acc)
        else:
            return ("(" + string_join(reverse(acc), " and ") + ")")
    else:
        return xar_py_num_eq_chain(tail(vals), cons(("al_num_eq(" + head(vals) + ", " + head(tail(vals)) + ")"), acc))

# Render host-boolean primitive calls without al_bool(...) wrapper (returns nil if not such a call).
# Used directly in condition position (xar-render-cond) and wrapped with al_bool(...) in value position
# for py/js/ts so predicates return True/None (py) or true/null (js/ts) instead of False/false.
def xar_render_raw_bool_call(hn, args, n, env, stbl, lang):
    if (al_equal(hn, "not") and al_num_eq(n, 1)):
        return xar_not_str(xar_render_cond(head(args), env, stbl, lang), lang)
    elif (al_equal(hn, "null") and al_num_eq(n, 1)):
        a0 = xar_render_expr(head(args), env, stbl, lang)
        if al_equal(lang, "py"):
            return ("(" + a0 + " is None)")
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            return ("(" + a0 + " === null)")
        else:
            return (xar_wrap_recv(a0) + ".is_none()")
    elif (al_truthy(xar_str_eq2(hn, "map-has", "has")) and al_num_eq(n, 2)):
        m = xar_render_expr(head(args), env, stbl, lang)
        k = xar_render_expr(head(tail(args)), env, stbl, lang)
        if al_equal(lang, "py"):
            return ("(" + k + " in " + m + ")")
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            return (xar_wrap_recv(m) + ".has(" + k + ")")
        else:
            return (xar_wrap_recv(m) + ".contains_key(" + k + ")")
    elif ((al_equal(hn, "i64-vecp") or
            al_equal(hn, "f64-vecp") or
            al_equal(hn, "f32-vecp") or
            al_equal(hn, "i32-vecp") or
            al_equal(hn, "u8-vecp")) and
        al_num_eq(n, 1)):
        v = xar_render_expr(head(args), env, stbl, lang)
        js_ctor = ("Float64Array" if al_equal(hn, "f64-vecp") else ("Float32Array" if al_equal(hn, "f32-vecp") else ("Int32Array" if al_equal(hn, "i32-vecp") else ("Uint8Array" if al_equal(hn, "u8-vecp") else None))))
        if al_equal(lang, "py"):
            return ("isinstance(" + v + ", list)")
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            if (js_ctor is None):
                return ("Array.isArray(" + v + ")")
            else:
                return ("(" + v + " instanceof " + js_ctor + ")")
        else:
            return (xar_sanitize_ident(hn, "rust", xar_env_kw(env)) + "(" + v + ")")
    elif ((al_equal(hn, "=") or al_equal(hn, "fx=") or al_equal(hn, "f64=")) and
        (n >= 2) and
        al_equal(lang, "py")):
        return xar_py_num_eq_chain(xar_render_expr_list(args, env, stbl, lang, None), None)
    elif (al_truthy(xar_cmp_head_p(hn)) and (n >= 2)):
        return xar_render_infix_raw(hn, args, env, stbl, lang)
    else:
        return None

# Render EXPR as a host-language boolean condition with Alien truthiness.
def xar_render_cond(expr, env, stbl, lang):
    hn = (str(head(expr)) if (pairp(expr) and symbolp(head(expr))) else "")
    local = al_bool((not (xar_env_rmap(env).get(hn) is None)))
    args = (tail(expr) if pairp(expr) else None)
    n = xar_proper_list_len(args)
    if al_truthy(xar_t18_predicate_p(expr)):
        return xar_t18_expr(expr, env, stbl, lang)
    elif ((not al_truthy(local)) and al_equal(hn, "not") and al_num_eq(n, 1)):
        return xar_not_str(xar_render_cond(head(args), env, stbl, lang), lang)
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and (n >= 2)):
        return xar_fmt_bin_chain(
            xar_render_cond_list(args, env, stbl, lang, None),
            xar_cond_op(hn, lang),
            xar_lang_unit(lang),
            96
        )
    else:
        rb = (
            xar_render_raw_bool_call(hn, args, n, env, stbl, lang)
            if ((not al_truthy(local)) and pairp(expr) and symbolp(head(expr)))
            else None
        )
        if (not (rb is None)):
            return rb
        else:
            s = xar_render_expr(expr, env, stbl, lang)
            if al_truthy(xar_static_bool_p(expr, env)):
                return s
            else:
                return xar_truthy_call(s, lang)

# Return true for side-effect-free atomic expressions safe to duplicate in a conditional `or`
# expression.
def xar_atom_expr_p(e):
    return (
        symbolp(e) or
        (numberp(e) or (f64p(e) or (stringp(e) or (al_bool((e is None)) or al_eq(e, True)))))
    )

# Check whether every operand of an `and`/`or` chain statically produces only `t`/`nil`.
def xar_all_static_bool_p(xs, env):
    if (xs is None):
        return True
    elif al_truthy(xar_static_bool_p(head(xs), env)):
        return xar_all_static_bool_p(tail(xs), env)
    else:
        return None

# Format a single-branch conditional expression inline when short, or across indented lines when long or multi-line.
def xar_fmt_cond_expr(fc: str, thn: str, els: str, lang: str) -> str:
    u = xar_lang_unit(lang)
    inline = xar_lang_case(
        lang,
        ("(" + thn + " if " + fc + " else " + els + ")"),
        ("(" + fc + " ? " + thn + " : " + els + ")"),
        ("(if " + fc + " { " + thn + " } else { " + els + " })")
    )
    if ((al_len(inline) <= 96) and (string_find(inline, "\n", 0) < 0)):
        return inline
    else:
        return xar_lang_case(
            lang,
            ("(\n" + u + xar_indent_cont(thn, u) + "\n" + u + "if " + xar_indent_cont(fc, u) + "\n" + u + "else " + xar_indent_cont(els, u) + "\n)"),
            ("(\n" + u + xar_indent_cont(fc, u) + "\n" + u + u + "? " + xar_indent_cont(thn, (u + u)) + "\n" + u + u + ": " + xar_indent_cont(els, (u + u)) + "\n)"),
            ("if " + xar_indent_cont(fc, u) + " {\n" + u + xar_indent_cont(thn, u) + "\n} else {\n" + u + xar_indent_cont(els, u) + "\n}")
        )

# Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
# local
def xar_andor_bool_tail_start(xs, env, idx: int, last_nb: int) -> int:
    if (not pairp(xs)):
        return al_wrap((last_nb + 1))
    else:
        nxt = (last_nb if al_truthy(xar_static_bool_p(head(xs), env)) else idx)
        return xar_andor_bool_tail_start(tail(xs), env, al_wrap((idx + 1)), nxt)

# Tail-recursively collect `and`/`or` wrapper frames left-to-right and assemble them in O(N).
# local
def xar_render_andor_collect(hn, args, env, stbl, lang, idx: int, bt_start: int, frames) -> str:
    first = head(args)
    rest = tail(args)
    if (not pairp(rest)):
        return xar_andor_chain(frames, xar_render_expr(first, env, stbl, lang), lang)
    else:
        first_bool = xar_static_bool_p(first, env)
        fr = ([sym("bool"), xar_render_expr(first, env, stbl, lang), xar_cond_op(hn, lang)] if (idx >= bt_start) else ([sym("and"), xar_render_cond(first, env, stbl, lang), xar_lit_nil(lang)] if (al_truthy(first_bool) and al_equal(hn, "and")) else ([sym("or-cond"), xar_render_cond(first, env, stbl, lang), xar_lit_true(lang)] if (al_truthy(first_bool) and al_equal(hn, "or")) else ([sym("and"), xar_truthy_call(xar_render_expr(first, env, stbl, lang), lang), xar_lit_nil(lang)] if al_equal(hn, "and") else ((
            lambda fs:
                [sym("or-cond"), xar_truthy_call(fs, lang), fs]
        )(xar_render_expr(first, env, stbl, lang)) if al_truthy(xar_atom_expr_p(first)) else [
            sym("or-fn"),
            xar_render_expr(first, env, stbl, lang),
            xar_lang_case(lang, "lambda: ", "() => ", "|| ")
        ])))))
        return xar_render_andor_collect(hn, rest, env, stbl, lang, al_wrap((idx + 1)), bt_start, cons(fr, frames))

# Render Alien `and`/`or` forms preserving short-circuiting and value-returning semantics for 0, 1, and multi-argument calls.
def xar_render_andor(hn, args, env, stbl, lang):
    fargs = xar_flatten_andor_args(hn, args, env)
    if (not pairp(fargs)):
        if al_equal(hn, "and"):
            return xar_lit_true(lang)
        else:
            return xar_lit_nil(lang)
    elif (not pairp(tail(fargs))):
        return xar_render_expr(head(fargs), env, stbl, lang)
    else:
        return xar_render_andor_collect(hn, fargs, env, stbl, lang, 0, xar_andor_bool_tail_start(fargs, env, 0, -1), None)

# Wrap a rendered integer expression to the 61-bit fixnum range.
def xar_fx_wrap(s):
    return ("al_wrap(" + s + ")")

# Identify fixnum arithmetic/shift ops (`fx+`, `fx-`, `fx*`, `fx/`, `fxshl`) whose result must wrap
# to signed 61-bit range.
def xar_fx_wrap_op_p(hn):
    return xar_pjtr_m_str_in(hn, "fx+", "fx-", "fx*", "fx/", "fxshl")

# Master list of `al_*` semantics helpers and `sym` whose calls trigger conditional prelude emission
# and identifier reservation.
def xar_helper_names():
    return [
        "al_truthy",
        "al_bool",
        "al_num_eq",
        "al_or",
        "al_eq",
        "al_equal",
        "al_at",
        "al_vec_ref",
        "al_map_get_or",
        "al_map_fold",
        "al_vec_get_or",
        "al_list_head_or",
        "al_f64_fma",
        "al_f32_fma",
        "al_f64_floor",
        "al_f64_ceil",
        "al_f64_trunc",
        "al_f16_widen",
        "al_f16_narrow",
        "al_soft_fma",
        "al_round_f32",
        "al_div",
        "al_mod",
        "al_wrap",
        "al_len",
        "al_sub",
        "al_bytes",
        "al_int",
        "al_idx",
        "al_str",
        "sym",
        "raise_err"
    ]

# Scan rendered output for `<helper>(` occurrences to emit only the prelude helpers actually
# referenced.
def xar_helpers_used_loop(hs, body, acc):
    if (hs is None):
        return reverse(acc)
    else:
        return xar_helpers_used_loop(tail(hs), body, (cons(head(hs), acc) if al_truthy(xar_str_contains_p(body, (head(hs) + "("))) else acc))

# Emit Python implementations of the referenced `al_*` and `sym` helpers preserving Alien truthiness,
# byte strings, and 61-bit wrap.
def xar_prelude_py(used):
    return xar_pjtr_m_prelude(used, "sym"(("class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)\n" + "    __slots__ = (\"name\",)\n" + "    def __init__(self, name): self.name = name\n" + "    def __repr__(self): return self.name\n" + "_al_syms = {}\n" + "def sym(s): return _al_syms.setdefault(s, _AlSym(s))\n")), "raise_err"("class AlienError(RuntimeError): pass\ndef raise_err(message): raise AlienError(message)\n"), "al_truthy"("def al_truthy(x): return x is not None and x is not False  # only nil is false (0, \"\", [] are true)\n"), "al_bool"("def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)\n"), "al_num_eq"("def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)\n"), "al_or"("def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand\n"), "al_eq"(("def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None\n" + "    if a is b: return True\n" + "    if (a is None or a is False) and (b is None or b is False): return True\n" + "    return True if (type(a) is int and type(b) is int and a == b) else None\n")), "al_equal"(("def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None\n" + "    if (a is None or a is False) and (b is None or b is False): return True\n" + "    if type(a) is not type(b): return None\n" + "    if type(a) is float: return True if a == b else None\n" + "    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None\n" + "    if isinstance(a, dict):\n" + "        if len(a) != len(b): return None\n" + "        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}\n" + "        for k, v in a.items():\n" + "            hit = bm.get((type(k), k))\n" + "            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None\n" + "        return True\n" + "    if hasattr(a, \"__dataclass_fields__\"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None\n" + "    return True if (a is b or a == b) else None\n")), "al_div"(("def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error\n" + "    if type(a) is int and type(b) is int: return a // b\n" + "    if type(a) is float and type(b) is float:\n" + "        if b == 0.0:\n" + "            if a == 0.0 or a != a: return float(\"nan\")\n" + "            return float(\"-inf\") if ((a < 0.0) != (str(b) == \"-0.0\")) else float(\"inf\")\n" + "        return a / b\n" + "    raise TypeError(\"Cannot mix integer and float operands\")\n")), "al_int"(("def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n" + "    if type(x) is int: return x\n" + "    if type(x) is float:\n" + "        if x != x or x == float(\"inf\") or x == float(\"-inf\"): raise ValueError(\"int of a non-finite float\")\n" + "        return int(x)\n" + "    if type(x) is str:\n" + "        i, n = 0, len(x)\n" + "        while i < n and x[i] in \" \\t\\n\\r\": i += 1\n" + "        j = i + 1 if i < n and x[i] in \"+-\" else i\n" + "        k = j\n" + "        while k < n and \"0\" <= x[k] <= \"9\": k += 1\n" + "        return int(x[i:k]) if k > j else 0\n" + "    raise TypeError(\"int: unsupported operand\")\n")), "al_at"(("def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n" + "    if v is None: return None\n" + "    return v.encode(\"utf-8\", \"surrogateescape\")[i] if isinstance(v, str) else v[i]\n")), "al_len"(("def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count\n" + "    return 0 if v is None else (len(v.encode(\"utf-8\", \"surrogateescape\")) if isinstance(v, str) else len(v))\n")), "al_sub"(("def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes\n" + "    if not isinstance(s, str): return s[i:j]\n" + "    return s.encode(\"utf-8\", \"surrogateescape\")[i:j].decode(\"utf-8\", \"surrogateescape\")\n")), "al_vec_ref"("def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error\n"), "al_map_get_or"(("def al_map_get_or(m, k, d):  # preserves nil values when key is present\n" + "    if not isinstance(m, dict): raise TypeError(\"map-get-or: expected map\")\n" + "    return m[k] if k in m else d\n")), "al_map_fold"(("def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry\n" + "    if not callable(fn): raise TypeError(\"map-fold: expected function\")\n" + "    if not isinstance(m, dict): raise TypeError(\"map-fold: expected map\")\n" + "    acc = init\n" + "    for k, v in m.items(): acc = fn(acc, k, v)\n" + "    return acc\n")), "al_vec_get_or"(("def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default\n" + "    if not isinstance(v, list): raise TypeError(\"vec-get-or: expected vec\")\n" + "    if type(i) is not int: raise TypeError(\"index must be an integer\")\n" + "    k = i + len(v) if i < 0 else i\n" + "    return v[k] if 0 <= k < len(v) else d\n")), "al_list_head_or"(("def al_list_head_or(xs, d):  # head of list or default when empty\n" + "    if xs is None: return d\n" + "    if not isinstance(xs, (list, tuple)): raise TypeError(\"list-head-or: expected list\")\n" + "    return d if len(xs) == 0 else xs[0]\n")), "al_wrap"("def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits\n"))

# Emit JS or TypeScript implementations of the referenced `al_*` and `sym` helpers (BigInt
# arithmetic, UTF-8 byte strings, structural `equal`).
def xar_prelude_js(used, ts):
    a = (": any" if al_truthy(ts) else "")
    r = (": any" if al_truthy(ts) else "")
    return ((
        ("const sym = (s" + (": string" if al_truthy(ts) else "") + ")" + (": symbol" if al_truthy(ts) else "") + " => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name\n")
        if ("sym" in used)
        else ""
    ) + (
        ("const al_str = (x" + a + ")" + (": string" if al_truthy(ts) else "") + " => (typeof x === \"symbol\" ? (Symbol.keyFor(x) ?? x.description ?? \"\") : (x === null ? \"nil\" : (x === true ? \"t\" : (x === false ? \"nil\" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n\n")
        if ("al_str" in used)
        else ""
    ) + (
        ("const al_truthy = (x" + a + ") => x !== null && x !== undefined && x !== false; // only nil is false (0, \"\", [] are true)\n")
        if ("al_truthy" in used)
        else ""
    ) + (
        ("const al_bool = (x" + a + ")" + r + " => (x ? true : null); // Alien predicates return true or null (nil)\n")
        if ("al_bool" in used)
        else ""
    ) + (
        ("const al_or = (a" + a + ", b" + a + ") => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand\n")
        if ("al_or" in used)
        else ""
    ) + (
        ("const al_eq = (a" + a + ", b" + a + ")" + r + " => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)\n")
        if ("al_eq" in used)
        else ""
    ) + (
        ("function al_equal(a" + a + ", b" + a + ")" + r + " { // equal: structural (NaN != NaN even in shared containers); returns true or null\n" + "  if (a === null || typeof a !== \"object\") return a === b ? true : null;\n" + "  if (b === null || typeof b !== \"object\") return null;\n" + "  if (Array.isArray(a) !== Array.isArray(b)) return null;\n" + "  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;\n" + "  if (a.constructor !== b.constructor) return null;\n" + "  const ka = Object.keys(a), kb = Object.keys(b);\n" + "  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;\n" + "}\n")
        if ("al_equal" in used)
        else ""
    ) + (
        ("function al_bytes(s" + a + ")" + r + " { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF\n" + "  const out" + (": number[]" if al_truthy(ts) else "") + " = [];\n" + "  for (const ch of s) {\n" + "    const c = ch.codePointAt(0)" + ("!" if al_truthy(ts) else "") + ";\n" + "    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);\n" + "    else for (const b of new TextEncoder().encode(ch)) out.push(b);\n" + "  }\n" + "  return Uint8Array.from(out);\n" + "}\n")
        if (("al_at" in used) or ("al_len" in used) or ("al_sub" in used))
        else ""
    ) + (
        ("function al_idx(i" + a + ")" + (": number" if al_truthy(ts) else "") + " { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien\n" + "  if (typeof i !== \"bigint\") throw new TypeError(\"index must be an integer\");\n" + "  return Number(i);\n" + "}\n")
        if (("al_idx" in used) or
            ("al_at" in used) or
            ("al_sub" in used) or
            ("al_vec_ref" in used) or
            ("al_vec_get_or" in used))
        else ""
    ) + (
        ("function al_at(v" + a + ", i" + a + ")" + r + " { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n" + "  if (v === null) return null;\n" + "  const b = typeof v === \"string\" ? al_bytes(v) : v; // strings are byte strings (UTF-8)\n" + "  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);\n" + "  if (k < 0 || k >= b.length) throw new Error(\"Index out of bounds\");\n" + "  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt\n" + "}\n")
        if ("al_at" in used)
        else ""
    ) + (
        ("function al_len(v" + a + ")" + r + " { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)\n" + "  if (v === null) return 0n;\n" + "  return BigInt(typeof v === \"string\" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));\n" + "}\n")
        if ("al_len" in used)
        else ""
    ) + (
        ("function al_sub(s" + a + ", i" + a + ", j" + a + ")" + r + " { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)\n" + "  if (typeof s !== \"string\") return s.slice(al_idx(i), al_idx(j));\n" + "  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));\n" + "}\n")
        if ("al_sub" in used)
        else ""
    ) + (
        ("function al_vec_ref(v" + a + ", i" + a + ")" + r + " { // negative i counts from the end; out of range is an error\n" + "  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);\n" + "  if (k < 0 || k >= v.length) throw new Error(\"Index out of bounds\");\n" + "  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt\n" + "}\n")
        if ("al_vec_ref" in used)
        else ""
    ) + (
        ("function al_map_get_or(m" + a + ", k" + a + ", d" + a + ")" + r + " { // preserves nil values when key is present\n" + "  if (!(m instanceof Map)) throw new TypeError(\"map-get-or: expected map\");\n" + "  return m.has(k) ? m.get(k) : d;\n" + "}\n")
        if ("al_map_get_or" in used)
        else ""
    ) + (
        ("function al_map_fold(fn" + a + ", init" + a + ", m" + a + ")" + r + " { // unordered fold calling fn(acc, k, v) for each entry\n" + "  if (typeof fn !== \"function\") throw new TypeError(\"map-fold: expected function\");\n" + "  if (!(m instanceof Map)) throw new TypeError(\"map-fold: expected map\");\n" + "  let acc = init;\n" + "  for (const [k, v] of m.entries()) acc = fn(acc, k, v);\n" + "  return acc;\n" + "}\n")
        if ("al_map_fold" in used)
        else ""
    ) + (
        ("function al_vec_get_or(v" + a + ", i" + a + ", d" + a + ")" + r + " { // negative i counts from the end; out of range returns default\n" + "  if (!Array.isArray(v)) throw new TypeError(\"vec-get-or: expected vec\");\n" + "  const idx = al_idx(i);\n" + "  const k = idx < 0 ? v.length + idx : idx;\n" + "  return (k >= 0 && k < v.length) ? v[k] : d;\n" + "}\n")
        if ("al_vec_get_or" in used)
        else ""
    ) + (
        ("function al_list_head_or(xs" + a + ", d" + a + ")" + r + " { // head of list or default\n" + "  if (xs === null || xs === undefined) return d;\n" + "  if (!Array.isArray(xs)) throw new TypeError(\"list-head-or: expected list\");\n" + "  return xs.length === 0 ? d : xs[0];\n" + "}\n")
        if ("al_list_head_or" in used)
        else ""
    ) + (
        ("function al_int(x" + a + ")" + r + " { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n" + "  if (typeof x === \"bigint\") return x;\n" + "  if (typeof x === \"number\") { if (!Number.isFinite(x)) throw new RangeError(\"int of a non-finite float\"); return BigInt(Math.trunc(x)); }\n" + "  if (typeof x === \"string\") { const m = /^[ \\t\\n\\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }\n" + "  throw new TypeError(\"int: unsupported operand\");\n" + "}\n")
        if ("al_int" in used)
        else ""
    ) + (
        ("function al_div(a" + a + ", b" + a + ")" + r + " { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error\n" + "  if (typeof a === \"bigint\" && typeof b === \"bigint\") {\n" + "    if (b === 0n) throw new Error(\"division by zero\");\n" + "    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;\n" + "  }\n" + "  if (typeof a === \"number\" && typeof b === \"number\") return a / b;\n" + "  throw new TypeError(\"Cannot mix integer and float operands\");\n" + "}\n")
        if ("al_div" in used)
        else ""
    ) + (
        ("function al_mod(a" + a + ", b" + a + ")" + r + " { // integer floored modulo: result has the sign of b\n" + "  if (typeof a !== \"bigint\" || typeof b !== \"bigint\") throw new TypeError(\"mod expects integer operands\");\n" + "  if (b === 0n) throw new Error(\"division by zero\");\n" + "  const m = a % b;\n" + "  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;\n" + "}\n")
        if ("al_mod" in used)
        else ""
    ) + (
        ("const al_wrap = (x" + a + ")" + r + " => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)\n")
        if ("al_wrap" in used)
        else ""
    ))

# Emit Rust semantics comments, the `AlienTruthy` truthiness rule behind `al_truthy`/`al_or`, and the
# `al_div`/`al_mod`/`al_wrap` helpers for any `al_*` calls present in the view.
def xar_prelude_rust(used):
    return ((
        ("// al_truthy(v): false only for nil (0, \"\", empty vec are true); al_or(a, f): first non-nil\n" + "// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end\n" + "// al_vec_ref(v, i): negative i counts from the end, out of range is an error\n" + "// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default\n")
        if (("al_truthy" in used) or
            ("al_or" in used) or
            ("al_eq" in used) or
            ("al_equal" in used) or
            ("al_at" in used) or
            ("al_vec_ref" in used) or
            ("al_map_get_or" in used) or
            ("al_map_fold" in used) or
            ("al_vec_get_or" in used) or
            ("al_list_head_or" in used))
        else ""
    ) + (
        ("pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value\n" + "impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }\n" + "impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None\n" + "impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien\n" + "impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }\n" + "impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }\n" + "macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }\n" + "alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);\n" + "fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }\n")
        if ("al_truthy" in used)
        else ""
    ) + (
        "fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand\n"
        if ("al_or" in used)
        else ""
    ) + (
        "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }\n"
        if ("al_vec_ref" in used)
        else ""
    ) + (
        "fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored\n"
        if ("al_div" in used)
        else ""
    ) + (
        "fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored\n"
        if ("al_mod" in used)
        else ""
    ) + (
        "fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits\n"
        if ("al_wrap" in used)
        else ""
    ))

# Definitions for exactly the al_* helpers that BODY calls (empty when none).
# Remove a specific helper name from a used-helper list (used to omit `sym` from Rust preludes).
def xar_drop_name(xs, n):
    if (xs is None):
        return None
    elif al_equal(head(xs), n):
        return xar_drop_name(tail(xs), n)
    else:
        return cons(head(xs), xar_drop_name(tail(xs), n))

# Emit the minimal prelude block defining every `al_*`/`sym` helper called in the rendered body,
# including transitive dependencies.
def xar_render_prelude(body, lang):
    names0 = xar_helpers_used_loop(xar_helper_names(), body, None)
    names1 = (
        cons("sym", names0)
        if (al_equal(lang, "py") and al_truthy(xar_str_contains_p(body, "_AlSym")))
        else names0
    )
    names = (xar_drop_name(names1, "sym") if al_equal(lang, "rust") else names1)
    t15_pre = xar_t15_pjtr_prelude(body, lang)
    t21_pre = xar_t21_pjtr_prelude(body, lang)
    if (names is None):
        return (t15_pre + t21_pre)
    else:
        nset = xar_list_to_set(names)
        used0 = (map_put(nset, "al_truthy", True) if ("al_or" in nset) else nset)
        used = (
            map_put(used0, "al_idx", True)
            if (("al_at" in used0) or
                ("al_sub" in used0) or
                ("al_vec_ref" in used0) or
                ("al_vec_get_or" in used0))
            else used0
        )
        cmt = ("# " if al_equal(lang, "py") else "// ")
        code = (xar_prelude_py(used) if al_equal(lang, "py") else (xar_prelude_js(used, None) if al_equal(lang, "js") else (xar_prelude_js(used, True) if al_equal(lang, "ts") else xar_prelude_rust(used))))
        return (t15_pre + t21_pre + cmt + "Alien semantics helpers used below\n" + code + xar_pjtr_fpx_prelude(used, lang))

# Parenthesize negative literals or unbracketed compound expressions before attaching method/indexing
# suffixes.
def xar_wrap_recv(s):
    n = al_len(s)
    if al_num_eq(n, 0):
        return "()"
    else:
        c0 = al_at(s, 0)
        if (al_num_eq(c0, 45) or
            (al_truthy(xar_str_contains_p(s, " ")) and
                (not al_truthy(xar_balanced_wrap_p(s, 40, 41))) and
                (not al_truthy(xar_balanced_wrap_p(s, 91, 93))))):
            return ("(" + s + ")")
        else:
            return s

# Host literal for an f64: finite values print as their shortest round-trip text; +-inf (an overflowing literal such
# as 1e999) and NaN have no bare-text form in any target language.
def xar_f64_lit(x, lang):
    t0 = str(x)
    if (not al_num_eq(x, x)):
        return xar_lang_case(lang, "float('nan')", "NaN", "f64::NAN")
    elif al_equal(t0, "inf"):
        return xar_lang_case(lang, "float('inf')", "Infinity", "f64::INFINITY")
    elif al_equal(t0, "-inf"):
        return xar_lang_case(lang, "(-float('inf'))", "(-Infinity)", "f64::NEG_INFINITY")
    else:
        return t0

# Render an integer or f64 literal using BigInt `n` suffixes in JS/TS and finite/NaN/Inf host syntax
# for floats.
def xar_num_lit(x, lang):
    if f64p(x):
        return xar_f64_lit(x, lang)
    elif (al_equal(lang, "js") or al_equal(lang, "ts")):
        return xar_render_int_lit(x, lang)
    else:
        return str(x)

# Return true only for finite `f64` values (excluding NaN, `inf`, and `-inf`) that are valid in
# native match/case patterns.
def xar_finite_f64_p(x):
    return (
        (
            (lambda s: (al_bool((not al_equal(s, "inf"))) and al_bool((not al_equal(s, "-inf")))))(str(x))
            if al_num_eq(x, x)
            else None
        )
        if f64p(x)
        else None
    )

# Render a quoted proper list as a host list/vec literal, or fold an improper dotted tail into nested
# `cons(...)` calls.
def xar_render_quote_list(xs, lang, acc):
    if (xs is None):
        items = reverse(acc)
        return xar_fmt_delim(
            ("vec![" if al_equal(lang, "rust") else "["),
            "]",
            items,
            xar_lang_unit(lang),
            None,
            100
        )
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        return xar_render_quote_list(tail(xs), lang, cons(xar_render_quote(head(xs), lang), acc))
    else:
        rhead = xar_render_quote(xs, lang)
        rrev = acc
        return xar_fold_cons_pair(rrev, rhead)

# Fold reversed leading elements of a dotted pair onto a rendered tail string via nested `cons(head,
# tail)`.
def xar_fold_cons_pair(ritems, tail_str):
    if (ritems is None):
        return tail_str
    else:
        return xar_fold_cons_pair(tail(ritems), ("cons(" + head(ritems) + ", " + tail_str + ")"))

# Render a scalar quoted Alien datum into Py/JS/TS/Rust syntax.
# local
def xar_render_quote_atom(q, lang) -> str:
    if (q is None):
        return xar_lit_nil(lang)
    elif al_eq(q, True):
        return xar_lit_true(lang)
    elif numberp(q):
        return xar_render_int_lit(q, lang)
    elif f64p(q):
        return xar_f64_lit(q, lang)
    elif stringp(q):
        return xar_escape_str(q)
    elif symbolp(q):
        return ("sym(" + xar_escape_str(str(q)) + ")")
    else:
        return xar_escape_str(format_sexp(q))

# Render any quoted Alien datum (nil, bool, int, float, string, interned `sym(...)`, vector, list, or
# dotted pair) into host syntax iteratively without stack overflow or O(D^3) indentation blowup.
def xar_render_quote(q, lang):
    opn = ("vec![" if al_equal(lang, "rust") else "[")
    u = xar_lang_unit(lang)
    cfg = [opn, "]", opn, "]", (opn + "]"), sym("cons"), "cons(", ", ", ")"]
    return xar_render_quote_iter(
        q,
        (lambda a: xar_render_quote_atom(a, lang)),
        (lambda items, _is_vec: xar_fmt_delim(opn, "]", items, u, None, 100)),
        cfg
    )

# Render a quasiquoted list into host list/vec syntax, expanding top-level splices as `*expr`/`...expr`
# in Py/JS/TS or `unquote_splicing(expr)` in Rust and improper tails via `cons(...)`.
def xar_render_qq_list(xs, env, stbl, lang, depth, proper, acc):
    if (xs is None):
        inner = string_join(reverse(acc), ", ")
        if al_equal(lang, "rust"):
            return ("vec![" + inner + "]")
        else:
            return ("[" + inner + "]")
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        it = head(xs)
        el = (
            (
                lambda es:
                    (("*" + xar_wrap_recv(es)) if al_equal(lang, "py") else (("..." + xar_wrap_recv(es)) if al_truthy(xar_str_eq2(lang, "js", "ts")) else ("unquote_splicing(" + es + ")")))
            )(xar_render_expr(head(tail(it)), env, stbl, lang))
            if (al_num_eq(depth, 1) and
                al_truthy(proper) and
                pairp(it) and
                symbolp(head(it)) and
                al_eq(head(it), sym("unquote-splicing")) and
                pairp(tail(it)))
            else xar_render_qq(it, env, stbl, lang, depth)
        )
        return xar_render_qq_list(tail(xs), env, stbl, lang, depth, proper, cons(el, acc))
    else:
        return xar_fold_cons_pair(acc, xar_render_qq(xs, env, stbl, lang, depth))

# Render a quasiquoted template while tracking nesting depth so `unquote`/`unquote-splicing` evaluate
# only at depth 1 and quoted data never gets misparsed as host code.
def xar_render_qq(q, env, stbl, lang, depth):
    if ((q is None) or al_eq(q, True) or numberp(q) or f64p(q) or stringp(q) or symbolp(q)):
        return xar_render_quote(q, lang)
    elif vecp(q):
        return xar_render_qq_list(xar_vec_to_list(q), env, stbl, lang, depth, True, None)
    elif pairp(q):
        if (symbolp(head(q)) and al_eq(head(q), sym("unquote")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return xar_render_expr(head(tail(q)), env, stbl, lang)
            else:
                inner = xar_render_qq(head(tail(q)), env, stbl, lang, al_wrap((depth - 1)))
                if al_equal(lang, "rust"):
                    return ("vec![sym(\"unquote\"), " + inner + "]")
                else:
                    return ("[sym(\"unquote\"), " + inner + "]")
        elif (symbolp(head(q)) and al_eq(head(q), sym("unquote-splicing")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return ("unquote_splicing(" + xar_render_expr(head(tail(q)), env, stbl, lang) + ")")
            else:
                inner = xar_render_qq(head(tail(q)), env, stbl, lang, al_wrap((depth - 1)))
                if al_equal(lang, "rust"):
                    return ("vec![sym(\"unquote-splicing\"), " + inner + "]")
                else:
                    return ("[sym(\"unquote-splicing\"), " + inner + "]")
        elif (symbolp(head(q)) and al_eq(head(q), sym("quasiquote")) and pairp(tail(q))):
            inner = xar_render_qq(head(tail(q)), env, stbl, lang, al_wrap((depth + 1)))
            if al_equal(lang, "rust"):
                return ("vec![sym(\"quasiquote\"), " + inner + "]")
            else:
                return ("[sym(\"quasiquote\"), " + inner + "]")
        elif (symbolp(head(q)) and al_eq(head(q), sym("__xa_vec_lit"))):
            return xar_render_qq_list(tail(q), env, stbl, lang, depth, xar_proper_list_p(tail(q)), None)
        else:
            return xar_render_qq_list(q, env, stbl, lang, depth, xar_proper_list_p(q), None)
    else:
        return xar_escape_str(format_sexp(q))

# Render a list of argument expressions into host syntax strings in evaluation order.
def xar_render_expr_list(xs, env, stbl, lang, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        return xar_render_expr_list(tail(xs), env, stbl, lang, cons(xar_render_expr(head(xs), env, stbl, lang), acc))
    else:
        return reverse(cons(xar_render_expr(xs, env, stbl, lang), acc))

# Map arithmetic, bitwise, comparison, and boolean builtins to their target-language infix operator
# token.
def xar_infix_op(hn, lang):
    return xar_pjtr_m_str_case(hn, ("+"("fx+", "f64+"))("+"), ("-"("fx-", "f64-"))("-"), ("*"("fx*", "f64*"))("*"), "/"("fx/")(("//" if al_equal(lang, "py") else "/")), "f64/"("/"), "mod"("fxmod")("%"), "fxand"("&"), "fxor"("|"), "fxxor"("^"), "fxshl"("<<"), "fxshr"(">>"), ("<"("fx<", "f64<"))("<"), ("<="("fx<=", "f64<="))("<="), (">"("fx>", "f64>"))(">"), (">="("fx>=", "f64>="))(">="), ("="("fx=", "f64=", "eq", "equal"))(("===" if al_truthy(xar_str_eq2(lang, "js", "ts")) else "==")), "and"(("and" if al_equal(lang, "py") else "&&")), "or"(("or" if al_equal(lang, "py") else "||")), else_(None))

# Render an infix operator expression and apply 61-bit `al_wrap` when the head is a wrapping fixnum
# op.
def xar_render_infix(hn, args, env, stbl, lang):
    s = xar_render_infix_raw(hn, args, env, stbl, lang)
    if (al_truthy(xar_fx_wrap_op_p(hn)) and (xar_proper_list_len(args) >= 1)):
        return xar_fx_wrap(s)
    else:
        return s

# Left-fold a floored helper call: (/ a b c) -> al_div(al_div(a, b), c)
def xar_render_helper_fold(fn, vals, acc):
    if (vals is None):
        return acc
    else:
        return xar_render_helper_fold(fn, tail(vals), (fn + "(" + acc + ", " + head(vals) + ")"))

# Expand a 3+ operand comparison into pairwise `&&` conjunctions for JS/TS/Rust (Rust forbids chained `<`; JS/TS mis-evaluate them).
# local
def xar_render_cmp_chain(op: str, vals, acc) -> str:
    if ((vals is None) or (tail(vals) is None)):
        return ("(" + string_join(reverse(acc), " && ") + ")")
    else:
        return xar_render_cmp_chain(op, tail(vals), cons(("(" + head(vals) + " " + op + " " + head(tail(vals)) + ")"), acc))

# Render 0-ary identity, unary negation/pass-through, or n-ary parenthesized infix chains for
# operator builtins.
def xar_render_infix_raw(hn, args, env, stbl, lang):
    op = xar_infix_op(hn, lang)
    n = xar_proper_list_len(args)
    if al_num_eq(n, 0):
        return xar_pjtr_m_str_case(hn, "+"("fx+")(xar_render_int_lit(0, lang)), "f64+"("0.0"), "*"("fx*")(xar_render_int_lit(1, lang)), "f64*"("1.0"), "and"(xar_lit_true(lang)), "or"(xar_lit_nil(lang)), else_((xar_sanitize_ident(hn, lang, xar_env_kw(env)) + "()")))
    elif al_num_eq(n, 1):
        a0 = xar_render_expr(head(args), env, stbl, lang)
        if al_truthy(xar_pjtr_m_str_in(hn, "-", "fx-", "f64-")):
            return ("(-" + xar_wrap_recv(a0) + ")")
        elif al_truthy(xar_pjtr_m_str_in(hn, "+", "fx+", "f64+", "*", "fx*", "f64*", "and", "or")):
            return a0
        else:
            return (xar_sanitize_ident(hn, lang, xar_env_kw(env)) + "(" + a0 + ")")
    elif (al_truthy(xar_str_eq2(hn, "fxshl", "fxshr")) and al_num_eq(n, 2)):
        a0 = xar_render_expr(head(args), env, stbl, lang)
        a1_ast = head(tail(args))
        a1 = xar_render_expr(a1_ast, env, stbl, lang)
        rhs = (
            a1
            if (numberp(a1_ast) and (a1_ast >= 0) and (a1_ast <= 63))
            else ("(" + a1 + " & " + xar_render_int_lit(63, lang) + ")")
        )
        return ("(" + a0 + " " + op + " " + rhs + ")")
    elif (al_truthy(xar_cmp_head_p(hn)) and (n >= 3) and (not al_equal(lang, "py"))):
        return xar_render_cmp_chain(op, xar_render_expr_list(args, env, stbl, lang, None), None)
    else:
        return ("(" + string_join(xar_render_expr_list(args, env, stbl, lang, None), (" " + op + " ")) + ")")

# Tail-recursively lower a value-position `(cond ...)` into O(N)-assembled host ternary/if-expressions.
# local
def xar_render_cond_expr_tail(clauses, env, stbl, lang, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> str:
    if (not pairp(clauses)):
        return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(xar_lit_nil(lang), sfxs)))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_cond_expr_tail(rem, env, stbl, lang, rev_pfxs, sfxs)
        else:
            test = head(cl)
            body = tail(cl)
            bexpr = (xar_render_expr(test, env, stbl, lang) if (body is None) else (xar_render_expr(head(body), env, stbl, lang) if (tail(body) is None) else xar_render_progn_expr(body, env, stbl, lang)))
            if ((al_eq(test, True) and (xar_env_rmap(env).get("t") is None)) or
                (pairp(test) and al_eq(head(test), sym("quote")) and al_eq(head(tail(test)), True))):
                return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(bexpr, sfxs)))
            else:
                tc = xar_render_cond(test, env, stbl, lang)
                pfx = xar_lang_case(
                    lang,
                    ("(" + bexpr + " if " + tc + " else "),
                    ("(" + tc + " ? " + bexpr + " : "),
                    ("(if " + tc + " { " + bexpr + " } else { ")
                )
                sfx = xar_lang_case(lang, ")", ")", " })")
                return xar_render_cond_expr_tail(rem, env, stbl, lang, cons(pfx, rev_pfxs), cons(sfx, sfxs))

# Lower a value-position `(cond ...)` into nested host ternary/if-expressions with Alien truthiness.
def xar_render_cond_expr_loop(clauses, env, stbl, lang):
    return xar_render_cond_expr_tail(clauses, env, stbl, lang, None, None)

# Lower a value-position `(progn ...)` into a Python tuple-slice `(...)[-1]`, JS IIFE, or Rust block
# expression.
def xar_render_progn_expr(exprs, env, stbl, lang):
    if (exprs is None):
        return xar_lit_nil(lang)
    elif (tail(exprs) is None):
        return xar_render_expr(head(exprs), env, stbl, lang)
    else:
        return xar_lang_case(
            lang,
            (
                lambda vals:
                    ("(" + string_join(vals, ", ") + ")[-1]")
            )(xar_render_expr_list(exprs, env, stbl, lang, None)),
            (
                lambda bstr:
                    ("(() => {\n" + bstr + "})()")
            )(xar_render_stmts(exprs, "ret", 1, env, stbl, lang, None)),
            (lambda bstr: ("{\n" + bstr + "}"))(xar_render_stmts(exprs, "ret", 1, env, stbl, lang, None))
        )

# Allocate unique Python lambda parameter names for `mv-let`/`bind` targets so duplicate binders stay
# valid Python.
def xar_py_bind_unique(syms, env, lang, acc):
    if (syms is None):
        return (reverse(acc), env)
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(syms))
        nm, env2 = xar_env_alloc_wild(sym_2, env, lang, True)
        return xar_py_bind_unique(tail(syms), env2, lang, cons(nm, acc))

# Evaluate `let` RHS expressions against the outer scope while allocating fresh Python lambda
# parameters for parallel binding.
def xar_py_let_expr_prep(bnds, outer_env, env, stbl, acc_ps, acc_as):
    if (bnds is None):
        return (reverse(acc_ps), reverse(acc_as), env)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_render_expr(rhs, outer_env, stbl, "py")
        sym_2, _ht, _ty = xar_split_let_lhs(lhs)
        nm, env2 = xar_env_alloc_wild(sym_2, env, "py", True)
        return xar_py_let_expr_prep(tail(bnds), outer_env, env2, stbl, cons(nm, acc_ps), cons(rstr, acc_as))

# Format an immediately invoked Python lambda inline when short, or across indented lines when long.
def xar_py_fmt_iife_lambda(ps_s: str, body_s: str, arg_s: str) -> str:
    inline = ("(lambda " + ps_s + ": " + body_s + ")(" + arg_s + ")")
    if ((al_len(inline) <= 96) and (string_find(inline, "\n", 0) < 0)):
        return inline
    else:
        return ("(\n    lambda " + ps_s + ":\n        " + xar_indent_cont(body_s, "        ") + "\n)(" + xar_indent_cont(arg_s, "    ") + ")")

# Tail-recursively peel nested single-form Python expression `(let ...)`/`(let* ...)` chains into O(N) IIFE frames.
# local
def xar_py_let_chain_body(body, env, stbl, frames) -> str:
    if (pairp(body) and
        (tail(body) is None) and
        pairp(head(body)) and
        symbolp(caar(body)) and
        pairp(cdar(body)) and
        (xar_env_rmap(env).get(str(caar(body))) is None)):
        e = head(body)
        hn = str(head(e))
        args = tail(e)
        bnds = head(args)
        ebody = ([None] if (tail(args) is None) else tail(args))
        if al_equal(hn, "let"):
            return xar_py_let_expr_tail(bnds, ebody, env, stbl, frames)
        elif al_equal(hn, "let*"):
            return xar_py_letstar_expr_tail(bnds, ebody, env, stbl, frames)
        else:
            return xar_py_iife_chain(frames, xar_render_progn_expr(body, env, stbl, "py"))
    else:
        return xar_py_iife_chain(frames, xar_render_progn_expr(body, env, stbl, "py"))

# Tail-recursively lower Python expression `(let ...)` onto accumulated IIFE frames.
# local
def xar_py_let_expr_tail(bnds, body, env, stbl, frames) -> str:
    if ((not al_truthy(xar_proper_list_p(bnds))) or (bnds is None)):
        return xar_py_let_chain_body(body, env, stbl, frames)
    else:
        ps, as_, env2 = xar_py_let_expr_prep(bnds, env, env, stbl, None, None)
        return xar_py_let_chain_body(body, env2, stbl, cons([string_join(ps, ", "), string_join(as_, ", ")], frames))

# Lower expression-position `(let ...)` in Python to an immediately invoked lambda preserving
# parallel binding semantics.
def xar_py_let_expr(bnds, body, env, stbl):
    return xar_py_let_expr_tail(bnds, body, env, stbl, None)

# Tail-recursively lower Python expression `(let* ...)` bindings onto accumulated IIFE frames.
# local
def xar_py_letstar_expr_tail(bnds, body, env, stbl, frames) -> str:
    if ((bnds is None) or (not pairp(bnds))):
        return xar_py_let_chain_body(body, env, stbl, frames)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_render_expr(rhs, env, stbl, "py")
        sym_2, _ht, _ty = xar_split_let_lhs(lhs)
        nm, env2 = xar_env_alloc_wild(sym_2, env, "py", True)
        return xar_py_letstar_expr_tail(tail(bnds), body, env2, stbl, cons([nm, rstr], frames))

# Lower expression-position `(let* ...)` in Python to nested immediately invoked lambdas preserving
# sequential scoping.
def xar_py_letstar_expr(bnds, body, env, stbl):
    return xar_py_letstar_expr_tail(bnds, body, env, stbl, None)

# Lower expression-position `(mv-let ...)`/`(bind ...)` in Python via direct call for 1-var or starred tuple unpacking for multi-var.
def xar_py_mvlet_expr(vars, prod, body, env, stbl):
    pstr = xar_render_expr(prod, env, stbl, "py")
    if ((vars is None) or (not al_truthy(xar_proper_list_p(vars)))):
        return ("(" + pstr + ", " + xar_render_progn_expr(body, env, stbl, "py") + ")[-1]")
    else:
        ps, env2 = xar_py_bind_unique(vars, env, "py", None)
        bstr = xar_render_progn_expr(body, env2, stbl, "py")
        if (tail(ps) is None):
            return xar_py_fmt_iife_lambda(head(ps), bstr, pstr)
        else:
            return xar_py_fmt_iife_lambda(string_join(ps, ", "), bstr, ("*(" + pstr + ")"))

# The default clause of `case` is keyed `else` or `t` (`otherwise` is an ordinary key in Alien).
def xar_case_default_p(kpat):
    return (al_eq(kpat, sym("else")) or al_eq(kpat, True))

# A clause key of nil is an empty key list: it never matches (Alien `case`). Reject improper key
# lists cleanly instead of crashing downstream iterators.
def xar_case_keys(kpat):
    if (kpat is None):
        return None
    elif pairp(kpat):
        if al_truthy(xar_proper_list_p(kpat)):
            return kpat
        else:
            raise RuntimeError("case clause key list must be a proper list")
    else:
        return [kpat]

# Build a Python `or`-chain comparing a `case` key temporary against all keys in a clause (or `False`
# for an empty key list).
def xar_py_case_key_cond(kvar, keys, env):
    if (not pairp(keys)):
        return "False"
    else:
        checks = xar_py_case_key_checks(kvar, keys, env, None)
        return string_join(checks, " or ")

# Build individual `kvar == <quoted-key>` equality checks for a Python expression-mode `case` clause.
def xar_py_case_key_checks(kvar, keys, env, acc):
    if (not pairp(keys)):
        return reverse(acc)
    else:
        kstr = xar_render_quote(head(keys), "py")
        return xar_py_case_key_checks(kvar, tail(keys), env, cons(("al_equal(" + kvar + ", " + kstr + ")"), acc))

# Tail-recursively lower expression-position `(case ...)` in Python into O(N)-assembled ternary chains.
# local
def xar_py_case_expr_tail(kvar, clauses, env, stbl, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> str:
    if (not pairp(clauses)):
        return bytes_concat(xar_chain_rev_append(rev_pfxs, cons("None", sfxs)))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_py_case_expr_tail(kvar, rem, env, stbl, rev_pfxs, sfxs)
        else:
            kpat = head(cl)
            body = tail(cl)
            bstr = xar_render_progn_expr(body, env, stbl, "py")
            if al_truthy(xar_case_default_p(kpat)):
                return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(bstr, sfxs)))
            else:
                keys = xar_case_keys(kpat)
                cond_s = xar_py_case_key_cond(kvar, keys, env)
                return xar_py_case_expr_tail(kvar, rem, env, stbl, cons(("(" + bstr + " if " + cond_s + " else "), rev_pfxs), cons(")", sfxs))

# Lower expression-position `(case ...)` in Python to nested ternary expressions respecting
# `else`/`t` defaults.
def xar_py_case_expr_loop(kvar, clauses, env, stbl):
    return xar_py_case_expr_tail(kvar, clauses, env, stbl, None, None)

# Format untyped lambda parameters with target-native variadic prefixes (`*xs` in Py, `...xs` in JS/TS).
def xar_fmt_untyped_params(ps, has_rest, lang, acc):
    if (ps is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(ps)
        is_last = al_bool((tail(ps) is None))
        entry = (("*" + nm) if (al_truthy(has_rest) and al_truthy(is_last) and al_equal(lang, "py")) else (("..." + nm) if (al_truthy(has_rest) and al_truthy(is_last) and al_truthy(xar_str_eq2(lang, "js", "ts"))) else nm))
        return xar_fmt_untyped_params(tail(ps), has_rest, lang, cons(entry, acc))

# Format TypeScript typed lambda parameters, defaulting untyped parameters to `any` and handling trailing `&rest`.
def xar_fmt_ts_lambda_params(pnames, ptypes, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        et = ("any" if (ty is None) else ty)
        is_rest = (al_bool((tail(pnames) is None)) if al_truthy(has_rest) else None)
        entry = (
            (
                lambda arr:
                    ("..." + nm + ": " + arr)
            )((
                    ("readonly (" + et + ")[]")
                    if (al_truthy(xar_str_contains_p(et, "=>")) or
                        al_truthy(xar_str_contains_p(et, " | ")) or
                        ((al_len(et) >= 9) and al_equal(al_sub(et, 0, 9), "readonly ")))
                    else ("readonly " + et + "[]")
                ))
            if al_truthy(is_rest)
            else (nm + ": " + et)
        )
        return xar_fmt_ts_lambda_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

# Format Rust closure parameters with optional `: Type` annotations, leaving untyped parameters inferred.
def xar_fmt_rust_lambda_params(pnames, ptypes, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        is_rest = (al_bool((tail(pnames) is None)) if al_truthy(has_rest) else None)
        entry = (nm if (ty is None) else ((nm + ": Vec<" + ty + ">") if al_truthy(is_rest) else (nm + ": " + ty)))
        return xar_fmt_rust_lambda_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

# Render an anonymous `(lambda ((x T) y) [-> RetType] body...)` as a Python lambda, JS/TS arrow function, or Rust closure.
def xar_render_lambda_expr(params, rest, env, stbl, lang):
    has_ret, raw_ret, body = xar_split_defun_body(rest)
    stbl_p = xar_stbl_rust_dyn(stbl, lang)
    ps, ptys, has_rest, env2 = xar_bind_typed_params_loop(params, env, stbl_p, lang, None, None)
    ret_ty_expr, _hrp, _rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_p, xar_eff_tpset(None, stbl_p), xar_env_to_mod_ctx(env))
    if al_truthy(has_ret)
    else (None, None, None)
)
    if al_equal(lang, "py"):
        pstr = xar_fmt_untyped_params(ps, has_rest, lang, None)
        bstr = xar_render_progn_expr(body, env2, stbl, lang)
        return ("(lambda " + pstr + ": " + bstr + ")")
    elif al_equal(lang, "js"):
        pstr = xar_fmt_untyped_params(ps, has_rest, lang, None)
        b1 = ([None] if (body is None) else body)
        bstr = xar_render_stmts(b1, "ret", 1, env2, stbl, lang, None)
        return ("((" + pstr + ") => {\n" + bstr + "})")
    elif al_equal(lang, "ts"):
        typed = (has_ret if al_truthy(has_ret) else xar_any_bounds_p(ptys))
        pstr = (
            xar_fmt_ts_lambda_params(ps, ptys, has_rest, None)
            if al_truthy(typed)
            else xar_fmt_untyped_params(ps, has_rest, lang, None)
        )
        rstr = (
            (": " + xar_render_type_in(ret_ty_expr, "ts", xar_env_kw(env), env2, stbl))
            if al_truthy(has_ret)
            else ""
        )
        b1 = ([None] if (body is None) else body)
        bstr = xar_render_stmts(b1, "ret", 1, env2, xar_t15_pjtr_lambda_tys(stbl, params, "ts"), lang, None)
        return ("((" + pstr + ")" + rstr + " => {\n" + bstr + "})")
    else:
        typed = (has_ret if al_truthy(has_ret) else xar_any_bounds_p(ptys))
        pstr = (
            xar_fmt_rust_lambda_params(ps, ptys, has_rest, None)
            if al_truthy(typed)
            else xar_fmt_untyped_params(ps, has_rest, lang, None)
        )
        rstr = (
            (" -> " + xar_render_type_in(ret_ty_expr, "rust", xar_env_kw(env), env2, stbl_p))
            if al_truthy(has_ret)
            else ""
        )
        stbl_b = xar_stbl_lambda_tys(stbl, params, "rust")
        b1 = ([None] if (body is None) else body)
        bstr = xar_render_stmts(b1, "ret", 1, env2, stbl_b, lang, None)
        return ("(|" + pstr + "|" + rstr + " {\n" + bstr + "})")

# Lower compound special forms (`let`, `let*`, `mv-let`, `case`, `match`, `recv-match`, `progn`,
# `cond`, `lambda`, `error`, `catch-return`) in expression position.
def xar_render_compound_expr(expr, env, stbl, lang):
    hd = head(expr)
    args = tail(expr)
    hn = str(hd)
    if (al_truthy(xar_pjtr_m_str_in(hn, "let", "par-let", "let*", "mv-let", "bind", "case", "match", "recv-match")) or
        al_truthy(xar_monadic_form_p(expr))):
        bad_arity = (
            (
                al_bool((not (pairp(args) and pairp(tail(args)))))
                if al_truthy(xar_str_eq2(hn, "mv-let", "bind"))
                else al_bool((not pairp(args)))
            )
            if (not al_truthy(xar_monadic_form_p(expr)))
            else None
        )
        if al_truthy(bad_arity):
            return xar_lit_nil(lang)
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            bstr = xar_render_stmts([expr], "ret", 1, env, stbl, lang, None)
            return ("(() => {\n" + bstr + "})()")
        elif al_equal(lang, "rust"):
            bstr = xar_render_stmts([expr], "ret", 1, env, stbl, lang, None)
            return ("{\n" + bstr + "}")
        elif al_truthy(xar_monadic_form_p(expr)):
            return xar_py_monadic_expr(expr, env, stbl)
        elif al_truthy(xar_str_eq2(hn, "let", "par-let")):
            return xar_py_let_expr(head(args), tail(args), env, stbl)
        elif al_equal(hn, "let*"):
            return xar_py_letstar_expr(head(args), tail(args), env, stbl)
        elif al_truthy(xar_str_eq2(hn, "mv-let", "bind")):
            return xar_py_mvlet_expr(head(args), head(tail(args)), tail(tail(args)), env, stbl)
        elif al_equal(hn, "case"):
            kv, env2 = xar_env_alloc(sym("__xar_k"), env, "py", True)
            kstr = xar_render_expr(head(args), env, stbl, "py")
            body_s = xar_py_case_expr_loop(kv, tail(args), env2, stbl)
            return ("(lambda " + kv + ": " + body_s + ")(" + kstr + ")")
        elif al_equal(hn, "match"):
            is_adt = xar_match_adt_in_p(tail(args), env, stbl)
            mv, env2 = xar_env_alloc(sym("__xar_m"), env, "py", True)
            mstr = xar_render_expr(head(args), env, stbl, "py")
            body_s = xar_py_match_expr_loop(mv, tail(args), env2, stbl, is_adt)
            return ("(lambda " + mv + ": " + body_s + ")(" + mstr + ")")
        else:
            return xar_py_recv_match_expr(args, env, stbl)
    elif al_truthy(xar_str_eq2(hn, "progn", "with-arena")):
        return xar_render_progn_expr(args, env, stbl, lang)
    elif al_equal(hn, "cond"):
        return xar_render_cond_expr_loop(args, env, stbl, lang)
    elif al_equal(hn, "lambda"):
        if pairp(args):
            return xar_render_lambda_expr(head(args), tail(args), env, stbl, lang)
        else:
            return xar_render_lambda_expr(None, None, env, stbl, lang)
    elif al_equal(hn, "error"):
        vals = xar_render_expr_list(args, env, stbl, lang, None)
        arg_s = ("\"error\"" if (vals is None) else string_join(vals, ", "))
        if al_equal(lang, "py"):
            return ("raise_err(" + arg_s + ")")
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            return ("(() => { throw new Error(" + arg_s + "); })()")
        else:
            return ("panic!(\"{}\", " + al_list_head_or(vals, "\"error\"") + ")")
    elif al_equal(hn, "catch-return"):
        if al_truthy(xar_str_eq2(lang, "js", "ts")):
            bstr = xar_render_stmts([expr], "ret", 1, env, stbl, lang, None)
            return ("(() => {\n" + bstr + "})()")
        else:
            bstr = xar_render_progn_expr(args, env, stbl, lang)
            if al_equal(lang, "py"):
                return ("catch_return(lambda: " + bstr + ")")
            else:
                return ("catch_return(|| " + bstr + ")")
    elif al_equal(hn, "return-val"):
        vstr = (xar_lit_nil(lang) if (args is None) else xar_render_expr(head(args), env, stbl, lang))
        return ("return_val(" + vstr + ")")
    else:
        return xar_lit_nil(lang)

# Group flat `(map k1 v1 k2 v2 ...)` arguments into Python `k: v`, JS `[k, v]`, or Rust `(k, v)` map
# literal entries.
def xar_render_map_pairs(vals: XarStrlist, lang: str, acc: XarStrlist) -> XarStrlist:
    if (vals is None):
        return reverse(acc)
    else:
        k = head(vals)
        v = al_list_head_or(tail(vals), xar_lit_nil(lang))
        rem = (tail(tail(vals)) if pairp(tail(vals)) else None)
        pair_s = xar_lang_case(lang, (k + ": " + v), ("[" + k + ", " + v + "]"), ("(" + k + ", " + v + ")"))
        return xar_render_map_pairs(rem, lang, cons(pair_s, acc))

# Render a `(map ...)` constructor as a Python dict, JS/TS `new Map(...)`, or Rust
# `HashMap::from(...)`.
def xar_render_map_expr(args, env, stbl, lang):
    if (args is None):
        return xar_lang_case(lang, "{}", "new Map()", "HashMap::new()")
    else:
        vals = xar_render_expr_list(args, env, stbl, lang, None)
        pairs = xar_render_map_pairs(vals, lang, None)
        u = xar_lang_unit(lang)
        return xar_lang_case(
            lang,
            xar_fmt_delim("{", "}", pairs, u, None, 96),
            xar_fmt_delim(
                ("new Map<any, any>([" if al_equal(lang, "ts") else "new Map(["),
                "])",
                pairs,
                u,
                None,
                96
            ),
            xar_fmt_delim("HashMap::from([", "])", pairs, u, None, 96)
        )

# Wrap recursive ADT constructor arguments in `Box::new(...)` for Rust enum variants that
# self-reference.
def xar_wrap_rust_box_args(vals, self_flags, acc):
    if (vals is None):
        return reverse(acc)
    else:
        v = head(vals)
        is_self = (head(self_flags) if pairp(self_flags) else None)
        nv = (("Box::new(" + v + ")") if al_truthy(is_self) else v)
        rem_flags = (tail(self_flags) if pairp(self_flags) else None)
        return xar_wrap_rust_box_args(tail(vals), rem_flags, cons(nv, acc))

# Identify core special forms whose heads must never be intercepted as shadowed local calls.
def xar_special_head_p(hn):
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "quasiquote") or
            (
                al_equal(hn, "__xa_vec_lit") or
                (
                    al_equal(hn, "if") or
                    (
                        al_equal(hn, "and") or
                        (
                            al_equal(hn, "or") or
                            (
                                al_equal(hn, "let") or
                                (
                                    al_equal(hn, "par-let") or
                                    (
                                        al_equal(hn, "let*") or
                                        (
                                            al_equal(hn, "cond") or
                                            (
                                                al_equal(hn, "case") or
                                                (
                                                    al_equal(hn, "match") or
                                                    (
                                                        al_equal(hn, "lambda") or
                                                        (
                                                            al_equal(hn, "progn") or
                                                            (
                                                                al_equal(hn, "setq") or
                                                                (
                                                                    al_equal(hn, "while") or
                                                                    (
                                                                        al_equal(hn, "with-arena") or
                                                                        (
                                                                            al_equal(hn, "mv-let") or
                                                                            (
                                                                                al_equal(hn, "bind") or
                                                                                (al_equal(hn, "recv-match") or (al_equal(hn, "future") or al_equal(hn, "->>")))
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

# Reject special forms and declarations as `->>` pipeline steps, matching the compiler's thread-last
# expansion rules.
def xar_thread_bad_head_p(hn):
    return (
        True
        if al_equal(hn, "quote")
        else (
            True
            if al_equal(hn, "__xa_vec_lit")
            else (
                True
                if al_equal(hn, "if")
                else (
                    True
                    if al_equal(hn, "cond")
                    else (
                        True
                        if al_equal(hn, "case")
                        else (
                            True
                            if al_equal(hn, "match")
                            else (
                                True
                                if al_equal(hn, "recv-match")
                                else (
                                    True
                                    if al_equal(hn, "let")
                                    else (
                                        True
                                        if al_equal(hn, "let*")
                                        else (
                                            True
                                            if al_equal(hn, "par-let")
                                            else (
                                                True
                                                if al_equal(hn, "mv-let")
                                                else (
                                                    True
                                                    if al_equal(hn, "bind")
                                                    else (
                                                        True
                                                        if al_equal(hn, "lambda")
                                                        else (
                                                            True
                                                            if al_equal(hn, "progn")
                                                            else (
                                                                True
                                                                if al_equal(hn, "and")
                                                                else (
                                                                    True
                                                                    if al_equal(hn, "or")
                                                                    else (
                                                                        True
                                                                        if al_equal(hn, "def")
                                                                        else (
                                                                            True
                                                                            if al_equal(hn, "defun")
                                                                            else (
                                                                                True
                                                                                if al_equal(hn, "def-")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(hn, "defun-local")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(hn, "struct")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(hn, "defstruct")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(hn, "data")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(hn, "newtype")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(hn, "module")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(hn, "import")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(hn, "export")
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if al_equal(hn, "setq")
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if al_equal(hn, "defvar")
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if al_equal(hn, "while")
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if al_equal(hn, "with-arena")
                                                                                                                                else (
                                                                                                                                    True
                                                                                                                                    if al_equal(hn, "catch-return")
                                                                                                                                    else (
                                                                                                                                        True
                                                                                                                                        if al_equal(hn, "return-val")
                                                                                                                                        else (
                                                                                                                                            True
                                                                                                                                            if al_equal(hn, "values")
                                                                                                                                            else (
                                                                                                                                                True
                                                                                                                                                if al_equal(hn, "future")
                                                                                                                                                else (
                                                                                                                                                    True
                                                                                                                                                    if al_equal(hn, "map")
                                                                                                                                                    else (
                                                                                                                                                        True
                                                                                                                                                        if al_equal(hn, "->>")
                                                                                                                                                        else (
                                                                                                                                                            True
                                                                                                                                                            if al_equal(hn, "quasiquote")
                                                                                                                                                            else (
                                                                                                                                                                True
                                                                                                                                                                if al_equal(hn, "unquote")
                                                                                                                                                                else (
                                                                                                                                                                    True
                                                                                                                                                                    if al_equal(hn, "unquote-splicing")
                                                                                                                                                                    else (
                                                                                                                                                                        True
                                                                                                                                                                        if al_equal(hn, "defmacro")
                                                                                                                                                                        else (True if al_equal(hn, "pack-dyn") else xar_t18_binding_p(string_to_symbol(hn)))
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

# Validate that a `->>` step is a callable symbol or proper call list whose head is not a disallowed
# special form.
def xar_thread_step_ok_p(st):
    if symbolp(st):
        return (
            al_bool((not (st is None))) and
            (
                al_bool((not al_eq(st, True))) and
                al_bool((not al_truthy(xar_thread_bad_head_p(string_downcase(str(st))))))
            )
        )
    elif (pairp(st) and al_truthy(xar_proper_list_p(st))):
        shd = head(st)
        return (
            pairp(shd) or
            (
                symbolp(shd) and
                (
                    al_bool((not (shd is None))) and
                    (
                        al_bool((not al_eq(shd, True))) and
                        al_bool((not al_truthy(xar_thread_bad_head_p(string_downcase(str(shd))))))
                    )
                )
            )
        )
    else:
        return None

# Collect all symbols occurring in a `->>` form so synthetic `__th_N` temporaries never capture user
# variables.
def xar_thread_used_loop(stk, used):
    if (stk is None):
        return used
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            return xar_thread_used_loop(rem, map_put(used, string_downcase(str(e)), True))
        elif pairp(e):
            return xar_thread_used_loop(cons(head(e), cons(tail(e), rem)), used)
        else:
            return xar_thread_used_loop(rem, used)

# Generate a hygienic `__th_N` temporary symbol unused by both the `->>` AST and the current scope
# rename map.
def xar_thread_fresh(n, used, env):
    nm = ("__th_" + str(n))
    if ((nm in used) or ((not (env is None)) and (not (xar_env_rmap(env).get(nm) is None)))):
        return xar_thread_fresh(al_wrap((n + 1)), used, env)
    else:
        return (string_to_symbol(nm), al_wrap((n + 1)), map_put(used, nm, True))

# Append the threaded temporary as the last argument of one `->>` step, raising on invalid step
# syntax.
def xar_thread_apply_step(st, tsym):
    if (not al_truthy(xar_thread_step_ok_p(st))):
        raise RuntimeError(("Invalid ->> step: " + format_sexp(st)))
    elif symbolp(st):
        return [st, tsym]
    else:
        return append(st, [tsym])

# Desugar `->>` steps into a sequential `let*` chain of hygienic `__th_N` bindings matching the
# compiler.
def xar_desugar_thread_steps(steps, prev, n, used, env, acc):
    applied = xar_thread_apply_step(head(steps), prev)
    if (tail(steps) is None):
        return [sym("let*"), reverse(acc), applied]
    else:
        nsym, n1, u1 = xar_thread_fresh(n, used, env)
        return xar_desugar_thread_steps(tail(steps), nsym, n1, u1, env, cons([nsym, applied], acc))

# Expand a thread-last `(->> init step ...)` pipeline into an equivalent `let*` form before
# rendering.
def xar_desugar_thread(args, env):
    if ((args is None) or (not al_truthy(xar_proper_list_p(args)))):
        raise RuntimeError("Syntax error: ->> requires at least 1 argument")
    elif (tail(args) is None):
        return head(args)
    else:
        used = xar_thread_used_loop([args], {})
        tsym, n1, u1 = xar_thread_fresh(1, used, env)
        return xar_desugar_thread_steps(tail(args), tsym, n1, u1, env, [[tsym, head(args)]])

# Wrap non-float-literal rendered operands in `float(...)` so Python `f64/` always takes the
# IEEE-754 float division path inside `al_div` even on integer operands.
def xar_py_float_vals(args, vals, acc):
    if ((args is None) or (vals is None)):
        return reverse(acc)
    else:
        a = head(args)
        v = head(vals)
        return xar_py_float_vals(tail(args), tail(vals), cons((v if f64p(a) else ("float(" + v + ")")), acc))

# Render `fn(arg1, arg2, ...)` from an Alien argument list.
# local
def xar_pjtr_m_call_list(fn: str, args, env, stbl, lang) -> str:
    return (fn + "(" + string_join(xar_render_expr_list(args, env, stbl, lang, None), ", ") + ")")

# Render typed arrays, indexing, maps and scalar conversions for the shared targets.
# local
def xar_render_primitive_call(expr, hd, hn: str, args, n: int, env, stbl, lang: str) -> str:
    if (al_truthy(xar_pjtr_m_str_in(hn, "vec-ref", "at", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref")) and
        al_num_eq(n, 2)):
        v0 = xar_render_expr(head(args), env, stbl, lang)
        i = xar_render_expr(head(tail(args)), env, stbl, lang)
        lit_ok = (
            (xar_str_eq2(lang, "py", "rust") if (head(tail(args)) >= 0) else None)
            if numberp(head(tail(args)))
            else None
        )
        if al_equal(hn, "at"):
            return ("al_at(" + v0 + ", " + i + ")")
        elif al_truthy(lit_ok):
            return (xar_wrap_recv(v0) + "[" + i + "]")
        else:
            return ("al_vec_ref(" + v0 + ", " + i + ")")
    elif (al_truthy(xar_pjtr_m_str_in(hn, "vec-make", "i64-vec-make", "f64-vec-make", "f32-vec-make", "i32-vec-make", "u8-vec-make")) and
        al_num_eq(n, 2)):
        cnt = xar_render_expr(head(args), env, stbl, lang)
        fill = xar_render_expr(head(tail(args)), env, stbl, lang)
        js_ctor = xar_pjtr_m_str_case(hn, "f64-vec-make"("Float64Array"), "f32-vec-make"("Float32Array"), "i32-vec-make"("Int32Array"), "u8-vec-make"("Uint8Array"), else_(None))
        return xar_lang_case(
            lang,
            ("([" + (("float(" + fill + ")") if al_equal(hn, "f64-vec-make") else fill) + "] * " + xar_wrap_recv(cnt) + ")"),
            (
                ("new Array(al_idx(" + cnt + ")).fill(" + fill + ")")
                if (js_ctor is None)
                else ("new " + js_ctor + "(al_idx(" + cnt + ")).fill(" + (
                    ("Number(" + fill + ")")
                    if al_truthy(xar_pjtr_m_str_in(hn, "u8-vec-make", "i32-vec-make", "f64-vec-make"))
                    else fill
                ) + ")")
            ),
            ("vec![" + (("(" + fill + ") as f64") if al_equal(hn, "f64-vec-make") else fill) + "; (" + cnt + ") as usize]")
        )
    elif (al_truthy(xar_pjtr_m_str_in(hn, "i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list")) and
        al_num_eq(n, 1)):
        xs = xar_render_expr(head(args), env, stbl, lang)
        js_ctor = xar_pjtr_m_str_case(hn, "f64-vec-from-list"("Float64Array"), "f32-vec-from-list"("Float32Array"), "i32-vec-from-list"("Int32Array"), "u8-vec-from-list"("Uint8Array"), else_(None))
        return xar_lang_case(
            lang,
            (
                ("[float(_x) for _x in " + xs + "]")
                if al_equal(hn, "f64-vec-from-list")
                else ("list(" + xs + ")")
            ),
            (("[..." + xs + "]") if (js_ctor is None) else ((js_ctor + ".from(" + xs + ", Number)") if al_truthy(xar_pjtr_m_str_in(hn, "f64-vec-from-list", "u8-vec-from-list", "i32-vec-from-list")) else ("new " + js_ctor + "(" + xs + ")"))),
            (xar_wrap_recv(xs) + ".clone()")
        )
    elif (al_truthy(xar_pjtr_m_str_in(hn, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum")) and
        al_num_eq(n, 1)):
        v = xar_render_expr(head(args), env, stbl, lang)
        return xar_lang_case(
            lang,
            ("sum(" + v + ")"),
            ((xar_wrap_recv(v) + ".reduce((a, b) => a + b, 0n)") if al_equal(hn, "i64-vec-sum") else ((xar_wrap_recv(v) + ".reduce((a, b) => a + BigInt(b), 0n)") if al_truthy(xar_str_eq2(hn, "i32-vec-sum", "u8-vec-sum")) else (xar_wrap_recv(v) + ".reduce((a, b) => a + b, 0)"))),
            ((xar_wrap_recv(v) + ".iter().copied().sum::<i64>()") if al_equal(hn, "i64-vec-sum") else ((xar_wrap_recv(v) + ".iter().copied().sum::<f64>()") if al_equal(hn, "f64-vec-sum") else ((xar_wrap_recv(v) + ".iter().copied().sum::<f32>()") if al_equal(hn, "f32-vec-sum") else (xar_wrap_recv(v) + ".iter().map(|&x| x as i64).sum::<i64>()"))))
        )
    elif (al_truthy(xar_str_eq2(hn, "map-get", "get")) and al_num_eq(n, 2)):
        return xar_t15_pjtr_render_get(args, env, stbl, lang)
    elif (al_truthy(xar_str_eq2(hn, "map-get-or", "get-or")) and al_num_eq(n, 3)):
        return xar_pjtr_m_call_list("al_map_get_or", args, env, stbl, lang)
    elif (al_equal(hn, "map-fold") and al_num_eq(n, 3)):
        return xar_pjtr_m_call_list("al_map_fold", args, env, stbl, lang)
    elif (al_truthy(xar_str_eq2(hn, "vec-get-or", "pvec-get-or")) and al_num_eq(n, 3)):
        return xar_pjtr_m_call_list("al_vec_get_or", args, env, stbl, lang)
    elif (al_equal(hn, "list-head-or") and al_num_eq(n, 2)):
        return xar_pjtr_m_call_list("al_list_head_or", args, env, stbl, lang)
    elif (al_truthy(xar_str_eq2(hn, "map-put", "put")) and al_num_eq(n, 3)):
        return xar_pjtr_m_call_list(xar_env_lookup_str("map-put", env, lang), args, env, stbl, lang)
    elif (al_truthy(xar_str_eq2(hn, "map-del", "del")) and al_num_eq(n, 2)):
        return xar_pjtr_m_call_list(xar_env_lookup_str("map-del", env, lang), args, env, stbl, lang)
    elif (al_truthy(xar_pjtr_m_str_in(hn, "slice", "substring", "sub")) and al_num_eq(n, 3)):
        s = xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang))
        i = xar_render_expr(head(tail(args)), env, stbl, lang)
        j = xar_render_expr(head(tail(tail(args))), env, stbl, lang)
        if al_equal(lang, "rust"):
            return ("(&" + s + "[" + i + ".." + j + "] /* approximate: byte-string sub, panics off a UTF-8 boundary */)")
        else:
            return ("al_sub(" + s + ", " + i + ", " + j + ")")
    elif (al_truthy(xar_str_eq2(hn, "char-code-at", "byte")) and al_num_eq(n, 2)):
        return ("al_at(" + xar_render_expr(head(args), env, stbl, lang) + ", " + xar_render_expr(head(tail(args)), env, stbl, lang) + ")")
    elif (al_truthy(xar_pjtr_m_str_in(hn, "string-length", "vec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len")) and
        al_num_eq(n, 1)):
        x = xar_render_expr(head(args), env, stbl, lang)
        if al_equal(lang, "rust"):
            return (xar_wrap_recv(x) + ".len()")
        else:
            return ("al_len(" + x + ")")
    elif al_truthy(xar_str_eq2(hn, "string-append", "cat")):
        vals = xar_render_expr_list(args, env, stbl, lang, None)
        if al_equal(lang, "rust"):
            return ("concat(" + string_join(vals, ", ") + ")")
        elif (vals is None):
            return "\"\""
        elif (tail(vals) is None):
            return head(vals)
        else:
            return ("(" + string_join(vals, " + ") + ")")
    elif (al_equal(hn, "str") and al_num_eq(n, 1)):
        x = xar_render_expr(head(args), env, stbl, lang)
        return xar_lang_case(lang, ("str(" + x + ")"), ("al_str(" + x + ")"), (xar_wrap_recv(x) + ".to_string()"))
    elif (al_truthy(xar_str_eq2(hn, "string-to-symbol", "sym")) and al_num_eq(n, 1)):
        return (xar_env_lookup_str("string-to-symbol", env, lang) + "(" + xar_render_expr(head(args), env, stbl, lang) + ")")
    elif (al_equal(hn, "int") and al_num_eq(n, 1)):
        x = xar_render_expr(head(args), env, stbl, lang)
        if al_equal(lang, "rust"):
            return ("(" + xar_wrap_recv(x) + " as i64)")
        else:
            return ("al_int(" + x + ")")
    else:
        return xar_render_compound_call(expr, hd, hn, args, n, env, stbl, lang)

# Render compound and constructor calls before falling back to the scoped function.
# local
def xar_render_compound_call(expr, hd, hn: str, args, n: int, env, stbl, lang: str) -> str:
    if (al_truthy(xar_str_eq2(hn, "car", "cdr")) and al_num_eq(n, 1)):
        return xar_t15_pjtr_render_carcdr(hn, head(args), env, stbl, lang)
    elif (al_equal(hn, "cadr") and al_num_eq(n, 1)):
        return ("head(tail(" + xar_render_expr(head(args), env, stbl, lang) + "))")
    elif (al_equal(hn, "cddr") and al_num_eq(n, 1)):
        return ("tail(tail(" + xar_render_expr(head(args), env, stbl, lang) + "))")
    elif (al_equal(hn, "list") and al_num_eq(n, 0)):
        return xar_lit_nil(lang)
    elif al_truthy(xar_str_eq2(hn, "list", "vec")):
        return xar_fmt_delim(
            ("vec![" if al_equal(lang, "rust") else "["),
            "]",
            xar_render_expr_list(args, env, stbl, lang, None),
            xar_lang_unit(lang),
            None,
            100
        )
    elif (al_equal(hn, "make-map") and al_num_eq(n, 0)):
        return xar_lang_case(lang, "{}", "new Map()", "Map::new()")
    elif al_equal(hn, "map"):
        return xar_render_map_expr(args, env, stbl, lang)
    elif (al_equal(hn, "funcall") and (n >= 1)):
        f = xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang))
        vals0 = xar_render_expr_list(tail(args), env, stbl, lang, None)
        rest_vals = (
            xar_rust_pack_args(vals0, xar_lamvar_call_k(head(args), stbl))
            if al_equal(lang, "rust")
            else vals0
        )
        return (f + "(" + string_join(rest_vals, ", ") + ")")
    elif (al_equal(hn, "apply") and al_num_eq(n, 2)):
        f = xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang))
        a = xar_render_expr(head(tail(args)), env, stbl, lang)
        return xar_lang_case(
            lang,
            (f + "(*" + xar_wrap_recv(a) + ")"),
            (f + "(..." + xar_wrap_recv(a) + ")"),
            ("apply(" + f + ", " + a + ")")
        )
    elif al_equal(hn, "values"):
        vals = xar_render_expr_list(args, env, stbl, lang, None)
        if al_num_eq(xar_proper_list_len(vals), 1):
            return head(vals)
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            return ("[" + string_join(vals, ", ") + "]")
        else:
            return ("(" + string_join(vals, ", ") + ")")
    elif (al_truthy(xar_pjtr_m_str_in(hn, "let", "par-let", "let*", "mv-let", "bind", "progn", "with-arena", "cond", "case", "match", "recv-match", "lambda", "error", "catch-return", "return-val")) or
        al_truthy(xar_monadic_form_p(expr))):
        return xar_render_compound_expr(expr, env, stbl, lang)
    elif al_truthy(xar_pjtr_m_str_in(hn, "mmap-file", "f64-vec-axpy", "f64-vec-set", "f32-vec-set", "f32-vec-dot", "f32-vec-add", "f32-vec-scale", "i32-vec-set", "i32-vec-add", "i32-vec-dot", "u8-vec-set", "u8-vec-find", "xa-jit-sandbox-stats", "xa-jit-sandbox-isolated", "unix-listen", "unix-accept", "unix-connect", "unix-read-line", "unix-write", "unix-close")):
        return xar_pjtr_m_call_list(xar_env_lookup_str(hn, env, lang), args, env, stbl, lang)
    elif al_truthy(xar_t21a_call_p(hn, env, stbl)):
        return xar_t21a_pjtr_call(hn, args, env, stbl, lang)
    elif al_truthy(xar_adt_ctor_head_p(hn, env, stbl)):
        adt_key, base_key, vmem, tmod = xar_resolve_adt_var(hn, env, stbl)
        kw = xar_env_kw(env)
        vname = xar_lookup_pascal_in(hn, env, stbl, kw, lang)
        enum_raw = stbl.get(adt_key)
        enum_key = (enum_raw if (tmod is None) else (tmod + "/" + enum_raw))
        ctor = (
            (xar_lookup_pascal_in(enum_key, env, stbl, kw, lang) + "::" + vname)
            if al_equal(lang, "rust")
            else vname
        )
        vals0 = xar_render_expr_list(args, env, stbl, lang, None)
        vals = (
            xar_wrap_rust_box_args(vals0, stbl.get(("__adt_self_" + base_key)), None)
            if al_equal(lang, "rust")
            else vals0
        )
        if (al_equal(lang, "rust") and (vals is None)):
            return ctor
        else:
            return xar_fmt_delim((ctor + "("), ")", vals, xar_lang_unit(lang), None, 100)
    else:
        raw_hd = str(hd)
        btv = (xar_rust_call_bound_tv_in(raw_hd, args, env, stbl) if al_equal(lang, "rust") else None)
        fn = (
            (btv + "::" + xar_sanitize_ident(xar_key_base(raw_hd), "rust", xar_env_kw(env)))
            if (not (btv is None))
            else xar_env_lookup_in_opt(raw_hd, env, stbl, lang, None)
        )
        vals0 = xar_render_expr_list(args, env, stbl, lang, None)
        vals1 = (
            (
                lambda vp:
                    (
                        lambda bslots:
                            (vp if (bslots is None) else xar_t21_rust_bor_call_args(args, vp, bslots, stbl, None))
                    )(xar_t21_rust_bor_slots(raw_hd, env, stbl))
            )(xar_rust_pack_args(vals0, xar_varfn_call_k(raw_hd, env, stbl, lang)))
            if al_equal(lang, "rust")
            else vals0
        )
        vals = (xar_t18b_rust_bound_args(
            raw_hd,
            xar_rust_clone_bound_args_typed(args, vals1, stbl, None),
            env,
            stbl
        ) if (not (btv is None)) else (xar_rust_coerce_trait_str_args(args, vals1, stbl, None) if (al_equal(lang, "rust") and
            (not (stbl is None)) and
            (xar_env_rmap(env).get(raw_hd) is None) and
            ((("__has_traits" in stbl) and
                    al_truthy((
                        lambda tl, mlow:
                            (xar_trait_owns_method_p(tl, mlow, stbl) if (not (tl is None)) else None)
                    )(*(xar_method_trait_in(raw_hd, env, stbl))))) or
                al_truthy(xar_t15_pjtr_rust_where_fn_p(raw_hd, env, stbl)))) else vals1))
        return xar_fmt_delim((fn + "("), ")", vals, xar_lang_unit(lang), None, 100)

# Resolve local call shadowing, syntax and operators before dispatching other shared-backend calls.
def xar_render_builtin_expr(expr, env, stbl, lang):
    hd = head(expr)
    args = tail(expr)
    hn = str(hd)
    n = xar_proper_list_len(args)
    if al_equal(hn, "__xar_t15_call"):
        return xar_t15_pjtr_call(args, env, stbl, lang)
    elif (al_equal(lang, "rust") and al_equal(hn, "__xar_t15_clone")):
        return (xar_render_expr(head(args), env, stbl, lang) + ".clone()")
    elif al_equal(hn, "__xar_t15_generic"):
        return xar_t15_pjtr_generic(args, env, stbl, lang)
    elif al_equal(hn, "__xar_t18b_dyn_pack"):
        return xar_t18b_pjtr_dyn_pack(args, env, stbl, lang)
    elif al_equal(hn, "__xar_t18b_dyn_call"):
        return xar_t18b_pjtr_dyn_call(args, env, stbl, lang)
    elif al_equal(hn, "__xar_t21_vecop"):
        return xar_t21_render_pjtr(args, env, stbl, lang)
    elif ((not al_truthy(xar_special_head_p(hn))) and (not (xar_env_rmap(env).get(hn) is None))):
        vals0 = xar_render_expr_list(args, env, stbl, lang, None)
        vals1 = (
            (
                lambda vp:
                    (
                        lambda bslots:
                            (vp if (bslots is None) else xar_t21_rust_bor_call_args(args, vp, bslots, stbl, None))
                    )(xar_t21_rust_bor_slots(hn, env, stbl))
            )(xar_rust_pack_args(vals0, xar_varfn_call_k(hn, env, stbl, lang)))
            if al_equal(lang, "rust")
            else vals0
        )
        vals = (
            xar_rust_coerce_trait_str_args(args, vals1, stbl, None)
            if (al_equal(lang, "rust") and al_truthy(xar_t15_pjtr_rust_where_fn_p(hn, env, stbl)))
            else vals1
        )
        fn = xar_env_lookup_in_opt(hn, env, stbl, lang, None)
        return (fn + "(" + string_join(vals, ", ") + ")")
    elif al_truthy(xar_fpx_builtin_p(hn)):
        return xar_pjtr_m_call_list(xar_fpx_helper(hn, n, lang), args, env, stbl, lang)
    elif al_equal(hn, "quote"):
        if pairp(args):
            return xar_render_quote(head(args), lang)
        else:
            return xar_lit_nil(lang)
    elif al_equal(hn, "quasiquote"):
        if pairp(args):
            return xar_render_qq(head(args), env, stbl, lang, 1)
        else:
            return xar_lit_nil(lang)
    elif (al_equal(hn, "unquote") and al_num_eq(n, 1)):
        return ("unquote(" + xar_render_expr(head(args), env, stbl, lang) + ")")
    elif (al_equal(hn, "unquote-splicing") and al_num_eq(n, 1)):
        return ("unquote_splicing(" + xar_render_expr(head(args), env, stbl, lang) + ")")
    elif al_equal(hn, "->>"):
        return xar_render_expr(xar_desugar_thread(args, env), env, stbl, lang)
    elif al_equal(hn, "__xa_vec_lit"):
        cnt, inner = xar_peel_singleton_vec(expr, 0)
        if (cnt >= 2):
            return xar_repeat_wrap(
                ("vec![" if al_equal(lang, "rust") else "["),
                "]",
                cnt,
                xar_render_expr(inner, env, stbl, lang)
            )
        else:
            inner_s = string_join(xar_render_expr_list(args, env, stbl, lang, None), ", ")
            if al_equal(lang, "rust"):
                return ("vec![" + inner_s + "]")
            else:
                return ("[" + inner_s + "]")
    elif (al_equal(hn, "cons") and al_num_eq(n, 2) and (xar_env_rmap(env).get("cons") is None)):
        cnt, hs, tail_2 = xar_peel_cons_chain(expr, env, None, 0)
        if (cnt >= 16):
            return xar_wrap_cons_chain(
                "cons(",
                ", ",
                ")",
                xar_render_expr_list(hs, env, stbl, lang, None),
                xar_render_expr(tail_2, env, stbl, lang)
            )
        else:
            return xar_render_primitive_call(expr, hd, hn, args, n, env, stbl, lang)
    elif al_truthy(xar_str_eq2(hn, "and", "or")):
        return xar_render_andor(hn, args, env, stbl, lang)
    elif (al_equal(hn, "eq") and al_num_eq(n, 2)):
        return xar_pjtr_m_call_list("al_eq", args, env, stbl, lang)
    elif (al_equal(hn, "equal") and
        al_num_eq(n, 2) and
        (al_equal(lang, "py") or al_truthy(xar_str_eq2(lang, "js", "ts")))):
        return xar_pjtr_m_call_list("al_equal", args, env, stbl, lang)
    elif (al_equal(hn, "f64/") and al_equal(lang, "py") and (n >= 2)):
        vals = xar_py_float_vals(args, xar_render_expr_list(args, env, stbl, lang, None), None)
        return xar_render_helper_fold("al_div", tail(vals), head(vals))
    elif (al_equal(hn, "/") and (n >= 2)):
        vals = xar_render_expr_list(args, env, stbl, lang, None)
        return xar_render_helper_fold("al_div", tail(vals), head(vals))
    elif (al_equal(hn, "fx/") and (n >= 2) and (not al_equal(lang, "py"))):
        vals = xar_render_expr_list(args, env, stbl, lang, None)
        return xar_fx_wrap(xar_render_helper_fold("al_div", tail(vals), head(vals)))
    elif (al_truthy(xar_str_eq2(hn, "mod", "fxmod")) and (n >= 2) and (not al_equal(lang, "py"))):
        vals = xar_render_expr_list(args, env, stbl, lang, None)
        return xar_render_helper_fold("al_mod", tail(vals), head(vals))
    elif al_truthy(xar_raw_bool_call_p(hn, n)):
        return xar_wrap_al_bool(xar_render_raw_bool_call(hn, args, n, env, stbl, lang), lang)
    elif al_truthy(xar_infix_op(hn, lang)):
        return xar_render_infix(hn, args, env, stbl, lang)
    elif (al_equal(hn, "if") and (n >= 2)):
        return xar_render_if_expr_chain(args, env, stbl, lang, None)
    else:
        return xar_render_primitive_call(expr, hd, hn, args, n, env, stbl, lang)

# Tail-recursively peel an expression-position `if`-`else` chain into O(N)-assembled conditional frames.
# local
def xar_render_if_expr_chain(args, env, stbl, lang, frames) -> str:
    fc = xar_render_cond(head(args), env, stbl, lang)
    thn = xar_render_expr(head(tail(args)), env, stbl, lang)
    has_els = pairp(tail(tail(args)))
    els_e = (head(tail(tail(args))) if al_truthy(has_els) else None)
    frames1 = cons([sym("or-cond"), fc, thn], frames)
    if (al_truthy(has_els) and
        pairp(els_e) and
        symbolp(head(els_e)) and
        al_equal(str(head(els_e)), "if") and
        (xar_env_rmap(env).get("if") is None) and
        (xar_proper_list_len(tail(els_e)) >= 2)):
        return xar_render_if_expr_chain(tail(els_e), env, stbl, lang, frames1)
    else:
        return xar_andor_chain(
            frames1,
            (xar_render_expr(els_e, env, stbl, lang) if al_truthy(has_els) else xar_lit_nil(lang)),
            lang
        )

# Resolve a call head to the fixed leading parameter count of a variadic `&rest` function in scope
# (qualified, module-local, unqualified import, or top level), or -1 when the callee is not variadic.
def xar_varfn_fixed_k(hn, env, stbl):
    if ((stbl is None) or (not stringp(hn))):
        return -1
    else:
        n = al_len(hn)
        sl = (
            -1
            if (al_equal(hn, "/") or al_equal(hn, "fx/") or al_equal(hn, "f64/"))
            else xar_last_slash_loop(hn, 0, n, -1)
        )
        if ((sl > 0) and (al_wrap((sl + 1)) < n)):
            pfx = string_downcase(al_sub(hn, 0, sl))
            meml = string_downcase(al_sub(hn, al_wrap((sl + 1)), n))
            al = (None if (env is None) else xar_env_aliases(env))
            tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
            hit = stbl.get(("__varfn_" + tm + "/" + meml))
            if (hit is None):
                return -1
            else:
                return hit
        else:
            low = string_downcase(hn)
            cm = (None if (env is None) else xar_env_curmod(env))
            hit_cm = (None if (cm is None) else stbl.get(("__varfn_" + cm + "/" + low)))
            if (not (hit_cm is None)):
                return hit_cm
            else:
                uq = (None if (env is None) else xar_env_unqual(env))
                tm = (None if (uq is None) else uq.get(low))
                hit_uq = (None if (tm is None) else stbl.get(("__varfn_" + tm + "/" + low)))
                hit = (stbl.get(("__varfn_" + low)) if (hit_uq is None) else hit_uq)
                if (hit is None):
                    return -1
                else:
                    return hit

# Split rendered Rust call arguments into `k` fixed leading arguments plus one `vec![...]` tail, so a
# call to a variadic `&rest` function matches the `xs: Vec<T>` parameter Rust renders for it.
def xar_rust_pack_args_loop(vals, k, acc):
    if (k <= 0):
        return reverse(cons(("vec![" + string_join(vals, ", ") + "]"), acc))
    else:
        return xar_rust_pack_args_loop(tail(vals), al_wrap((k - 1)), cons(head(vals), acc))

# Pack a Rust call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
# calls that supply fewer arguments than the callee's fixed parameters.
def xar_rust_pack_args(vals, k):
    if ((k < 0) or (xar_proper_list_len(vals) < k)):
        return vals
    else:
        return xar_rust_pack_args_loop(vals, k, None)

# Fixed parameter count of a variadic callee for a Rust call site, or -1 when the target is not a
# variadic function or when a lexical binding shadows it (a shadowing binder renders under a
# deduplicated name, so an unchanged spelling proves the call still reaches the global function).
def xar_varfn_call_k(hn, env, stbl, lang):
    k = xar_varfn_fixed_k(hn, env, stbl)
    if ((k < 0) or
        ((not (env is None)) and
            al_truthy((
                lambda u:
                    (al_bool((not (u is None))) and al_bool((("__xar_loc_" + hn) in u)))
            )(xar_env_used(env))))):
        return -1
    else:
        return k

# Resolve a bare variant symbol against the enclosing module, unqualified imports, and top-level ADT
# entries, returning nil keys when the symbol names no variant.
def xar_resolve_adt_var_bare(raw, env, stbl):
    low = string_downcase(raw)
    cm = (None if (env is None) else xar_env_curmod(env))
    if ((not (cm is None)) and (("__adt_" + cm + "/" + low) in stbl)):
        bk = (cm + "/" + low)
        return (("__adt_" + bk), bk, raw, cm)
    else:
        uq = (None if (env is None) else xar_env_unqual(env))
        tm = (None if (uq is None) else uq.get(low))
        if ((not (tm is None)) and (("__adt_" + tm + "/" + low) in stbl)):
            bk = (tm + "/" + low)
            return (("__adt_" + bk), bk, raw, tm)
        else:
            ak = ("__adt_" + low)
            if (ak in stbl):
                return (ak, low, raw, None)
            else:
                return (None, None, raw, None)

# Decide whether a slash-bearing variant symbol is a real `module/variant` reference, so a top-level
# variant whose own name contains a slash (`|V/a|`) is never split at that slash.
def xar_adt_var_qual_p(raw, tm, meml, stbl):
    if al_truthy(xar_mod_has_type_p(tm, meml, stbl)):
        return True
    else:
        return al_bool((not al_truthy(xar_top_type_p(raw, stbl))))

# Resolve a variant constructor symbol across qualified, module-local, imported, and top-level ADT
# entries in the symbol table.
def xar_resolve_adt_var(raw, env, stbl):
    if ((stbl is None) or ("__no_adt" in stbl) or (not stringp(raw))):
        return (None, None, raw, None)
    else:
        n = al_len(raw)
        sl = (
            -1
            if (al_equal(raw, "/") or al_equal(raw, "fx/") or al_equal(raw, "f64/"))
            else xar_last_slash_loop(raw, 0, n, -1)
        )
        if ((sl > 0) and (al_wrap((sl + 1)) < n)):
            pfx = string_downcase(al_sub(raw, 0, sl))
            mem = al_sub(raw, al_wrap((sl + 1)), n)
            meml = string_downcase(mem)
            al = (None if (env is None) else xar_env_aliases(env))
            tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
            bk = (tm + "/" + meml)
            ak = ("__adt_" + bk)
            if ((ak in stbl) and al_truthy(xar_adt_var_qual_p(raw, tm, meml, stbl))):
                return (ak, bk, mem, tm)
            else:
                return xar_resolve_adt_var_bare(raw, env, stbl)
        else:
            return xar_resolve_adt_var_bare(raw, env, stbl)

# Test whether a call head resolves to a declared ADT variant constructor.
def xar_adt_ctor_head_p(hn, env, stbl):
    ak, _bk, _m, _tm = xar_resolve_adt_var(hn, env, stbl)
    return al_bool((not (ak is None)))

# Test whether a bare symbol resolves to a 0-field (unit) ADT variant in the active module scope.
def xar_adt_zero_field_in_p(pat, env, stbl):
    if (symbolp(pat) and (not (stbl is None))):
        ak, bk, _m, _tm = xar_resolve_adt_var(str(pat), env, stbl)
        return (al_bool((not (ak is None))) and al_bool((stbl.get(bk) is None)))
    else:
        return None

# Resolve a struct or ADT variant name to its canonical symbol-table key across module aliases,
# current module, and imports.
def xar_stbl_resolve_key(hn, env, stbl):
    if (stbl is None):
        return None
    else:
        n = al_len(hn)
        sl = (
            -1
            if (al_equal(hn, "/") or al_equal(hn, "fx/") or al_equal(hn, "f64/"))
            else xar_last_slash_loop(hn, 0, n, -1)
        )
        if ((sl > 0) and (al_wrap((sl + 1)) < n)):
            pfx = string_downcase(al_sub(hn, 0, sl))
            meml = string_downcase(al_sub(hn, al_wrap((sl + 1)), n))
            al = (None if (env is None) else xar_env_aliases(env))
            tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
            qk = (tm + "/" + meml)
            if (qk in stbl):
                return qk
            else:
                return None
        else:
            low = string_downcase(hn)
            cm = (None if (env is None) else xar_env_curmod(env))
            if ((not (cm is None)) and ((cm + "/" + low) in stbl)):
                return (cm + "/" + low)
            else:
                uq = (None if (env is None) else xar_env_unqual(env))
                tm = (None if (uq is None) else uq.get(low))
                if ((not (tm is None)) and ((tm + "/" + low) in stbl)):
                    return (tm + "/" + low)
                elif (hn in stbl):
                    return hn
                elif (low in stbl):
                    return low
                else:
                    return None

# Return true if a struct or variant name is registered in the symbol table within the current scope.
def xar_stbl_has_in_p(hn, env, stbl):
    return al_bool((not (xar_stbl_resolve_key(hn, env, stbl) is None)))

# Fetch the ordered field-name list for a resolved struct or ADT variant from the symbol table.
def xar_stbl_get_fields_in(hn, env, stbl):
    k = xar_stbl_resolve_key(hn, env, stbl)
    if (k is None):
        return None
    else:
        return stbl.get(k)

# Fetch the ordered raw field-type list (`nil` entries for untyped fields) for a resolved struct or ADT variant.
def xar_stbl_get_field_tys_in(hn, env, stbl):
    k = xar_stbl_resolve_key(hn, env, stbl)
    if (k is None):
        return None
    else:
        return stbl.get(("__ftys_" + string_downcase(k)))

# Top-level expression renderer handling literals, symbols, zero-field ADT constructors, vectors,
# builtin forms, and indirect calls.
def xar_render_expr(expr, env, stbl, lang):
    if al_truthy(xar_t18_marker_p(expr)):
        return xar_t18_expr(expr, env, stbl, lang)
    elif (expr is None):
        return xar_lit_nil(lang)
    elif (al_eq(expr, True) and (xar_env_rmap(env).get("t") is None)):
        return xar_lit_true(lang)
    elif numberp(expr):
        return xar_render_int_lit(expr, lang)
    elif f64p(expr):
        return xar_f64_lit(expr, lang)
    elif stringp(expr):
        return xar_escape_str(expr)
    elif symbolp(expr):
        if ((xar_env_rmap(env).get(str(expr)) is None) and
            al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))):
            ak, _bk, _m, tmod = xar_resolve_adt_var(str(expr), env, stbl)
            kw = xar_env_kw(env)
            vname = xar_lookup_pascal_in(str(expr), env, stbl, kw, lang)
            if al_equal(lang, "rust"):
                enum_raw = stbl.get(ak)
                enum_key = (enum_raw if (tmod is None) else (tmod + "/" + enum_raw))
                return (xar_lookup_pascal_in(enum_key, env, stbl, kw, lang) + "::" + vname)
            else:
                return (vname + "()")
        else:
            return xar_env_lookup_in(str(expr), env, stbl, lang)
    elif vecp(expr):
        cnt, inner = xar_peel_singleton_vec(expr, 0)
        if (cnt >= 2):
            return xar_repeat_wrap(
                ("vec![" if al_equal(lang, "rust") else "["),
                "]",
                cnt,
                xar_render_expr(inner, env, stbl, lang)
            )
        else:
            vals = xar_render_expr_list(xar_vec_to_list(expr), env, stbl, lang, None)
            return xar_fmt_delim(
                ("vec![" if al_equal(lang, "rust") else "["),
                "]",
                vals,
                xar_lang_unit(lang),
                None,
                100
            )
    elif pairp(expr):
        hd = head(expr)
        if symbolp(hd):
            return xar_render_builtin_expr(expr, env, stbl, lang)
        else:
            fn = xar_wrap_recv(xar_render_expr(hd, env, stbl, lang))
            vals = xar_render_expr_list(tail(expr), env, stbl, lang, None)
            return xar_fmt_delim((fn + "("), ")", vals, xar_lang_unit(lang), None, 100)
    else:
        return xar_lit_nil(lang)

# Expression-mode helper for (match ...) in Python
# Compile an Alien match pattern into an inline Python boolean test expression for expression-mode
# `(match ...)`.
# Compile an Alien match pattern into a host boolean condition expression for Py, JS/TS, or Rust.
# local
def xar_pjtr_m_pat_cond_in(pat, scrut, env, stbl, lang):
    is_py = al_equal(lang, "py")
    is_rs = al_equal(lang, "rust")
    t_lit = ("True" if al_truthy(is_py) else "true")
    f_lit = ("False" if al_truthy(is_py) else "false")
    eq_op = (" == " if (al_truthy(is_py) or al_truthy(is_rs)) else " === ")
    nil_chk = (("(" + scrut + " is None)") if al_truthy(is_py) else ((xar_wrap_recv(scrut) + ".is_none()") if al_truthy(is_rs) else ("(" + scrut + " === null)")))
    true_chk = (("(" + scrut + " is True)") if al_truthy(is_py) else (("(" + scrut + " == true)") if al_truthy(is_rs) else ("(" + scrut + " === true)")))
    if (pat is None):
        return nil_chk
    elif al_eq(pat, True):
        return true_chk
    elif (numberp(pat) or f64p(pat)):
        if al_truthy(is_py):
            return ("al_equal(" + scrut + ", " + xar_num_lit(pat, "py") + ")")
        else:
            return ("(" + scrut + eq_op + xar_num_lit(pat, lang) + ")")
    elif stringp(pat):
        return ("(" + scrut + eq_op + xar_escape_str(pat) + ")")
    elif symbolp(pat):
        nm = str(pat)
        if al_equal(nm, "nil"):
            return nil_chk
        elif al_equal(nm, "t"):
            return true_chk
        elif al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)):
            return xar_pjtr_m_pat_struct_in(nm, None, None, scrut, env, stbl, lang)
        else:
            return t_lit
    elif (not pairp(pat)):
        return t_lit
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        qv = head(tail(pat))
        if al_truthy(is_py):
            return ("al_equal(" + scrut + ", " + xar_render_quote(qv, "py") + ")")
        elif ((not al_truthy(is_rs)) and (pairp(qv) or vecp(qv))):
            return ("(al_equal(" + scrut + ", " + xar_render_quote(qv, lang) + ") === true)")
        else:
            return ("(" + scrut + eq_op + xar_render_quote(qv, lang) + ")")
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("__xa_vec_lit"))):
        if al_truthy(is_py):
            return ("al_equal(" + scrut + ", " + xar_render_quote(pat, "py") + ")")
        elif al_truthy(is_rs):
            return ("(" + scrut + " == " + xar_render_quote(pat, "rust") + ")")
        else:
            return ("(al_equal(" + scrut + ", " + xar_render_quote(pat, lang) + ") === true)")
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            return xar_pjtr_m_pat_or_in(args, scrut, env, stbl, lang, None)
        elif al_equal(hn, "cons"):
            if al_num_eq(xar_proper_list_len(args), 2):
                return xar_pjtr_m_pat_pair_in(scrut, xar_pjtr_m_pat_cond_in(head(args), ("head(" + scrut + ")"), env, stbl, lang), xar_pjtr_m_pat_cond_in(head(tail(args)), ("tail(" + scrut + ")"), env, stbl, lang), lang)
            else:
                return f_lit
        elif al_equal(hn, "list"):
            return xar_pjtr_m_pat_list_in(args, scrut, env, stbl, lang)
        elif al_equal(hn, "vec"):
            return xar_pjtr_m_pat_vec_in(args, 0, xar_proper_list_len(args), scrut, env, stbl, lang, None)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            return xar_pjtr_m_pat_struct_in(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl, lang)
        else:
            return f_lit
    else:
        return f_lit

# Combine `is_pair`/`isPair` with head and tail sub-conditions for Py, JS/TS, or Rust.
# local
def xar_pjtr_m_pat_pair_in(scrut, c0, c1, lang):
    return xar_lang_case(
        lang,
        ("(is_pair(" + scrut + ") and " + c0 + " and " + c1 + ")"),
        ("(isPair(" + scrut + ") && " + c0 + " && " + c1 + ")"),
        xar_rust_and_parts(xar_rust_keep_nontrivial([("is_pair(" + scrut + ")"), c0, c1], None))
    )

# Combine sub-pattern tests of an `(or ...)` pattern into a host disjunction.
# local
def xar_pjtr_m_pat_or_in(pats, scrut, env, stbl, lang, acc):
    if (not pairp(pats)):
        if (acc is None):
            if al_equal(lang, "py"):
                return "False"
            else:
                return "false"
        else:
            return ("(" + string_join(reverse(acc), (" or " if al_equal(lang, "py") else " || ")) + ")")
    else:
        return xar_pjtr_m_pat_or_in(tail(pats), scrut, env, stbl, lang, cons(xar_pjtr_m_pat_cond_in(head(pats), scrut, env, stbl, lang), acc))

# Compile a `(list ...)` pattern into nested pair checks terminated by nil check.
# local
def xar_pjtr_m_pat_list_in(pats, scrut, env, stbl, lang):
    if (not pairp(pats)):
        return xar_lang_case(
            lang,
            ("(" + scrut + " is None)"),
            ("(" + scrut + " === null)"),
            (xar_wrap_recv(scrut) + ".is_none()")
        )
    else:
        return xar_pjtr_m_pat_pair_in(scrut, xar_pjtr_m_pat_cond_in(head(pats), ("head(" + scrut + ")"), env, stbl, lang), xar_pjtr_m_pat_list_in(tail(pats), ("tail(" + scrut + ")"), env, stbl, lang), lang)

# Compile a `(vec ...)` pattern into a host vector/array type + length + per-index conjunction.
# local
def xar_pjtr_m_pat_vec_in(pats, idx, n, scrut, env, stbl, lang, acc):
    if (not pairp(pats)):
        hdr = xar_lang_case(
            lang,
            ("isinstance(" + scrut + ", list) and len(" + scrut + ") == " + str(n)),
            ("Array.isArray(" + scrut + ") && " + scrut + ".length === " + str(n)),
            ("is_vec(" + scrut + ") && " + xar_wrap_recv(scrut) + ".len() == " + str(n))
        )
        rev = reverse(acc)
        subs = (xar_rust_keep_nontrivial(rev, None) if al_equal(lang, "rust") else rev)
        sep = (" and " if al_equal(lang, "py") else " && ")
        return ("(" + string_join(cons(hdr, subs), sep) + ")")
    else:
        return xar_pjtr_m_pat_vec_in(tail(pats), al_wrap((idx + 1)), n, scrut, env, stbl, lang, cons(xar_pjtr_m_pat_cond_in(head(pats), (scrut + "[" + str(idx) + "]"), env, stbl, lang), acc))

# Build field-access sub-conditions for every non-trivial field pattern of a struct or ADT match.
# local
def xar_pjtr_m_pat_struct_fields_in(fields, args, scrut, env, stbl, lang, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return reverse(acc)
    else:
        f = xar_sanitize_ident(str(head(fields)), lang, xar_stbl_kw(stbl, lang))
        sub = xar_pjtr_m_pat_cond_in(head(args), (scrut + "." + f), env, stbl, lang)
        t_lit = ("True" if al_equal(lang, "py") else "true")
        return xar_pjtr_m_pat_struct_fields_in(tail(fields), tail(args), scrut, env, stbl, lang, (acc if al_equal(sub, t_lit) else cons(sub, acc)))

# Compile a struct or ADT variant test with all non-trivial field sub-conditions.
def xar_pjtr_m_pat_struct_in(hn, fields, args, scrut, env, stbl, lang):
    kw = xar_stbl_kw(stbl, lang)
    hdr = xar_lang_case(
        lang,
        ("isinstance(" + scrut + ", " + xar_lookup_pascal_in(hn, env, stbl, kw, "py") + ")"),
        (
            lambda adt_key, _bk, vmem, tmod:
                (
                    (
                        lambda tlow:
                            (
                                lambda dkey:
                                    (
                                        lambda dt:
                                            (
                                                lambda dtag:
                                                    (
                                                        lambda tag_s:
                                                            ("(" + scrut + " !== null && typeof " + scrut + " === \"object\" && " + scrut + "." + dtag + " === " + xar_escape_str(tag_s) + ")")
                                                    )((
                                                            (
                                                                lambda qlow:
                                                                    (
                                                                        lambda hit:
                                                                            (
                                                                                lambda base:
                                                                                    xar_fix_ident_head(base, kw)
                                                                            )((xar_pascal_loop(vmem, 0, al_len(vmem), True, None) if (hit is None) else hit))
                                                                    )((None if (stbl is None) else stbl.get(("__pascal_" + qlow))))
                                                            )((string_downcase(vmem) if (tmod is None) else (tmod + "/" + string_downcase(vmem))))
                                                            if al_equal(lang, "ts")
                                                            else xar_lookup_pascal_in(hn, env, stbl, kw, lang)
                                                        ))
                                            )(("tag" if (dt is None) else dt))
                                    )(stbl.get(("__adt_dtag_" + dkey)))
                            )((tlow if (tmod is None) else (tmod + "/" + tlow)))
                    )(stbl.get(adt_key))
                    if (not (adt_key is None))
                    else ("isStruct(" + scrut + ", " + xar_escape_str(xar_lookup_pascal_in(hn, env, stbl, kw, lang)) + ")")
                )
        )(*(xar_resolve_adt_var(hn, env, stbl))),
        (
            lambda adt_key, _bk, _m, tmod:
                (
                    (
                        lambda enum_raw:
                            (
                                lambda enum_key:
                                    (
                                        lambda vname:
                                            (
                                                lambda ename:
                                                    (
                                                        ("matches!(" + scrut + ", " + ename + "::" + vname + ")")
                                                        if (fields is None)
                                                        else ("matches!(" + scrut + ", " + ename + "::" + vname + "(..))")
                                                    )
                                            )(xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust"))
                                    )(xar_lookup_pascal_in(hn, env, stbl, kw, "rust"))
                            )((enum_raw if (tmod is None) else (tmod + "/" + enum_raw)))
                    )(stbl.get(adt_key))
                    if (not (adt_key is None))
                    else ("is_struct(" + scrut + ", " + xar_escape_str(xar_lookup_pascal_in(hn, env, stbl, kw, "rust")) + ")")
                )
        )(*(xar_resolve_adt_var(hn, env, stbl)))
    )
    subs = xar_pjtr_m_pat_struct_fields_in(fields, args, scrut, env, stbl, lang, None)
    sep = (" and " if al_equal(lang, "py") else " && ")
    if (subs is None):
        return hdr
    else:
        return ("(" + string_join(cons(hdr, subs), sep) + ")")

# Compile an Alien match pattern into a Python boolean condition expression.
def xar_pat_expr_cond_in(pat, scrut, env, stbl):
    return xar_pjtr_m_pat_cond_in(pat, scrut, env, stbl, "py")

# Extract `(var-sym . access-expr)` bindings from a pattern for expression-mode `match` or `if`-chain
# lowering.
def xar_pat_collect_binds_in(pat, access, env, stbl, lang, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))):
            return acc
        else:
            return cons(cons(pat, access), acc)
    elif (not pairp(pat)):
        return acc
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or
            al_eq(head(pat), sym("__xa_vec_lit")) or
            al_eq(head(pat), sym("or")))):
        return acc
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if (al_equal(hn, "cons") and al_num_eq(xar_proper_list_len(args), 2)):
            hacc = ("head(" + access + ")")
            tacc = ("tail(" + access + ")")
            return xar_pat_collect_binds_in(head(tail(args)), tacc, env, stbl, lang, xar_pat_collect_binds_in(head(args), hacc, env, stbl, lang, acc))
        elif al_equal(hn, "list"):
            return xar_pat_collect_list_binds_in(args, access, env, stbl, lang, acc)
        elif al_equal(hn, "vec"):
            return xar_pat_collect_vec_binds_in(args, 0, access, env, stbl, lang, acc)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            return xar_pat_collect_struct_binds_in(xar_stbl_get_fields_in(hn, env, stbl), args, access, env, stbl, lang, acc)
        else:
            return acc
    else:
        return acc

# Recursively collect variable bindings from each element of a `(list ...)` pattern via `head`/`tail`
# chains.
def xar_pat_collect_list_binds_in(pats, access, env, stbl, lang, acc):
    if (not pairp(pats)):
        return acc
    else:
        return xar_pat_collect_list_binds_in(tail(pats), ("tail(" + access + ")"), env, stbl, lang, xar_pat_collect_binds_in(head(pats), ("head(" + access + ")"), env, stbl, lang, acc))

# Recursively collect variable bindings from each indexed slot of a `(vec ...)` pattern.
def xar_pat_collect_vec_binds_in(pats, idx, access, env, stbl, lang, acc):
    if (not pairp(pats)):
        return acc
    else:
        return xar_pat_collect_vec_binds_in(tail(pats), al_wrap((idx + 1)), access, env, stbl, lang, xar_pat_collect_binds_in(head(pats), (access + "[" + str(idx) + "]"), env, stbl, lang, acc))

# Recursively collect variable bindings from each named field of a struct/variant pattern.
def xar_pat_collect_struct_binds_in(fields, args, access, env, stbl, lang, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return acc
    else:
        f = xar_sanitize_ident(str(head(fields)), lang, xar_stbl_kw(stbl, lang))
        facc = (access + "." + f)
        return xar_pat_collect_struct_binds_in(tail(fields), tail(args), access, env, stbl, lang, xar_pat_collect_binds_in(head(args), facc, env, stbl, lang, acc))

# Pattern variable set helpers (for `or`-pattern shared bindings & expansion)
def xar_pat_bind_vars_in(pat, env, stbl, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))):
            return acc
        else:
            return map_put(acc, nm, True)
    elif (not pairp(pat)):
        return acc
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit")))):
        return acc
    elif symbolp(head(pat)):
        return xar_pats_bind_vars_in(tail(pat), env, stbl, acc)
    else:
        return acc

def xar_pats_bind_vars_in(ps, env, stbl, acc):
    if (not pairp(ps)):
        return acc
    else:
        return xar_pats_bind_vars_in(tail(ps), env, stbl, xar_pat_bind_vars_in(head(ps), env, stbl, acc))

def xar_map_same_keys_loop(ks, b):
    if (ks is None):
        return True
    elif (not (head(ks) in b)):
        return None
    else:
        return xar_map_same_keys_loop(tail(ks), b)

def xar_map_same_keys_p(a, b):
    return (xar_map_same_keys_loop(map_keys(a), b) if al_num_eq(al_len(a), al_len(b)) else None)

def xar_or_same_vars_loop(ps, v0, env, stbl):
    if (not pairp(ps)):
        return al_bool((ps is None))
    elif (not al_truthy(xar_map_same_keys_p(v0, xar_pat_bind_vars_in(head(ps), env, stbl, {})))):
        return None
    else:
        return xar_or_same_vars_loop(tail(ps), v0, env, stbl)

def xar_or_same_vars_in_p(ps, env, stbl):
    if (not pairp(ps)):
        return None
    else:
        v0 = xar_pat_bind_vars_in(head(ps), env, stbl, {})
        return xar_or_same_vars_loop(tail(ps), v0, env, stbl)

def xar_shared_add_vars(ks, rmap, shared):
    if (ks is None):
        return shared
    else:
        k = head(ks)
        v = rmap.get(k)
        return xar_shared_add_vars(tail(ks), rmap, (shared if (v is None) else map_put(shared, k, v)))

def xar_pat_has_or_binds_in_p(pat, env, stbl):
    if ((not pairp(pat)) or (not symbolp(head(pat)))):
        return None
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return None
    elif al_equal(str(head(pat)), "or"):
        return al_bool((al_len(xar_pats_bind_vars_in(tail(pat), env, stbl, {})) > 0))
    else:
        return xar_pats_has_or_binds_in_p(tail(pat), env, stbl)

def xar_pats_has_or_binds_in_p(ps, env, stbl):
    if (not pairp(ps)):
        return None
    elif al_truthy(xar_pat_has_or_binds_in_p(head(ps), env, stbl)):
        return True
    else:
        return xar_pats_has_or_binds_in_p(tail(ps), env, stbl)

def xar_pat_cart_prepend_one(h, tails, acc):
    if (tails is None):
        return reverse(acc)
    else:
        return xar_pat_cart_prepend_one(h, tail(tails), cons(cons(h, head(tails)), acc))

def xar_pat_cart_prepend(heads, tails, acc):
    if (heads is None):
        return acc
    else:
        return xar_pat_cart_prepend(tail(heads), tails, xar_append_fast(acc, xar_pat_cart_prepend_one(head(heads), tails, None)))

def xar_pat_expand_args(args, env, stbl):
    if (not pairp(args)):
        return [None]
    else:
        h_alts = xar_pat_expand_ors_in(head(args), env, stbl)
        t_alts = xar_pat_expand_args(tail(args), env, stbl)
        return xar_pat_cart_prepend(h_alts, t_alts, None)

def xar_pat_wrap_head(hd, combos, acc):
    if (combos is None):
        return reverse(acc)
    else:
        return xar_pat_wrap_head(hd, tail(combos), cons(cons(hd, head(combos)), acc))

def xar_pat_expand_or_list(ps, env, stbl, acc):
    if (not pairp(ps)):
        return acc
    else:
        return xar_pat_expand_or_list(tail(ps), env, stbl, xar_append_fast(acc, xar_pat_expand_ors_in(head(ps), env, stbl)))

def xar_pat_expand_ors_in(pat, env, stbl):
    if (not al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl))):
        return [pat]
    elif al_equal(str(head(pat)), "or"):
        return xar_pat_expand_or_list(tail(pat), env, stbl, None)
    else:
        return xar_pat_wrap_head(head(pat), xar_pat_expand_args(tail(pat), env, stbl), None)

def xar_or_plain_clauses(alts, body, rem):
    if (alts is None):
        return rem
    else:
        return cons(cons(head(alts), body), xar_or_plain_clauses(tail(alts), body, rem))

def xar_negate_cond_list(conds, lang, acc):
    if (conds is None):
        return reverse(acc)
    else:
        c = head(conds)
        nc = (("(not " + c + ")") if al_equal(lang, "py") else ("(!" + xar_wrap_recv(c) + ")"))
        return xar_negate_cond_list(tail(conds), lang, cons(nc, acc))

def xar_prepend_prev_negs(prev_conds, cond_s, lang):
    if (prev_conds is None):
        return cond_s
    else:
        negs = xar_negate_cond_list(reverse(prev_conds), lang, None)
        sep = (" and " if al_equal(lang, "py") else " && ")
        return ("(" + string_join(xar_append_fast(negs, [cond_s]), sep) + ")")

# Split a `match` clause into `(values pattern has-guard guard-expr body-forms)`, handling optional
# `:when` guards.
def xar_split_match_clause(cl):
    if (pairp(cl) and
        pairp(tail(cl)) and
        pairp(tail(tail(cl))) and
        symbolp(head(tail(cl))) and
        al_equal(string_downcase(str(head(tail(cl)))), ":when") and
        pairp(tail(tail(tail(cl))))):
        return (head(cl), True, head(tail(tail(cl))), tail(tail(tail(cl))))
    else:
        return ((head(cl) if pairp(cl) else sym("_")), None, None, (tail(cl) if pairp(cl) else [None]))

# Separate a `recv-match` clause list into pattern clauses plus an optional `(:after timeout ...)`
# fallback.
def xar_split_recv_clauses(clauses, acc_p):
    if (not pairp(clauses)):
        return (reverse(acc_p), None, None, None)
    else:
        cl = head(clauses)
        if (pairp(cl) and
            pairp(head(cl)) and
            symbolp(head(head(cl))) and
            al_equal(string_downcase(str(head(head(cl)))), ":after")):
            a0 = head(cl)
            to_e = (head(tail(a0)) if pairp(tail(a0)) else 0)
            abody = ([None] if (tail(cl) is None) else tail(cl))
            return (reverse(acc_p), True, to_e, abody)
        else:
            return xar_split_recv_clauses(tail(clauses), cons(cl, acc_p))

def xar_pat_is_adt_in_p(pat, env, stbl):
    if (pairp(pat) and symbolp(head(pat)) and al_equal(str(head(pat)), "or")):
        return xar_pats_any_adt_in_p(tail(pat), env, stbl)
    elif (pairp(pat) and
        symbolp(head(pat)) and
        al_truthy(xar_adt_ctor_head_p(str(head(pat)), env, stbl))):
        return True
    elif (symbolp(pat) and
        al_truthy((
            lambda sn:
                (
                    (
                        (
                            (xar_adt_ctor_head_p(str(pat), env, stbl) if (not al_equal(sn, "nil")) else None)
                            if (not al_equal(sn, "t"))
                            else None
                        )
                        if (not al_equal(sn, "else"))
                        else None
                    )
                    if (not al_equal(sn, "_"))
                    else None
                )
        )(string_downcase(str(pat))))):
        return True
    else:
        return None

def xar_pats_any_adt_in_p(ps, env, stbl):
    if (not pairp(ps)):
        return None
    elif al_truthy(xar_pat_is_adt_in_p(head(ps), env, stbl)):
        return True
    else:
        return xar_pats_any_adt_in_p(tail(ps), env, stbl)

# Detect whether any clause in a `match` discriminates on an ADT variant (so bare `t` acts as a
# wildcard fallback rather than boolean true).
def xar_match_adt_in_p(clauses, env, stbl):
    if ((not pairp(clauses)) or (stbl is None)):
        return None
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_match_adt_in_p(tail(clauses), env, stbl)
        elif al_truthy(xar_pat_is_adt_in_p(head(cl), env, stbl)):
            return True
        else:
            return xar_match_adt_in_p(tail(clauses), env, stbl)

def xar_py_wrap_pat_guard(bnds, guard, env, stbl):
    if (bnds is None):
        return xar_render_cond(guard, env, stbl, "py")
    else:
        ps, as_, env2 = xar_py_pat_binds_prep(bnds, env, None, None)
        gstr = xar_render_cond(guard, env2, stbl, "py")
        return ("(lambda " + string_join(ps, ", ") + ": " + gstr + ")(" + string_join(as_, ", ") + ")")

def xar_py_match_expr_or_alts(mv, alts, guard, body, rem, env, stbl, is_adt, prev_conds):
    if (alts is None):
        return xar_py_match_expr_loop(mv, rem, env, stbl, is_adt)
    else:
        pat = head(alts)
        is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
        cond_s = ("True" if al_truthy(is_wild) else xar_pat_expr_cond_in(pat, mv, env, stbl))
        bnds = (
            None
            if al_truthy(is_wild)
            else reverse(xar_pat_collect_binds_in(pat, mv, env, stbl, "py", None))
        )
        b_expr = xar_py_wrap_pat_binds(bnds, body, env, stbl)
        g_expr = xar_py_wrap_pat_guard(bnds, guard, env, stbl)
        c1 = (g_expr if al_equal(cond_s, "True") else ("(" + cond_s + " and " + g_expr + ")"))
        full_cond = xar_prepend_prev_negs(prev_conds, c1, "py")
        return ("(" + b_expr + " if " + full_cond + " else " + xar_py_match_expr_or_alts(mv, tail(alts), guard, body, rem, env, stbl, is_adt, cons(cond_s, prev_conds)) + ")")

# Tail-recursively lower expression-position `(match ...)` in Python into O(N)-assembled conditional frames.
# local
def xar_py_match_expr_tail(mv, clauses, env, stbl, is_adt, frames) -> str:
    if (not pairp(clauses)):
        return xar_andor_chain(frames, "None", "py")
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_py_match_expr_tail(mv, rem, env, stbl, is_adt, frames)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            if al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl)):
                alts = xar_pat_expand_ors_in(pat, env, stbl)
                if al_truthy(has_g):
                    return xar_andor_chain(
                        frames,
                        xar_py_match_expr_or_alts(mv, alts, guard, body, rem, env, stbl, is_adt, None),
                        "py"
                    )
                else:
                    return xar_py_match_expr_tail(mv, xar_or_plain_clauses(alts, body, rem), env, stbl, is_adt, frames)
            else:
                is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
                cond_s = ("True" if al_truthy(is_wild) else xar_pat_expr_cond_in(pat, mv, env, stbl))
                bnds = (
                    None
                    if al_truthy(is_wild)
                    else reverse(xar_pat_collect_binds_in(pat, mv, env, stbl, "py", None))
                )
                b_expr = xar_py_wrap_pat_binds(bnds, body, env, stbl)
                g_expr = (xar_py_wrap_pat_guard(bnds, guard, env, stbl) if al_truthy(has_g) else None)
                full_cond = (cond_s if (not al_truthy(has_g)) else (g_expr if al_equal(cond_s, "True") else ("(" + cond_s + " and " + g_expr + ")")))
                if ((not al_truthy(has_g)) and al_equal(cond_s, "True")):
                    return xar_andor_chain(frames, b_expr, "py")
                else:
                    return xar_py_match_expr_tail(mv, rem, env, stbl, is_adt, cons([sym("or-cond"), full_cond, b_expr], frames))

# Lower expression-position `(match ...)` in Python into nested ternary expressions with optional
# `:when` guards and pattern bindings.
def xar_py_match_expr_loop(mv, clauses, env, stbl, is_adt):
    return xar_py_match_expr_tail(mv, clauses, env, stbl, is_adt, None)

# Lower expression-position `(recv-match ...)` in Python using `recv()` or `recv_timeout(...)` with
# an `:after` timeout branch.
def xar_py_recv_match_expr(args, env, stbl):
    pcls, has_after, to_e, abody = xar_split_recv_clauses(args, None)
    is_adt = xar_match_adt_in_p(pcls, env, stbl)
    if (not al_truthy(has_after)):
        mv, env2 = xar_env_alloc(sym("__xar_m"), env, "py", True)
        body_s = xar_py_match_expr_loop(mv, pcls, env2, stbl, is_adt)
        return xar_py_fmt_iife_lambda(mv, body_s, "recv()")
    else:
        msgv, env1 = xar_env_alloc(sym("__xar_msg"), env, "py", True)
        mv, env2 = xar_env_alloc(sym("__xar_m"), env1, "py", True)
        tstr = xar_render_expr(to_e, env, stbl, "py")
        a_expr = xar_render_progn_expr(abody, env1, stbl, "py")
        m_expr = ("None" if (pcls is None) else xar_py_match_expr_loop(mv, pcls, env2, stbl, is_adt))
        val_expr = ("None" if (pcls is None) else xar_py_fmt_iife_lambda(mv, m_expr, (msgv + "[1]")))
        cond_body = xar_fmt_cond_expr(("(" + msgv + " is None)"), a_expr, val_expr, "py")
        return xar_py_fmt_iife_lambda(msgv, cond_body, ("recv_timeout(" + tstr + ")"))

# Wrap a Python expression-mode match body or guard in an immediately invoked lambda binding
# extracted pattern variables.
def xar_py_wrap_pat_binds(bnds, body, env, stbl):
    if (bnds is None):
        return xar_render_progn_expr(body, env, stbl, "py")
    else:
        ps, as_, env2 = xar_py_pat_binds_prep(bnds, env, None, None)
        bstr = xar_render_progn_expr(body, env2, stbl, "py")
        return ("(lambda " + string_join(ps, ", ") + ": " + bstr + ")(" + string_join(as_, ", ") + ")")

# Allocate fresh Python parameter names for extracted `(sym . access-expr)` pattern bindings.
def xar_py_pat_binds_prep(bnds, env, acc_ps, acc_as):
    if (bnds is None):
        return (reverse(acc_ps), reverse(acc_as), env)
    else:
        sym_2 = head(head(bnds))
        aexpr = tail(head(bnds))
        nm, env2 = xar_env_alloc(sym_2, env, "py", True)
        return xar_py_pat_binds_prep(tail(bnds), env2, cons(nm, acc_ps), cons(aexpr, acc_as))

# Python 3.10+ native `match` statement pattern compiler
# Test whether a pattern symbol is a variable binder rather than `_`, `nil`, `t`, or a 0-field ADT variant (a
# top-level `else` head was already normalized to `_`).
def xar_py_pat_is_var_in_p(pat, env, stbl):
    return (
        (
            lambda nm:
                (
                    al_bool((not al_equal(nm, "_"))) and
                    (
                        al_bool((not al_equal(nm, "nil"))) and
                        (
                            al_bool((not al_equal(nm, "t"))) and
                            al_bool((not al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))))
                        )
                    )
                )
        )(str(pat))
        if symbolp(pat)
        else None
    )

# Flatten nested (cons p1 (cons p2 ... tail)) for Python PEP 634 sequence patterns.
# Returns (values heads-list tail-pat ok-p). Valid PEP 634 tails: nil, 'nil, (list ...), _, else, or bare var.
def xar_py_cons_flatten(pat, env, stbl, acc):
    if (pairp(pat) and
        symbolp(head(pat)) and
        al_equal(str(head(pat)), "cons") and
        al_num_eq(xar_proper_list_len(tail(pat)), 2)):
        return xar_py_cons_flatten(head(tail(tail(pat))), env, stbl, cons(head(tail(pat)), acc))
    elif ((pat is None) or
        (symbolp(pat) and al_equal(str(pat), "nil")) or
        (pairp(pat) and
            symbolp(head(pat)) and
            al_eq(head(pat), sym("quote")) and
            (head(tail(pat)) is None))):
        return (reverse(acc), None, True)
    elif (pairp(pat) and
        symbolp(head(pat)) and
        al_equal(str(head(pat)), "list") and
        al_truthy(xar_proper_list_p(tail(pat)))):
        return (xar_append_fast(reverse(acc), tail(pat)), None, True)
    elif (symbolp(pat) and al_equal(str(pat), "_")):
        return (reverse(acc), sym("_"), True)
    elif al_truthy(xar_py_pat_is_var_in_p(pat, env, stbl)):
        return (reverse(acc), pat, True)
    else:
        return (None, None, None)

# Python PEP 634 `case 0:` / `case 1:` / `case 1.0:` uses `==`, conflating bool/int/float.
# Reject bare and quoted numeric literals here so Python falls back to the `al_equal` if-chain!
# Check whether a pattern can be compiled directly to a Python 3.10+ `match`/`case` pattern without
# losing semantics or PEP 634 irrefutability rules (`_` and `else` are only valid when `is-last`).
def xar_py_pat_can_match_in_p(pat, env, stbl, is_last):
    if ((pat is None) or al_eq(pat, True) or stringp(pat)):
        return True
    elif (numberp(pat) or f64p(pat)):
        return None
    elif symbolp(pat):
        nm = str(pat)
        return (
            True
            if al_equal(nm, "nil")
            else (True if al_equal(nm, "t") else al_or(xar_adt_zero_field_in_p(pat, env, stbl), lambda: is_last))
        )
    elif (not pairp(pat)):
        return None
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return (
            symbolp(head(tail(pat))) or
            (
                al_bool((head(tail(pat)) is None)) or
                (al_eq(head(tail(pat)), True) or stringp(head(tail(pat))))
            )
        )
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("__xa_vec_lit"))):
        return None
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            return (
                (
                    xar_py_pats_can_match_or_in_p(args, env, stbl, is_last)
                    if al_truthy(xar_py_pats_no_quote_p(args))
                    else None
                )
                if al_truthy(xar_or_same_vars_in_p(args, env, stbl))
                else None
            )
        elif al_equal(hn, "cons"):
            if al_num_eq(xar_proper_list_len(args), 2):
                heads, _tail, ok_f = xar_py_cons_flatten(pat, env, stbl, None)
                return (xar_py_pats_can_match_in_p(heads, env, stbl, True) if al_truthy(ok_f) else None)
            else:
                return None
        elif al_truthy(xar_str_eq2(hn, "list", "vec")):
            return xar_py_pats_can_match_in_p(args, env, stbl, True)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            return (
                xar_py_pats_can_match_in_p(args, env, stbl, True)
                if al_num_eq(xar_proper_list_len(args), xar_proper_list_len(xar_stbl_get_fields_in(hn, env, stbl)))
                else None
            )
        else:
            return None
    else:
        return None

# Verify that every sub-pattern in a list is eligible for Python native `match`/`case` compilation.
def xar_py_pats_can_match_in_p(ps, env, stbl, is_last):
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif al_truthy(xar_py_pat_can_match_in_p(head(ps), env, stbl, is_last)):
        return xar_py_pats_can_match_in_p(tail(ps), env, stbl, is_last)
    else:
        return None

# Verify `or` sub-patterns under PEP 634: irrefutable patterns are only allowed in the final alternative
# when the `or` itself is in final/guarded position.
def xar_py_pats_can_match_or_in_p(ps, env, stbl, is_last):
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif (tail(ps) is None):
        return xar_py_pat_can_match_in_p(head(ps), env, stbl, is_last)
    elif al_truthy(xar_py_pat_can_match_in_p(head(ps), env, stbl, None)):
        return xar_py_pats_can_match_or_in_p(tail(ps), env, stbl, is_last)
    else:
        return None

# Reject quoted symbols inside Python `or` patterns since they require guard temporaries unsupported
# across `|` alternatives.
def xar_py_pats_no_quote_p(ps):
    if (not pairp(ps)):
        return al_bool((ps is None))
    else:
        p = head(ps)
        if (pairp(p) and
            symbolp(head(p)) and
            al_eq(head(p), sym("quote")) and
            pairp(tail(p)) and
            symbolp(head(tail(p)))):
            return None
        elif pairp(p):
            return (xar_py_pats_no_quote_p(tail(ps)) if al_truthy(xar_py_pats_no_quote_p(p)) else None)
        else:
            return xar_py_pats_no_quote_p(tail(ps))

# Check every clause of a `(match ...)` for Python native `match`/`case` eligibility, rejecting
# non-final unguarded wildcards (including ADT `t` catch-alls).
def xar_py_match_all_ok_loop(clauses, env, stbl, is_adt):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return None
        else:
            pat, has_g, _g, _b = xar_split_match_clause(cl)
            allow_wild = (True if (rem is None) else has_g)
            if (al_truthy(is_adt) and al_eq(pat, True) and (not al_truthy(allow_wild))):
                return None
            elif al_truthy(xar_py_pat_can_match_in_p(pat, env, stbl, allow_wild)):
                return xar_py_match_all_ok_loop(rem, env, stbl, is_adt)
            else:
                return None

# Determine whether an entire `(match ...)` can use Python 3.10+ native `match`/`case`, falling back
# to `if`/`elif` otherwise.
def xar_py_match_all_ok_in_p(clauses, env, stbl):
    return xar_py_match_all_ok_loop(clauses, env, stbl, xar_match_adt_in_p(clauses, env, stbl))

# Allocate an unused `_xa_mN` temporary identifier for guarding quoted-symbol patterns in Python
# `match`.
def xar_py_fresh_temp(gid, env):
    used = xar_env_used(env)
    cand = ("_xa_m" + str(gid))
    if (cand in used):
        return xar_py_fresh_temp(al_wrap((gid + 1)), env)
    else:
        nenv = [
            xar_env_rmap(env),
            map_put(used, cand, True),
            xar_env_kw(env),
            xar_env_curmod(env),
            xar_env_aliases(env),
            xar_env_unqual(env)
        ]
        return (cand, nenv, al_wrap((gid + 1)))

def xar_str_list_has_p(xs, s):
    if (xs is None):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xar_str_list_has_p(tail(xs), s)

def xar_py_star_norm_lines(svs, lvl, acc):
    if (svs is None):
        return bytes_concat(reverse(acc))
    else:
        v = head(svs)
        return xar_py_star_norm_lines(tail(svs), lvl, cons((xar_indent(lvl) + v + " = " + v + " or None\n"), acc))

def xar_py_star_guard_args(svs, acc):
    if (svs is None):
        return reverse(acc)
    else:
        return xar_py_star_guard_args(tail(svs), cons(("(" + head(svs) + " or None)"), acc))

# Compile Python `match` pattern -> (values pat-str guards-rev star-vars-rev env gid)
# `shared` maps bound symbol names from earlier `or` alternatives to their already-allocated rendered names.
# `stars` collects capture variable names bound via `*rest` so empty `[]` is normalized to `None` (Alien `nil`).
def xar_py_compile_pat_in(pat, env, stbl, guards, stars, gid, shared):
    if (pat is None):
        return ("None", guards, stars, env, gid)
    elif al_eq(pat, True):
        return ("True", guards, stars, env, gid)
    elif (numberp(pat) or f64p(pat)):
        return (xar_num_lit(pat, "py"), guards, stars, env, gid)
    elif stringp(pat):
        return (xar_escape_str(pat), guards, stars, env, gid)
    elif symbolp(pat):
        nm = str(pat)
        if al_equal(nm, "_"):
            return ("_", guards, stars, env, gid)
        elif al_equal(nm, "nil"):
            return ("None", guards, stars, env, gid)
        elif al_equal(nm, "t"):
            return ("True", guards, stars, env, gid)
        elif al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)):
            return ((xar_lookup_pascal_in(nm, env, stbl, xar_stbl_kw(stbl, "py"), "py") + "()"), guards, stars, env, gid)
        elif ((not (shared is None)) and (nm in shared)):
            return (shared.get(nm), guards, stars, env, gid)
        else:
            vn, env2 = xar_env_alloc(pat, env, "py", True)
            return (vn, guards, stars, env2, gid)
    elif (pairp(pat) and symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        qv = head(tail(pat))
        if (qv is None):
            return ("None", guards, stars, env, gid)
        elif al_eq(qv, True):
            return ("True", guards, stars, env, gid)
        elif (numberp(qv) or f64p(qv)):
            return (xar_num_lit(qv, "py"), guards, stars, env, gid)
        elif stringp(qv):
            return (xar_escape_str(qv), guards, stars, env, gid)
        else:
            gv, env2, gid2 = xar_py_fresh_temp(gid, env)
            gcond = (gv + " == " + xar_render_quote(qv, "py"))
            return (gv, cons(gcond, guards), stars, env2, gid2)
    elif (pairp(pat) and symbolp(head(pat))):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            if (args is None):
                return ("_", guards, stars, env, gid)
            else:
                p0, g1, s1, env1, gid1 = xar_py_compile_pat_in(head(args), env, stbl, guards, stars, gid, shared)
                v0 = xar_pat_bind_vars_in(head(args), env, stbl, {})
                or_sh = xar_shared_add_vars(map_keys(v0), xar_env_rmap(env1), ({} if (shared is None) else shared))
                ps, g2, s2, env2, gid2 = xar_py_compile_pat_list_in(tail(args), env1, stbl, g1, s1, gid1, or_sh, [p0])
                return (string_join(ps, " | "), g2, s2, env2, gid2)
        elif al_equal(hn, "cons"):
            heads, tail_pat, _ok = xar_py_cons_flatten(pat, env, stbl, None)
            ps, g1, s1, env1, gid1 = xar_py_compile_pat_list_in(heads, env, stbl, guards, stars, gid, shared, None)
            if (tail_pat is None):
                return (("[" + string_join(ps, ", ") + "]"), g1, s1, env1, gid1)
            else:
                tstr, g2, s2, env2, gid2 = xar_py_compile_pat_in(tail_pat, env1, stbl, g1, s1, gid1, shared)
                is_w = al_equal(tstr, "_")
                rest_p = ("*_" if al_truthy(is_w) else ("*" + tstr))
                s3 = (s2 if (al_truthy(is_w) or al_truthy(xar_str_list_has_p(s2, tstr))) else cons(tstr, s2))
                return (("[" + string_join(xar_append_fast(ps, [rest_p]), ", ") + "]"), g2, s3, env2, gid2)
        elif al_equal(hn, "list"):
            if (args is None):
                return ("None", guards, stars, env, gid)
            else:
                ps, g2, s2, env2, gid2 = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, None)
                return (("[" + string_join(ps, ", ") + "]"), g2, s2, env2, gid2)
        elif al_equal(hn, "vec"):
            ps, g2, s2, env2, gid2 = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, None)
            return (("[" + string_join(ps, ", ") + "]"), g2, s2, env2, gid2)
        else:
            sname = xar_lookup_pascal_in(hn, env, stbl, xar_stbl_kw(stbl, "py"), "py")
            ps, g2, s2, env2, gid2 = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, None)
            return ((sname + "(" + string_join(ps, ", ") + ")"), g2, s2, env2, gid2)
    else:
        return ("_", guards, stars, env, gid)

# Compile a list of sub-patterns for Python native `match`, threading guard expressions, lexical env,
# and temp IDs.
def xar_py_compile_pat_list_in(pats, env, stbl, guards, stars, gid, shared, acc):
    if (not pairp(pats)):
        return (reverse(acc), guards, stars, env, gid)
    else:
        ps, g2, s2, env2, gid2 = xar_py_compile_pat_in(head(pats), env, stbl, guards, stars, gid, shared)
        return xar_py_compile_pat_list_in(tail(pats), env2, stbl, g2, s2, gid2, shared, cons(ps, acc))

def xar_py_compile_pat(pat, env, stbl, guards, gid):
    return xar_py_compile_pat_in(pat, env, stbl, guards, None, gid, None)

# Emit Python 3.10+ `case <pat> [if <guards>]:` blocks for every clause of a native `match`
# statement.
def xar_render_py_match_clauses(clauses, mode, lvl, env, stbl, is_adt, acc):
    if (not pairp(clauses)):
        return bytes_concat(reverse(acc))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_py_match_clauses(rem, mode, lvl, env, stbl, is_adt, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
            pstr, guards0, stars0, env2, _gid = (
    ("_", None, None, env, 0)
    if al_truthy(is_wild)
    else xar_py_compile_pat(pat, env, stbl, None, 0)
)
            svs = reverse(stars0)
            g0 = (xar_render_cond(guard, env2, stbl, "py") if al_truthy(has_g) else None)
            g1 = (
                ("(lambda " + string_join(svs, ", ") + ": " + g0 + ")(" + string_join(xar_py_star_guard_args(svs, None), ", ") + ")")
                if (al_truthy(has_g) and (not (svs is None)))
                else g0
            )
            guards = (cons(g1, guards0) if al_truthy(has_g) else guards0)
            pad = xar_indent(lvl)
            graw = (
                ""
                if (guards is None)
                else (
                    lambda gs:
                        (head(gs) if (tail(gs) is None) else xar_fmt_bin_chain(gs, "and", "    ", 96))
                )(reverse(guards))
            )
            gstr = ("" if (guards is None) else (" if " + xar_indent_cont(xar_wrap_py_cond(graw), pad)))
            hdr = (pad + "case " + pstr + gstr + ":\n")
            norm_s = xar_py_star_norm_lines(svs, al_wrap((lvl + 1)), None)
            b1 = ([None] if (raw_body is None) else raw_body)
            bstr = (norm_s + xar_render_stmts(b1, mode, al_wrap((lvl + 1)), env2, stbl, "py", None))
            return xar_render_py_match_clauses(rem, mode, lvl, env, stbl, is_adt, cons(bstr, cons(hdr, acc)))

# JS/TS/Py-fallback `match` via clean if/else if/else chain
# Join non-empty Rust boolean conjunction parts with ` && ` (or `"true"` when empty).
def xar_rust_and_parts(parts):
    if (parts is None):
        return "true"
    elif (tail(parts) is None):
        return head(parts)
    else:
        return ("(" + string_join(parts, " && ") + ")")

# Filter out trivial `"true"` conditions from a Rust conjunction list.
def xar_rust_keep_nontrivial(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xar_rust_keep_nontrivial(tail(xs), (acc if al_equal(head(xs), "true") else cons(head(xs), acc)))

# Emit local variable binding statements (`nm = expr` / `const nm = expr` / `let nm = expr`) for a
# matched branch's extracted fields.
def xar_emit_pat_binds(bnds, lvl, env, lang, acc):
    if (bnds is None):
        return (env, bytes_concat(reverse(acc)))
    else:
        sym_2 = head(head(bnds))
        aexpr = tail(head(bnds))
        pad = xar_lang_indent(lang, lvl)
        nm, env2 = xar_env_alloc(sym_2, env, lang, True)
        line = ((pad + nm + " = " + aexpr + "\n") if al_equal(lang, "py") else ((pad + "const " + nm + " = " + aexpr + ";\n") if al_truthy(xar_str_eq2(lang, "js", "ts")) else (pad + "let " + nm + " = " + aexpr + ";\n")))
        return xar_emit_pat_binds(tail(bnds), lvl, env2, lang, cons(line, acc))

# Pair bound guard parameter names with their scrutinee access expressions for inline guard
# evaluation.
def xar_collect_guard_bind_parts(bnds, env2, lang, acc_p, acc_a):
    if (bnds is None):
        return (reverse(acc_p), reverse(acc_a))
    else:
        b = head(bnds)
        nm = xar_env_lookup(head(b), env2, lang)
        ax = tail(b)
        return xar_collect_guard_bind_parts(tail(bnds), env2, lang, cons(nm, acc_p), cons(ax, acc_a))

# Render a `:when` guard expression, wrapping it in an immediately invoked lambda/closure when the
# guard references pattern binders.
def xar_render_guard_with_binds(guard, bnds, env2, stbl, lang):
    gstr = xar_render_cond(guard, env2, stbl, lang)
    if (bnds is None):
        return gstr
    else:
        pnames, accs = xar_collect_guard_bind_parts(bnds, env2, lang, None, None)
        if al_equal(lang, "py"):
            return ("(lambda " + string_join(pnames, ", ") + ": " + gstr + ")(" + string_join(accs, ", ") + ")")
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            return ("((" + string_join(pnames, ", ") + ") => " + gstr + ")(" + string_join(accs, ", ") + ")")
        else:
            return ("(|" + string_join(pnames, ", ") + "| " + gstr + ")(" + string_join(accs, ", ") + ")")

# Compile an `if`-chain pattern condition for any target language (returning true literal on wildcards).
def xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild):
    if al_truthy(is_wild):
        if al_equal(lang, "py"):
            return "True"
        else:
            return "true"
    else:
        return xar_pjtr_m_pat_cond_in(pat, scrut, env, stbl, lang)

def xar_render_if_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, lang, first, is_adt, prev_conds, acc):
    if (alts is None):
        return xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, first, is_adt, acc)
    else:
        pat = head(alts)
        is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
        cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild)
        base_true = xar_str_eq2(cond_base, "True", "true")
        pad = xar_lang_indent(lang, lvl)
        bnds = (
            None
            if al_truthy(is_wild)
            else reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, None))
        )
        env2, bnd_s = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None)
        stbl2 = (
            xar_stbl_clear_match_scrut(stbl)
            if al_truthy(is_wild)
            else xar_stbl_pat_tys(stbl, pat, env, lang)
        )
        gstr = xar_render_guard_with_binds(guard, bnds, env2, stbl2, lang)
        c1 = (gstr if al_truthy(base_true) else ((cond_base + " and " + gstr) if al_equal(lang, "py") else (cond_base + " && " + gstr)))
        cond_s = xar_prepend_prev_negs(prev_conds, c1, lang)
        bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, lang, None)
        hdr = xar_fmt_if_hdr(pad, ("if" if al_truthy(first) else ("elif" if al_equal(lang, "py") else "} else if")), cond_s, lang)
        return xar_render_if_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, lang, None, is_adt, cons(cond_base, prev_conds), cons(bstr, cons(bnd_s, cons(hdr, acc))))

# Format a JS/TS/Python/Rust `if` or `else if` header line, indenting multi-line conditions cleanly.
def xar_fmt_if_hdr(pad: str, kw: str, cstr: str, lang: str) -> str:
    if al_equal(lang, "py"):
        wc = xar_indent_cont(xar_wrap_py_cond(cstr), pad)
        return (pad + kw + " " + wc + ":\n")
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        return (pad + kw + " (" + xar_indent_cont(cstr, pad) + ") {\n")
    else:
        return (pad + kw + " " + xar_indent_cont(cstr, pad) + " {\n")

# Emit sequential return-mode `if` blocks for JS/TS `match` clauses so `:when` guards use bound
# local `const` declarations instead of giant inline arrow-function IIFEs.
def xar_render_js_ret_match_clauses(scrut, clauses, lvl, env, stbl, lang, is_adt, acc):
    if (not pairp(clauses)):
        return bytes_concat(reverse(cons((xar_lang_indent(lang, lvl) + "return null;\n"), acc)))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            if al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl)):
                alts = xar_pat_expand_ors_in(pat, env, stbl)
                if al_truthy(has_g):
                    return xar_render_if_match_or_guarded(scrut, alts, guard, body, rem, "ret", lvl, env, stbl, lang, True, is_adt, None, acc)
                else:
                    return xar_render_js_ret_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), lvl, env, stbl, lang, is_adt, acc)
            else:
                is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
                cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild)
                base_true = al_equal(cond_base, "true")
                is_else = (base_true if (not al_truthy(has_g)) else None)
                pad = xar_lang_indent(lang, lvl)
                pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)))
                bnds = (
                    None
                    if al_truthy(is_wild)
                    else reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, None))
                )
                if al_truthy(is_else):
                    env2, bs0 = xar_emit_pat_binds(bnds, lvl, env, lang, None)
                    b0 = xar_render_stmts(body, "ret", lvl, env2, stbl, lang, None)
                    return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                elif (al_truthy(base_true) and al_truthy(has_g)):
                    if (bnds is None):
                        gstr = xar_render_cond(guard, env, stbl, lang)
                        hdr = xar_fmt_if_hdr(pad, "if", gstr, lang)
                        bstr = xar_render_stmts(body, "ret", al_wrap((lvl + 1)), env, stbl, lang, None)
                        blk = (hdr + bstr + pad + "}\n")
                        return xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, cons(blk, acc))
                    else:
                        env2, bnd_s = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None)
                        gstr = xar_render_cond(guard, env2, stbl, lang)
                        ghdr = xar_fmt_if_hdr(pad1, "if", gstr, lang)
                        bstr = xar_render_stmts(body, "ret", al_wrap((lvl + 2)), env2, stbl, lang, None)
                        blk = (pad + "{\n" + bnd_s + ghdr + bstr + pad1 + "}\n" + pad + "}\n")
                        return xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, cons(blk, acc))
                else:
                    env2, bnd_s = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None)
                    hdr = xar_fmt_if_hdr(pad, "if", cond_base, lang)
                    inner = (
                        (
                            lambda gstr:
                                (
                                    lambda ghdr:
                                        (
                                            lambda bstr:
                                                (bnd_s + ghdr + bstr + pad1 + "}\n")
                                        )(xar_render_stmts(body, "ret", al_wrap((lvl + 2)), env2, stbl, lang, None))
                                )(xar_fmt_if_hdr(pad1, "if", gstr, lang))
                        )(xar_render_cond(guard, env2, stbl, lang))
                        if al_truthy(has_g)
                        else (bnd_s + xar_render_stmts(body, "ret", al_wrap((lvl + 1)), env2, stbl, lang, None))
                    )
                    blk = (hdr + inner + pad + "}\n")
                    return xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, cons(blk, acc))

# Lower a `match` into an `if`/`elif`/`else` (or `if`/`else if`/`else`) statement chain across Python
# fallback, JS/TS, and Rust fallback.
def xar_render_if_match_clauses(scrut, clauses, mode, lvl, env, stbl, lang, first, is_adt, acc):
    if (al_truthy(first) and
        (acc is None) and
        al_truthy(xar_str_eq2(lang, "js", "ts")) and
        al_equal(mode, "ret")):
        return xar_render_js_ret_match_clauses(scrut, clauses, lvl, env, stbl, lang, is_adt, None)
    elif (not pairp(clauses)):
        if (not al_equal(mode, "void")):
            pad = xar_lang_indent(lang, lvl)
            ret_nil = ((
                xar_emit_ret_str("None", mode, lvl, lang)
                if al_truthy(first)
                else (pad + "else:\n" + xar_emit_ret_str("None", mode, al_wrap((lvl + 1)), lang))
            ) if al_equal(lang, "py") else ((
                (pad + "return null;\n")
                if al_truthy(first)
                else (pad + "} else {\n" + xar_lang_indent(lang, al_wrap((lvl + 1))) + "return null;\n" + pad + "}\n")
            ) if al_truthy(xar_str_eq2(lang, "js", "ts")) else (
                (pad + "None\n")
                if al_truthy(first)
                else (pad + "} else {\n" + xar_lang_indent(lang, al_wrap((lvl + 1))) + "None\n" + pad + "}\n")
            )))
            return bytes_concat(reverse(cons(ret_nil, acc)))
        else:
            cls = (
                cons((xar_lang_indent(lang, lvl) + "}\n"), acc)
                if ((not al_truthy(first)) and (not al_equal(lang, "py")))
                else acc
            )
            return bytes_concat(reverse(cls))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, first, is_adt, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            if al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl)):
                alts = xar_pat_expand_ors_in(pat, env, stbl)
                if al_truthy(has_g):
                    return xar_render_if_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, lang, first, is_adt, None, acc)
                else:
                    return xar_render_if_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, lang, first, is_adt, acc)
            else:
                is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
                cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild)
                base_true = xar_str_eq2(cond_base, "True", "true")
                is_else = (base_true if (not al_truthy(has_g)) else None)
                pad = xar_lang_indent(lang, lvl)
                bnds = (
                    None
                    if al_truthy(is_wild)
                    else reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, None))
                )
                env2, bnd_s = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None)
                stbl2 = (
                    xar_stbl_clear_match_scrut(stbl)
                    if al_truthy(is_wild)
                    else xar_stbl_pat_tys(stbl, pat, env, lang)
                )
                gstr = (xar_render_guard_with_binds(guard, bnds, env2, stbl2, lang) if al_truthy(has_g) else None)
                cond_s = (cond_base if (not al_truthy(has_g)) else (gstr if al_truthy(base_true) else (xar_fmt_bin_chain([cond_base, gstr], "and", "    ", 96) if al_equal(lang, "py") else xar_fmt_bin_chain([cond_base, gstr], "&&", xar_lang_unit(lang), 96))))
                bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, lang, None)
                if al_equal(lang, "py"):
                    hdr = (None if (al_truthy(first) and al_truthy(is_else)) else (xar_fmt_if_hdr(pad, "if", cond_s, "py") if al_truthy(first) else ((pad + "else:\n") if al_truthy(is_else) else xar_fmt_if_hdr(pad, "elif", cond_s, "py"))))
                    if (hdr is None):
                        b0 = xar_render_stmts(body, mode, lvl, env2, stbl2, lang, None)
                        _e, bs0 = xar_emit_pat_binds(bnds, lvl, env, lang, None)
                        return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                    elif al_truthy(is_else):
                        return bytes_concat(reverse(cons(bstr, cons(bnd_s, cons(hdr, acc)))))
                    else:
                        return xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, None, is_adt, cons(bstr, cons(bnd_s, cons(hdr, acc))))
                elif (al_truthy(first) and al_truthy(is_else)):
                    _e, bs0 = xar_emit_pat_binds(bnds, lvl, env, lang, None)
                    b0 = xar_render_stmts(body, mode, lvl, env2, stbl2, lang, None)
                    return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                else:
                    hdr = (xar_fmt_if_hdr(pad, "if", cond_s, lang) if al_truthy(first) else ((pad + "} else {\n") if al_truthy(is_else) else xar_fmt_if_hdr(pad, "} else if", cond_s, lang)))
                    if al_truthy(is_else):
                        endb = (pad + "}\n")
                        return bytes_concat(reverse(cons(endb, cons(bstr, cons(bnd_s, cons(hdr, acc))))))
                    else:
                        return xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, None, is_adt, cons(bstr, cons(bnd_s, cons(hdr, acc))))

# Rust native `match` pattern check & compiler
# Check whether a pattern can be lowered to a native Rust `match` arm (literals, wildcards, `or`,
# structs/ADT variants).
def xar_rust_pat_ok_in_p(pat, env, stbl, is_last):
    if ((pat is None) or
        al_eq(pat, True) or
        numberp(pat) or
        al_truthy(xar_finite_f64_p(pat)) or
        stringp(pat)):
        return True
    elif symbolp(pat):
        nm = str(pat)
        return (
            True
            if al_equal(nm, "_")
            else (
                True
                if al_equal(nm, "nil")
                else (True if al_equal(nm, "t") else al_or(xar_adt_zero_field_in_p(pat, env, stbl), lambda: is_last))
            )
        )
    elif (not pairp(pat)):
        return None
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit")))):
        return None
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            return (
                xar_rust_pats_ok_in_p(args, env, stbl, is_last)
                if al_truthy(xar_or_same_vars_in_p(args, env, stbl))
                else None
            )
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            return (
                xar_rust_pats_ok_in_p(args, env, stbl, True)
                if al_num_eq(xar_proper_list_len(args), xar_proper_list_len(xar_stbl_get_fields_in(hn, env, stbl)))
                else None
            )
        else:
            return None
    else:
        return None

# Verify that every sub-pattern in a list is eligible for native Rust `match` compilation.
def xar_rust_pats_ok_in_p(ps, env, stbl, is_last):
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif al_truthy(xar_rust_pat_ok_in_p(head(ps), env, stbl, is_last)):
        return xar_rust_pats_ok_in_p(tail(ps), env, stbl, is_last)
    else:
        return None

# Determine whether all clauses of a `match` can use native Rust `match` syntax rather than an
# `if`/`else if` fallback.
def xar_rust_match_all_ok_in_p(clauses, env, stbl):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return None
        else:
            pat, has_g, _g, _b = xar_split_match_clause(cl)
            if al_truthy(xar_rust_pat_ok_in_p(pat, env, stbl, (True if (rem is None) else has_g))):
                return xar_rust_match_all_ok_in_p(rem, env, stbl)
            else:
                return None

# Compile a pattern into native Rust `match` pattern syntax, qualifying ADT variants with
# `Enum::Variant`.
def xar_rust_compile_pat_in(pat, env, stbl, shared):
    if (pat is None):
        return ("None", env)
    elif al_eq(pat, True):
        return ("true", env)
    elif (numberp(pat) or f64p(pat)):
        return (xar_num_lit(pat, "rust"), env)
    elif stringp(pat):
        return (xar_escape_str(pat), env)
    elif symbolp(pat):
        nm = str(pat)
        if al_equal(nm, "_"):
            return ("_", env)
        elif al_equal(nm, "nil"):
            return ("None", env)
        elif al_equal(nm, "t"):
            return ("true", env)
        elif al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)):
            ak, _bk, _m, tmod = xar_resolve_adt_var(nm, env, stbl)
            kw = xar_stbl_kw(stbl, "rust")
            sname = xar_lookup_pascal_in(nm, env, stbl, kw, "rust")
            enum_raw = stbl.get(ak)
            enum_key = (enum_raw if (tmod is None) else (tmod + "/" + enum_raw))
            return ((xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust") + "::" + sname), env)
        elif ((not (shared is None)) and (nm in shared)):
            return (shared.get(nm), env)
        else:
            vn, env2 = xar_env_alloc(pat, env, "rust", True)
            return (vn, env2)
    elif (pairp(pat) and symbolp(head(pat))):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            if (args is None):
                return ("_", env)
            else:
                p0, env1 = xar_rust_compile_pat_in(head(args), env, stbl, shared)
                v0 = xar_pat_bind_vars_in(head(args), env, stbl, {})
                or_sh = xar_shared_add_vars(map_keys(v0), xar_env_rmap(env1), ({} if (shared is None) else shared))
                ps, env2 = xar_rust_compile_pat_list_in(tail(args), env1, stbl, or_sh, [p0])
                return (string_join(ps, " | "), env2)
        else:
            ak, _bk, _m, tmod = xar_resolve_adt_var(hn, env, stbl)
            kw = xar_stbl_kw(stbl, "rust")
            sname = xar_lookup_pascal_in(hn, env, stbl, kw, "rust")
            ctor = (
                (
                    lambda enum_raw:
                        (
                            lambda enum_key:
                                (xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust") + "::" + sname)
                        )((enum_raw if (tmod is None) else (tmod + "/" + enum_raw)))
                )(stbl.get(ak))
                if (not (ak is None))
                else sname
            )
            if ((ak is None) and al_truthy(xar_stbl_has_in_p(hn, env, stbl))):
                return xar_rust_compile_struct_pat(sname, xar_stbl_get_fields_in(hn, env, stbl), args, env, stbl, shared, kw)
            else:
                ps, env2 = xar_rust_compile_pat_list_in(args, env, stbl, shared, None)
                if ((not (ak is None)) and (ps is None)):
                    return (ctor, env2)
                else:
                    return ((ctor + "(" + string_join(ps, ", ") + ")"), env2)
    else:
        return ("_", env)

# Compile the `field: subpattern` items of a Rust braced struct pattern, threading lexical variable
# allocations across sub-patterns.
def xar_rust_struct_pat_items(fields, args, env, stbl, shared, kw, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return (reverse(acc), env)
    else:
        ps, env2 = xar_rust_compile_pat_in(head(args), env, stbl, shared)
        fnm = xar_sanitize_ident(str(head(fields)), "rust", kw)
        item = (fnm if al_equal(fnm, ps) else (fnm + ": " + ps))
        return xar_rust_struct_pat_items(tail(fields), tail(args), env2, stbl, shared, kw, cons(item, acc))

# Render a declared struct as a Rust braced `Name { field: pat, .. }` pattern, since rendered Alien
# structs are named-field structs and never tuple structs.
def xar_rust_compile_struct_pat(sname, fields, args, env, stbl, shared, kw):
    items, env2 = xar_rust_struct_pat_items(fields, args, env, stbl, shared, kw, None)
    partial = al_bool((xar_proper_list_len(args) < xar_proper_list_len(fields)))
    all = (append(items, [".."]) if al_truthy(partial) else items)
    if (all is None):
        return ((sname + " {}"), env2)
    else:
        return ((sname + " { " + string_join(all, ", ") + " }"), env2)

# Compile a list of sub-patterns for Rust `match`, threading lexical variable allocations.
def xar_rust_compile_pat_list_in(pats, env, stbl, shared, acc):
    if (not pairp(pats)):
        return (reverse(acc), env)
    else:
        ps, env2 = xar_rust_compile_pat_in(head(pats), env, stbl, shared)
        return xar_rust_compile_pat_list_in(tail(pats), env2, stbl, shared, cons(ps, acc))

def xar_rust_compile_pat(pat, env, stbl):
    return xar_rust_compile_pat_in(pat, env, stbl, None)

# Emit Rust `match` arms with optional `if` guards and an exhaustive `_ => ...` fallback when the
# last arm is guarded.
def xar_render_rust_match_clauses(clauses, mode, lvl, env, stbl, is_adt, last_guarded, acc):
    if (not pairp(clauses)):
        acc2 = (
            cons((xar_indent(lvl) + "_ => " + ("{}\n" if al_equal(mode, "void") else "None\n")), acc)
            if al_truthy(last_guarded)
            else acc
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_rust_match_clauses(rem, mode, lvl, env, stbl, is_adt, last_guarded, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
            pstr, env2 = (("_", env) if al_truthy(is_wild) else xar_rust_compile_pat(pat, env, stbl))
            stbl2 = (
                xar_stbl_clear_match_scrut(stbl)
                if al_truthy(is_wild)
                else xar_stbl_pat_tys(stbl, pat, env, "rust")
            )
            pad = xar_indent(lvl)
            gpart = ((" if " + xar_render_cond(guard, env2, stbl2, "rust")) if al_truthy(has_g) else "")
            hdr = (pad + pstr + gpart + " => {\n")
            b1 = ([None] if (raw_body is None) else raw_body)
            bstr = xar_render_stmts(b1, mode, al_wrap((lvl + 1)), env2, stbl2, "rust", None)
            endb = (pad + "}\n")
            return xar_render_rust_match_clauses(rem, mode, lvl, env, stbl, is_adt, has_g, cons(endb, cons(bstr, cons(hdr, acc))))

