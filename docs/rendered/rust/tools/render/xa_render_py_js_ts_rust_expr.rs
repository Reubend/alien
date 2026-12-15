// [Alien pure view (rust) | 178 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Return true when `x` equals any of the given string literals (evaluating `x` once).
// macro
pub fn xar_pjtr_m_str_in(x: Val, strs: Val) -> Val {
    let go = (|self_, v, xs, acc| {
        if xs.is_none() {
            reverse(acc)
        } else {
            self_(self_, v, tail(xs), cons(vec![sym("equal"), v, head(xs)], acc))
        }
    });
    vec![sym("let"), vec![vec![sym("x#"), x]], vec![sym("or"), unquote_splicing(go(go, sym("x#"), strs, None))]]
}

/// Dispatch string `x` against `((s1 s2 ...) body...)`, `(s body...)`, or `(else body...)` clauses.
// macro
pub fn xar_pjtr_m_str_case(x: Val, clauses: Val) -> Val {
    let mk_test = (|self_, v, ks, acc| {
        if ks.is_none() {
            let rs = reverse(acc);
            if tail(rs).is_none() {
                head(rs)
            } else {
                vec![sym("or"), unquote_splicing(rs)]
            }
        } else {
            self_(self_, v, tail(ks), cons(vec![sym("equal"), v, head(ks)], acc))
        }
    });
    let go = (|self_, v, cls, acc| {
        if cls.is_none() {
            reverse(acc)
        } else {
            let cl = head(cls);
            let k = head(cl);
            let body = tail(cl);
            let tst = (if al_eq(k, sym("else")) { true } else { (if pairp(k) { mk_test(mk_test, v, k, None) } else { vec![sym("equal"), v, k] }) });
            self_(self_, v, tail(cls), cons(vec![tst, unquote_splicing(body)], acc))
        }
    });
    vec![sym("let"), vec![vec![sym("x#"), x]], vec![sym("cond"), unquote_splicing(go(go, sym("x#"), clauses, None))]]
}

/// Concatenate prelude snippets for each `(key code-expr)` whose `key` is present in `used`.
// macro
pub fn xar_pjtr_m_prelude(used: Val, pairs: Val) -> Val {
    let go = (|self_, u, ps, acc| {
        if ps.is_none() {
            reverse(acc)
        } else {
            let p = head(ps);
            self_(self_, u, tail(ps), cons(vec![sym("if"), vec![sym("has"), u, head(p)], head(tail(p)), ""], acc))
        }
    });
    vec![sym("let"), vec![vec![sym("u#"), used]], vec![sym("cat"), unquote_splicing(go(go, sym("u#"), pairs, None))]]
}

/// Render Alien `nil` as `null` in JS/TS and `None` in Python/Rust.
pub fn xar_lit_nil(lang: Val) -> Val {
    if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        "null"
    } else {
        "None"
    }
}

/// Render Alien `t` as `True` in Python and `true` in JS/TS/Rust.
pub fn xar_lit_true(lang: Val) -> Val {
    if (lang == "py") {
        "True"
    } else {
        "true"
    }
}

/// Render boolean false as `False` in Python and `false` in JS/TS/Rust.
pub fn xar_lit_false(lang: Val) -> Val {
    if (lang == "py") {
        "False"
    } else {
        "false"
    }
}

/// Integer literal: exact in every target.  In JS/TS every Alien integer is a BigInt (`123n`) so arithmetic
/// never silently loses precision; in Rust a literal beyond i64 is an `i128` literal and one beyond i128 is a
/// `compile_error!`, so a too-wide literal never compiles to a wrong value.
pub fn xar_render_int_lit(q: Val, lang: Val) -> Val {
    if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        concat(q.to_string(), "n")
    } else if (lang == "rust") {
        if ((q > 170141183460469231731687303715884105727i128) ||
            (q < -170141183460469231731687303715884105728i128)) {
            concat("compile_error!(\"Alien integer literal ", q.to_string(), " exceeds the Rust view's i128 range\")")
        } else if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
            concat(q.to_string(), "i128")
        } else {
            q.to_string()
        }
    } else {
        q.to_string()
    }
}

/// Identify Alien primitive heads guaranteed to yield booleans (`t`/`nil`) so `and`/`or` rendering can emit native boolean operators safely.
pub fn xar_bool_head_p(hn: Val) -> Val {
    xar_pjtr_m_str_in(hn, "<", "<=", ">", ">=", "=", "fx<", "fx<=", "fx>", "fx>=", "fx=", "f64<", "f64>", "f64<=", "f64>=", "f64=", "f64p", "f64-vecp", "f32-vecp", "eq", "equal", "null", "not", "numberp", "pairp", "symbolp", "stringp", "vecp", "mapp", "map-has", "has", "i64-vecp", "i32-vecp", "u8-vecp")
}

/// True when EXPR statically yields t/nil only (so host truthiness is faithful).
pub fn xar_static_bool_p(expr: Val, env: Val) -> Val {
    if al_eq(expr, true) {
        xar_env_rmap(env).get("t").is_none()
    } else if (!pairp(expr)) {
        None
    } else if (!symbolp(head(expr))) {
        None
    } else {
        let hn = head(expr).to_string();
        if (!xar_env_rmap(env).get(hn).is_none()) {
            None
        } else if al_truthy(&(xar_str_eq2(hn, "and", "or"))) {
            if al_truthy(&(xar_proper_list_p(tail(expr)))) {
                xar_all_static_bool_p(tail(expr), env)
            } else {
                None
            }
        } else {
            xar_bool_head_p(hn)
        }
    }
}

/// Wrap a rendered expression in `al_truthy(...)` to enforce Alien truthiness (only `nil` is false;
/// `0`, `""`, `[]` are truthy). Rust takes it by reference so the operand stays usable afterwards.
pub fn xar_truthy_call(s: Val, lang: Val) -> Val {
    if (lang == "rust") {
        concat("al_truthy(&(", s, "))")
    } else {
        concat("al_truthy(", s, ")")
    }
}

/// Negate a rendered boolean condition using Python `not` or JS/TS/Rust `!`.
pub fn xar_not_str(s: Val, lang: Val) -> Val {
    if (lang == "py") {
        concat("(not ", s, ")")
    } else {
        concat("(!", xar_wrap_recv(s), ")")
    }
}

/// Map logical `and`/`or` to `and`/`or` in Python and `&&`/`||` in JS/TS/Rust.
pub fn xar_cond_op(hn: Val, lang: Val) -> Val {
    if (hn == "and") {
        if (lang == "py") {
            "and"
        } else {
            "&&"
        }
    } else if (lang == "py") {
        "or"
    } else {
        "||"
    }
}

/// Render a list of operand expressions as host boolean conditions for short-circuit `and`/`or`.
pub fn xar_render_cond_list(xs: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xar_render_cond_list(tail(xs), env, stbl, lang, cons(xar_render_cond(head(xs), env, stbl, lang), acc))
    }
}

/// Return true when `hn` is a numeric/fixnum/f64 comparison operator.
pub fn xar_cmp_head_p(hn: Val) -> Val {
    xar_pjtr_m_str_in(hn, "=", "fx=", "f64=", "<", "fx<", "f64<", "<=", "fx<=", "f64<=", ">", "fx>", "f64>", ">=", "fx>=", "f64>=")
}

/// Wrap a native boolean expression in `al_bool(...)` for Python/JS/TS so Alien predicates yield `True`/`None` or `true`/`null`.
pub fn xar_wrap_al_bool(s: Val, lang: Val) -> Val {
    if ((lang == "py") || al_truthy(&(xar_str_eq2(lang, "js", "ts")))) {
        concat("al_bool(", s, ")")
    } else {
        s
    }
}

/// Return true when `(hn ...)` with arity `n` renders directly as a host boolean expression.
pub fn xar_raw_bool_call_p(hn: Val, n: Val) -> Val {
    al_or(
        (if al_truthy(&(xar_str_eq2(hn, "not", "null"))) { (n == 1) } else { None }),
        || al_or(
            (if al_truthy(&(xar_str_eq2(hn, "map-has", "has"))) { (n == 2) } else { None }),
            || al_or(
                if al_truthy(&(xar_pjtr_m_str_in(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"))) {
                    (n == 1)
                } else {
                    None
                },
                || (if al_truthy(&(xar_cmp_head_p(hn))) { (n >= 2) } else { None })
            )
        )
    )
}

pub fn xar_py_num_eq_chain(vals: Val, acc: Val) -> Val {
    if (vals.is_none() || tail(vals).is_none()) {
        if acc.is_none() {
            "True"
        } else if tail(acc).is_none() {
            head(acc)
        } else {
            concat("(", string_join(reverse(acc), " and "), ")")
        }
    } else {
        xar_py_num_eq_chain(tail(vals), cons(concat("al_num_eq(", head(vals), ", ", head(tail(vals)), ")"), acc))
    }
}

/// Render host-boolean primitive calls without al_bool(...) wrapper (returns nil if not such a call).
/// Used directly in condition position (xar-render-cond) and wrapped with al_bool(...) in value position
/// for py/js/ts so predicates return True/None (py) or true/null (js/ts) instead of False/false.
pub fn xar_render_raw_bool_call(hn: Val, args: Val, n: Val, env: Val, stbl: Val, lang: Val) -> Val {
    if ((hn == "not") && (n == 1)) {
        xar_not_str(xar_render_cond(head(args), env, stbl, lang), lang)
    } else if ((hn == "null") && (n == 1)) {
        let a0 = xar_render_expr(head(args), env, stbl, lang);
        if (lang == "py") {
            concat("(", a0, " is None)")
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            concat("(", a0, " === null)")
        } else {
            concat(xar_wrap_recv(a0), ".is_none()")
        }
    } else if (al_truthy(&(xar_str_eq2(hn, "map-has", "has"))) && (n == 2)) {
        let m = xar_render_expr(head(args), env, stbl, lang);
        let k = xar_render_expr(head(tail(args)), env, stbl, lang);
        if (lang == "py") {
            concat("(", k, " in ", m, ")")
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            concat(xar_wrap_recv(m), ".has(", k, ")")
        } else {
            concat(xar_wrap_recv(m), ".contains_key(", k, ")")
        }
    } else if (((hn == "i64-vecp") ||
            (hn == "f64-vecp") ||
            (hn == "f32-vecp") ||
            (hn == "i32-vecp") ||
            (hn == "u8-vecp")) &&
        (n == 1)) {
        let v = xar_render_expr(head(args), env, stbl, lang);
        let js_ctor = (if (hn == "f64-vecp") { "Float64Array" } else { (if (hn == "f32-vecp") { "Float32Array" } else { (if (hn == "i32-vecp") { "Int32Array" } else { (if (hn == "u8-vecp") { "Uint8Array" } else { None }) }) }) });
        if (lang == "py") {
            concat("isinstance(", v, ", list)")
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            if js_ctor.is_none() {
                concat("Array.isArray(", v, ")")
            } else {
                concat("(", v, " instanceof ", js_ctor, ")")
            }
        } else {
            concat(xar_sanitize_ident(hn, "rust", xar_env_kw(env)), "(", v, ")")
        }
    } else if (((hn == "=") || (hn == "fx=") || (hn == "f64=")) && (n >= 2) && (lang == "py")) {
        xar_py_num_eq_chain(xar_render_expr_list(args, env, stbl, lang, None), None)
    } else if (al_truthy(&(xar_cmp_head_p(hn))) && (n >= 2)) {
        xar_render_infix_raw(hn, args, env, stbl, lang)
    } else {
        None
    }
}

/// Render EXPR as a host-language boolean condition with Alien truthiness.
pub fn xar_render_cond(expr: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let hn = (if (pairp(expr) && symbolp(head(expr))) { head(expr).to_string() } else { "" });
    let local = (!xar_env_rmap(env).get(hn).is_none());
    let args = (if pairp(expr) { tail(expr) } else { None });
    let n = xar_proper_list_len(args);
    if al_truthy(&(xar_t18_predicate_p(expr))) {
        xar_t18_expr(expr, env, stbl, lang)
    } else if ((!al_truthy(&(local))) && (hn == "not") && (n == 1)) {
        xar_not_str(xar_render_cond(head(args), env, stbl, lang), lang)
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n >= 2)) {
        xar_fmt_bin_chain(
            xar_render_cond_list(args, env, stbl, lang, None),
            xar_cond_op(hn, lang),
            xar_lang_unit(lang),
            96
        )
    } else {
        let rb = if ((!al_truthy(&(local))) && pairp(expr) && symbolp(head(expr))) {
            xar_render_raw_bool_call(hn, args, n, env, stbl, lang)
        } else {
            None
        };
        if (!rb.is_none()) {
            rb
        } else {
            let s = xar_render_expr(expr, env, stbl, lang);
            if al_truthy(&(xar_static_bool_p(expr, env))) {
                s
            } else {
                xar_truthy_call(s, lang)
            }
        }
    }
}

/// Return true for side-effect-free atomic expressions safe to duplicate in a conditional `or`
/// expression.
pub fn xar_atom_expr_p(e: Val) -> Val {
    (symbolp(e) || (numberp(e) || (f64p(e) || (stringp(e) || (e.is_none() || al_eq(e, true))))))
}

/// Check whether every operand of an `and`/`or` chain statically produces only `t`/`nil`.
pub fn xar_all_static_bool_p(xs: Val, env: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xar_static_bool_p(head(xs), env))) {
        xar_all_static_bool_p(tail(xs), env)
    } else {
        None
    }
}

/// Format a single-branch conditional expression inline when short, or across indented lines when long or multi-line.
pub fn xar_fmt_cond_expr(fc: String, thn: String, els: String, lang: String) -> String {
    let u = xar_lang_unit(lang);
    let inline = xar_lang_case(
        lang,
        concat("(", thn, " if ", fc, " else ", els, ")"),
        concat("(", fc, " ? ", thn, " : ", els, ")"),
        concat("(if ", fc, " { ", thn, " } else { ", els, " })")
    );
    if ((inline.len() <= 96) && (string_find(inline, "\n", 0) < 0)) {
        inline
    } else {
        xar_lang_case(
            lang,
            concat("(\n", u, xar_indent_cont(thn, u), "\n", u, "if ", xar_indent_cont(fc, u), "\n", u, "else ", xar_indent_cont(els, u), "\n)"),
            concat("(\n", u, xar_indent_cont(fc, u), "\n", u, u, "? ", xar_indent_cont(thn, concat(u, u)), "\n", u, u, ": ", xar_indent_cont(els, concat(u, u)), "\n)"),
            concat("if ", xar_indent_cont(fc, u), " {\n", u, xar_indent_cont(thn, u), "\n} else {\n", u, xar_indent_cont(els, u), "\n}")
        )
    }
}

/// Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
// local
fn xar_andor_bool_tail_start(xs: Val, env: Val, idx: i64, last_nb: i64) -> i64 {
    if (!pairp(xs)) {
        al_wrap((last_nb + 1))
    } else {
        let nxt = (if al_truthy(&(xar_static_bool_p(head(xs), env))) { last_nb } else { idx });
        xar_andor_bool_tail_start(tail(xs), env, al_wrap((idx + 1)), nxt)
    }
}

/// Tail-recursively collect `and`/`or` wrapper frames left-to-right and assemble them in O(N).
// local
fn xar_render_andor_collect(hn: Val, args: Val, env: Val, stbl: Val, lang: Val, idx: i64, bt_start: i64, frames: Val) -> String {
    let first = head(args);
    let rest = tail(args);
    if (!pairp(rest)) {
        xar_andor_chain(frames, xar_render_expr(first, env, stbl, lang), lang)
    } else {
        let first_bool = xar_static_bool_p(first, env);
        let fr = (if (idx >= bt_start) { vec![sym("bool"), xar_render_expr(first, env, stbl, lang), xar_cond_op(hn, lang)] } else { (if (al_truthy(&(first_bool)) && (hn == "and")) { vec![sym("and"), xar_render_cond(first, env, stbl, lang), xar_lit_nil(lang)] } else { (if (al_truthy(&(first_bool)) && (hn == "or")) { vec![sym("or-cond"), xar_render_cond(first, env, stbl, lang), xar_lit_true(lang)] } else { (if (hn == "and") { vec![sym("and"), xar_truthy_call(xar_render_expr(first, env, stbl, lang), lang), xar_lit_nil(lang)] } else { (if al_truthy(&(xar_atom_expr_p(first))) { {
            let fs = xar_render_expr(first, env, stbl, lang);
            vec![sym("or-cond"), xar_truthy_call(fs, lang), fs]
        } } else { vec![
            sym("or-fn"),
            xar_render_expr(first, env, stbl, lang),
            xar_lang_case(lang, "lambda: ", "() => ", "|| ")
        ] }) }) }) }) });
        xar_render_andor_collect(hn, rest, env, stbl, lang, al_wrap((idx + 1)), bt_start, cons(fr, frames))
    }
}

/// Render Alien `and`/`or` forms preserving short-circuiting and value-returning semantics for 0, 1, and multi-argument calls.
pub fn xar_render_andor(hn: Val, args: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let fargs = xar_flatten_andor_args(hn, args, env);
    if (!pairp(fargs)) {
        if (hn == "and") {
            xar_lit_true(lang)
        } else {
            xar_lit_nil(lang)
        }
    } else if (!pairp(tail(fargs))) {
        xar_render_expr(head(fargs), env, stbl, lang)
    } else {
        xar_render_andor_collect(hn, fargs, env, stbl, lang, 0, xar_andor_bool_tail_start(fargs, env, 0, -1), None)
    }
}

/// Wrap a rendered integer expression to the 61-bit fixnum range.
pub fn xar_fx_wrap(s: Val) -> Val {
    concat("al_wrap(", s, ")")
}

/// Identify fixnum arithmetic/shift ops (`fx+`, `fx-`, `fx*`, `fx/`, `fxshl`) whose result must wrap
/// to signed 61-bit range.
pub fn xar_fx_wrap_op_p(hn: Val) -> Val {
    xar_pjtr_m_str_in(hn, "fx+", "fx-", "fx*", "fx/", "fxshl")
}

/// Master list of `al_*` semantics helpers and `sym` whose calls trigger conditional prelude emission
/// and identifier reservation.
pub fn xar_helper_names() -> Val {
    vec![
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
}

/// Scan rendered output for `<helper>(` occurrences to emit only the prelude helpers actually
/// referenced.
pub fn xar_helpers_used_loop(hs: Val, body: Val, acc: Val) -> Val {
    if hs.is_none() {
        reverse(acc)
    } else {
        xar_helpers_used_loop(tail(hs), body, if al_truthy(&(xar_str_contains_p(body, concat(head(hs), "(")))) {
            cons(head(hs), acc)
        } else {
            acc
        })
    }
}

/// Emit Python implementations of the referenced `al_*` and `sym` helpers preserving Alien truthiness,
/// byte strings, and 61-bit wrap.
pub fn xar_prelude_py(used: Val) -> Val {
    xar_pjtr_m_prelude(used, "sym"(concat("class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)\n", "    __slots__ = (\"name\",)\n", "    def __init__(self, name): self.name = name\n", "    def __repr__(self): return self.name\n", "_al_syms = {}\n", "def sym(s): return _al_syms.setdefault(s, _AlSym(s))\n")), "raise_err"("class AlienError(RuntimeError): pass\ndef raise_err(message): raise AlienError(message)\n"), "al_truthy"("def al_truthy(x): return x is not None and x is not False  # only nil is false (0, \"\", [] are true)\n"), "al_bool"("def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)\n"), "al_num_eq"("def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)\n"), "al_or"("def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand\n"), "al_eq"(concat("def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None\n", "    if a is b: return True\n", "    if (a is None or a is False) and (b is None or b is False): return True\n", "    return True if (type(a) is int and type(b) is int and a == b) else None\n")), "al_equal"(concat("def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None\n", "    if (a is None or a is False) and (b is None or b is False): return True\n", "    if type(a) is not type(b): return None\n", "    if type(a) is float: return True if a == b else None\n", "    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None\n", "    if isinstance(a, dict):\n", "        if len(a) != len(b): return None\n", "        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}\n", "        for k, v in a.items():\n", "            hit = bm.get((type(k), k))\n", "            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None\n", "        return True\n", "    if hasattr(a, \"__dataclass_fields__\"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None\n", "    return True if (a is b or a == b) else None\n")), "al_div"(concat("def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error\n", "    if type(a) is int and type(b) is int: return a // b\n", "    if type(a) is float and type(b) is float:\n", "        if b == 0.0:\n", "            if a == 0.0 or a != a: return float(\"nan\")\n", "            return float(\"-inf\") if ((a < 0.0) != (str(b) == \"-0.0\")) else float(\"inf\")\n", "        return a / b\n", "    raise TypeError(\"Cannot mix integer and float operands\")\n")), "al_int"(concat("def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n", "    if type(x) is int: return x\n", "    if type(x) is float:\n", "        if x != x or x == float(\"inf\") or x == float(\"-inf\"): raise ValueError(\"int of a non-finite float\")\n", "        return int(x)\n", "    if type(x) is str:\n", "        i, n = 0, len(x)\n", "        while i < n and x[i] in \" \\t\\n\\r\": i += 1\n", "        j = i + 1 if i < n and x[i] in \"+-\" else i\n", "        k = j\n", "        while k < n and \"0\" <= x[k] <= \"9\": k += 1\n", "        return int(x[i:k]) if k > j else 0\n", "    raise TypeError(\"int: unsupported operand\")\n")), "al_at"(concat("def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n", "    if v is None: return None\n", "    return v.encode(\"utf-8\", \"surrogateescape\")[i] if isinstance(v, str) else v[i]\n")), "al_len"(concat("def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count\n", "    return 0 if v is None else (len(v.encode(\"utf-8\", \"surrogateescape\")) if isinstance(v, str) else len(v))\n")), "al_sub"(concat("def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes\n", "    if not isinstance(s, str): return s[i:j]\n", "    return s.encode(\"utf-8\", \"surrogateescape\")[i:j].decode(\"utf-8\", \"surrogateescape\")\n")), "al_vec_ref"("def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error\n"), "al_map_get_or"(concat("def al_map_get_or(m, k, d):  # preserves nil values when key is present\n", "    if not isinstance(m, dict): raise TypeError(\"map-get-or: expected map\")\n", "    return m[k] if k in m else d\n")), "al_map_fold"(concat("def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry\n", "    if not callable(fn): raise TypeError(\"map-fold: expected function\")\n", "    if not isinstance(m, dict): raise TypeError(\"map-fold: expected map\")\n", "    acc = init\n", "    for k, v in m.items(): acc = fn(acc, k, v)\n", "    return acc\n")), "al_vec_get_or"(concat("def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default\n", "    if not isinstance(v, list): raise TypeError(\"vec-get-or: expected vec\")\n", "    if type(i) is not int: raise TypeError(\"index must be an integer\")\n", "    k = i + len(v) if i < 0 else i\n", "    return v[k] if 0 <= k < len(v) else d\n")), "al_list_head_or"(concat("def al_list_head_or(xs, d):  # head of list or default when empty\n", "    if xs is None: return d\n", "    if not isinstance(xs, (list, tuple)): raise TypeError(\"list-head-or: expected list\")\n", "    return d if len(xs) == 0 else xs[0]\n")), "al_wrap"("def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits\n"))
}

/// Emit JS or TypeScript implementations of the referenced `al_*` and `sym` helpers (BigInt
/// arithmetic, UTF-8 byte strings, structural `equal`).
pub fn xar_prelude_js(used: Val, ts: Val) -> Val {
    let a = (if al_truthy(&(ts)) { ": any" } else { "" });
    let r = (if al_truthy(&(ts)) { ": any" } else { "" });
    concat(if used.contains_key("sym") {
        concat("const sym = (s", (if al_truthy(&(ts)) { ": string" } else { "" }), ")", (if al_truthy(&(ts)) { ": symbol" } else { "" }), " => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name\n")
    } else {
        ""
    }, if used.contains_key("al_str") {
        concat("const al_str = (x", a, ")", (if al_truthy(&(ts)) { ": string" } else { "" }), " => (typeof x === \"symbol\" ? (Symbol.keyFor(x) ?? x.description ?? \"\") : (x === null ? \"nil\" : (x === true ? \"t\" : (x === false ? \"nil\" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n\n")
    } else {
        ""
    }, if used.contains_key("al_truthy") {
        concat("const al_truthy = (x", a, ") => x !== null && x !== undefined && x !== false; // only nil is false (0, \"\", [] are true)\n")
    } else {
        ""
    }, if used.contains_key("al_bool") {
        concat("const al_bool = (x", a, ")", r, " => (x ? true : null); // Alien predicates return true or null (nil)\n")
    } else {
        ""
    }, if used.contains_key("al_or") {
        concat("const al_or = (a", a, ", b", a, ") => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand\n")
    } else {
        ""
    }, if used.contains_key("al_eq") {
        concat("const al_eq = (a", a, ", b", a, ")", r, " => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)\n")
    } else {
        ""
    }, if used.contains_key("al_equal") {
        concat("function al_equal(a", a, ", b", a, ")", r, " { // equal: structural (NaN != NaN even in shared containers); returns true or null\n", "  if (a === null || typeof a !== \"object\") return a === b ? true : null;\n", "  if (b === null || typeof b !== \"object\") return null;\n", "  if (Array.isArray(a) !== Array.isArray(b)) return null;\n", "  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;\n", "  if (a.constructor !== b.constructor) return null;\n", "  const ka = Object.keys(a), kb = Object.keys(b);\n", "  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;\n", "}\n")
    } else {
        ""
    }, if (used.contains_key("al_at") || used.contains_key("al_len") || used.contains_key("al_sub")) {
        concat("function al_bytes(s", a, ")", r, " { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF\n", "  const out", (if al_truthy(&(ts)) { ": number[]" } else { "" }), " = [];\n", "  for (const ch of s) {\n", "    const c = ch.codePointAt(0)", (if al_truthy(&(ts)) { "!" } else { "" }), ";\n", "    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);\n", "    else for (const b of new TextEncoder().encode(ch)) out.push(b);\n", "  }\n", "  return Uint8Array.from(out);\n", "}\n")
    } else {
        ""
    }, if (used.contains_key("al_idx") ||
            used.contains_key("al_at") ||
            used.contains_key("al_sub") ||
            used.contains_key("al_vec_ref") ||
            used.contains_key("al_vec_get_or")) {
        concat("function al_idx(i", a, ")", (if al_truthy(&(ts)) { ": number" } else { "" }), " { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien\n", "  if (typeof i !== \"bigint\") throw new TypeError(\"index must be an integer\");\n", "  return Number(i);\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_at") {
        concat("function al_at(v", a, ", i", a, ")", r, " { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n", "  if (v === null) return null;\n", "  const b = typeof v === \"string\" ? al_bytes(v) : v; // strings are byte strings (UTF-8)\n", "  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);\n", "  if (k < 0 || k >= b.length) throw new Error(\"Index out of bounds\");\n", "  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_len") {
        concat("function al_len(v", a, ")", r, " { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)\n", "  if (v === null) return 0n;\n", "  return BigInt(typeof v === \"string\" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_sub") {
        concat("function al_sub(s", a, ", i", a, ", j", a, ")", r, " { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)\n", "  if (typeof s !== \"string\") return s.slice(al_idx(i), al_idx(j));\n", "  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_vec_ref") {
        concat("function al_vec_ref(v", a, ", i", a, ")", r, " { // negative i counts from the end; out of range is an error\n", "  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);\n", "  if (k < 0 || k >= v.length) throw new Error(\"Index out of bounds\");\n", "  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_map_get_or") {
        concat("function al_map_get_or(m", a, ", k", a, ", d", a, ")", r, " { // preserves nil values when key is present\n", "  if (!(m instanceof Map)) throw new TypeError(\"map-get-or: expected map\");\n", "  return m.has(k) ? m.get(k) : d;\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_map_fold") {
        concat("function al_map_fold(fn", a, ", init", a, ", m", a, ")", r, " { // unordered fold calling fn(acc, k, v) for each entry\n", "  if (typeof fn !== \"function\") throw new TypeError(\"map-fold: expected function\");\n", "  if (!(m instanceof Map)) throw new TypeError(\"map-fold: expected map\");\n", "  let acc = init;\n", "  for (const [k, v] of m.entries()) acc = fn(acc, k, v);\n", "  return acc;\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_vec_get_or") {
        concat("function al_vec_get_or(v", a, ", i", a, ", d", a, ")", r, " { // negative i counts from the end; out of range returns default\n", "  if (!Array.isArray(v)) throw new TypeError(\"vec-get-or: expected vec\");\n", "  const idx = al_idx(i);\n", "  const k = idx < 0 ? v.length + idx : idx;\n", "  return (k >= 0 && k < v.length) ? v[k] : d;\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_list_head_or") {
        concat("function al_list_head_or(xs", a, ", d", a, ")", r, " { // head of list or default\n", "  if (xs === null || xs === undefined) return d;\n", "  if (!Array.isArray(xs)) throw new TypeError(\"list-head-or: expected list\");\n", "  return xs.length === 0 ? d : xs[0];\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_int") {
        concat("function al_int(x", a, ")", r, " { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n", "  if (typeof x === \"bigint\") return x;\n", "  if (typeof x === \"number\") { if (!Number.isFinite(x)) throw new RangeError(\"int of a non-finite float\"); return BigInt(Math.trunc(x)); }\n", "  if (typeof x === \"string\") { const m = /^[ \\t\\n\\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }\n", "  throw new TypeError(\"int: unsupported operand\");\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_div") {
        concat("function al_div(a", a, ", b", a, ")", r, " { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error\n", "  if (typeof a === \"bigint\" && typeof b === \"bigint\") {\n", "    if (b === 0n) throw new Error(\"division by zero\");\n", "    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;\n", "  }\n", "  if (typeof a === \"number\" && typeof b === \"number\") return a / b;\n", "  throw new TypeError(\"Cannot mix integer and float operands\");\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_mod") {
        concat("function al_mod(a", a, ", b", a, ")", r, " { // integer floored modulo: result has the sign of b\n", "  if (typeof a !== \"bigint\" || typeof b !== \"bigint\") throw new TypeError(\"mod expects integer operands\");\n", "  if (b === 0n) throw new Error(\"division by zero\");\n", "  const m = a % b;\n", "  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;\n", "}\n")
    } else {
        ""
    }, if used.contains_key("al_wrap") {
        concat("const al_wrap = (x", a, ")", r, " => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)\n")
    } else {
        ""
    })
}

/// Emit Rust semantics comments, the `AlienTruthy` truthiness rule behind `al_truthy`/`al_or`, and the
/// `al_div`/`al_mod`/`al_wrap` helpers for any `al_*` calls present in the view.
pub fn xar_prelude_rust(used: Val) -> Val {
    concat(if (used.contains_key("al_truthy") ||
            used.contains_key("al_or") ||
            used.contains_key("al_eq") ||
            used.contains_key("al_equal") ||
            used.contains_key("al_at") ||
            used.contains_key("al_vec_ref") ||
            used.contains_key("al_map_get_or") ||
            used.contains_key("al_map_fold") ||
            used.contains_key("al_vec_get_or") ||
            used.contains_key("al_list_head_or")) {
        concat("// al_truthy(v): false only for nil (0, \"\", empty vec are true); al_or(a, f): first non-nil\n", "// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end\n", "// al_vec_ref(v, i): negative i counts from the end, out of range is an error\n", "// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default\n")
    } else {
        ""
    }, if used.contains_key("al_truthy") {
        concat("pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value\n", "impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }\n", "impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None\n", "impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien\n", "impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }\n", "impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }\n", "macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }\n", "alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);\n", "fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }\n")
    } else {
        ""
    }, if used.contains_key("al_or") {
        concat("fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand\n")
    } else {
        ""
    }, if used.contains_key("al_vec_ref") {
        concat("fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }\n")
    } else {
        ""
    }, if used.contains_key("al_div") {
        concat("fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored\n")
    } else {
        ""
    }, if used.contains_key("al_mod") {
        concat("fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored\n")
    } else {
        ""
    }, if used.contains_key("al_wrap") {
        concat("fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits\n")
    } else {
        ""
    })
}

/// Definitions for exactly the al_* helpers that BODY calls (empty when none).
/// Remove a specific helper name from a used-helper list (used to omit `sym` from Rust preludes).
pub fn xar_drop_name(xs: Val, n: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == n) {
        xar_drop_name(tail(xs), n)
    } else {
        cons(head(xs), xar_drop_name(tail(xs), n))
    }
}

/// Emit the minimal prelude block defining every `al_*`/`sym` helper called in the rendered body,
/// including transitive dependencies.
pub fn xar_render_prelude(body: Val, lang: Val) -> Val {
    let names0 = xar_helpers_used_loop(xar_helper_names(), body, None);
    let names1 = if ((lang == "py") && al_truthy(&(xar_str_contains_p(body, "_AlSym")))) {
        cons("sym", names0)
    } else {
        names0
    };
    let names = (if (lang == "rust") { xar_drop_name(names1, "sym") } else { names1 });
    let t15_pre = xar_t15_pjtr_prelude(body, lang);
    let t21_pre = xar_t21_pjtr_prelude(body, lang);
    if names.is_none() {
        concat(t15_pre, t21_pre)
    } else {
        let nset = xar_list_to_set(names);
        let used0 = (if nset.contains_key("al_or") { map_put(nset, "al_truthy", true) } else { nset });
        let used = if (used0.contains_key("al_at") ||
                used0.contains_key("al_sub") ||
                used0.contains_key("al_vec_ref") ||
                used0.contains_key("al_vec_get_or")) {
            map_put(used0, "al_idx", true)
        } else {
            used0
        };
        let cmt = (if (lang == "py") { "# " } else { "// " });
        let code = (if (lang == "py") { xar_prelude_py(used) } else { (if (lang == "js") { xar_prelude_js(used, None) } else { (if (lang == "ts") { xar_prelude_js(used, true) } else { xar_prelude_rust(used) }) }) });
        concat(t15_pre, t21_pre, cmt, "Alien semantics helpers used below\n", code, xar_pjtr_fpx_prelude(used, lang))
    }
}

/// Parenthesize negative literals or unbracketed compound expressions before attaching method/indexing
/// suffixes.
pub fn xar_wrap_recv(s: Val) -> Val {
    let n = s.len();
    if (n == 0) {
        "()"
    } else {
        let c0 = al_at(s, 0);
        if ((c0 == 45) ||
            (al_truthy(&(xar_str_contains_p(s, " "))) &&
                (!(al_truthy(&(xar_balanced_wrap_p(s, 40, 41))))) &&
                (!(al_truthy(&(xar_balanced_wrap_p(s, 91, 93))))))) {
            concat("(", s, ")")
        } else {
            s
        }
    }
}

/// Host literal for an f64: finite values print as their shortest round-trip text; +-inf (an overflowing literal such
/// as 1e999) and NaN have no bare-text form in any target language.
pub fn xar_f64_lit(x: Val, lang: Val) -> Val {
    let t0 = x.to_string();
    if (!(x == x)) {
        xar_lang_case(lang, "float('nan')", "NaN", "f64::NAN")
    } else if (t0 == "inf") {
        xar_lang_case(lang, "float('inf')", "Infinity", "f64::INFINITY")
    } else if (t0 == "-inf") {
        xar_lang_case(lang, "(-float('inf'))", "(-Infinity)", "f64::NEG_INFINITY")
    } else {
        t0
    }
}

/// Render an integer or f64 literal using BigInt `n` suffixes in JS/TS and finite/NaN/Inf host syntax
/// for floats.
pub fn xar_num_lit(x: Val, lang: Val) -> Val {
    if f64p(x) {
        xar_f64_lit(x, lang)
    } else if ((lang == "js") || (lang == "ts")) {
        xar_render_int_lit(x, lang)
    } else {
        x.to_string()
    }
}

/// Return true only for finite `f64` values (excluding NaN, `inf`, and `-inf`) that are valid in
/// native match/case patterns.
pub fn xar_finite_f64_p(x: Val) -> Val {
    if f64p(x) {
        if (x == x) {
            {
                let s = x.to_string();
                ((!(s == "inf")) && (!(s == "-inf")))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Render a quoted proper list as a host list/vec literal, or fold an improper dotted tail into nested
/// `cons(...)` calls.
pub fn xar_render_quote_list(xs: Val, lang: Val, acc: Val) -> Val {
    if xs.is_none() {
        let items = reverse(acc);
        xar_fmt_delim(
            (if (lang == "rust") { "vec![" } else { "[" }),
            "]",
            items,
            xar_lang_unit(lang),
            None,
            100
        )
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        xar_render_quote_list(tail(xs), lang, cons(xar_render_quote(head(xs), lang), acc))
    } else {
        let rhead = xar_render_quote(xs, lang);
        let rrev = acc;
        xar_fold_cons_pair(rrev, rhead)
    }
}

/// Fold reversed leading elements of a dotted pair onto a rendered tail string via nested `cons(head,
/// tail)`.
pub fn xar_fold_cons_pair(ritems: Val, tail_str: Val) -> Val {
    if ritems.is_none() {
        tail_str
    } else {
        xar_fold_cons_pair(tail(ritems), concat("cons(", head(ritems), ", ", tail_str, ")"))
    }
}

/// Render a scalar quoted Alien datum into Py/JS/TS/Rust syntax.
// local
fn xar_render_quote_atom(q: Val, lang: Val) -> String {
    if q.is_none() {
        xar_lit_nil(lang)
    } else if al_eq(q, true) {
        xar_lit_true(lang)
    } else if numberp(q) {
        xar_render_int_lit(q, lang)
    } else if f64p(q) {
        xar_f64_lit(q, lang)
    } else if stringp(q) {
        xar_escape_str(q)
    } else if symbolp(q) {
        concat("sym(", xar_escape_str(q.to_string()), ")")
    } else {
        xar_escape_str(format_sexp(q))
    }
}

/// Render any quoted Alien datum (nil, bool, int, float, string, interned `sym(...)`, vector, list, or
/// dotted pair) into host syntax iteratively without stack overflow or O(D^3) indentation blowup.
pub fn xar_render_quote(q: Val, lang: Val) -> Val {
    let opn = (if (lang == "rust") { "vec![" } else { "[" });
    let u = xar_lang_unit(lang);
    let cfg = vec![opn, "]", opn, "]", concat(opn, "]"), sym("cons"), "cons(", ", ", ")"];
    xar_render_quote_iter(
        q,
        (|a| {
            xar_render_quote_atom(a, lang)
        }),
        (|items, _is_vec| {
            xar_fmt_delim(opn, "]", items, u, None, 100)
        }),
        cfg
    )
}

/// Render a quasiquoted list into host list/vec syntax, expanding top-level splices as `*expr`/`...expr`
/// in Py/JS/TS or `unquote_splicing(expr)` in Rust and improper tails via `cons(...)`.
pub fn xar_render_qq_list(xs: Val, env: Val, stbl: Val, lang: Val, depth: Val, proper: Val, acc: Val) -> Val {
    if xs.is_none() {
        let inner = string_join(reverse(acc), ", ");
        if (lang == "rust") {
            concat("vec![", inner, "]")
        } else {
            concat("[", inner, "]")
        }
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        let it = head(xs);
        let el = if ((depth == 1) &&
                al_truthy(&(proper)) &&
                pairp(it) &&
                symbolp(head(it)) &&
                al_eq(head(it), sym("unquote-splicing")) &&
                pairp(tail(it))) {
            {
                let es = xar_render_expr(head(tail(it)), env, stbl, lang);
                if (lang == "py") {
                    concat("*", xar_wrap_recv(es))
                } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
                    concat("...", xar_wrap_recv(es))
                } else {
                    concat("unquote_splicing(", es, ")")
                }
            }
        } else {
            xar_render_qq(it, env, stbl, lang, depth)
        };
        xar_render_qq_list(tail(xs), env, stbl, lang, depth, proper, cons(el, acc))
    } else {
        xar_fold_cons_pair(acc, xar_render_qq(xs, env, stbl, lang, depth))
    }
}

/// Render a quasiquoted template while tracking nesting depth so `unquote`/`unquote-splicing` evaluate
/// only at depth 1 and quoted data never gets misparsed as host code.
pub fn xar_render_qq(q: Val, env: Val, stbl: Val, lang: Val, depth: Val) -> Val {
    if (q.is_none() || al_eq(q, true) || numberp(q) || f64p(q) || stringp(q) || symbolp(q)) {
        xar_render_quote(q, lang)
    } else if vecp(q) {
        xar_render_qq_list(xar_vec_to_list(q), env, stbl, lang, depth, true, None)
    } else if pairp(q) {
        if (symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q))) {
            if (depth == 1) {
                xar_render_expr(head(tail(q)), env, stbl, lang)
            } else {
                let inner = xar_render_qq(head(tail(q)), env, stbl, lang, al_wrap((depth - 1)));
                if (lang == "rust") {
                    concat("vec![sym(\"unquote\"), ", inner, "]")
                } else {
                    concat("[sym(\"unquote\"), ", inner, "]")
                }
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q))) {
            if (depth == 1) {
                concat("unquote_splicing(", xar_render_expr(head(tail(q)), env, stbl, lang), ")")
            } else {
                let inner = xar_render_qq(head(tail(q)), env, stbl, lang, al_wrap((depth - 1)));
                if (lang == "rust") {
                    concat("vec![sym(\"unquote-splicing\"), ", inner, "]")
                } else {
                    concat("[sym(\"unquote-splicing\"), ", inner, "]")
                }
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q))) {
            let inner = xar_render_qq(head(tail(q)), env, stbl, lang, al_wrap((depth + 1)));
            if (lang == "rust") {
                concat("vec![sym(\"quasiquote\"), ", inner, "]")
            } else {
                concat("[sym(\"quasiquote\"), ", inner, "]")
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit"))) {
            xar_render_qq_list(tail(q), env, stbl, lang, depth, xar_proper_list_p(tail(q)), None)
        } else {
            xar_render_qq_list(q, env, stbl, lang, depth, xar_proper_list_p(q), None)
        }
    } else {
        xar_escape_str(format_sexp(q))
    }
}

/// Render a list of argument expressions into host syntax strings in evaluation order.
pub fn xar_render_expr_list(xs: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        xar_render_expr_list(tail(xs), env, stbl, lang, cons(xar_render_expr(head(xs), env, stbl, lang), acc))
    } else {
        reverse(cons(xar_render_expr(xs, env, stbl, lang), acc))
    }
}

/// Map arithmetic, bitwise, comparison, and boolean builtins to their target-language infix operator
/// token.
pub fn xar_infix_op(hn: Val, lang: Val) -> Val {
    xar_pjtr_m_str_case(hn, ("+"("fx+", "f64+"))("+"), ("-"("fx-", "f64-"))("-"), ("*"("fx*", "f64*"))("*"), "/"("fx/")((if (lang == "py") { "//" } else { "/" })), "f64/"("/"), "mod"("fxmod")("%"), "fxand"("&"), "fxor"("|"), "fxxor"("^"), "fxshl"("<<"), "fxshr"(">>"), ("<"("fx<", "f64<"))("<"), ("<="("fx<=", "f64<="))("<="), (">"("fx>", "f64>"))(">"), (">="("fx>=", "f64>="))(">="), ("="("fx=", "f64=", "eq", "equal"))((if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { "===" } else { "==" })), "and"((if (lang == "py") { "and" } else { "&&" })), "or"((if (lang == "py") { "or" } else { "||" })), else_(None))
}

/// Render an infix operator expression and apply 61-bit `al_wrap` when the head is a wrapping fixnum
/// op.
pub fn xar_render_infix(hn: Val, args: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let s = xar_render_infix_raw(hn, args, env, stbl, lang);
    if (al_truthy(&(xar_fx_wrap_op_p(hn))) && (xar_proper_list_len(args) >= 1)) {
        xar_fx_wrap(s)
    } else {
        s
    }
}

/// Left-fold a floored helper call: (/ a b c) -> al_div(al_div(a, b), c)
pub fn xar_render_helper_fold(fn_: Val, vals: Val, acc: Val) -> Val {
    if vals.is_none() {
        acc
    } else {
        xar_render_helper_fold(fn_, tail(vals), concat(fn_, "(", acc, ", ", head(vals), ")"))
    }
}

/// Expand a 3+ operand comparison into pairwise `&&` conjunctions for JS/TS/Rust (Rust forbids chained `<`; JS/TS mis-evaluate them).
// local
fn xar_render_cmp_chain(op: String, vals: Val, acc: Val) -> String {
    if (vals.is_none() || tail(vals).is_none()) {
        concat("(", string_join(reverse(acc), " && "), ")")
    } else {
        xar_render_cmp_chain(op, tail(vals), cons(concat("(", head(vals), " ", op, " ", head(tail(vals)), ")"), acc))
    }
}

/// Render 0-ary identity, unary negation/pass-through, or n-ary parenthesized infix chains for
/// operator builtins.
pub fn xar_render_infix_raw(hn: Val, args: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let op = xar_infix_op(hn, lang);
    let n = xar_proper_list_len(args);
    if (n == 0) {
        xar_pjtr_m_str_case(hn, "+"("fx+")(xar_render_int_lit(0, lang)), "f64+"("0.0"), "*"("fx*")(xar_render_int_lit(1, lang)), "f64*"("1.0"), "and"(xar_lit_true(lang)), "or"(xar_lit_nil(lang)), else_(concat(xar_sanitize_ident(hn, lang, xar_env_kw(env)), "()")))
    } else if (n == 1) {
        let a0 = xar_render_expr(head(args), env, stbl, lang);
        if al_truthy(&(xar_pjtr_m_str_in(hn, "-", "fx-", "f64-"))) {
            concat("(-", xar_wrap_recv(a0), ")")
        } else if al_truthy(&(xar_pjtr_m_str_in(hn, "+", "fx+", "f64+", "*", "fx*", "f64*", "and", "or"))) {
            a0
        } else {
            concat(xar_sanitize_ident(hn, lang, xar_env_kw(env)), "(", a0, ")")
        }
    } else if (al_truthy(&(xar_str_eq2(hn, "fxshl", "fxshr"))) && (n == 2)) {
        let a0 = xar_render_expr(head(args), env, stbl, lang);
        let a1_ast = head(tail(args));
        let a1 = xar_render_expr(a1_ast, env, stbl, lang);
        let rhs = if (numberp(a1_ast) && (a1_ast >= 0) && (a1_ast <= 63)) {
            a1
        } else {
            concat("(", a1, " & ", xar_render_int_lit(63, lang), ")")
        };
        concat("(", a0, " ", op, " ", rhs, ")")
    } else if (al_truthy(&(xar_cmp_head_p(hn))) && (n >= 3) && (!(lang == "py"))) {
        xar_render_cmp_chain(op, xar_render_expr_list(args, env, stbl, lang, None), None)
    } else {
        concat("(", string_join(xar_render_expr_list(args, env, stbl, lang, None), concat(" ", op, " ")), ")")
    }
}

/// Tail-recursively lower a value-position `(cond ...)` into O(N)-assembled host ternary/if-expressions.
// local
fn xar_render_cond_expr_tail(clauses: Val, env: Val, stbl: Val, lang: Val, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> String {
    if (!pairp(clauses)) {
        bytes_concat(xar_chain_rev_append(rev_pfxs, cons(xar_lit_nil(lang), sfxs)))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_cond_expr_tail(rem, env, stbl, lang, rev_pfxs, sfxs)
        } else {
            let test = head(cl);
            let body = tail(cl);
            let bexpr = (if body.is_none() { xar_render_expr(test, env, stbl, lang) } else { (if tail(body).is_none() { xar_render_expr(head(body), env, stbl, lang) } else { xar_render_progn_expr(body, env, stbl, lang) }) });
            if ((al_eq(test, true) && xar_env_rmap(env).get("t").is_none()) ||
                (pairp(test) && al_eq(head(test), sym("quote")) && al_eq(head(tail(test)), true))) {
                bytes_concat(xar_chain_rev_append(rev_pfxs, cons(bexpr, sfxs)))
            } else {
                let tc = xar_render_cond(test, env, stbl, lang);
                let pfx = xar_lang_case(
                    lang,
                    concat("(", bexpr, " if ", tc, " else "),
                    concat("(", tc, " ? ", bexpr, " : "),
                    concat("(if ", tc, " { ", bexpr, " } else { ")
                );
                let sfx = xar_lang_case(lang, ")", ")", " })");
                xar_render_cond_expr_tail(rem, env, stbl, lang, cons(pfx, rev_pfxs), cons(sfx, sfxs))
            }
        }
    }
}

/// Lower a value-position `(cond ...)` into nested host ternary/if-expressions with Alien truthiness.
pub fn xar_render_cond_expr_loop(clauses: Val, env: Val, stbl: Val, lang: Val) -> Val {
    xar_render_cond_expr_tail(clauses, env, stbl, lang, None, None)
}

/// Lower a value-position `(progn ...)` into a Python tuple-slice `(...)[-1]`, JS IIFE, or Rust block
/// expression.
pub fn xar_render_progn_expr(exprs: Val, env: Val, stbl: Val, lang: Val) -> Val {
    if exprs.is_none() {
        xar_lit_nil(lang)
    } else if tail(exprs).is_none() {
        xar_render_expr(head(exprs), env, stbl, lang)
    } else {
        xar_lang_case(
            lang,
            {
                let vals = xar_render_expr_list(exprs, env, stbl, lang, None);
                concat("(", string_join(vals, ", "), ")[-1]")
            },
            {
                let bstr = xar_render_stmts(exprs, "ret", 1, env, stbl, lang, None);
                concat("(() => {\n", bstr, "})()")
            },
            {
                let bstr = xar_render_stmts(exprs, "ret", 1, env, stbl, lang, None);
                concat("{\n", bstr, "}")
            }
        )
    }
}

/// Allocate unique Python lambda parameter names for `mv-let`/`bind` targets so duplicate binders stay
/// valid Python.
pub fn xar_py_bind_unique(syms: Val, env: Val, lang: Val, acc: Val) -> Val {
    if syms.is_none() {
        (reverse(acc), env)
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(syms));
        let (nm, env2) = xar_env_alloc_wild(sym_2, env, lang, true);
        xar_py_bind_unique(tail(syms), env2, lang, cons(nm, acc))
    }
}

/// Evaluate `let` RHS expressions against the outer scope while allocating fresh Python lambda
/// parameters for parallel binding.
pub fn xar_py_let_expr_prep(bnds: Val, outer_env: Val, env: Val, stbl: Val, acc_ps: Val, acc_as: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc_ps), reverse(acc_as), env)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_render_expr(rhs, outer_env, stbl, "py");
        let (sym_2, _ht, _ty) = xar_split_let_lhs(lhs);
        let (nm, env2) = xar_env_alloc_wild(sym_2, env, "py", true);
        xar_py_let_expr_prep(tail(bnds), outer_env, env2, stbl, cons(nm, acc_ps), cons(rstr, acc_as))
    }
}

/// Format an immediately invoked Python lambda inline when short, or across indented lines when long.
pub fn xar_py_fmt_iife_lambda(ps_s: String, body_s: String, arg_s: String) -> String {
    let inline = concat("(lambda ", ps_s, ": ", body_s, ")(", arg_s, ")");
    if ((inline.len() <= 96) && (string_find(inline, "\n", 0) < 0)) {
        inline
    } else {
        concat("(\n    lambda ", ps_s, ":\n        ", xar_indent_cont(body_s, "        "), "\n)(", xar_indent_cont(arg_s, "    "), ")")
    }
}

/// Tail-recursively peel nested single-form Python expression `(let ...)`/`(let* ...)` chains into O(N) IIFE frames.
// local
fn xar_py_let_chain_body(body: Val, env: Val, stbl: Val, frames: Val) -> String {
    if (pairp(body) &&
        tail(body).is_none() &&
        pairp(head(body)) &&
        symbolp(caar(body)) &&
        pairp(cdar(body)) &&
        xar_env_rmap(env).get(caar(body).to_string()).is_none()) {
        let e = head(body);
        let hn = head(e).to_string();
        let args = tail(e);
        let bnds = head(args);
        let ebody = (if tail(args).is_none() { vec![None] } else { tail(args) });
        if (hn == "let") {
            xar_py_let_expr_tail(bnds, ebody, env, stbl, frames)
        } else if (hn == "let*") {
            xar_py_letstar_expr_tail(bnds, ebody, env, stbl, frames)
        } else {
            xar_py_iife_chain(frames, xar_render_progn_expr(body, env, stbl, "py"))
        }
    } else {
        xar_py_iife_chain(frames, xar_render_progn_expr(body, env, stbl, "py"))
    }
}

/// Tail-recursively lower Python expression `(let ...)` onto accumulated IIFE frames.
// local
fn xar_py_let_expr_tail(bnds: Val, body: Val, env: Val, stbl: Val, frames: Val) -> String {
    if ((!al_truthy(&(xar_proper_list_p(bnds)))) || bnds.is_none()) {
        xar_py_let_chain_body(body, env, stbl, frames)
    } else {
        let (ps, as_, env2) = xar_py_let_expr_prep(bnds, env, env, stbl, None, None);
        xar_py_let_chain_body(body, env2, stbl, cons(vec![string_join(ps, ", "), string_join(as_, ", ")], frames))
    }
}

/// Lower expression-position `(let ...)` in Python to an immediately invoked lambda preserving
/// parallel binding semantics.
pub fn xar_py_let_expr(bnds: Val, body: Val, env: Val, stbl: Val) -> Val {
    xar_py_let_expr_tail(bnds, body, env, stbl, None)
}

/// Tail-recursively lower Python expression `(let* ...)` bindings onto accumulated IIFE frames.
// local
fn xar_py_letstar_expr_tail(bnds: Val, body: Val, env: Val, stbl: Val, frames: Val) -> String {
    if (bnds.is_none() || (!pairp(bnds))) {
        xar_py_let_chain_body(body, env, stbl, frames)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_render_expr(rhs, env, stbl, "py");
        let (sym_2, _ht, _ty) = xar_split_let_lhs(lhs);
        let (nm, env2) = xar_env_alloc_wild(sym_2, env, "py", true);
        xar_py_letstar_expr_tail(tail(bnds), body, env2, stbl, cons(vec![nm, rstr], frames))
    }
}

/// Lower expression-position `(let* ...)` in Python to nested immediately invoked lambdas preserving
/// sequential scoping.
pub fn xar_py_letstar_expr(bnds: Val, body: Val, env: Val, stbl: Val) -> Val {
    xar_py_letstar_expr_tail(bnds, body, env, stbl, None)
}

/// Lower expression-position `(mv-let ...)`/`(bind ...)` in Python via direct call for 1-var or starred tuple unpacking for multi-var.
pub fn xar_py_mvlet_expr(vars: Val, prod: Val, body: Val, env: Val, stbl: Val) -> Val {
    let pstr = xar_render_expr(prod, env, stbl, "py");
    if (vars.is_none() || (!al_truthy(&(xar_proper_list_p(vars))))) {
        concat("(", pstr, ", ", xar_render_progn_expr(body, env, stbl, "py"), ")[-1]")
    } else {
        let (ps, env2) = xar_py_bind_unique(vars, env, "py", None);
        let bstr = xar_render_progn_expr(body, env2, stbl, "py");
        if tail(ps).is_none() {
            xar_py_fmt_iife_lambda(head(ps), bstr, pstr)
        } else {
            xar_py_fmt_iife_lambda(string_join(ps, ", "), bstr, concat("*(", pstr, ")"))
        }
    }
}

/// The default clause of `case` is keyed `else` or `t` (`otherwise` is an ordinary key in Alien).
pub fn xar_case_default_p(kpat: Val) -> Val {
    (al_eq(kpat, sym("else")) || al_eq(kpat, true))
}

/// A clause key of nil is an empty key list: it never matches (Alien `case`). Reject improper key
/// lists cleanly instead of crashing downstream iterators.
pub fn xar_case_keys(kpat: Val) -> Val {
    if kpat.is_none() {
        None
    } else if pairp(kpat) {
        if al_truthy(&(xar_proper_list_p(kpat))) {
            kpat
        } else {
            panic!("{}", "case clause key list must be a proper list");
        }
    } else {
        vec![kpat]
    }
}

/// Build a Python `or`-chain comparing a `case` key temporary against all keys in a clause (or `False`
/// for an empty key list).
pub fn xar_py_case_key_cond(kvar: Val, keys: Val, env: Val) -> Val {
    if (!pairp(keys)) {
        "False"
    } else {
        let checks = xar_py_case_key_checks(kvar, keys, env, None);
        string_join(checks, " or ")
    }
}

/// Build individual `kvar == <quoted-key>` equality checks for a Python expression-mode `case` clause.
pub fn xar_py_case_key_checks(kvar: Val, keys: Val, env: Val, acc: Val) -> Val {
    if (!pairp(keys)) {
        reverse(acc)
    } else {
        let kstr = xar_render_quote(head(keys), "py");
        xar_py_case_key_checks(kvar, tail(keys), env, cons(concat("al_equal(", kvar, ", ", kstr, ")"), acc))
    }
}

/// Tail-recursively lower expression-position `(case ...)` in Python into O(N)-assembled ternary chains.
// local
fn xar_py_case_expr_tail(kvar: Val, clauses: Val, env: Val, stbl: Val, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> String {
    if (!pairp(clauses)) {
        bytes_concat(xar_chain_rev_append(rev_pfxs, cons("None", sfxs)))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_py_case_expr_tail(kvar, rem, env, stbl, rev_pfxs, sfxs)
        } else {
            let kpat = head(cl);
            let body = tail(cl);
            let bstr = xar_render_progn_expr(body, env, stbl, "py");
            if al_truthy(&(xar_case_default_p(kpat))) {
                bytes_concat(xar_chain_rev_append(rev_pfxs, cons(bstr, sfxs)))
            } else {
                let keys = xar_case_keys(kpat);
                let cond_s = xar_py_case_key_cond(kvar, keys, env);
                xar_py_case_expr_tail(kvar, rem, env, stbl, cons(concat("(", bstr, " if ", cond_s, " else "), rev_pfxs), cons(")", sfxs))
            }
        }
    }
}

/// Lower expression-position `(case ...)` in Python to nested ternary expressions respecting
/// `else`/`t` defaults.
pub fn xar_py_case_expr_loop(kvar: Val, clauses: Val, env: Val, stbl: Val) -> Val {
    xar_py_case_expr_tail(kvar, clauses, env, stbl, None, None)
}

/// Format untyped lambda parameters with target-native variadic prefixes (`*xs` in Py, `...xs` in JS/TS).
pub fn xar_fmt_untyped_params(ps: Val, has_rest: Val, lang: Val, acc: Val) -> Val {
    if ps.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(ps);
        let is_last = tail(ps).is_none();
        let entry = (if (al_truthy(&(has_rest)) && al_truthy(&(is_last)) && (lang == "py")) { concat("*", nm) } else { (if (al_truthy(&(has_rest)) && al_truthy(&(is_last)) && al_truthy(&(xar_str_eq2(lang, "js", "ts")))) { concat("...", nm) } else { nm }) });
        xar_fmt_untyped_params(tail(ps), has_rest, lang, cons(entry, acc))
    }
}

/// Format TypeScript typed lambda parameters, defaulting untyped parameters to `any` and handling trailing `&rest`.
pub fn xar_fmt_ts_lambda_params(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let et = (if ty.is_none() { "any" } else { ty });
        let is_rest = (if al_truthy(&(has_rest)) { tail(pnames).is_none() } else { None });
        let entry = if al_truthy(&(is_rest)) {
            {
                let arr = if (al_truthy(&(xar_str_contains_p(et, "=>"))) ||
                        al_truthy(&(xar_str_contains_p(et, " | "))) ||
                        ((et.len() >= 9) &&
                            ((&et[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "readonly "))) {
                    concat("readonly (", et, ")[]")
                } else {
                    concat("readonly ", et, "[]")
                };
                concat("...", nm, ": ", arr)
            }
        } else {
            concat(nm, ": ", et)
        };
        xar_fmt_ts_lambda_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Format Rust closure parameters with optional `: Type` annotations, leaving untyped parameters inferred.
pub fn xar_fmt_rust_lambda_params(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let is_rest = (if al_truthy(&(has_rest)) { tail(pnames).is_none() } else { None });
        let entry = (if ty.is_none() { nm } else { (if al_truthy(&(is_rest)) { concat(nm, ": Vec<", ty, ">") } else { concat(nm, ": ", ty) }) });
        xar_fmt_rust_lambda_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Render an anonymous `(lambda ((x T) y) [-> RetType] body...)` as a Python lambda, JS/TS arrow function, or Rust closure.
pub fn xar_render_lambda_expr(params: Val, rest: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let (has_ret, raw_ret, body) = xar_split_defun_body(rest);
    let stbl_p = xar_stbl_rust_dyn(stbl, lang);
    let (ps, ptys, has_rest, env2) = xar_bind_typed_params_loop(params, env, stbl_p, lang, None, None);
    let (ret_ty_expr, _hrp, _rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_p, xar_eff_tpset(None, stbl_p), xar_env_to_mod_ctx(env))
} else {
    (None, None, None)
};
    if (lang == "py") {
        let pstr = xar_fmt_untyped_params(ps, has_rest, lang, None);
        let bstr = xar_render_progn_expr(body, env2, stbl, lang);
        concat("(lambda ", pstr, ": ", bstr, ")")
    } else if (lang == "js") {
        let pstr = xar_fmt_untyped_params(ps, has_rest, lang, None);
        let b1 = (if body.is_none() { vec![None] } else { body });
        let bstr = xar_render_stmts(b1, "ret", 1, env2, stbl, lang, None);
        concat("((", pstr, ") => {\n", bstr, "})")
    } else if (lang == "ts") {
        let typed = (if al_truthy(&(has_ret)) { has_ret } else { xar_any_bounds_p(ptys) });
        let pstr = if al_truthy(&(typed)) {
            xar_fmt_ts_lambda_params(ps, ptys, has_rest, None)
        } else {
            xar_fmt_untyped_params(ps, has_rest, lang, None)
        };
        let rstr = if al_truthy(&(has_ret)) {
            concat(": ", xar_render_type_in(ret_ty_expr, "ts", xar_env_kw(env), env2, stbl))
        } else {
            ""
        };
        let b1 = (if body.is_none() { vec![None] } else { body });
        let bstr = xar_render_stmts(b1, "ret", 1, env2, xar_t15_pjtr_lambda_tys(stbl, params, "ts"), lang, None);
        concat("((", pstr, ")", rstr, " => {\n", bstr, "})")
    } else {
        let typed = (if al_truthy(&(has_ret)) { has_ret } else { xar_any_bounds_p(ptys) });
        let pstr = if al_truthy(&(typed)) {
            xar_fmt_rust_lambda_params(ps, ptys, has_rest, None)
        } else {
            xar_fmt_untyped_params(ps, has_rest, lang, None)
        };
        let rstr = if al_truthy(&(has_ret)) {
            concat(" -> ", xar_render_type_in(ret_ty_expr, "rust", xar_env_kw(env), env2, stbl_p))
        } else {
            ""
        };
        let stbl_b = xar_stbl_lambda_tys(stbl, params, "rust");
        let b1 = (if body.is_none() { vec![None] } else { body });
        let bstr = xar_render_stmts(b1, "ret", 1, env2, stbl_b, lang, None);
        concat("(|", pstr, "|", rstr, " {\n", bstr, "})")
    }
}

/// Lower compound special forms (`let`, `let*`, `mv-let`, `case`, `match`, `recv-match`, `progn`,
/// `cond`, `lambda`, `error`, `catch-return`) in expression position.
pub fn xar_render_compound_expr(expr: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let hd = head(expr);
    let args = tail(expr);
    let hn = hd.to_string();
    if (al_truthy(&(xar_pjtr_m_str_in(hn, "let", "par-let", "let*", "mv-let", "bind", "case", "match", "recv-match"))) ||
        al_truthy(&(xar_monadic_form_p(expr)))) {
        let bad_arity = if (!al_truthy(&(xar_monadic_form_p(expr)))) {
            if al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) {
                (!(pairp(args) && pairp(tail(args))))
            } else {
                (!pairp(args))
            }
        } else {
            None
        };
        if al_truthy(&(bad_arity)) {
            xar_lit_nil(lang)
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            let bstr = xar_render_stmts(vec![expr], "ret", 1, env, stbl, lang, None);
            concat("(() => {\n", bstr, "})()")
        } else if (lang == "rust") {
            let bstr = xar_render_stmts(vec![expr], "ret", 1, env, stbl, lang, None);
            concat("{\n", bstr, "}")
        } else if al_truthy(&(xar_monadic_form_p(expr))) {
            xar_py_monadic_expr(expr, env, stbl)
        } else if al_truthy(&(xar_str_eq2(hn, "let", "par-let"))) {
            xar_py_let_expr(head(args), tail(args), env, stbl)
        } else if (hn == "let*") {
            xar_py_letstar_expr(head(args), tail(args), env, stbl)
        } else if al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) {
            xar_py_mvlet_expr(head(args), head(tail(args)), tail(tail(args)), env, stbl)
        } else if (hn == "case") {
            let (kv, env2) = xar_env_alloc(sym("__xar_k"), env, "py", true);
            let kstr = xar_render_expr(head(args), env, stbl, "py");
            let body_s = xar_py_case_expr_loop(kv, tail(args), env2, stbl);
            concat("(lambda ", kv, ": ", body_s, ")(", kstr, ")")
        } else if (hn == "match") {
            let is_adt = xar_match_adt_in_p(tail(args), env, stbl);
            let (mv, env2) = xar_env_alloc(sym("__xar_m"), env, "py", true);
            let mstr = xar_render_expr(head(args), env, stbl, "py");
            let body_s = xar_py_match_expr_loop(mv, tail(args), env2, stbl, is_adt);
            concat("(lambda ", mv, ": ", body_s, ")(", mstr, ")")
        } else {
            xar_py_recv_match_expr(args, env, stbl)
        }
    } else if al_truthy(&(xar_str_eq2(hn, "progn", "with-arena"))) {
        xar_render_progn_expr(args, env, stbl, lang)
    } else if (hn == "cond") {
        xar_render_cond_expr_loop(args, env, stbl, lang)
    } else if (hn == "lambda") {
        if pairp(args) {
            xar_render_lambda_expr(head(args), tail(args), env, stbl, lang)
        } else {
            xar_render_lambda_expr(None, None, env, stbl, lang)
        }
    } else if (hn == "error") {
        let vals = xar_render_expr_list(args, env, stbl, lang, None);
        let arg_s = (if vals.is_none() { "\"error\"" } else { string_join(vals, ", ") });
        if (lang == "py") {
            concat("raise_err(", arg_s, ")")
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            concat("(() => { throw new Error(", arg_s, "); })()")
        } else {
            concat("panic!(\"{}\", ", al_list_head_or(vals, "\"error\""), ")")
        }
    } else if (hn == "catch-return") {
        if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            let bstr = xar_render_stmts(vec![expr], "ret", 1, env, stbl, lang, None);
            concat("(() => {\n", bstr, "})()")
        } else {
            let bstr = xar_render_progn_expr(args, env, stbl, lang);
            if (lang == "py") {
                concat("catch_return(lambda: ", bstr, ")")
            } else {
                concat("catch_return(|| ", bstr, ")")
            }
        }
    } else if (hn == "return-val") {
        let vstr = (if args.is_none() { xar_lit_nil(lang) } else { xar_render_expr(head(args), env, stbl, lang) });
        concat("return_val(", vstr, ")")
    } else {
        xar_lit_nil(lang)
    }
}

/// Group flat `(map k1 v1 k2 v2 ...)` arguments into Python `k: v`, JS `[k, v]`, or Rust `(k, v)` map
/// literal entries.
pub fn xar_render_map_pairs(vals: XarStrlist, lang: String, acc: XarStrlist) -> XarStrlist {
    if vals.is_none() {
        reverse(acc)
    } else {
        let k = head(vals);
        let v = al_list_head_or(tail(vals), xar_lit_nil(lang));
        let rem = (if pairp(tail(vals)) { tail(tail(vals)) } else { None });
        let pair_s = xar_lang_case(lang, concat(k, ": ", v), concat("[", k, ", ", v, "]"), concat("(", k, ", ", v, ")"));
        xar_render_map_pairs(rem, lang, cons(pair_s, acc))
    }
}

/// Render a `(map ...)` constructor as a Python dict, JS/TS `new Map(...)`, or Rust
/// `HashMap::from(...)`.
pub fn xar_render_map_expr(args: Val, env: Val, stbl: Val, lang: Val) -> Val {
    if args.is_none() {
        xar_lang_case(lang, "{}", "new Map()", "HashMap::new()")
    } else {
        let vals = xar_render_expr_list(args, env, stbl, lang, None);
        let pairs = xar_render_map_pairs(vals, lang, None);
        let u = xar_lang_unit(lang);
        xar_lang_case(
            lang,
            xar_fmt_delim("{", "}", pairs, u, None, 96),
            xar_fmt_delim(
                (if (lang == "ts") { "new Map<any, any>([" } else { "new Map([" }),
                "])",
                pairs,
                u,
                None,
                96
            ),
            xar_fmt_delim("HashMap::from([", "])", pairs, u, None, 96)
        )
    }
}

/// Wrap recursive ADT constructor arguments in `Box::new(...)` for Rust enum variants that
/// self-reference.
pub fn xar_wrap_rust_box_args(vals: Val, self_flags: Val, acc: Val) -> Val {
    if vals.is_none() {
        reverse(acc)
    } else {
        let v = head(vals);
        let is_self = (if pairp(self_flags) { head(self_flags) } else { None });
        let nv = (if al_truthy(&(is_self)) { concat("Box::new(", v, ")") } else { v });
        let rem_flags = (if pairp(self_flags) { tail(self_flags) } else { None });
        xar_wrap_rust_box_args(tail(vals), rem_flags, cons(nv, acc))
    }
}

/// Identify core special forms whose heads must never be intercepted as shadowed local calls.
pub fn xar_special_head_p(hn: Val) -> Val {
    (
        (hn == "quote") ||
        (
            (hn == "quasiquote") ||
            (
                (hn == "__xa_vec_lit") ||
                (
                    (hn == "if") ||
                    (
                        (hn == "and") ||
                        (
                            (hn == "or") ||
                            (
                                (hn == "let") ||
                                (
                                    (hn == "par-let") ||
                                    (
                                        (hn == "let*") ||
                                        (
                                            (hn == "cond") ||
                                            (
                                                (hn == "case") ||
                                                (
                                                    (hn == "match") ||
                                                    (
                                                        (hn == "lambda") ||
                                                        (
                                                            (hn == "progn") ||
                                                            (
                                                                (hn == "setq") ||
                                                                (
                                                                    (hn == "while") ||
                                                                    (
                                                                        (hn == "with-arena") ||
                                                                        (
                                                                            (hn == "mv-let") ||
                                                                            ((hn == "bind") || ((hn == "recv-match") || ((hn == "future") || (hn == "->>"))))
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
}

/// Reject special forms and declarations as `->>` pipeline steps, matching the compiler's thread-last
/// expansion rules.
pub fn xar_thread_bad_head_p(hn: Val) -> Val {
    if (hn == "quote") {
        true
    } else {
        if (hn == "__xa_vec_lit") {
            true
        } else {
            if (hn == "if") {
                true
            } else {
                if (hn == "cond") {
                    true
                } else {
                    if (hn == "case") {
                        true
                    } else {
                        if (hn == "match") {
                            true
                        } else {
                            if (hn == "recv-match") {
                                true
                            } else {
                                if (hn == "let") {
                                    true
                                } else {
                                    if (hn == "let*") {
                                        true
                                    } else {
                                        if (hn == "par-let") {
                                            true
                                        } else {
                                            if (hn == "mv-let") {
                                                true
                                            } else {
                                                if (hn == "bind") {
                                                    true
                                                } else {
                                                    if (hn == "lambda") {
                                                        true
                                                    } else {
                                                        if (hn == "progn") {
                                                            true
                                                        } else {
                                                            if (hn == "and") {
                                                                true
                                                            } else {
                                                                if (hn == "or") {
                                                                    true
                                                                } else {
                                                                    if (hn == "def") {
                                                                        true
                                                                    } else {
                                                                        if (hn == "defun") {
                                                                            true
                                                                        } else {
                                                                            if (hn == "def-") {
                                                                                true
                                                                            } else {
                                                                                if (hn == "defun-local") {
                                                                                    true
                                                                                } else {
                                                                                    if (hn == "struct") {
                                                                                        true
                                                                                    } else {
                                                                                        if (hn == "defstruct") {
                                                                                            true
                                                                                        } else {
                                                                                            if (hn == "data") {
                                                                                                true
                                                                                            } else {
                                                                                                if (hn == "newtype") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (hn == "module") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (hn == "import") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (hn == "export") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (hn == "setq") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (hn == "defvar") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (hn == "while") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (hn == "with-arena") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (hn == "catch-return") {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (hn == "return-val") {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        if (hn == "values") {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            if (hn == "future") {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                if (hn == "map") {
                                                                                                                                                    true
                                                                                                                                                } else {
                                                                                                                                                    if (hn == "->>") {
                                                                                                                                                        true
                                                                                                                                                    } else {
                                                                                                                                                        if (hn == "quasiquote") {
                                                                                                                                                            true
                                                                                                                                                        } else {
                                                                                                                                                            if (hn == "unquote") {
                                                                                                                                                                true
                                                                                                                                                            } else {
                                                                                                                                                                if (hn == "unquote-splicing") {
                                                                                                                                                                    true
                                                                                                                                                                } else {
                                                                                                                                                                    if (hn == "defmacro") {
                                                                                                                                                                        true
                                                                                                                                                                    } else {
                                                                                                                                                                        (if (hn == "pack-dyn") { true } else { xar_t18_binding_p(string_to_symbol(hn)) })
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Validate that a `->>` step is a callable symbol or proper call list whose head is not a disallowed
/// special form.
pub fn xar_thread_step_ok_p(st: Val) -> Val {
    if symbolp(st) {
        (
            (!st.is_none()) &&
            (
                (!(al_eq(st, true))) &&
                (!al_truthy(&(xar_thread_bad_head_p(string_downcase(st.to_string())))))
            )
        )
    } else if (pairp(st) && al_truthy(&(xar_proper_list_p(st)))) {
        let shd = head(st);
        (
            pairp(shd) ||
            (
                symbolp(shd) &&
                (
                    (!shd.is_none()) &&
                    (
                        (!(al_eq(shd, true))) &&
                        (!al_truthy(&(xar_thread_bad_head_p(string_downcase(shd.to_string())))))
                    )
                )
            )
        )
    } else {
        None
    }
}

/// Collect all symbols occurring in a `->>` form so synthetic `__th_N` temporaries never capture user
/// variables.
pub fn xar_thread_used_loop(stk: Val, used: Val) -> Val {
    if stk.is_none() {
        used
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            xar_thread_used_loop(rem, map_put(used, string_downcase(e.to_string()), true))
        } else if pairp(e) {
            xar_thread_used_loop(cons(head(e), cons(tail(e), rem)), used)
        } else {
            xar_thread_used_loop(rem, used)
        }
    }
}

/// Generate a hygienic `__th_N` temporary symbol unused by both the `->>` AST and the current scope
/// rename map.
pub fn xar_thread_fresh(n: Val, used: Val, env: Val) -> Val {
    let nm = concat("__th_", n.to_string());
    if (used.contains_key(nm) || ((!env.is_none()) && (!xar_env_rmap(env).get(nm).is_none()))) {
        xar_thread_fresh(al_wrap((n + 1)), used, env)
    } else {
        (string_to_symbol(nm), al_wrap((n + 1)), map_put(used, nm, true))
    }
}

/// Append the threaded temporary as the last argument of one `->>` step, raising on invalid step
/// syntax.
pub fn xar_thread_apply_step(st: Val, tsym: Val) -> Val {
    if (!al_truthy(&(xar_thread_step_ok_p(st)))) {
        panic!("{}", concat("Invalid ->> step: ", format_sexp(st)));
    } else if symbolp(st) {
        vec![st, tsym]
    } else {
        append(st, vec![tsym])
    }
}

/// Desugar `->>` steps into a sequential `let*` chain of hygienic `__th_N` bindings matching the
/// compiler.
pub fn xar_desugar_thread_steps(steps: Val, prev: Val, n: Val, used: Val, env: Val, acc: Val) -> Val {
    let applied = xar_thread_apply_step(head(steps), prev);
    if tail(steps).is_none() {
        vec![sym("let*"), reverse(acc), applied]
    } else {
        let (nsym, n1, u1) = xar_thread_fresh(n, used, env);
        xar_desugar_thread_steps(tail(steps), nsym, n1, u1, env, cons(vec![nsym, applied], acc))
    }
}

/// Expand a thread-last `(->> init step ...)` pipeline into an equivalent `let*` form before
/// rendering.
pub fn xar_desugar_thread(args: Val, env: Val) -> Val {
    if (args.is_none() || (!al_truthy(&(xar_proper_list_p(args))))) {
        panic!("{}", "Syntax error: ->> requires at least 1 argument");
    } else if tail(args).is_none() {
        head(args)
    } else {
        let used = xar_thread_used_loop(vec![args], HashMap::new());
        let (tsym, n1, u1) = xar_thread_fresh(1, used, env);
        xar_desugar_thread_steps(tail(args), tsym, n1, u1, env, vec![vec![tsym, head(args)]])
    }
}

/// Wrap non-float-literal rendered operands in `float(...)` so Python `f64/` always takes the
/// IEEE-754 float division path inside `al_div` even on integer operands.
pub fn xar_py_float_vals(args: Val, vals: Val, acc: Val) -> Val {
    if (args.is_none() || vals.is_none()) {
        reverse(acc)
    } else {
        let a = head(args);
        let v = head(vals);
        xar_py_float_vals(tail(args), tail(vals), cons((if f64p(a) { v } else { concat("float(", v, ")") }), acc))
    }
}

/// Render `fn(arg1, arg2, ...)` from an Alien argument list.
// local
fn xar_pjtr_m_call_list(fn_: String, args: Val, env: Val, stbl: Val, lang: Val) -> String {
    concat(fn_, "(", string_join(xar_render_expr_list(args, env, stbl, lang, None), ", "), ")")
}

/// Render typed arrays, indexing, maps and scalar conversions for the shared targets.
// local
fn xar_render_primitive_call(expr: Val, hd: Val, hn: String, args: Val, n: i64, env: Val, stbl: Val, lang: String) -> String {
    if (al_truthy(&(xar_pjtr_m_str_in(hn, "vec-ref", "at", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"))) &&
        (n == 2)) {
        let v0 = xar_render_expr(head(args), env, stbl, lang);
        let i = xar_render_expr(head(tail(args)), env, stbl, lang);
        let lit_ok = if numberp(head(tail(args))) {
            (if (head(tail(args)) >= 0) { xar_str_eq2(lang, "py", "rust") } else { None })
        } else {
            None
        };
        if (hn == "at") {
            concat("al_at(", v0, ", ", i, ")")
        } else if al_truthy(&(lit_ok)) {
            concat(xar_wrap_recv(v0), "[", i, "]")
        } else {
            concat("al_vec_ref(", v0, ", ", i, ")")
        }
    } else if (al_truthy(&(xar_pjtr_m_str_in(hn, "vec-make", "i64-vec-make", "f64-vec-make", "f32-vec-make", "i32-vec-make", "u8-vec-make"))) &&
        (n == 2)) {
        let cnt = xar_render_expr(head(args), env, stbl, lang);
        let fill = xar_render_expr(head(tail(args)), env, stbl, lang);
        let js_ctor = xar_pjtr_m_str_case(hn, "f64-vec-make"("Float64Array"), "f32-vec-make"("Float32Array"), "i32-vec-make"("Int32Array"), "u8-vec-make"("Uint8Array"), else_(None));
        xar_lang_case(
            lang,
            concat("([", (if (hn == "f64-vec-make") { concat("float(", fill, ")") } else { fill }), "] * ", xar_wrap_recv(cnt), ")"),
            if js_ctor.is_none() {
                concat("new Array(al_idx(", cnt, ")).fill(", fill, ")")
            } else {
                concat("new ", js_ctor, "(al_idx(", cnt, ")).fill(", if al_truthy(&(xar_pjtr_m_str_in(hn, "u8-vec-make", "i32-vec-make", "f64-vec-make"))) {
                    concat("Number(", fill, ")")
                } else {
                    fill
                }, ")")
            },
            concat("vec![", (if (hn == "f64-vec-make") { concat("(", fill, ") as f64") } else { fill }), "; (", cnt, ") as usize]")
        )
    } else if (al_truthy(&(xar_pjtr_m_str_in(hn, "i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list"))) &&
        (n == 1)) {
        let xs = xar_render_expr(head(args), env, stbl, lang);
        let js_ctor = xar_pjtr_m_str_case(hn, "f64-vec-from-list"("Float64Array"), "f32-vec-from-list"("Float32Array"), "i32-vec-from-list"("Int32Array"), "u8-vec-from-list"("Uint8Array"), else_(None));
        xar_lang_case(
            lang,
            if (hn == "f64-vec-from-list") {
                concat("[float(_x) for _x in ", xs, "]")
            } else {
                concat("list(", xs, ")")
            },
            (if js_ctor.is_none() { concat("[...", xs, "]") } else { (if al_truthy(&(xar_pjtr_m_str_in(hn, "f64-vec-from-list", "u8-vec-from-list", "i32-vec-from-list"))) { concat(js_ctor, ".from(", xs, ", Number)") } else { concat("new ", js_ctor, "(", xs, ")") }) }),
            concat(xar_wrap_recv(xs), ".clone()")
        )
    } else if (al_truthy(&(xar_pjtr_m_str_in(hn, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"))) &&
        (n == 1)) {
        let v = xar_render_expr(head(args), env, stbl, lang);
        xar_lang_case(
            lang,
            concat("sum(", v, ")"),
            (if (hn == "i64-vec-sum") { concat(xar_wrap_recv(v), ".reduce((a, b) => a + b, 0n)") } else { (if al_truthy(&(xar_str_eq2(hn, "i32-vec-sum", "u8-vec-sum"))) { concat(xar_wrap_recv(v), ".reduce((a, b) => a + BigInt(b), 0n)") } else { concat(xar_wrap_recv(v), ".reduce((a, b) => a + b, 0)") }) }),
            (if (hn == "i64-vec-sum") { concat(xar_wrap_recv(v), ".iter().copied().sum::<i64>()") } else { (if (hn == "f64-vec-sum") { concat(xar_wrap_recv(v), ".iter().copied().sum::<f64>()") } else { (if (hn == "f32-vec-sum") { concat(xar_wrap_recv(v), ".iter().copied().sum::<f32>()") } else { concat(xar_wrap_recv(v), ".iter().map(|&x| x as i64).sum::<i64>()") }) }) })
        )
    } else if (al_truthy(&(xar_str_eq2(hn, "map-get", "get"))) && (n == 2)) {
        xar_t15_pjtr_render_get(args, env, stbl, lang)
    } else if (al_truthy(&(xar_str_eq2(hn, "map-get-or", "get-or"))) && (n == 3)) {
        xar_pjtr_m_call_list("al_map_get_or", args, env, stbl, lang)
    } else if ((hn == "map-fold") && (n == 3)) {
        xar_pjtr_m_call_list("al_map_fold", args, env, stbl, lang)
    } else if (al_truthy(&(xar_str_eq2(hn, "vec-get-or", "pvec-get-or"))) && (n == 3)) {
        xar_pjtr_m_call_list("al_vec_get_or", args, env, stbl, lang)
    } else if ((hn == "list-head-or") && (n == 2)) {
        xar_pjtr_m_call_list("al_list_head_or", args, env, stbl, lang)
    } else if (al_truthy(&(xar_str_eq2(hn, "map-put", "put"))) && (n == 3)) {
        xar_pjtr_m_call_list(xar_env_lookup_str("map-put", env, lang), args, env, stbl, lang)
    } else if (al_truthy(&(xar_str_eq2(hn, "map-del", "del"))) && (n == 2)) {
        xar_pjtr_m_call_list(xar_env_lookup_str("map-del", env, lang), args, env, stbl, lang)
    } else if (al_truthy(&(xar_pjtr_m_str_in(hn, "slice", "substring", "sub"))) && (n == 3)) {
        let s = xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang));
        let i = xar_render_expr(head(tail(args)), env, stbl, lang);
        let j = xar_render_expr(head(tail(tail(args))), env, stbl, lang);
        if (lang == "rust") {
            concat("(&", s, "[", i, "..", j, "] /* approximate: byte-string sub, panics off a UTF-8 boundary */)")
        } else {
            concat("al_sub(", s, ", ", i, ", ", j, ")")
        }
    } else if (al_truthy(&(xar_str_eq2(hn, "char-code-at", "byte"))) && (n == 2)) {
        concat("al_at(", xar_render_expr(head(args), env, stbl, lang), ", ", xar_render_expr(head(tail(args)), env, stbl, lang), ")")
    } else if (al_truthy(&(xar_pjtr_m_str_in(hn, "string-length", "vec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"))) &&
        (n == 1)) {
        let x = xar_render_expr(head(args), env, stbl, lang);
        if (lang == "rust") {
            concat(xar_wrap_recv(x), ".len()")
        } else {
            concat("al_len(", x, ")")
        }
    } else if al_truthy(&(xar_str_eq2(hn, "string-append", "cat"))) {
        let vals = xar_render_expr_list(args, env, stbl, lang, None);
        if (lang == "rust") {
            concat("concat(", string_join(vals, ", "), ")")
        } else if vals.is_none() {
            "\"\""
        } else if tail(vals).is_none() {
            head(vals)
        } else {
            concat("(", string_join(vals, " + "), ")")
        }
    } else if ((hn == "str") && (n == 1)) {
        let x = xar_render_expr(head(args), env, stbl, lang);
        xar_lang_case(
            lang,
            concat("str(", x, ")"),
            concat("al_str(", x, ")"),
            concat(xar_wrap_recv(x), ".to_string()")
        )
    } else if (al_truthy(&(xar_str_eq2(hn, "string-to-symbol", "sym"))) && (n == 1)) {
        concat(xar_env_lookup_str("string-to-symbol", env, lang), "(", xar_render_expr(head(args), env, stbl, lang), ")")
    } else if ((hn == "int") && (n == 1)) {
        let x = xar_render_expr(head(args), env, stbl, lang);
        if (lang == "rust") {
            concat("(", xar_wrap_recv(x), " as i64)")
        } else {
            concat("al_int(", x, ")")
        }
    } else {
        xar_render_compound_call(expr, hd, hn, args, n, env, stbl, lang)
    }
}

/// Render compound and constructor calls before falling back to the scoped function.
// local
fn xar_render_compound_call(expr: Val, hd: Val, hn: String, args: Val, n: i64, env: Val, stbl: Val, lang: String) -> String {
    if (al_truthy(&(xar_str_eq2(hn, "car", "cdr"))) && (n == 1)) {
        xar_t15_pjtr_render_carcdr(hn, head(args), env, stbl, lang)
    } else if ((hn == "cadr") && (n == 1)) {
        concat("head(tail(", xar_render_expr(head(args), env, stbl, lang), "))")
    } else if ((hn == "cddr") && (n == 1)) {
        concat("tail(tail(", xar_render_expr(head(args), env, stbl, lang), "))")
    } else if ((hn == "list") && (n == 0)) {
        xar_lit_nil(lang)
    } else if al_truthy(&(xar_str_eq2(hn, "list", "vec"))) {
        xar_fmt_delim(
            (if (lang == "rust") { "vec![" } else { "[" }),
            "]",
            xar_render_expr_list(args, env, stbl, lang, None),
            xar_lang_unit(lang),
            None,
            100
        )
    } else if ((hn == "make-map") && (n == 0)) {
        xar_lang_case(lang, "{}", "new Map()", "Map::new()")
    } else if (hn == "map") {
        xar_render_map_expr(args, env, stbl, lang)
    } else if ((hn == "funcall") && (n >= 1)) {
        let f = xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang));
        let vals0 = xar_render_expr_list(tail(args), env, stbl, lang, None);
        let rest_vals = if (lang == "rust") {
            xar_rust_pack_args(vals0, xar_lamvar_call_k(head(args), stbl))
        } else {
            vals0
        };
        concat(f, "(", string_join(rest_vals, ", "), ")")
    } else if ((hn == "apply") && (n == 2)) {
        let f = xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang));
        let a = xar_render_expr(head(tail(args)), env, stbl, lang);
        xar_lang_case(
            lang,
            concat(f, "(*", xar_wrap_recv(a), ")"),
            concat(f, "(...", xar_wrap_recv(a), ")"),
            concat("apply(", f, ", ", a, ")")
        )
    } else if (hn == "values") {
        let vals = xar_render_expr_list(args, env, stbl, lang, None);
        if (xar_proper_list_len(vals) == 1) {
            head(vals)
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            concat("[", string_join(vals, ", "), "]")
        } else {
            concat("(", string_join(vals, ", "), ")")
        }
    } else if (al_truthy(&(xar_pjtr_m_str_in(hn, "let", "par-let", "let*", "mv-let", "bind", "progn", "with-arena", "cond", "case", "match", "recv-match", "lambda", "error", "catch-return", "return-val"))) ||
        al_truthy(&(xar_monadic_form_p(expr)))) {
        xar_render_compound_expr(expr, env, stbl, lang)
    } else if al_truthy(&(xar_pjtr_m_str_in(hn, "mmap-file", "f64-vec-axpy", "f64-vec-set", "f32-vec-set", "f32-vec-dot", "f32-vec-add", "f32-vec-scale", "i32-vec-set", "i32-vec-add", "i32-vec-dot", "u8-vec-set", "u8-vec-find", "xa-jit-sandbox-stats", "xa-jit-sandbox-isolated", "unix-listen", "unix-accept", "unix-connect", "unix-read-line", "unix-write", "unix-close"))) {
        xar_pjtr_m_call_list(xar_env_lookup_str(hn, env, lang), args, env, stbl, lang)
    } else if al_truthy(&(xar_t21a_call_p(hn, env, stbl))) {
        xar_t21a_pjtr_call(hn, args, env, stbl, lang)
    } else if al_truthy(&(xar_adt_ctor_head_p(hn, env, stbl))) {
        let (adt_key, base_key, vmem, tmod) = xar_resolve_adt_var(hn, env, stbl);
        let kw = xar_env_kw(env);
        let vname = xar_lookup_pascal_in(hn, env, stbl, kw, lang);
        let enum_raw = stbl.get(adt_key);
        let enum_key = (if tmod.is_none() { enum_raw } else { concat(tmod, "/", enum_raw) });
        let ctor = if (lang == "rust") {
            concat(xar_lookup_pascal_in(enum_key, env, stbl, kw, lang), "::", vname)
        } else {
            vname
        };
        let vals0 = xar_render_expr_list(args, env, stbl, lang, None);
        let vals = if (lang == "rust") {
            xar_wrap_rust_box_args(vals0, stbl.get(concat("__adt_self_", base_key)), None)
        } else {
            vals0
        };
        if ((lang == "rust") && vals.is_none()) {
            ctor
        } else {
            xar_fmt_delim(concat(ctor, "("), ")", vals, xar_lang_unit(lang), None, 100)
        }
    } else {
        let raw_hd = hd.to_string();
        let btv = (if (lang == "rust") { xar_rust_call_bound_tv_in(raw_hd, args, env, stbl) } else { None });
        let fn_ = if (!btv.is_none()) {
            concat(btv, "::", xar_sanitize_ident(xar_key_base(raw_hd), "rust", xar_env_kw(env)))
        } else {
            xar_env_lookup_in_opt(raw_hd, env, stbl, lang, None)
        };
        let vals0 = xar_render_expr_list(args, env, stbl, lang, None);
        let vals1 = if (lang == "rust") {
            {
                let vp = xar_rust_pack_args(vals0, xar_varfn_call_k(raw_hd, env, stbl, lang));
                let bslots = xar_t21_rust_bor_slots(raw_hd, env, stbl);
                if bslots.is_none() {
                    vp
                } else {
                    xar_t21_rust_bor_call_args(args, vp, bslots, stbl, None)
                }
            }
        } else {
            vals0
        };
        let vals = (if (!btv.is_none()) { xar_t18b_rust_bound_args(
            raw_hd,
            xar_rust_clone_bound_args_typed(args, vals1, stbl, None),
            env,
            stbl
        ) } else { (if ((lang == "rust") &&
            (!stbl.is_none()) &&
            xar_env_rmap(env).get(raw_hd).is_none() &&
            ((stbl.contains_key("__has_traits") &&
                    al_truthy(&({
                        let (tl, mlow) = xar_method_trait_in(raw_hd, env, stbl);
                        (if (!tl.is_none()) { xar_trait_owns_method_p(tl, mlow, stbl) } else { None })
                    }))) ||
                al_truthy(&(xar_t15_pjtr_rust_where_fn_p(raw_hd, env, stbl))))) { xar_rust_coerce_trait_str_args(args, vals1, stbl, None) } else { vals1 }) });
        xar_fmt_delim(concat(fn_, "("), ")", vals, xar_lang_unit(lang), None, 100)
    }
}

/// Resolve local call shadowing, syntax and operators before dispatching other shared-backend calls.
pub fn xar_render_builtin_expr(expr: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let hd = head(expr);
    let args = tail(expr);
    let hn = hd.to_string();
    let n = xar_proper_list_len(args);
    if (hn == "__xar_t15_call") {
        xar_t15_pjtr_call(args, env, stbl, lang)
    } else if ((lang == "rust") && (hn == "__xar_t15_clone")) {
        concat(xar_render_expr(head(args), env, stbl, lang), ".clone()")
    } else if (hn == "__xar_t15_generic") {
        xar_t15_pjtr_generic(args, env, stbl, lang)
    } else if (hn == "__xar_t18b_dyn_pack") {
        xar_t18b_pjtr_dyn_pack(args, env, stbl, lang)
    } else if (hn == "__xar_t18b_dyn_call") {
        xar_t18b_pjtr_dyn_call(args, env, stbl, lang)
    } else if (hn == "__xar_t21_vecop") {
        xar_t21_render_pjtr(args, env, stbl, lang)
    } else if ((!al_truthy(&(xar_special_head_p(hn)))) && (!xar_env_rmap(env).get(hn).is_none())) {
        let vals0 = xar_render_expr_list(args, env, stbl, lang, None);
        let vals1 = if (lang == "rust") {
            {
                let vp = xar_rust_pack_args(vals0, xar_varfn_call_k(hn, env, stbl, lang));
                let bslots = xar_t21_rust_bor_slots(hn, env, stbl);
                if bslots.is_none() {
                    vp
                } else {
                    xar_t21_rust_bor_call_args(args, vp, bslots, stbl, None)
                }
            }
        } else {
            vals0
        };
        let vals = if ((lang == "rust") && al_truthy(&(xar_t15_pjtr_rust_where_fn_p(hn, env, stbl)))) {
            xar_rust_coerce_trait_str_args(args, vals1, stbl, None)
        } else {
            vals1
        };
        let fn_ = xar_env_lookup_in_opt(hn, env, stbl, lang, None);
        concat(fn_, "(", string_join(vals, ", "), ")")
    } else if al_truthy(&(xar_fpx_builtin_p(hn))) {
        xar_pjtr_m_call_list(xar_fpx_helper(hn, n, lang), args, env, stbl, lang)
    } else if (hn == "quote") {
        if pairp(args) {
            xar_render_quote(head(args), lang)
        } else {
            xar_lit_nil(lang)
        }
    } else if (hn == "quasiquote") {
        if pairp(args) {
            xar_render_qq(head(args), env, stbl, lang, 1)
        } else {
            xar_lit_nil(lang)
        }
    } else if ((hn == "unquote") && (n == 1)) {
        concat("unquote(", xar_render_expr(head(args), env, stbl, lang), ")")
    } else if ((hn == "unquote-splicing") && (n == 1)) {
        concat("unquote_splicing(", xar_render_expr(head(args), env, stbl, lang), ")")
    } else if (hn == "->>") {
        xar_render_expr(xar_desugar_thread(args, env), env, stbl, lang)
    } else if (hn == "__xa_vec_lit") {
        let (cnt, inner) = xar_peel_singleton_vec(expr, 0);
        if (cnt >= 2) {
            xar_repeat_wrap(
                (if (lang == "rust") { "vec![" } else { "[" }),
                "]",
                cnt,
                xar_render_expr(inner, env, stbl, lang)
            )
        } else {
            let inner_s = string_join(xar_render_expr_list(args, env, stbl, lang, None), ", ");
            if (lang == "rust") {
                concat("vec![", inner_s, "]")
            } else {
                concat("[", inner_s, "]")
            }
        }
    } else if ((hn == "cons") && (n == 2) && xar_env_rmap(env).get("cons").is_none()) {
        let (cnt, hs, tail_2) = xar_peel_cons_chain(expr, env, None, 0);
        if (cnt >= 16) {
            xar_wrap_cons_chain(
                "cons(",
                ", ",
                ")",
                xar_render_expr_list(hs, env, stbl, lang, None),
                xar_render_expr(tail_2, env, stbl, lang)
            )
        } else {
            xar_render_primitive_call(expr, hd, hn, args, n, env, stbl, lang)
        }
    } else if al_truthy(&(xar_str_eq2(hn, "and", "or"))) {
        xar_render_andor(hn, args, env, stbl, lang)
    } else if ((hn == "eq") && (n == 2)) {
        xar_pjtr_m_call_list("al_eq", args, env, stbl, lang)
    } else if ((hn == "equal") && (n == 2) && ((lang == "py") || al_truthy(&(xar_str_eq2(lang, "js", "ts"))))) {
        xar_pjtr_m_call_list("al_equal", args, env, stbl, lang)
    } else if ((hn == "f64/") && (lang == "py") && (n >= 2)) {
        let vals = xar_py_float_vals(args, xar_render_expr_list(args, env, stbl, lang, None), None);
        xar_render_helper_fold("al_div", tail(vals), head(vals))
    } else if ((hn == "/") && (n >= 2)) {
        let vals = xar_render_expr_list(args, env, stbl, lang, None);
        xar_render_helper_fold("al_div", tail(vals), head(vals))
    } else if ((hn == "fx/") && (n >= 2) && (!(lang == "py"))) {
        let vals = xar_render_expr_list(args, env, stbl, lang, None);
        xar_fx_wrap(xar_render_helper_fold("al_div", tail(vals), head(vals)))
    } else if (al_truthy(&(xar_str_eq2(hn, "mod", "fxmod"))) && (n >= 2) && (!(lang == "py"))) {
        let vals = xar_render_expr_list(args, env, stbl, lang, None);
        xar_render_helper_fold("al_mod", tail(vals), head(vals))
    } else if al_truthy(&(xar_raw_bool_call_p(hn, n))) {
        xar_wrap_al_bool(xar_render_raw_bool_call(hn, args, n, env, stbl, lang), lang)
    } else if al_truthy(&(xar_infix_op(hn, lang))) {
        xar_render_infix(hn, args, env, stbl, lang)
    } else if ((hn == "if") && (n >= 2)) {
        xar_render_if_expr_chain(args, env, stbl, lang, None)
    } else {
        xar_render_primitive_call(expr, hd, hn, args, n, env, stbl, lang)
    }
}

/// Tail-recursively peel an expression-position `if`-`else` chain into O(N)-assembled conditional frames.
// local
fn xar_render_if_expr_chain(args: Val, env: Val, stbl: Val, lang: Val, frames: Val) -> String {
    let fc = xar_render_cond(head(args), env, stbl, lang);
    let thn = xar_render_expr(head(tail(args)), env, stbl, lang);
    let has_els = pairp(tail(tail(args)));
    let els_e = (if al_truthy(&(has_els)) { head(tail(tail(args))) } else { None });
    let frames1 = cons(vec![sym("or-cond"), fc, thn], frames);
    if (al_truthy(&(has_els)) &&
        pairp(els_e) &&
        symbolp(head(els_e)) &&
        (head(els_e).to_string() == "if") &&
        xar_env_rmap(env).get("if").is_none() &&
        (xar_proper_list_len(tail(els_e)) >= 2)) {
        xar_render_if_expr_chain(tail(els_e), env, stbl, lang, frames1)
    } else {
        xar_andor_chain(
            frames1,
            if al_truthy(&(has_els)) {
                xar_render_expr(els_e, env, stbl, lang)
            } else {
                xar_lit_nil(lang)
            },
            lang
        )
    }
}

/// Resolve a call head to the fixed leading parameter count of a variadic `&rest` function in scope
/// (qualified, module-local, unqualified import, or top level), or -1 when the callee is not variadic.
pub fn xar_varfn_fixed_k(hn: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!stringp(hn))) {
        -1
    } else {
        let n = hn.len();
        let sl = if ((hn == "/") || (hn == "fx/") || (hn == "f64/")) {
            -1
        } else {
            xar_last_slash_loop(hn, 0, n, -1)
        };
        if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
            let pfx = string_downcase((&hn[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let meml = string_downcase((&hn[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let al = (if env.is_none() { None } else { xar_env_aliases(env) });
            let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
            let hit = stbl.get(concat("__varfn_", tm, "/", meml));
            if hit.is_none() {
                -1
            } else {
                hit
            }
        } else {
            let low = string_downcase(hn);
            let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
            let hit_cm = (if cm.is_none() { None } else { stbl.get(concat("__varfn_", cm, "/", low)) });
            if (!hit_cm.is_none()) {
                hit_cm
            } else {
                let uq = (if env.is_none() { None } else { xar_env_unqual(env) });
                let tm = (if uq.is_none() { None } else { uq.get(low) });
                let hit_uq = (if tm.is_none() { None } else { stbl.get(concat("__varfn_", tm, "/", low)) });
                let hit = (if hit_uq.is_none() { stbl.get(concat("__varfn_", low)) } else { hit_uq });
                if hit.is_none() {
                    -1
                } else {
                    hit
                }
            }
        }
    }
}

/// Split rendered Rust call arguments into `k` fixed leading arguments plus one `vec![...]` tail, so a
/// call to a variadic `&rest` function matches the `xs: Vec<T>` parameter Rust renders for it.
pub fn xar_rust_pack_args_loop(vals: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        reverse(cons(concat("vec![", string_join(vals, ", "), "]"), acc))
    } else {
        xar_rust_pack_args_loop(tail(vals), al_wrap((k - 1)), cons(head(vals), acc))
    }
}

/// Pack a Rust call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
/// calls that supply fewer arguments than the callee's fixed parameters.
pub fn xar_rust_pack_args(vals: Val, k: Val) -> Val {
    if ((k < 0) || (xar_proper_list_len(vals) < k)) {
        vals
    } else {
        xar_rust_pack_args_loop(vals, k, None)
    }
}

/// Fixed parameter count of a variadic callee for a Rust call site, or -1 when the target is not a
/// variadic function or when a lexical binding shadows it (a shadowing binder renders under a
/// deduplicated name, so an unchanged spelling proves the call still reaches the global function).
pub fn xar_varfn_call_k(hn: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let k = xar_varfn_fixed_k(hn, env, stbl);
    if ((k < 0) ||
        ((!env.is_none()) &&
            al_truthy(&({
                let u = xar_env_used(env);
                ((!u.is_none()) && u.contains_key(concat("__xar_loc_", hn)))
            })))) {
        -1
    } else {
        k
    }
}

/// Resolve a bare variant symbol against the enclosing module, unqualified imports, and top-level ADT
/// entries, returning nil keys when the symbol names no variant.
pub fn xar_resolve_adt_var_bare(raw: Val, env: Val, stbl: Val) -> Val {
    let low = string_downcase(raw);
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    if ((!cm.is_none()) && stbl.contains_key(concat("__adt_", cm, "/", low))) {
        let bk = concat(cm, "/", low);
        (concat("__adt_", bk), bk, raw, cm)
    } else {
        let uq = (if env.is_none() { None } else { xar_env_unqual(env) });
        let tm = (if uq.is_none() { None } else { uq.get(low) });
        if ((!tm.is_none()) && stbl.contains_key(concat("__adt_", tm, "/", low))) {
            let bk = concat(tm, "/", low);
            (concat("__adt_", bk), bk, raw, tm)
        } else {
            let ak = concat("__adt_", low);
            if stbl.contains_key(ak) {
                (ak, low, raw, None)
            } else {
                (None, None, raw, None)
            }
        }
    }
}

/// Decide whether a slash-bearing variant symbol is a real `module/variant` reference, so a top-level
/// variant whose own name contains a slash (`|V/a|`) is never split at that slash.
pub fn xar_adt_var_qual_p(raw: Val, tm: Val, meml: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_mod_has_type_p(tm, meml, stbl))) {
        true
    } else {
        (!(al_truthy(&(xar_top_type_p(raw, stbl)))))
    }
}

/// Resolve a variant constructor symbol across qualified, module-local, imported, and top-level ADT
/// entries in the symbol table.
pub fn xar_resolve_adt_var(raw: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || stbl.contains_key("__no_adt") || (!stringp(raw))) {
        (None, None, raw, None)
    } else {
        let n = raw.len();
        let sl = if ((raw == "/") || (raw == "fx/") || (raw == "f64/")) {
            -1
        } else {
            xar_last_slash_loop(raw, 0, n, -1)
        };
        if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
            let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let meml = string_downcase(mem);
            let al = (if env.is_none() { None } else { xar_env_aliases(env) });
            let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
            let bk = concat(tm, "/", meml);
            let ak = concat("__adt_", bk);
            if (stbl.contains_key(ak) && al_truthy(&(xar_adt_var_qual_p(raw, tm, meml, stbl)))) {
                (ak, bk, mem, tm)
            } else {
                xar_resolve_adt_var_bare(raw, env, stbl)
            }
        } else {
            xar_resolve_adt_var_bare(raw, env, stbl)
        }
    }
}

/// Test whether a call head resolves to a declared ADT variant constructor.
pub fn xar_adt_ctor_head_p(hn: Val, env: Val, stbl: Val) -> Val {
    let (ak, _bk, _m, _tm) = xar_resolve_adt_var(hn, env, stbl);
    (!ak.is_none())
}

/// Test whether a bare symbol resolves to a 0-field (unit) ADT variant in the active module scope.
pub fn xar_adt_zero_field_in_p(pat: Val, env: Val, stbl: Val) -> Val {
    if (symbolp(pat) && (!stbl.is_none())) {
        let (ak, bk, _m, _tm) = xar_resolve_adt_var(pat.to_string(), env, stbl);
        ((!ak.is_none()) && stbl.get(bk).is_none())
    } else {
        None
    }
}

/// Resolve a struct or ADT variant name to its canonical symbol-table key across module aliases,
/// current module, and imports.
pub fn xar_stbl_resolve_key(hn: Val, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        let n = hn.len();
        let sl = if ((hn == "/") || (hn == "fx/") || (hn == "f64/")) {
            -1
        } else {
            xar_last_slash_loop(hn, 0, n, -1)
        };
        if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
            let pfx = string_downcase((&hn[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let meml = string_downcase((&hn[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let al = (if env.is_none() { None } else { xar_env_aliases(env) });
            let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
            let qk = concat(tm, "/", meml);
            if stbl.contains_key(qk) {
                qk
            } else {
                None
            }
        } else {
            let low = string_downcase(hn);
            let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
            if ((!cm.is_none()) && stbl.contains_key(concat(cm, "/", low))) {
                concat(cm, "/", low)
            } else {
                let uq = (if env.is_none() { None } else { xar_env_unqual(env) });
                let tm = (if uq.is_none() { None } else { uq.get(low) });
                if ((!tm.is_none()) && stbl.contains_key(concat(tm, "/", low))) {
                    concat(tm, "/", low)
                } else if stbl.contains_key(hn) {
                    hn
                } else if stbl.contains_key(low) {
                    low
                } else {
                    None
                }
            }
        }
    }
}

/// Return true if a struct or variant name is registered in the symbol table within the current scope.
pub fn xar_stbl_has_in_p(hn: Val, env: Val, stbl: Val) -> Val {
    (!((xar_stbl_resolve_key(hn, env, stbl)).is_none()))
}

/// Fetch the ordered field-name list for a resolved struct or ADT variant from the symbol table.
pub fn xar_stbl_get_fields_in(hn: Val, env: Val, stbl: Val) -> Val {
    let k = xar_stbl_resolve_key(hn, env, stbl);
    if k.is_none() {
        None
    } else {
        stbl.get(k)
    }
}

/// Fetch the ordered raw field-type list (`nil` entries for untyped fields) for a resolved struct or ADT variant.
pub fn xar_stbl_get_field_tys_in(hn: Val, env: Val, stbl: Val) -> Val {
    let k = xar_stbl_resolve_key(hn, env, stbl);
    if k.is_none() {
        None
    } else {
        stbl.get(concat("__ftys_", string_downcase(k)))
    }
}

/// Top-level expression renderer handling literals, symbols, zero-field ADT constructors, vectors,
/// builtin forms, and indirect calls.
pub fn xar_render_expr(expr: Val, env: Val, stbl: Val, lang: Val) -> Val {
    if al_truthy(&(xar_t18_marker_p(expr))) {
        xar_t18_expr(expr, env, stbl, lang)
    } else if expr.is_none() {
        xar_lit_nil(lang)
    } else if (al_eq(expr, true) && xar_env_rmap(env).get("t").is_none()) {
        xar_lit_true(lang)
    } else if numberp(expr) {
        xar_render_int_lit(expr, lang)
    } else if f64p(expr) {
        xar_f64_lit(expr, lang)
    } else if stringp(expr) {
        xar_escape_str(expr)
    } else if symbolp(expr) {
        if (xar_env_rmap(env).get(expr.to_string()).is_none() &&
            al_truthy(&(xar_adt_zero_field_in_p(expr, env, stbl)))) {
            let (ak, _bk, _m, tmod) = xar_resolve_adt_var(expr.to_string(), env, stbl);
            let kw = xar_env_kw(env);
            let vname = xar_lookup_pascal_in(expr.to_string(), env, stbl, kw, lang);
            if (lang == "rust") {
                let enum_raw = stbl.get(ak);
                let enum_key = (if tmod.is_none() { enum_raw } else { concat(tmod, "/", enum_raw) });
                concat(xar_lookup_pascal_in(enum_key, env, stbl, kw, lang), "::", vname)
            } else {
                concat(vname, "()")
            }
        } else {
            xar_env_lookup_in(expr.to_string(), env, stbl, lang)
        }
    } else if vecp(expr) {
        let (cnt, inner) = xar_peel_singleton_vec(expr, 0);
        if (cnt >= 2) {
            xar_repeat_wrap(
                (if (lang == "rust") { "vec![" } else { "[" }),
                "]",
                cnt,
                xar_render_expr(inner, env, stbl, lang)
            )
        } else {
            let vals = xar_render_expr_list(xar_vec_to_list(expr), env, stbl, lang, None);
            xar_fmt_delim(
                (if (lang == "rust") { "vec![" } else { "[" }),
                "]",
                vals,
                xar_lang_unit(lang),
                None,
                100
            )
        }
    } else if pairp(expr) {
        let hd = head(expr);
        if symbolp(hd) {
            xar_render_builtin_expr(expr, env, stbl, lang)
        } else {
            let fn_ = xar_wrap_recv(xar_render_expr(hd, env, stbl, lang));
            let vals = xar_render_expr_list(tail(expr), env, stbl, lang, None);
            xar_fmt_delim(concat(fn_, "("), ")", vals, xar_lang_unit(lang), None, 100)
        }
    } else {
        xar_lit_nil(lang)
    }
}

/// Expression-mode helper for (match ...) in Python
/// Compile an Alien match pattern into an inline Python boolean test expression for expression-mode
/// `(match ...)`.
/// Compile an Alien match pattern into a host boolean condition expression for Py, JS/TS, or Rust.
// local
fn xar_pjtr_m_pat_cond_in(pat: Val, scrut: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let is_py = (lang == "py");
    let is_rs = (lang == "rust");
    let t_lit = (if al_truthy(&(is_py)) { "True" } else { "true" });
    let f_lit = (if al_truthy(&(is_py)) { "False" } else { "false" });
    let eq_op = (if (al_truthy(&(is_py)) || al_truthy(&(is_rs))) { " == " } else { " === " });
    let nil_chk = (if al_truthy(&(is_py)) { concat("(", scrut, " is None)") } else { (if al_truthy(&(is_rs)) { concat(xar_wrap_recv(scrut), ".is_none()") } else { concat("(", scrut, " === null)") }) });
    let true_chk = (if al_truthy(&(is_py)) { concat("(", scrut, " is True)") } else { (if al_truthy(&(is_rs)) { concat("(", scrut, " == true)") } else { concat("(", scrut, " === true)") }) });
    if pat.is_none() {
        nil_chk
    } else if al_eq(pat, true) {
        true_chk
    } else if (numberp(pat) || f64p(pat)) {
        if al_truthy(&(is_py)) {
            concat("al_equal(", scrut, ", ", xar_num_lit(pat, "py"), ")")
        } else {
            concat("(", scrut, eq_op, xar_num_lit(pat, lang), ")")
        }
    } else if stringp(pat) {
        concat("(", scrut, eq_op, xar_escape_str(pat), ")")
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "nil") {
            nil_chk
        } else if (nm == "t") {
            true_chk
        } else if al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))) {
            xar_pjtr_m_pat_struct_in(nm, None, None, scrut, env, stbl, lang)
        } else {
            t_lit
        }
    } else if (!pairp(pat)) {
        t_lit
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        let qv = head(tail(pat));
        if al_truthy(&(is_py)) {
            concat("al_equal(", scrut, ", ", xar_render_quote(qv, "py"), ")")
        } else if ((!al_truthy(&(is_rs))) && (pairp(qv) || vecp(qv))) {
            concat("(al_equal(", scrut, ", ", xar_render_quote(qv, lang), ") === true)")
        } else {
            concat("(", scrut, eq_op, xar_render_quote(qv, lang), ")")
        }
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit"))) {
        if al_truthy(&(is_py)) {
            concat("al_equal(", scrut, ", ", xar_render_quote(pat, "py"), ")")
        } else if al_truthy(&(is_rs)) {
            concat("(", scrut, " == ", xar_render_quote(pat, "rust"), ")")
        } else {
            concat("(al_equal(", scrut, ", ", xar_render_quote(pat, lang), ") === true)")
        }
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            xar_pjtr_m_pat_or_in(args, scrut, env, stbl, lang, None)
        } else if (hn == "cons") {
            if (xar_proper_list_len(args) == 2) {
                xar_pjtr_m_pat_pair_in(scrut, xar_pjtr_m_pat_cond_in(head(args), concat("head(", scrut, ")"), env, stbl, lang), xar_pjtr_m_pat_cond_in(head(tail(args)), concat("tail(", scrut, ")"), env, stbl, lang), lang)
            } else {
                f_lit
            }
        } else if (hn == "list") {
            xar_pjtr_m_pat_list_in(args, scrut, env, stbl, lang)
        } else if (hn == "vec") {
            xar_pjtr_m_pat_vec_in(args, 0, xar_proper_list_len(args), scrut, env, stbl, lang, None)
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            xar_pjtr_m_pat_struct_in(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl, lang)
        } else {
            f_lit
        }
    } else {
        f_lit
    }
}

/// Combine `is_pair`/`isPair` with head and tail sub-conditions for Py, JS/TS, or Rust.
// local
fn xar_pjtr_m_pat_pair_in(scrut: Val, c0: Val, c1: Val, lang: Val) -> Val {
    xar_lang_case(
        lang,
        concat("(is_pair(", scrut, ") and ", c0, " and ", c1, ")"),
        concat("(isPair(", scrut, ") && ", c0, " && ", c1, ")"),
        xar_rust_and_parts(xar_rust_keep_nontrivial(vec![concat("is_pair(", scrut, ")"), c0, c1], None))
    )
}

/// Combine sub-pattern tests of an `(or ...)` pattern into a host disjunction.
// local
fn xar_pjtr_m_pat_or_in(pats: Val, scrut: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        if acc.is_none() {
            if (lang == "py") {
                "False"
            } else {
                "false"
            }
        } else {
            concat("(", string_join(reverse(acc), (if (lang == "py") { " or " } else { " || " })), ")")
        }
    } else {
        xar_pjtr_m_pat_or_in(tail(pats), scrut, env, stbl, lang, cons(xar_pjtr_m_pat_cond_in(head(pats), scrut, env, stbl, lang), acc))
    }
}

/// Compile a `(list ...)` pattern into nested pair checks terminated by nil check.
// local
fn xar_pjtr_m_pat_list_in(pats: Val, scrut: Val, env: Val, stbl: Val, lang: Val) -> Val {
    if (!pairp(pats)) {
        xar_lang_case(
            lang,
            concat("(", scrut, " is None)"),
            concat("(", scrut, " === null)"),
            concat(xar_wrap_recv(scrut), ".is_none()")
        )
    } else {
        xar_pjtr_m_pat_pair_in(scrut, xar_pjtr_m_pat_cond_in(head(pats), concat("head(", scrut, ")"), env, stbl, lang), xar_pjtr_m_pat_list_in(tail(pats), concat("tail(", scrut, ")"), env, stbl, lang), lang)
    }
}

/// Compile a `(vec ...)` pattern into a host vector/array type + length + per-index conjunction.
// local
fn xar_pjtr_m_pat_vec_in(pats: Val, idx: Val, n: Val, scrut: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        let hdr = xar_lang_case(
            lang,
            concat("isinstance(", scrut, ", list) and len(", scrut, ") == ", n.to_string()),
            concat("Array.isArray(", scrut, ") && ", scrut, ".length === ", n.to_string()),
            concat("is_vec(", scrut, ") && ", xar_wrap_recv(scrut), ".len() == ", n.to_string())
        );
        let rev = reverse(acc);
        let subs = (if (lang == "rust") { xar_rust_keep_nontrivial(rev, None) } else { rev });
        let sep = (if (lang == "py") { " and " } else { " && " });
        concat("(", string_join(cons(hdr, subs), sep), ")")
    } else {
        xar_pjtr_m_pat_vec_in(tail(pats), al_wrap((idx + 1)), n, scrut, env, stbl, lang, cons(
            xar_pjtr_m_pat_cond_in(head(pats), concat(scrut, "[", idx.to_string(), "]"), env, stbl, lang),
            acc
        ))
    }
}

/// Build field-access sub-conditions for every non-trivial field pattern of a struct or ADT match.
// local
fn xar_pjtr_m_pat_struct_fields_in(fields: Val, args: Val, scrut: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        reverse(acc)
    } else {
        let f = xar_sanitize_ident(head(fields).to_string(), lang, xar_stbl_kw(stbl, lang));
        let sub = xar_pjtr_m_pat_cond_in(head(args), concat(scrut, ".", f), env, stbl, lang);
        let t_lit = (if (lang == "py") { "True" } else { "true" });
        xar_pjtr_m_pat_struct_fields_in(tail(fields), tail(args), scrut, env, stbl, lang, (if (sub == t_lit) { acc } else { cons(sub, acc) }))
    }
}

/// Compile a struct or ADT variant test with all non-trivial field sub-conditions.
pub fn xar_pjtr_m_pat_struct_in(hn: Val, fields: Val, args: Val, scrut: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let kw = xar_stbl_kw(stbl, lang);
    let hdr = xar_lang_case(
        lang,
        concat("isinstance(", scrut, ", ", xar_lookup_pascal_in(hn, env, stbl, kw, "py"), ")"),
        {
            let (adt_key, _bk, vmem, tmod) = xar_resolve_adt_var(hn, env, stbl);
            if (!adt_key.is_none()) {
                let tlow = stbl.get(adt_key);
                let dkey = (if tmod.is_none() { tlow } else { concat(tmod, "/", tlow) });
                let dt = stbl.get(concat("__adt_dtag_", dkey));
                let dtag = (if dt.is_none() { "tag" } else { dt });
                let tag_s = if (lang == "ts") {
                    {
                        let qlow = (if tmod.is_none() { string_downcase(vmem) } else { concat(tmod, "/", string_downcase(vmem)) });
                        let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", qlow)) });
                        let base = (if hit.is_none() { xar_pascal_loop(vmem, 0, vmem.len(), true, None) } else { hit });
                        xar_fix_ident_head(base, kw)
                    }
                } else {
                    xar_lookup_pascal_in(hn, env, stbl, kw, lang)
                };
                concat("(", scrut, " !== null && typeof ", scrut, " === \"object\" && ", scrut, ".", dtag, " === ", xar_escape_str(tag_s), ")")
            } else {
                concat("isStruct(", scrut, ", ", xar_escape_str(xar_lookup_pascal_in(hn, env, stbl, kw, lang)), ")")
            }
        },
        {
            let (adt_key, _bk, _m, tmod) = xar_resolve_adt_var(hn, env, stbl);
            if (!adt_key.is_none()) {
                let enum_raw = stbl.get(adt_key);
                let enum_key = (if tmod.is_none() { enum_raw } else { concat(tmod, "/", enum_raw) });
                let vname = xar_lookup_pascal_in(hn, env, stbl, kw, "rust");
                let ename = xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust");
                if fields.is_none() {
                    concat("matches!(", scrut, ", ", ename, "::", vname, ")")
                } else {
                    concat("matches!(", scrut, ", ", ename, "::", vname, "(..))")
                }
            } else {
                concat("is_struct(", scrut, ", ", xar_escape_str(xar_lookup_pascal_in(hn, env, stbl, kw, "rust")), ")")
            }
        }
    );
    let subs = xar_pjtr_m_pat_struct_fields_in(fields, args, scrut, env, stbl, lang, None);
    let sep = (if (lang == "py") { " and " } else { " && " });
    if subs.is_none() {
        hdr
    } else {
        concat("(", string_join(cons(hdr, subs), sep), ")")
    }
}

/// Compile an Alien match pattern into a Python boolean condition expression.
pub fn xar_pat_expr_cond_in(pat: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    xar_pjtr_m_pat_cond_in(pat, scrut, env, stbl, "py")
}

/// Extract `(var-sym . access-expr)` bindings from a pattern for expression-mode `match` or `if`-chain
/// lowering.
pub fn xar_pat_collect_binds_in(pat: Val, access: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl)))) {
            acc
        } else {
            cons(cons(pat, access), acc)
        }
    } else if (!pairp(pat)) {
        acc
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) ||
            al_eq(head(pat), sym("__xa_vec_lit")) ||
            al_eq(head(pat), sym("or")))) {
        acc
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if ((hn == "cons") && (xar_proper_list_len(args) == 2)) {
            let hacc = concat("head(", access, ")");
            let tacc = concat("tail(", access, ")");
            xar_pat_collect_binds_in(head(tail(args)), tacc, env, stbl, lang, xar_pat_collect_binds_in(head(args), hacc, env, stbl, lang, acc))
        } else if (hn == "list") {
            xar_pat_collect_list_binds_in(args, access, env, stbl, lang, acc)
        } else if (hn == "vec") {
            xar_pat_collect_vec_binds_in(args, 0, access, env, stbl, lang, acc)
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            xar_pat_collect_struct_binds_in(xar_stbl_get_fields_in(hn, env, stbl), args, access, env, stbl, lang, acc)
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Recursively collect variable bindings from each element of a `(list ...)` pattern via `head`/`tail`
/// chains.
pub fn xar_pat_collect_list_binds_in(pats: Val, access: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        acc
    } else {
        xar_pat_collect_list_binds_in(tail(pats), concat("tail(", access, ")"), env, stbl, lang, xar_pat_collect_binds_in(head(pats), concat("head(", access, ")"), env, stbl, lang, acc))
    }
}

/// Recursively collect variable bindings from each indexed slot of a `(vec ...)` pattern.
pub fn xar_pat_collect_vec_binds_in(pats: Val, idx: Val, access: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        acc
    } else {
        xar_pat_collect_vec_binds_in(tail(pats), al_wrap((idx + 1)), access, env, stbl, lang, xar_pat_collect_binds_in(head(pats), concat(access, "[", idx.to_string(), "]"), env, stbl, lang, acc))
    }
}

/// Recursively collect variable bindings from each named field of a struct/variant pattern.
pub fn xar_pat_collect_struct_binds_in(fields: Val, args: Val, access: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        acc
    } else {
        let f = xar_sanitize_ident(head(fields).to_string(), lang, xar_stbl_kw(stbl, lang));
        let facc = concat(access, ".", f);
        xar_pat_collect_struct_binds_in(tail(fields), tail(args), access, env, stbl, lang, xar_pat_collect_binds_in(head(args), facc, env, stbl, lang, acc))
    }
}

/// Pattern variable set helpers (for `or`-pattern shared bindings & expansion)
pub fn xar_pat_bind_vars_in(pat: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl)))) {
            acc
        } else {
            map_put(acc, nm, true)
        }
    } else if (!pairp(pat)) {
        acc
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
        acc
    } else if symbolp(head(pat)) {
        xar_pats_bind_vars_in(tail(pat), env, stbl, acc)
    } else {
        acc
    }
}

pub fn xar_pats_bind_vars_in(ps: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        xar_pats_bind_vars_in(tail(ps), env, stbl, xar_pat_bind_vars_in(head(ps), env, stbl, acc))
    }
}

pub fn xar_map_same_keys_loop(ks: Val, b: Val) -> Val {
    if ks.is_none() {
        true
    } else if (!b.contains_key(head(ks))) {
        None
    } else {
        xar_map_same_keys_loop(tail(ks), b)
    }
}

pub fn xar_map_same_keys_p(a: Val, b: Val) -> Val {
    (if (a.len() == b.len()) { xar_map_same_keys_loop(map_keys(a), b) } else { None })
}

pub fn xar_or_same_vars_loop(ps: Val, v0: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(ps)) {
        ps.is_none()
    } else if (!(al_truthy(&(xar_map_same_keys_p(v0, xar_pat_bind_vars_in(head(ps), env, stbl, HashMap::new())))))) {
        None
    } else {
        xar_or_same_vars_loop(tail(ps), v0, env, stbl)
    }
}

pub fn xar_or_same_vars_in_p(ps: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else {
        let v0 = xar_pat_bind_vars_in(head(ps), env, stbl, HashMap::new());
        xar_or_same_vars_loop(tail(ps), v0, env, stbl)
    }
}

pub fn xar_shared_add_vars(ks: Val, rmap: Val, shared: Val) -> Val {
    if ks.is_none() {
        shared
    } else {
        let k = head(ks);
        let v = rmap.get(k);
        xar_shared_add_vars(tail(ks), rmap, (if v.is_none() { shared } else { map_put(shared, k, v) }))
    }
}

pub fn xar_pat_has_or_binds_in_p(pat: Val, env: Val, stbl: Val) -> Val {
    if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        None
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        None
    } else if (head(pat).to_string() == "or") {
        ((xar_pats_bind_vars_in(tail(pat), env, stbl, HashMap::new())).len() > 0)
    } else {
        xar_pats_has_or_binds_in_p(tail(pat), env, stbl)
    }
}

pub fn xar_pats_has_or_binds_in_p(ps: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xar_pat_has_or_binds_in_p(head(ps), env, stbl))) {
        true
    } else {
        xar_pats_has_or_binds_in_p(tail(ps), env, stbl)
    }
}

pub fn xar_pat_cart_prepend_one(h: Val, tails: Val, acc: Val) -> Val {
    if tails.is_none() {
        reverse(acc)
    } else {
        xar_pat_cart_prepend_one(h, tail(tails), cons(cons(h, head(tails)), acc))
    }
}

pub fn xar_pat_cart_prepend(heads: Val, tails: Val, acc: Val) -> Val {
    if heads.is_none() {
        acc
    } else {
        xar_pat_cart_prepend(tail(heads), tails, xar_append_fast(acc, xar_pat_cart_prepend_one(head(heads), tails, None)))
    }
}

pub fn xar_pat_expand_args(args: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(args)) {
        vec![None]
    } else {
        let h_alts = xar_pat_expand_ors_in(head(args), env, stbl);
        let t_alts = xar_pat_expand_args(tail(args), env, stbl);
        xar_pat_cart_prepend(h_alts, t_alts, None)
    }
}

pub fn xar_pat_wrap_head(hd: Val, combos: Val, acc: Val) -> Val {
    if combos.is_none() {
        reverse(acc)
    } else {
        xar_pat_wrap_head(hd, tail(combos), cons(cons(hd, head(combos)), acc))
    }
}

pub fn xar_pat_expand_or_list(ps: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        xar_pat_expand_or_list(tail(ps), env, stbl, xar_append_fast(acc, xar_pat_expand_ors_in(head(ps), env, stbl)))
    }
}

pub fn xar_pat_expand_ors_in(pat: Val, env: Val, stbl: Val) -> Val {
    if (!(al_truthy(&(xar_pat_has_or_binds_in_p(pat, env, stbl))))) {
        vec![pat]
    } else if (head(pat).to_string() == "or") {
        xar_pat_expand_or_list(tail(pat), env, stbl, None)
    } else {
        xar_pat_wrap_head(head(pat), xar_pat_expand_args(tail(pat), env, stbl), None)
    }
}

pub fn xar_or_plain_clauses(alts: Val, body: Val, rem: Val) -> Val {
    if alts.is_none() {
        rem
    } else {
        cons(cons(head(alts), body), xar_or_plain_clauses(tail(alts), body, rem))
    }
}

pub fn xar_negate_cond_list(conds: Val, lang: Val, acc: Val) -> Val {
    if conds.is_none() {
        reverse(acc)
    } else {
        let c = head(conds);
        let nc = (if (lang == "py") { concat("(not ", c, ")") } else { concat("(!", xar_wrap_recv(c), ")") });
        xar_negate_cond_list(tail(conds), lang, cons(nc, acc))
    }
}

pub fn xar_prepend_prev_negs(prev_conds: Val, cond_s: Val, lang: Val) -> Val {
    if prev_conds.is_none() {
        cond_s
    } else {
        let negs = xar_negate_cond_list(reverse(prev_conds), lang, None);
        let sep = (if (lang == "py") { " and " } else { " && " });
        concat("(", string_join(xar_append_fast(negs, vec![cond_s]), sep), ")")
    }
}

/// Split a `match` clause into `(values pattern has-guard guard-expr body-forms)`, handling optional
/// `:when` guards.
pub fn xar_split_match_clause(cl: Val) -> Val {
    if (pairp(cl) &&
        pairp(tail(cl)) &&
        pairp(tail(tail(cl))) &&
        symbolp(head(tail(cl))) &&
        (string_downcase(head(tail(cl)).to_string()) == ":when") &&
        pairp(tail(tail(tail(cl))))) {
        (head(cl), true, head(tail(tail(cl))), tail(tail(tail(cl))))
    } else {
        ((if pairp(cl) { head(cl) } else { sym("_") }), None, None, (if pairp(cl) { tail(cl) } else { vec![None] }))
    }
}

/// Separate a `recv-match` clause list into pattern clauses plus an optional `(:after timeout ...)`
/// fallback.
pub fn xar_split_recv_clauses(clauses: Val, acc_p: Val) -> Val {
    if (!pairp(clauses)) {
        (reverse(acc_p), None, None, None)
    } else {
        let cl = head(clauses);
        if (pairp(cl) &&
            pairp(head(cl)) &&
            symbolp(head(head(cl))) &&
            (string_downcase(head(head(cl)).to_string()) == ":after")) {
            let a0 = head(cl);
            let to_e = (if pairp(tail(a0)) { head(tail(a0)) } else { 0 });
            let abody = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            (reverse(acc_p), true, to_e, abody)
        } else {
            xar_split_recv_clauses(tail(clauses), cons(cl, acc_p))
        }
    }
}

pub fn xar_pat_is_adt_in_p(pat: Val, env: Val, stbl: Val) -> Val {
    if (pairp(pat) && symbolp(head(pat)) && (head(pat).to_string() == "or")) {
        xar_pats_any_adt_in_p(tail(pat), env, stbl)
    } else if (pairp(pat) &&
        symbolp(head(pat)) &&
        al_truthy(&(xar_adt_ctor_head_p(head(pat).to_string(), env, stbl)))) {
        true
    } else if (symbolp(pat) &&
        al_truthy(&({
            let sn = string_downcase(pat.to_string());
            if (!(sn == "_")) {
                if (!(sn == "else")) {
                    if (!(sn == "t")) {
                        (if (!(sn == "nil")) { xar_adt_ctor_head_p(pat.to_string(), env, stbl) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        true
    } else {
        None
    }
}

pub fn xar_pats_any_adt_in_p(ps: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xar_pat_is_adt_in_p(head(ps), env, stbl))) {
        true
    } else {
        xar_pats_any_adt_in_p(tail(ps), env, stbl)
    }
}

/// Detect whether any clause in a `match` discriminates on an ADT variant (so bare `t` acts as a
/// wildcard fallback rather than boolean true).
pub fn xar_match_adt_in_p(clauses: Val, env: Val, stbl: Val) -> Val {
    if ((!pairp(clauses)) || stbl.is_none()) {
        None
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_match_adt_in_p(tail(clauses), env, stbl)
        } else if al_truthy(&(xar_pat_is_adt_in_p(head(cl), env, stbl))) {
            true
        } else {
            xar_match_adt_in_p(tail(clauses), env, stbl)
        }
    }
}

pub fn xar_py_wrap_pat_guard(bnds: Val, guard: Val, env: Val, stbl: Val) -> Val {
    if bnds.is_none() {
        xar_render_cond(guard, env, stbl, "py")
    } else {
        let (ps, as_, env2) = xar_py_pat_binds_prep(bnds, env, None, None);
        let gstr = xar_render_cond(guard, env2, stbl, "py");
        concat("(lambda ", string_join(ps, ", "), ": ", gstr, ")(", string_join(as_, ", "), ")")
    }
}

pub fn xar_py_match_expr_or_alts(mv: Val, alts: Val, guard: Val, body: Val, rem: Val, env: Val, stbl: Val, is_adt: Val, prev_conds: Val) -> Val {
    if alts.is_none() {
        xar_py_match_expr_loop(mv, rem, env, stbl, is_adt)
    } else {
        let pat = head(alts);
        let is_wild = if al_eq(pat, sym("_")) {
            true
        } else {
            (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
        };
        let cond_s = (if al_truthy(&(is_wild)) { "True" } else { xar_pat_expr_cond_in(pat, mv, env, stbl) });
        let bnds = if al_truthy(&(is_wild)) {
            None
        } else {
            reverse(xar_pat_collect_binds_in(pat, mv, env, stbl, "py", None))
        };
        let b_expr = xar_py_wrap_pat_binds(bnds, body, env, stbl);
        let g_expr = xar_py_wrap_pat_guard(bnds, guard, env, stbl);
        let c1 = (if (cond_s == "True") { g_expr } else { concat("(", cond_s, " and ", g_expr, ")") });
        let full_cond = xar_prepend_prev_negs(prev_conds, c1, "py");
        concat("(", b_expr, " if ", full_cond, " else ", xar_py_match_expr_or_alts(mv, tail(alts), guard, body, rem, env, stbl, is_adt, cons(cond_s, prev_conds)), ")")
    }
}

/// Tail-recursively lower expression-position `(match ...)` in Python into O(N)-assembled conditional frames.
// local
fn xar_py_match_expr_tail(mv: Val, clauses: Val, env: Val, stbl: Val, is_adt: Val, frames: Val) -> String {
    if (!pairp(clauses)) {
        xar_andor_chain(frames, "None", "py")
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_py_match_expr_tail(mv, rem, env, stbl, is_adt, frames)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            if al_truthy(&(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
                let alts = xar_pat_expand_ors_in(pat, env, stbl);
                if al_truthy(&(has_g)) {
                    xar_andor_chain(
                        frames,
                        xar_py_match_expr_or_alts(mv, alts, guard, body, rem, env, stbl, is_adt, None),
                        "py"
                    )
                } else {
                    xar_py_match_expr_tail(mv, xar_or_plain_clauses(alts, body, rem), env, stbl, is_adt, frames)
                }
            } else {
                let is_wild = if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
                };
                let cond_s = (if al_truthy(&(is_wild)) { "True" } else { xar_pat_expr_cond_in(pat, mv, env, stbl) });
                let bnds = if al_truthy(&(is_wild)) {
                    None
                } else {
                    reverse(xar_pat_collect_binds_in(pat, mv, env, stbl, "py", None))
                };
                let b_expr = xar_py_wrap_pat_binds(bnds, body, env, stbl);
                let g_expr = (if al_truthy(&(has_g)) { xar_py_wrap_pat_guard(bnds, guard, env, stbl) } else { None });
                let full_cond = (if (!al_truthy(&(has_g))) { cond_s } else { (if (cond_s == "True") { g_expr } else { concat("(", cond_s, " and ", g_expr, ")") }) });
                if ((!al_truthy(&(has_g))) && (cond_s == "True")) {
                    xar_andor_chain(frames, b_expr, "py")
                } else {
                    xar_py_match_expr_tail(mv, rem, env, stbl, is_adt, cons(vec![sym("or-cond"), full_cond, b_expr], frames))
                }
            }
        }
    }
}

/// Lower expression-position `(match ...)` in Python into nested ternary expressions with optional
/// `:when` guards and pattern bindings.
pub fn xar_py_match_expr_loop(mv: Val, clauses: Val, env: Val, stbl: Val, is_adt: Val) -> Val {
    xar_py_match_expr_tail(mv, clauses, env, stbl, is_adt, None)
}

/// Lower expression-position `(recv-match ...)` in Python using `recv()` or `recv_timeout(...)` with
/// an `:after` timeout branch.
pub fn xar_py_recv_match_expr(args: Val, env: Val, stbl: Val) -> Val {
    let (pcls, has_after, to_e, abody) = xar_split_recv_clauses(args, None);
    let is_adt = xar_match_adt_in_p(pcls, env, stbl);
    if (!al_truthy(&(has_after))) {
        let (mv, env2) = xar_env_alloc(sym("__xar_m"), env, "py", true);
        let body_s = xar_py_match_expr_loop(mv, pcls, env2, stbl, is_adt);
        xar_py_fmt_iife_lambda(mv, body_s, "recv()")
    } else {
        let (msgv, env1) = xar_env_alloc(sym("__xar_msg"), env, "py", true);
        let (mv, env2) = xar_env_alloc(sym("__xar_m"), env1, "py", true);
        let tstr = xar_render_expr(to_e, env, stbl, "py");
        let a_expr = xar_render_progn_expr(abody, env1, stbl, "py");
        let m_expr = (if pcls.is_none() { "None" } else { xar_py_match_expr_loop(mv, pcls, env2, stbl, is_adt) });
        let val_expr = (if pcls.is_none() { "None" } else { xar_py_fmt_iife_lambda(mv, m_expr, concat(msgv, "[1]")) });
        let cond_body = xar_fmt_cond_expr(concat("(", msgv, " is None)"), a_expr, val_expr, "py");
        xar_py_fmt_iife_lambda(msgv, cond_body, concat("recv_timeout(", tstr, ")"))
    }
}

/// Wrap a Python expression-mode match body or guard in an immediately invoked lambda binding
/// extracted pattern variables.
pub fn xar_py_wrap_pat_binds(bnds: Val, body: Val, env: Val, stbl: Val) -> Val {
    if bnds.is_none() {
        xar_render_progn_expr(body, env, stbl, "py")
    } else {
        let (ps, as_, env2) = xar_py_pat_binds_prep(bnds, env, None, None);
        let bstr = xar_render_progn_expr(body, env2, stbl, "py");
        concat("(lambda ", string_join(ps, ", "), ": ", bstr, ")(", string_join(as_, ", "), ")")
    }
}

/// Allocate fresh Python parameter names for extracted `(sym . access-expr)` pattern bindings.
pub fn xar_py_pat_binds_prep(bnds: Val, env: Val, acc_ps: Val, acc_as: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc_ps), reverse(acc_as), env)
    } else {
        let sym_2 = head(head(bnds));
        let aexpr = tail(head(bnds));
        let (nm, env2) = xar_env_alloc(sym_2, env, "py", true);
        xar_py_pat_binds_prep(tail(bnds), env2, cons(nm, acc_ps), cons(aexpr, acc_as))
    }
}

/// Python 3.10+ native `match` statement pattern compiler
/// Test whether a pattern symbol is a variable binder rather than `_`, `nil`, `t`, or a 0-field ADT variant (a
/// top-level `else` head was already normalized to `_`).
pub fn xar_py_pat_is_var_in_p(pat: Val, env: Val, stbl: Val) -> Val {
    if symbolp(pat) {
        {
            let nm = pat.to_string();
            (
                (!(nm == "_")) &&
                (
                    (!(nm == "nil")) &&
                    ((!(nm == "t")) && (!(al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))))))
                )
            )
        }
    } else {
        None
    }
}

/// Flatten nested (cons p1 (cons p2 ... tail)) for Python PEP 634 sequence patterns.
/// Returns (values heads-list tail-pat ok-p). Valid PEP 634 tails: nil, 'nil, (list ...), _, else, or bare var.
pub fn xar_py_cons_flatten(pat: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (pairp(pat) &&
        symbolp(head(pat)) &&
        (head(pat).to_string() == "cons") &&
        (xar_proper_list_len(tail(pat)) == 2)) {
        xar_py_cons_flatten(head(tail(tail(pat))), env, stbl, cons(head(tail(pat)), acc))
    } else if (pat.is_none() ||
        (symbolp(pat) && (pat.to_string() == "nil")) ||
        (pairp(pat) &&
            symbolp(head(pat)) &&
            al_eq(head(pat), sym("quote")) &&
            head(tail(pat)).is_none())) {
        (reverse(acc), None, true)
    } else if (pairp(pat) &&
        symbolp(head(pat)) &&
        (head(pat).to_string() == "list") &&
        al_truthy(&(xar_proper_list_p(tail(pat))))) {
        (xar_append_fast(reverse(acc), tail(pat)), None, true)
    } else if (symbolp(pat) && (pat.to_string() == "_")) {
        (reverse(acc), sym("_"), true)
    } else if al_truthy(&(xar_py_pat_is_var_in_p(pat, env, stbl))) {
        (reverse(acc), pat, true)
    } else {
        (None, None, None)
    }
}

/// Python PEP 634 `case 0:` / `case 1:` / `case 1.0:` uses `==`, conflating bool/int/float.
/// Reject bare and quoted numeric literals here so Python falls back to the `al_equal` if-chain!
/// Check whether a pattern can be compiled directly to a Python 3.10+ `match`/`case` pattern without
/// losing semantics or PEP 634 irrefutability rules (`_` and `else` are only valid when `is-last`).
pub fn xar_py_pat_can_match_in_p(pat: Val, env: Val, stbl: Val, is_last: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || stringp(pat)) {
        true
    } else if (numberp(pat) || f64p(pat)) {
        None
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "nil") {
            true
        } else {
            (if (nm == "t") { true } else { al_or(xar_adt_zero_field_in_p(pat, env, stbl), || is_last) })
        }
    } else if (!pairp(pat)) {
        None
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        (
            symbolp(head(tail(pat))) ||
            (head(tail(pat)).is_none() || (al_eq(head(tail(pat)), true) || stringp(head(tail(pat)))))
        )
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit"))) {
        None
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            if al_truthy(&(xar_or_same_vars_in_p(args, env, stbl))) {
                if al_truthy(&(xar_py_pats_no_quote_p(args))) {
                    xar_py_pats_can_match_or_in_p(args, env, stbl, is_last)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (hn == "cons") {
            if (xar_proper_list_len(args) == 2) {
                let (heads, _tail, ok_f) = xar_py_cons_flatten(pat, env, stbl, None);
                (if al_truthy(&(ok_f)) { xar_py_pats_can_match_in_p(heads, env, stbl, true) } else { None })
            } else {
                None
            }
        } else if al_truthy(&(xar_str_eq2(hn, "list", "vec"))) {
            xar_py_pats_can_match_in_p(args, env, stbl, true)
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            if (xar_proper_list_len(args) == xar_proper_list_len(xar_stbl_get_fields_in(hn, env, stbl))) {
                xar_py_pats_can_match_in_p(args, env, stbl, true)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify that every sub-pattern in a list is eligible for Python native `match`/`case` compilation.
pub fn xar_py_pats_can_match_in_p(ps: Val, env: Val, stbl: Val, is_last: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if al_truthy(&(xar_py_pat_can_match_in_p(head(ps), env, stbl, is_last))) {
        xar_py_pats_can_match_in_p(tail(ps), env, stbl, is_last)
    } else {
        None
    }
}

/// Verify `or` sub-patterns under PEP 634: irrefutable patterns are only allowed in the final alternative
/// when the `or` itself is in final/guarded position.
pub fn xar_py_pats_can_match_or_in_p(ps: Val, env: Val, stbl: Val, is_last: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if tail(ps).is_none() {
        xar_py_pat_can_match_in_p(head(ps), env, stbl, is_last)
    } else if al_truthy(&(xar_py_pat_can_match_in_p(head(ps), env, stbl, None))) {
        xar_py_pats_can_match_or_in_p(tail(ps), env, stbl, is_last)
    } else {
        None
    }
}

/// Reject quoted symbols inside Python `or` patterns since they require guard temporaries unsupported
/// across `|` alternatives.
pub fn xar_py_pats_no_quote_p(ps: Val) -> Val {
    if (!pairp(ps)) {
        ps.is_none()
    } else {
        let p = head(ps);
        if (pairp(p) &&
            symbolp(head(p)) &&
            al_eq(head(p), sym("quote")) &&
            pairp(tail(p)) &&
            symbolp(head(tail(p)))) {
            None
        } else if pairp(p) {
            (if al_truthy(&(xar_py_pats_no_quote_p(p))) { xar_py_pats_no_quote_p(tail(ps)) } else { None })
        } else {
            xar_py_pats_no_quote_p(tail(ps))
        }
    }
}

/// Check every clause of a `(match ...)` for Python native `match`/`case` eligibility, rejecting
/// non-final unguarded wildcards (including ADT `t` catch-alls).
pub fn xar_py_match_all_ok_loop(clauses: Val, env: Val, stbl: Val, is_adt: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            None
        } else {
            let (pat, has_g, _g, _b) = xar_split_match_clause(cl);
            let allow_wild = (if rem.is_none() { true } else { has_g });
            if (al_truthy(&(is_adt)) && al_eq(pat, true) && (!al_truthy(&(allow_wild)))) {
                None
            } else if al_truthy(&(xar_py_pat_can_match_in_p(pat, env, stbl, allow_wild))) {
                xar_py_match_all_ok_loop(rem, env, stbl, is_adt)
            } else {
                None
            }
        }
    }
}

/// Determine whether an entire `(match ...)` can use Python 3.10+ native `match`/`case`, falling back
/// to `if`/`elif` otherwise.
pub fn xar_py_match_all_ok_in_p(clauses: Val, env: Val, stbl: Val) -> Val {
    xar_py_match_all_ok_loop(clauses, env, stbl, xar_match_adt_in_p(clauses, env, stbl))
}

/// Allocate an unused `_xa_mN` temporary identifier for guarding quoted-symbol patterns in Python
/// `match`.
pub fn xar_py_fresh_temp(gid: Val, env: Val) -> Val {
    let used = xar_env_used(env);
    let cand = concat("_xa_m", gid.to_string());
    if used.contains_key(cand) {
        xar_py_fresh_temp(al_wrap((gid + 1)), env)
    } else {
        let nenv = vec![
            xar_env_rmap(env),
            map_put(used, cand, true),
            xar_env_kw(env),
            xar_env_curmod(env),
            xar_env_aliases(env),
            xar_env_unqual(env)
        ];
        (cand, nenv, al_wrap((gid + 1)))
    }
}

pub fn xar_str_list_has_p(xs: Val, s: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xar_str_list_has_p(tail(xs), s)
    }
}

pub fn xar_py_star_norm_lines(svs: Val, lvl: Val, acc: Val) -> Val {
    if svs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let v = head(svs);
        xar_py_star_norm_lines(tail(svs), lvl, cons(concat(xar_indent(lvl), v, " = ", v, " or None\n"), acc))
    }
}

pub fn xar_py_star_guard_args(svs: Val, acc: Val) -> Val {
    if svs.is_none() {
        reverse(acc)
    } else {
        xar_py_star_guard_args(tail(svs), cons(concat("(", head(svs), " or None)"), acc))
    }
}

/// Compile Python `match` pattern -> (values pat-str guards-rev star-vars-rev env gid)
/// `shared` maps bound symbol names from earlier `or` alternatives to their already-allocated rendered names.
/// `stars` collects capture variable names bound via `*rest` so empty `[]` is normalized to `None` (Alien `nil`).
pub fn xar_py_compile_pat_in(pat: Val, env: Val, stbl: Val, guards: Val, stars: Val, gid: Val, shared: Val) -> Val {
    if pat.is_none() {
        ("None", guards, stars, env, gid)
    } else if al_eq(pat, true) {
        ("True", guards, stars, env, gid)
    } else if (numberp(pat) || f64p(pat)) {
        (xar_num_lit(pat, "py"), guards, stars, env, gid)
    } else if stringp(pat) {
        (xar_escape_str(pat), guards, stars, env, gid)
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "_") {
            ("_", guards, stars, env, gid)
        } else if (nm == "nil") {
            ("None", guards, stars, env, gid)
        } else if (nm == "t") {
            ("True", guards, stars, env, gid)
        } else if al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))) {
            (concat(xar_lookup_pascal_in(nm, env, stbl, xar_stbl_kw(stbl, "py"), "py"), "()"), guards, stars, env, gid)
        } else if ((!shared.is_none()) && shared.contains_key(nm)) {
            (shared.get(nm), guards, stars, env, gid)
        } else {
            let (vn, env2) = xar_env_alloc(pat, env, "py", true);
            (vn, guards, stars, env2, gid)
        }
    } else if (pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        let qv = head(tail(pat));
        if qv.is_none() {
            ("None", guards, stars, env, gid)
        } else if al_eq(qv, true) {
            ("True", guards, stars, env, gid)
        } else if (numberp(qv) || f64p(qv)) {
            (xar_num_lit(qv, "py"), guards, stars, env, gid)
        } else if stringp(qv) {
            (xar_escape_str(qv), guards, stars, env, gid)
        } else {
            let (gv, env2, gid2) = xar_py_fresh_temp(gid, env);
            let gcond = concat(gv, " == ", xar_render_quote(qv, "py"));
            (gv, cons(gcond, guards), stars, env2, gid2)
        }
    } else if (pairp(pat) && symbolp(head(pat))) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            if args.is_none() {
                ("_", guards, stars, env, gid)
            } else {
                let (p0, g1, s1, env1, gid1) = xar_py_compile_pat_in(head(args), env, stbl, guards, stars, gid, shared);
                let v0 = xar_pat_bind_vars_in(head(args), env, stbl, HashMap::new());
                let or_sh = xar_shared_add_vars(map_keys(v0), xar_env_rmap(env1), (if shared.is_none() { HashMap::new() } else { shared }));
                let (ps, g2, s2, env2, gid2) = xar_py_compile_pat_list_in(tail(args), env1, stbl, g1, s1, gid1, or_sh, vec![p0]);
                (string_join(ps, " | "), g2, s2, env2, gid2)
            }
        } else if (hn == "cons") {
            let (heads, tail_pat, _ok) = xar_py_cons_flatten(pat, env, stbl, None);
            let (ps, g1, s1, env1, gid1) = xar_py_compile_pat_list_in(heads, env, stbl, guards, stars, gid, shared, None);
            if tail_pat.is_none() {
                (concat("[", string_join(ps, ", "), "]"), g1, s1, env1, gid1)
            } else {
                let (tstr, g2, s2, env2, gid2) = xar_py_compile_pat_in(tail_pat, env1, stbl, g1, s1, gid1, shared);
                let is_w = (tstr == "_");
                let rest_p = (if al_truthy(&(is_w)) { "*_" } else { concat("*", tstr) });
                let s3 = if (al_truthy(&(is_w)) || al_truthy(&(xar_str_list_has_p(s2, tstr)))) {
                    s2
                } else {
                    cons(tstr, s2)
                };
                (concat("[", string_join(xar_append_fast(ps, vec![rest_p]), ", "), "]"), g2, s3, env2, gid2)
            }
        } else if (hn == "list") {
            if args.is_none() {
                ("None", guards, stars, env, gid)
            } else {
                let (ps, g2, s2, env2, gid2) = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, None);
                (concat("[", string_join(ps, ", "), "]"), g2, s2, env2, gid2)
            }
        } else if (hn == "vec") {
            let (ps, g2, s2, env2, gid2) = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, None);
            (concat("[", string_join(ps, ", "), "]"), g2, s2, env2, gid2)
        } else {
            let sname = xar_lookup_pascal_in(hn, env, stbl, xar_stbl_kw(stbl, "py"), "py");
            let (ps, g2, s2, env2, gid2) = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, None);
            (concat(sname, "(", string_join(ps, ", "), ")"), g2, s2, env2, gid2)
        }
    } else {
        ("_", guards, stars, env, gid)
    }
}

/// Compile a list of sub-patterns for Python native `match`, threading guard expressions, lexical env,
/// and temp IDs.
pub fn xar_py_compile_pat_list_in(pats: Val, env: Val, stbl: Val, guards: Val, stars: Val, gid: Val, shared: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        (reverse(acc), guards, stars, env, gid)
    } else {
        let (ps, g2, s2, env2, gid2) = xar_py_compile_pat_in(head(pats), env, stbl, guards, stars, gid, shared);
        xar_py_compile_pat_list_in(tail(pats), env2, stbl, g2, s2, gid2, shared, cons(ps, acc))
    }
}

pub fn xar_py_compile_pat(pat: Val, env: Val, stbl: Val, guards: Val, gid: Val) -> Val {
    xar_py_compile_pat_in(pat, env, stbl, guards, None, gid, None)
}

/// Emit Python 3.10+ `case <pat> [if <guards>]:` blocks for every clause of a native `match`
/// statement.
pub fn xar_render_py_match_clauses(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_adt: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        bytes_concat(reverse(acc))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_py_match_clauses(rem, mode, lvl, env, stbl, is_adt, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let is_wild = if al_eq(pat, sym("_")) {
                true
            } else {
                (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
            };
            let (pstr, guards0, stars0, env2, _gid) = if al_truthy(&(is_wild)) {
    ("_", None, None, env, 0)
} else {
    xar_py_compile_pat(pat, env, stbl, None, 0)
};
            let svs = reverse(stars0);
            let g0 = (if al_truthy(&(has_g)) { xar_render_cond(guard, env2, stbl, "py") } else { None });
            let g1 = if (al_truthy(&(has_g)) && (!svs.is_none())) {
                concat("(lambda ", string_join(svs, ", "), ": ", g0, ")(", string_join(xar_py_star_guard_args(svs, None), ", "), ")")
            } else {
                g0
            };
            let guards = (if al_truthy(&(has_g)) { cons(g1, guards0) } else { guards0 });
            let pad = xar_indent(lvl);
            let graw = if guards.is_none() {
                ""
            } else {
                {
                    let gs = reverse(guards);
                    if tail(gs).is_none() {
                        head(gs)
                    } else {
                        xar_fmt_bin_chain(gs, "and", "    ", 96)
                    }
                }
            };
            let gstr = if guards.is_none() {
                ""
            } else {
                concat(" if ", xar_indent_cont(xar_wrap_py_cond(graw), pad))
            };
            let hdr = concat(pad, "case ", pstr, gstr, ":\n");
            let norm_s = xar_py_star_norm_lines(svs, al_wrap((lvl + 1)), None);
            let b1 = (if raw_body.is_none() { vec![None] } else { raw_body });
            let bstr = concat(norm_s, xar_render_stmts(b1, mode, al_wrap((lvl + 1)), env2, stbl, "py", None));
            xar_render_py_match_clauses(rem, mode, lvl, env, stbl, is_adt, cons(bstr, cons(hdr, acc)))
        }
    }
}

/// JS/TS/Py-fallback `match` via clean if/else if/else chain
/// Join non-empty Rust boolean conjunction parts with ` && ` (or `"true"` when empty).
pub fn xar_rust_and_parts(parts: Val) -> Val {
    if parts.is_none() {
        "true"
    } else if tail(parts).is_none() {
        head(parts)
    } else {
        concat("(", string_join(parts, " && "), ")")
    }
}

/// Filter out trivial `"true"` conditions from a Rust conjunction list.
pub fn xar_rust_keep_nontrivial(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xar_rust_keep_nontrivial(tail(xs), (if (head(xs) == "true") { acc } else { cons(head(xs), acc) }))
    }
}

/// Emit local variable binding statements (`nm = expr` / `const nm = expr` / `let nm = expr`) for a
/// matched branch's extracted fields.
pub fn xar_emit_pat_binds(bnds: Val, lvl: Val, env: Val, lang: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, bytes_concat(reverse(acc)))
    } else {
        let sym_2 = head(head(bnds));
        let aexpr = tail(head(bnds));
        let pad = xar_lang_indent(lang, lvl);
        let (nm, env2) = xar_env_alloc(sym_2, env, lang, true);
        let line = (if (lang == "py") { concat(pad, nm, " = ", aexpr, "\n") } else { (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { concat(pad, "const ", nm, " = ", aexpr, ";\n") } else { concat(pad, "let ", nm, " = ", aexpr, ";\n") }) });
        xar_emit_pat_binds(tail(bnds), lvl, env2, lang, cons(line, acc))
    }
}

/// Pair bound guard parameter names with their scrutinee access expressions for inline guard
/// evaluation.
pub fn xar_collect_guard_bind_parts(bnds: Val, env2: Val, lang: Val, acc_p: Val, acc_a: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc_p), reverse(acc_a))
    } else {
        let b = head(bnds);
        let nm = xar_env_lookup(head(b), env2, lang);
        let ax = tail(b);
        xar_collect_guard_bind_parts(tail(bnds), env2, lang, cons(nm, acc_p), cons(ax, acc_a))
    }
}

/// Render a `:when` guard expression, wrapping it in an immediately invoked lambda/closure when the
/// guard references pattern binders.
pub fn xar_render_guard_with_binds(guard: Val, bnds: Val, env2: Val, stbl: Val, lang: Val) -> Val {
    let gstr = xar_render_cond(guard, env2, stbl, lang);
    if bnds.is_none() {
        gstr
    } else {
        let (pnames, accs) = xar_collect_guard_bind_parts(bnds, env2, lang, None, None);
        if (lang == "py") {
            concat("(lambda ", string_join(pnames, ", "), ": ", gstr, ")(", string_join(accs, ", "), ")")
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            concat("((", string_join(pnames, ", "), ") => ", gstr, ")(", string_join(accs, ", "), ")")
        } else {
            concat("(|", string_join(pnames, ", "), "| ", gstr, ")(", string_join(accs, ", "), ")")
        }
    }
}

/// Compile an `if`-chain pattern condition for any target language (returning true literal on wildcards).
pub fn xar_if_pat_cond(pat: Val, scrut: Val, env: Val, stbl: Val, lang: Val, is_wild: Val) -> Val {
    if al_truthy(&(is_wild)) {
        if (lang == "py") {
            "True"
        } else {
            "true"
        }
    } else {
        xar_pjtr_m_pat_cond_in(pat, scrut, env, stbl, lang)
    }
}

pub fn xar_render_if_match_or_guarded(scrut: Val, alts: Val, guard: Val, body: Val, rem: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val, first: Val, is_adt: Val, prev_conds: Val, acc: Val) -> Val {
    if alts.is_none() {
        xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, first, is_adt, acc)
    } else {
        let pat = head(alts);
        let is_wild = if al_eq(pat, sym("_")) {
            true
        } else {
            (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
        };
        let cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild);
        let base_true = xar_str_eq2(cond_base, "True", "true");
        let pad = xar_lang_indent(lang, lvl);
        let bnds = if al_truthy(&(is_wild)) {
            None
        } else {
            reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, None))
        };
        let (env2, bnd_s) = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None);
        let stbl2 = if al_truthy(&(is_wild)) {
            xar_stbl_clear_match_scrut(stbl)
        } else {
            xar_stbl_pat_tys(stbl, pat, env, lang)
        };
        let gstr = xar_render_guard_with_binds(guard, bnds, env2, stbl2, lang);
        let c1 = (if al_truthy(&(base_true)) { gstr } else { (if (lang == "py") { concat(cond_base, " and ", gstr) } else { concat(cond_base, " && ", gstr) }) });
        let cond_s = xar_prepend_prev_negs(prev_conds, c1, lang);
        let bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, lang, None);
        let hdr = xar_fmt_if_hdr(pad, (if al_truthy(&(first)) { "if" } else { (if (lang == "py") { "elif" } else { "} else if" }) }), cond_s, lang);
        xar_render_if_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, lang, None, is_adt, cons(cond_base, prev_conds), cons(bstr, cons(bnd_s, cons(hdr, acc))))
    }
}

/// Format a JS/TS/Python/Rust `if` or `else if` header line, indenting multi-line conditions cleanly.
pub fn xar_fmt_if_hdr(pad: String, kw: String, cstr: String, lang: String) -> String {
    if (lang == "py") {
        let wc = xar_indent_cont(xar_wrap_py_cond(cstr), pad);
        concat(pad, kw, " ", wc, ":\n")
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        concat(pad, kw, " (", xar_indent_cont(cstr, pad), ") {\n")
    } else {
        concat(pad, kw, " ", xar_indent_cont(cstr, pad), " {\n")
    }
}

/// Emit sequential return-mode `if` blocks for JS/TS `match` clauses so `:when` guards use bound
/// local `const` declarations instead of giant inline arrow-function IIFEs.
pub fn xar_render_js_ret_match_clauses(scrut: Val, clauses: Val, lvl: Val, env: Val, stbl: Val, lang: Val, is_adt: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        bytes_concat(reverse(cons(concat(xar_lang_indent(lang, lvl), "return null;\n"), acc)))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            if al_truthy(&(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
                let alts = xar_pat_expand_ors_in(pat, env, stbl);
                if al_truthy(&(has_g)) {
                    xar_render_if_match_or_guarded(scrut, alts, guard, body, rem, "ret", lvl, env, stbl, lang, true, is_adt, None, acc)
                } else {
                    xar_render_js_ret_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), lvl, env, stbl, lang, is_adt, acc)
                }
            } else {
                let is_wild = if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
                };
                let cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild);
                let base_true = (cond_base == "true");
                let is_else = (if (!al_truthy(&(has_g))) { base_true } else { None });
                let pad = xar_lang_indent(lang, lvl);
                let pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)));
                let bnds = if al_truthy(&(is_wild)) {
                    None
                } else {
                    reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, None))
                };
                if al_truthy(&(is_else)) {
                    let (env2, bs0) = xar_emit_pat_binds(bnds, lvl, env, lang, None);
                    let b0 = xar_render_stmts(body, "ret", lvl, env2, stbl, lang, None);
                    bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                } else if (al_truthy(&(base_true)) && al_truthy(&(has_g))) {
                    if bnds.is_none() {
                        let gstr = xar_render_cond(guard, env, stbl, lang);
                        let hdr = xar_fmt_if_hdr(pad, "if", gstr, lang);
                        let bstr = xar_render_stmts(body, "ret", al_wrap((lvl + 1)), env, stbl, lang, None);
                        let blk = concat(hdr, bstr, pad, "}\n");
                        xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, cons(blk, acc))
                    } else {
                        let (env2, bnd_s) = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None);
                        let gstr = xar_render_cond(guard, env2, stbl, lang);
                        let ghdr = xar_fmt_if_hdr(pad1, "if", gstr, lang);
                        let bstr = xar_render_stmts(body, "ret", al_wrap((lvl + 2)), env2, stbl, lang, None);
                        let blk = concat(pad, "{\n", bnd_s, ghdr, bstr, pad1, "}\n", pad, "}\n");
                        xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, cons(blk, acc))
                    }
                } else {
                    let (env2, bnd_s) = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None);
                    let hdr = xar_fmt_if_hdr(pad, "if", cond_base, lang);
                    let inner = if al_truthy(&(has_g)) {
                        {
                            let gstr = xar_render_cond(guard, env2, stbl, lang);
                            let ghdr = xar_fmt_if_hdr(pad1, "if", gstr, lang);
                            let bstr = xar_render_stmts(body, "ret", al_wrap((lvl + 2)), env2, stbl, lang, None);
                            concat(bnd_s, ghdr, bstr, pad1, "}\n")
                        }
                    } else {
                        concat(bnd_s, xar_render_stmts(body, "ret", al_wrap((lvl + 1)), env2, stbl, lang, None))
                    };
                    let blk = concat(hdr, inner, pad, "}\n");
                    xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, cons(blk, acc))
                }
            }
        }
    }
}

/// Lower a `match` into an `if`/`elif`/`else` (or `if`/`else if`/`else`) statement chain across Python
/// fallback, JS/TS, and Rust fallback.
pub fn xar_render_if_match_clauses(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val, first: Val, is_adt: Val, acc: Val) -> Val {
    if (al_truthy(&(first)) &&
        acc.is_none() &&
        al_truthy(&(xar_str_eq2(lang, "js", "ts"))) &&
        (mode == "ret")) {
        xar_render_js_ret_match_clauses(scrut, clauses, lvl, env, stbl, lang, is_adt, None)
    } else if (!pairp(clauses)) {
        if (!(mode == "void")) {
            let pad = xar_lang_indent(lang, lvl);
            let ret_nil = (if (lang == "py") { if al_truthy(&(first)) {
                xar_emit_ret_str("None", mode, lvl, lang)
            } else {
                concat(pad, "else:\n", xar_emit_ret_str("None", mode, al_wrap((lvl + 1)), lang))
            } } else { (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { if al_truthy(&(first)) {
                concat(pad, "return null;\n")
            } else {
                concat(pad, "} else {\n", xar_lang_indent(lang, al_wrap((lvl + 1))), "return null;\n", pad, "}\n")
            } } else { if al_truthy(&(first)) {
                concat(pad, "None\n")
            } else {
                concat(pad, "} else {\n", xar_lang_indent(lang, al_wrap((lvl + 1))), "None\n", pad, "}\n")
            } }) });
            bytes_concat(reverse(cons(ret_nil, acc)))
        } else {
            let cls = if ((!al_truthy(&(first))) && (!(lang == "py"))) {
                cons(concat(xar_lang_indent(lang, lvl), "}\n"), acc)
            } else {
                acc
            };
            bytes_concat(reverse(cls))
        }
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, first, is_adt, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            if al_truthy(&(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
                let alts = xar_pat_expand_ors_in(pat, env, stbl);
                if al_truthy(&(has_g)) {
                    xar_render_if_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, lang, first, is_adt, None, acc)
                } else {
                    xar_render_if_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, lang, first, is_adt, acc)
                }
            } else {
                let is_wild = if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
                };
                let cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild);
                let base_true = xar_str_eq2(cond_base, "True", "true");
                let is_else = (if (!al_truthy(&(has_g))) { base_true } else { None });
                let pad = xar_lang_indent(lang, lvl);
                let bnds = if al_truthy(&(is_wild)) {
                    None
                } else {
                    reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, None))
                };
                let (env2, bnd_s) = xar_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, lang, None);
                let stbl2 = if al_truthy(&(is_wild)) {
                    xar_stbl_clear_match_scrut(stbl)
                } else {
                    xar_stbl_pat_tys(stbl, pat, env, lang)
                };
                let gstr = if al_truthy(&(has_g)) {
                    xar_render_guard_with_binds(guard, bnds, env2, stbl2, lang)
                } else {
                    None
                };
                let cond_s = (if (!al_truthy(&(has_g))) { cond_base } else { (if al_truthy(&(base_true)) { gstr } else { (if (lang == "py") { xar_fmt_bin_chain(vec![cond_base, gstr], "and", "    ", 96) } else { xar_fmt_bin_chain(vec![cond_base, gstr], "&&", xar_lang_unit(lang), 96) }) }) });
                let bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, lang, None);
                if (lang == "py") {
                    let hdr = (if (al_truthy(&(first)) && al_truthy(&(is_else))) { None } else { (if al_truthy(&(first)) { xar_fmt_if_hdr(pad, "if", cond_s, "py") } else { (if al_truthy(&(is_else)) { concat(pad, "else:\n") } else { xar_fmt_if_hdr(pad, "elif", cond_s, "py") }) }) });
                    if hdr.is_none() {
                        let b0 = xar_render_stmts(body, mode, lvl, env2, stbl2, lang, None);
                        let (_e, bs0) = xar_emit_pat_binds(bnds, lvl, env, lang, None);
                        bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                    } else if al_truthy(&(is_else)) {
                        bytes_concat(reverse(cons(bstr, cons(bnd_s, cons(hdr, acc)))))
                    } else {
                        xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, None, is_adt, cons(bstr, cons(bnd_s, cons(hdr, acc))))
                    }
                } else if (al_truthy(&(first)) && al_truthy(&(is_else))) {
                    let (_e, bs0) = xar_emit_pat_binds(bnds, lvl, env, lang, None);
                    let b0 = xar_render_stmts(body, mode, lvl, env2, stbl2, lang, None);
                    bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                } else {
                    let hdr = (if al_truthy(&(first)) { xar_fmt_if_hdr(pad, "if", cond_s, lang) } else { (if al_truthy(&(is_else)) { concat(pad, "} else {\n") } else { xar_fmt_if_hdr(pad, "} else if", cond_s, lang) }) });
                    if al_truthy(&(is_else)) {
                        let endb = concat(pad, "}\n");
                        bytes_concat(reverse(cons(endb, cons(bstr, cons(bnd_s, cons(hdr, acc))))))
                    } else {
                        xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, None, is_adt, cons(bstr, cons(bnd_s, cons(hdr, acc))))
                    }
                }
            }
        }
    }
}

/// Rust native `match` pattern check & compiler
/// Check whether a pattern can be lowered to a native Rust `match` arm (literals, wildcards, `or`,
/// structs/ADT variants).
pub fn xar_rust_pat_ok_in_p(pat: Val, env: Val, stbl: Val, is_last: Val) -> Val {
    if (pat.is_none() ||
        al_eq(pat, true) ||
        numberp(pat) ||
        al_truthy(&(xar_finite_f64_p(pat))) ||
        stringp(pat)) {
        true
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "_") {
            true
        } else {
            if (nm == "nil") {
                true
            } else {
                (if (nm == "t") { true } else { al_or(xar_adt_zero_field_in_p(pat, env, stbl), || is_last) })
            }
        }
    } else if (!pairp(pat)) {
        None
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
        None
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            if al_truthy(&(xar_or_same_vars_in_p(args, env, stbl))) {
                xar_rust_pats_ok_in_p(args, env, stbl, is_last)
            } else {
                None
            }
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            if (xar_proper_list_len(args) == xar_proper_list_len(xar_stbl_get_fields_in(hn, env, stbl))) {
                xar_rust_pats_ok_in_p(args, env, stbl, true)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify that every sub-pattern in a list is eligible for native Rust `match` compilation.
pub fn xar_rust_pats_ok_in_p(ps: Val, env: Val, stbl: Val, is_last: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if al_truthy(&(xar_rust_pat_ok_in_p(head(ps), env, stbl, is_last))) {
        xar_rust_pats_ok_in_p(tail(ps), env, stbl, is_last)
    } else {
        None
    }
}

/// Determine whether all clauses of a `match` can use native Rust `match` syntax rather than an
/// `if`/`else if` fallback.
pub fn xar_rust_match_all_ok_in_p(clauses: Val, env: Val, stbl: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            None
        } else {
            let (pat, has_g, _g, _b) = xar_split_match_clause(cl);
            if al_truthy(&(xar_rust_pat_ok_in_p(pat, env, stbl, (if rem.is_none() { true } else { has_g })))) {
                xar_rust_match_all_ok_in_p(rem, env, stbl)
            } else {
                None
            }
        }
    }
}

/// Compile a pattern into native Rust `match` pattern syntax, qualifying ADT variants with
/// `Enum::Variant`.
pub fn xar_rust_compile_pat_in(pat: Val, env: Val, stbl: Val, shared: Val) -> Val {
    if pat.is_none() {
        ("None", env)
    } else if al_eq(pat, true) {
        ("true", env)
    } else if (numberp(pat) || f64p(pat)) {
        (xar_num_lit(pat, "rust"), env)
    } else if stringp(pat) {
        (xar_escape_str(pat), env)
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "_") {
            ("_", env)
        } else if (nm == "nil") {
            ("None", env)
        } else if (nm == "t") {
            ("true", env)
        } else if al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))) {
            let (ak, _bk, _m, tmod) = xar_resolve_adt_var(nm, env, stbl);
            let kw = xar_stbl_kw(stbl, "rust");
            let sname = xar_lookup_pascal_in(nm, env, stbl, kw, "rust");
            let enum_raw = stbl.get(ak);
            let enum_key = (if tmod.is_none() { enum_raw } else { concat(tmod, "/", enum_raw) });
            (concat(xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust"), "::", sname), env)
        } else if ((!shared.is_none()) && shared.contains_key(nm)) {
            (shared.get(nm), env)
        } else {
            let (vn, env2) = xar_env_alloc(pat, env, "rust", true);
            (vn, env2)
        }
    } else if (pairp(pat) && symbolp(head(pat))) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            if args.is_none() {
                ("_", env)
            } else {
                let (p0, env1) = xar_rust_compile_pat_in(head(args), env, stbl, shared);
                let v0 = xar_pat_bind_vars_in(head(args), env, stbl, HashMap::new());
                let or_sh = xar_shared_add_vars(map_keys(v0), xar_env_rmap(env1), (if shared.is_none() { HashMap::new() } else { shared }));
                let (ps, env2) = xar_rust_compile_pat_list_in(tail(args), env1, stbl, or_sh, vec![p0]);
                (string_join(ps, " | "), env2)
            }
        } else {
            let (ak, _bk, _m, tmod) = xar_resolve_adt_var(hn, env, stbl);
            let kw = xar_stbl_kw(stbl, "rust");
            let sname = xar_lookup_pascal_in(hn, env, stbl, kw, "rust");
            let ctor = if (!ak.is_none()) {
                {
                    let enum_raw = stbl.get(ak);
                    let enum_key = (if tmod.is_none() { enum_raw } else { concat(tmod, "/", enum_raw) });
                    concat(xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust"), "::", sname)
                }
            } else {
                sname
            };
            if (ak.is_none() && al_truthy(&(xar_stbl_has_in_p(hn, env, stbl)))) {
                xar_rust_compile_struct_pat(sname, xar_stbl_get_fields_in(hn, env, stbl), args, env, stbl, shared, kw)
            } else {
                let (ps, env2) = xar_rust_compile_pat_list_in(args, env, stbl, shared, None);
                if ((!ak.is_none()) && ps.is_none()) {
                    (ctor, env2)
                } else {
                    (concat(ctor, "(", string_join(ps, ", "), ")"), env2)
                }
            }
        }
    } else {
        ("_", env)
    }
}

/// Compile the `field: subpattern` items of a Rust braced struct pattern, threading lexical variable
/// allocations across sub-patterns.
pub fn xar_rust_struct_pat_items(fields: Val, args: Val, env: Val, stbl: Val, shared: Val, kw: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        (reverse(acc), env)
    } else {
        let (ps, env2) = xar_rust_compile_pat_in(head(args), env, stbl, shared);
        let fnm = xar_sanitize_ident(head(fields).to_string(), "rust", kw);
        let item = (if (fnm == ps) { fnm } else { concat(fnm, ": ", ps) });
        xar_rust_struct_pat_items(tail(fields), tail(args), env2, stbl, shared, kw, cons(item, acc))
    }
}

/// Render a declared struct as a Rust braced `Name { field: pat, .. }` pattern, since rendered Alien
/// structs are named-field structs and never tuple structs.
pub fn xar_rust_compile_struct_pat(sname: Val, fields: Val, args: Val, env: Val, stbl: Val, shared: Val, kw: Val) -> Val {
    let (items, env2) = xar_rust_struct_pat_items(fields, args, env, stbl, shared, kw, None);
    let partial = (xar_proper_list_len(args) < xar_proper_list_len(fields));
    let all = (if al_truthy(&(partial)) { append(items, vec![".."]) } else { items });
    if all.is_none() {
        (concat(sname, " {}"), env2)
    } else {
        (concat(sname, " { ", string_join(all, ", "), " }"), env2)
    }
}

/// Compile a list of sub-patterns for Rust `match`, threading lexical variable allocations.
pub fn xar_rust_compile_pat_list_in(pats: Val, env: Val, stbl: Val, shared: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        (reverse(acc), env)
    } else {
        let (ps, env2) = xar_rust_compile_pat_in(head(pats), env, stbl, shared);
        xar_rust_compile_pat_list_in(tail(pats), env2, stbl, shared, cons(ps, acc))
    }
}

pub fn xar_rust_compile_pat(pat: Val, env: Val, stbl: Val) -> Val {
    xar_rust_compile_pat_in(pat, env, stbl, None)
}

/// Emit Rust `match` arms with optional `if` guards and an exhaustive `_ => ...` fallback when the
/// last arm is guarded.
pub fn xar_render_rust_match_clauses(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_adt: Val, last_guarded: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        let acc2 = if al_truthy(&(last_guarded)) {
            cons(concat(xar_indent(lvl), "_ => ", (if (mode == "void") { "{}\n" } else { "None\n" })), acc)
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_rust_match_clauses(rem, mode, lvl, env, stbl, is_adt, last_guarded, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let is_wild = if al_eq(pat, sym("_")) {
                true
            } else {
                (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
            };
            let (pstr, env2) = (if al_truthy(&(is_wild)) { ("_", env) } else { xar_rust_compile_pat(pat, env, stbl) });
            let stbl2 = if al_truthy(&(is_wild)) {
                xar_stbl_clear_match_scrut(stbl)
            } else {
                xar_stbl_pat_tys(stbl, pat, env, "rust")
            };
            let pad = xar_indent(lvl);
            let gpart = if al_truthy(&(has_g)) {
                concat(" if ", xar_render_cond(guard, env2, stbl2, "rust"))
            } else {
                ""
            };
            let hdr = concat(pad, pstr, gpart, " => {\n");
            let b1 = (if raw_body.is_none() { vec![None] } else { raw_body });
            let bstr = xar_render_stmts(b1, mode, al_wrap((lvl + 1)), env2, stbl2, "rust", None);
            let endb = concat(pad, "}\n");
            xar_render_rust_match_clauses(rem, mode, lvl, env, stbl, is_adt, has_g, cons(endb, cons(bstr, cons(hdr, acc))))
        }
    }
}

