// [Alien pure view (rust) | 149 fns, 0 structs | 18 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Up-front program validation (parity with the compiler's xa-check-no-internal-ops): the whole program is walked
/// before anything runs, so malformed special-form shapes (let/case/cond/lambda/... anywhere in a body, reachable or not),
/// duplicate else clauses and forbidden internal compiler names are rejected exactly like the compilers do.
/// Returns proper list length or -1 for improper tails during up-front AST validation.
pub fn xae_pv_plen(xs: Val, n: Val) -> Val {
    if pairp(xs) {
        xae_pv_plen(tail(xs), (n + 1))
    } else if xs.is_none() {
        n
    } else {
        -1
    }
}

/// String-equality membership check over small fixed keyword and internal-op lists.
pub fn xae_pv_member(s: String, names: XaeStrList) -> bool {
    xae_list_any_p(
        (|nm| {
            (s == nm)
        }),
        names
    )
}

/// Recognizes compiler-internal __xa_* operator names forbidden in user code.
pub fn xae_pv_internal_op_p(hn: Val) -> Val {
    xae_pv_member(hn, vec![
        "__xa_raw_f64_struct",
        "__xa_raw_f64_ref",
        "__xa_raw_i64_struct",
        "__xa_raw_i64_ref",
        "__xa_recv_stash_take",
        "__xa_recv_stash_put",
        "__xa_recv_deadline",
        "__xa_recv_mbox_raw",
        "__xa_uniq",
        "__xa_while",
        "__xa_setq",
        "__xa_str_range_to_sym",
        "__xa_map_get_str_range",
        "__xa_mod_priv_meta",
        "__xa_mod_top",
        "__xa_contract_fail",
        "__xa_contract_nonnegative",
        "__xa_str_range_eq",
        "__xa_str_range_to_str",
        "__xa_slice_chk",
        "__xa_struct_meta",
        "__xa_data_meta",
        "__xa_par_run",
        "__xa_future",
        "__xa_par_vec",
        "__xa_par_ref"
    ])
}

/// Checks whether a symbol name carries the reserved __xa_ compiler prefix.
pub fn xae_pv_xa_pfx_p(s: Val) -> Val {
    (
        (s.len() >= 5) &&
        ((&string_downcase(s)[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
    )
}

/// Checks whether a symbol name carries the __xa_licm_ loop-invariant code motion prefix allowed in let/setq.
pub fn xae_pv_licm_pfx_p(s: Val) -> Val {
    (
        (s.len() >= 10) &&
        ((&string_downcase(s)[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_licm_")
    )
}

/// Rejects forbidden internal names (__xa_*, __xae_b_*, __xam_*, quote, __xa_vec_lit) in binder positions.
pub fn xae_pv_bad_bind_p(s: Val, allow_licm: Val) -> Val {
    let low = string_downcase(s);
    if ((low == "quote") || (low == "__xa_vec_lit")) {
        true
    } else if al_truthy(&(xae_pv_internal_op_p(low))) {
        true
    } else if al_truthy(&(xae_mac_xam_pfx_p(low))) {
        true
    } else if ((low.len() >= 8) &&
        ((&low[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xae_b_")) {
        true
    } else if al_truthy(&(xae_pv_xa_pfx_p(low))) {
        if al_truthy(&(allow_licm)) {
            xae_pv_licm_pfx_p(low).is_none()
        } else {
            true
        }
    } else {
        None
    }
}

/// Rejects forbidden internal compiler symbols appearing in expression value positions.
pub fn xae_pv_bad_val_sym_p(s: Val) -> Val {
    let low = string_downcase(s);
    if (low == "__xa_vec_lit") {
        true
    } else {
        al_or(
            xae_pv_internal_op_p(low),
            || al_or(
                xae_mac_xam_pfx_p(low),
                || if ((low.len() >= 8) &&
                        ((&low[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xae_b_")) {
                    true
                } else {
                    (if al_truthy(&(xae_pv_xa_pfx_p(low))) { xae_pv_licm_pfx_p(low).is_none() } else { None })
                }
            )
        )
    }
}

/// Rejects forbidden internal compiler symbols in call-head position (permitting __xa_vec_lit and shielded hygienic builtin aliases).
pub fn xae_pv_bad_op_head_p(s: Val) -> Val {
    let low = string_downcase(s);
    al_or(
        xae_pv_internal_op_p(low),
        || al_or(
            xae_mac_xam_pfx_p(low),
            || if ((low.len() >= 8) &&
                    ((&low[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xae_b_")) {
                true
            } else {
                if al_truthy(&(xae_pv_xa_pfx_p(low))) {
                    ((!(low == "__xa_vec_lit")) && xae_shielded_bi_alias_name(low).is_none())
                } else {
                    None
                }
            }
        )
    )
}

/// Raises the compiler-parity error for forbidden internal compiler operators in user code.
pub fn xae_pv_forbid(s: Val) -> Val {
    xae_raise(concat("Forbidden internal compiler op in user code: ", s))
}

/// Recognizes case default clause heads else and t for duplicate-else detection.
pub fn xae_pv_case_else_p(hd: Val) -> Val {
    if symbolp(hd).is_none() {
        None
    } else {
        let nm = hd.to_string();
        ((nm == "else") || (nm == "t"))
    }
}

/// Identifies special forms whose argument list shape is validated up front before execution.
pub fn xae_pv_shape_special_p(hn: Val) -> Val {
    xae_pv_member(hn, vec![
        "if",
        "let",
        "par-let",
        "let*",
        "quote",
        "setq",
        "while",
        "lambda",
        "bind",
        "mv-let",
        "case",
        "cond",
        "defvar",
        "match",
        "recv-match",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "def",
        "defun",
        "def-",
        "defun-local",
        "return-val",
        "progn",
        "and",
        "or",
        "with-arena",
        "catch-return",
        "values",
        "future",
        "->>"
    ])
}

/// Validates that every let/par-let/let* binding entry is a proper 2-element (lhs init) pair.
pub fn xae_pv_shape_let_bnds(bnds: Val, hn: Val) -> Val {
    if bnds.is_none() {
        true
    } else if pairp(bnds).is_none() {
        xae_raise(concat("Malformed ", hn, " bindings list"))
    } else {
        let b = head(bnds);
        let n = (if pairp(b) { xae_pv_plen(b, 0) } else { -1 });
        if ((n == 2) &&
            head(b).is_none().is_none() &&
            (symbolp(head(b)) || (pairp(head(b)) && symbolp(head(head(b)))))) {
            xae_pv_shape_let_bnds(tail(bnds), hn)
        } else {
            xae_raise(concat("Invalid ", hn, " binding: ", xae_format_sexp(b)))
        }
    }
}

/// Validates that a parameter/binder list is a proper list of non-nil symbols or (name ...) pairs.
pub fn xae_pv_shape_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        xae_raise("Malformed argument list")
    } else {
        let p = head(ps);
        if ((symbolp(p) && p.is_none().is_none()) || (pairp(p) && symbolp(head(p)))) {
            xae_pv_shape_params(tail(ps))
        } else {
            xae_raise("Malformed argument list")
        }
    }
}

/// Validates lambda binders (bare non-nil symbol, 2-elem (sym Type), or 3-elem (sym Type pred)) while rejecting top-level ! unique types.
pub fn xae_pv_shape_lambda_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        xae_raise("Malformed argument list")
    } else {
        let p = head(ps);
        if (symbolp(p) && (!p.is_none())) {
            if (string_downcase(p.to_string()) == "&rest") {
                xae_pv_shape_lambda_bind_params(tail(ps))
            } else {
                xae_pv_shape_lambda_params(tail(ps))
            }
        } else if (pairp(p) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            pairp(tail(p)) &&
            (tail(tail(p)).is_none() ||
                (pairp(tail(tail(p))) && tail(tail(tail(p))).is_none() && pairp(nth(2, p))))) {
            if al_truthy(&(xae_type_has_top_bang_p(head(tail(p))))) {
                xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
            } else {
                xae_pv_shape_lambda_params(tail(ps))
            }
        } else {
            xae_raise("Malformed argument list")
        }
    }
}

/// Validates bind/mv-let binders (bare non-nil symbol or 2-elem (sym Type)) while rejecting top-level ! unique types.
pub fn xae_pv_shape_lambda_bind_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        xae_raise("Malformed argument list")
    } else {
        let p = head(ps);
        if (symbolp(p) && (!p.is_none())) {
            xae_pv_shape_lambda_bind_params(tail(ps))
        } else if (pairp(p) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            pairp(tail(p)) &&
            tail(tail(p)).is_none()) {
            if al_truthy(&(xae_type_has_top_bang_p(head(tail(p))))) {
                xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
            } else {
                xae_pv_shape_lambda_bind_params(tail(ps))
            }
        } else {
            xae_raise("Malformed argument list")
        }
    }
}

/// Validates case clause shapes, proper datum lists, and rejects duplicate else/t clauses.
pub fn xae_pv_shape_case_cls(cls: Val, seen: Val) -> Val {
    if cls.is_none() {
        true
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xae_raise("Malformed case clauses")
        } else if (xae_pv_plen(cl, 0) < 1) {
            xae_raise("Malformed case clauses")
        } else if (pairp(head(cl)) && (xae_pv_plen(head(cl), 0) < 0)) {
            xae_raise("Malformed case datum list")
        } else if al_truthy(&(xae_pv_case_else_p(head(cl)))) {
            if al_truthy(&(seen)) {
                xae_raise("Duplicate else clause in case")
            } else {
                xae_pv_shape_case_cls(tail(cls), true)
            }
        } else {
            xae_pv_shape_case_cls(tail(cls), seen)
        }
    }
}

/// Validates that every cond clause is a non-empty proper list.
pub fn xae_pv_shape_cond_cls(cls: Val) -> Val {
    if cls.is_none() {
        true
    } else {
        let cl = head(cls);
        if cl.is_none() {
            xae_raise("Empty cond clause")
        } else if (xae_pv_plen(cl, 0) < 1) {
            xae_raise("Malformed cond clauses")
        } else {
            xae_pv_shape_cond_cls(tail(cls))
        }
    }
}

/// Validates that every match clause is a non-empty proper list.
pub fn xae_pv_shape_match_cls(cls: Val) -> Val {
    if cls.is_none() {
        true
    } else if (xae_pv_plen(head(cls), 0) < 1) {
        xae_raise("Malformed match clauses")
    } else if (symbolp(head(head(cls))) &&
        (!head(head(cls)).is_none()) &&
        (string_downcase(head(head(cls)).to_string()) == "quote")) {
        xae_pv_forbid("quote")
    } else {
        xae_pv_shape_match_cls(tail(cls))
    }
}

/// Validates arity and sub-clause structure for case, cond, defvar, match, recv-match, def*, return-val, future, and ->>.
pub fn xae_pv_shape_form_b(hn: Val, args: Val, n: Val) -> Val {
    if (hn == "case") {
        if (n < 1) {
            xae_raise("case requires a key expression")
        } else {
            xae_pv_shape_case_cls(tail(args), None)
        }
    } else if (hn == "cond") {
        xae_pv_shape_cond_cls(args)
    } else if (hn == "defvar") {
        if ((n == 2) && symbolp(head(args)) && head(args).is_none().is_none()) {
            true
        } else {
            xae_raise("defvar requires name and value")
        }
    } else if (hn == "match") {
        if (n < 1) {
            xae_raise("match requires a scrutinee expression")
        } else {
            xae_pv_shape_match_cls(tail(args))
        }
    } else if (hn == "recv-match") {
        if (n < 1) {
            xae_raise("recv-match: expected at least one clause")
        } else {
            xae_pv_shape_match_cls(args)
        }
    } else if ((hn == "if-some") || (hn == "when-some")) {
        xae_t18_parse_some(hn, args);
        true
    } else if ((hn == "if-match") || (hn == "when-match")) {
        xae_t18_parse_ifmatch(hn, args);
        true
    } else if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
        if (n < 3) {
            xae_raise("defun requires name, params, and body")
        } else {
            let _h = xae_parse_fn_hdr(head(args));
            xae_pv_shape_params(nth(1, args))
        }
    } else if (hn == "return-val") {
        if (n > 1) {
            xae_raise("return-val expects at most 1 arg")
        } else {
            true
        }
    } else if (hn == "future") {
        if (n == 1) {
            true
        } else {
            xae_raise("future expects 1 arg")
        }
    } else if (hn == "->>") {
        if (n < 1) {
            xae_raise("Syntax error: ->> requires at least 1 argument")
        } else {
            xae_thread_validate_steps(tail(args))
        }
    } else {
        true
    }
}

/// Validates arity and binder structure for if, let*, quote, setq, while, lambda, and bind/mv-let.
pub fn xae_pv_shape_form_a(hn: Val, args: Val, n: Val) -> Val {
    if (hn == "if") {
        if ((n < 2) || (n > 3)) {
            xae_raise("Malformed if")
        } else {
            true
        }
    } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
        if (n < 2) {
            xae_raise(concat("Malformed ", hn))
        } else {
            xae_pv_shape_let_bnds(head(args), hn)
        }
    } else if (hn == "quote") {
        if (n == 1) {
            true
        } else {
            xae_raise("quote expects 1 arg")
        }
    } else if (hn == "setq") {
        if (n == 2).is_none() {
            xae_raise("Malformed setq")
        } else if (symbolp(head(args)) && head(args).is_none().is_none()) {
            true
        } else {
            xae_raise(concat("setq target must be symbol: ", xae_format_sexp(head(args))))
        }
    } else if (hn == "while") {
        if (n < 1) {
            xae_raise("Malformed while")
        } else {
            true
        }
    } else if (hn == "lambda") {
        if (n < 2) {
            xae_raise("lambda requires params and body")
        } else {
            let _p = xae_pv_shape_lambda_params(head(args));
            let after = tail(args);
            let has_ret = (pairp(after) && (symbolp(head(after)) && (string_downcase(head(after).to_string()) == "->")));
            if al_truthy(&(has_ret)) {
                if (n < 4) {
                    xae_raise("lambda -> requires return type and body")
                } else if al_truthy(&(xae_type_has_top_bang_p(head(tail(after))))) {
                    xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
                } else {
                    true
                }
            } else {
                true
            }
        }
    } else if ((hn == "bind") || (hn == "mv-let")) {
        if (n < 3) {
            xae_raise("mv-let requires vars, producer, and body")
        } else {
            xae_pv_shape_lambda_bind_params(head(args))
        }
    } else {
        xae_pv_shape_form_b(hn, args, n)
    }
}

/// Rejects impure setq/while/defvar up front and delegates remaining special-form shape checks.
pub fn xae_pv_shape_form(hn: Val, args: Val) -> Val {
    if ((hn == "setq") || (hn == "while") || (hn == "defvar")) {
        xae_raise(concat("Pure error: Alien is strictly pure; ", hn, " is not supported"))
    } else {
        xae_pv_shape_form_c(hn, args)
    }
}

/// Verifies proper argument lists on recognized special forms before dispatching shape validation.
pub fn xae_pv_shape_form_c(hn: Val, args: Val) -> Val {
    if al_truthy(&(xae_pv_shape_special_p(hn))) {
        let n = xae_pv_plen(args, 0);
        if (n < 0) {
            xae_raise(concat("Malformed ", hn, ": improper argument list"))
        } else {
            xae_pv_shape_form_a(hn, args, n)
        }
    } else {
        true
    }
}

/// declarations (type names, binder heads, and vector literals inside refinement predicates): every symbol is checked
/// as a binder name, skipping quoted payloads (a normalized `(quote <f64>)` literal and a Wave-T12 singleton symbol type).
pub fn xae_pv_decl(d: Val) -> Val {
    if symbolp(d) {
        if al_truthy(&(xae_pv_bad_bind_p(d.to_string(), None))) {
            xae_pv_forbid(d.to_string())
        } else {
            true
        }
    } else if vecp(d) {
        xae_pv_decl_vec(d, 0, d.len())
    } else if (pairp(d) && al_eq(head(d), sym("quote")) && pairp(tail(d)) && tail(tail(d)).is_none()) {
        true
    } else if pairp(d) {
        xae_pv_decl_list(d)
    } else {
        true
    }
}

/// Walks elements of a vector literal inside a declaration with xae-pv-decl.
pub fn xae_pv_decl_vec(v: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let _a = xae_pv_decl(al_at(v, i));
        xae_pv_decl_vec(v, al_wrap((i + 1)), n)
    }
}

/// Walks a declaration list or dotted pair validating every symbol with xae-pv-decl.
pub fn xae_pv_decl_list(d: Val) -> Val {
    if pairp(d) {
        let _a = xae_pv_decl(head(d));
        xae_pv_decl_list(tail(d))
    } else if d.is_none() {
        true
    } else {
        xae_pv_decl(d)
    }
}

/// Recursively runs up-front program validation over every expression in a list.
pub fn xae_pv_exprs(xs: Val, istop: Val) -> Val {
    if pairp(xs) {
        let _a = xae_pv_expr(head(xs), istop);
        xae_pv_exprs(tail(xs), istop)
    } else if xs.is_none() {
        true
    } else {
        xae_pv_expr(xs, istop)
    }
}

/// Validates only the body expressions of case/match clauses (skipping literal keys/patterns).
pub fn xae_pv_clauses_bodies(cls: Val) -> Val {
    if pairp(cls) {
        let cl = head(cls);
        let _a = (if pairp(cl) { xae_pv_exprs(tail(cl), None) } else { xae_pv_expr(cl, None) });
        xae_pv_clauses_bodies(tail(cls))
    } else {
        true
    }
}

/// Validates both test and body expressions of every cond clause.
pub fn xae_pv_clauses_all(cls: Val) -> Val {
    if pairp(cls) {
        let cl = head(cls);
        let _a = (if pairp(cl) { xae_pv_exprs(cl, None) } else { xae_pv_expr(cl, None) });
        xae_pv_clauses_all(tail(cls))
    } else {
        true
    }
}

/// Validates recv-match clause timeouts (:after), guards (:when), and bodies while skipping pattern heads.
pub fn xae_pv_recv_clauses(cls: Val) -> Val {
    if pairp(cls) {
        let cl = head(cls);
        let _a = if pairp(cl).is_none() {
            xae_pv_expr(cl, None)
        } else {
            {
                let pat = head(cl);
                if (pairp(pat) && symbolp(head(pat)) && (string_downcase(head(pat).to_string()) == ":after")) {
                    let _b = xae_pv_exprs(tail(pat), None);
                    xae_pv_exprs(tail(cl), None)
                } else {
                    let rest = tail(cl);
                    xae_pv_exprs(if (pairp(rest) && symbolp(head(rest)) && (string_downcase(head(rest).to_string()) == ":when")) {
                        tail(rest)
                    } else {
                        rest
                    }, None)
                }
            }
        };
        xae_pv_recv_clauses(tail(cls))
    } else {
        true
    }
}

/// Validates let/par-let/let* binding names against forbidden internal symbols and checks initializer expressions.
pub fn xae_pv_let_bnds(bnds: Val) -> Val {
    if pairp(bnds) {
        let b = head(bnds);
        let _a = (if pairp(b) { {
            let v = head(b);
            let _n = (if symbolp(v) { if al_truthy(&(xae_pv_bad_bind_p(v.to_string(), true))) {
                xae_pv_forbid(v.to_string())
            } else {
                true
            } } else { (if (pairp(v) && symbolp(head(v))) { {
                let _h = if al_truthy(&(xae_pv_bad_bind_p(head(v).to_string(), true))) {
                    xae_pv_forbid(head(v).to_string())
                } else {
                    true
                };
                xae_pv_decl_list(tail(v))
            } } else { (if pairp(v) { xae_pv_decl(v) } else { true }) }) });
            xae_pv_exprs(tail(b), None)
        } } else { (if (symbolp(b) && al_truthy(&(xae_pv_bad_bind_p(b.to_string(), true)))) { xae_pv_forbid(b.to_string()) } else { true }) });
        xae_pv_let_bnds(tail(bnds))
    } else {
        true
    }
}

/// Validates lambda/mv-let/bind/export binder lists against forbidden internal symbols.
pub fn xae_pv_syms_or_exprs(xs: Val, allow_licm: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        if symbolp(xs) {
            if al_truthy(&(xae_pv_bad_bind_p(xs.to_string(), allow_licm))) {
                xae_pv_forbid(xs.to_string())
            } else {
                true
            }
        } else {
            xae_pv_expr(xs, None)
        }
    } else {
        let x = head(xs);
        let _a = if symbolp(x) {
            if al_truthy(&(xae_pv_bad_bind_p(x.to_string(), allow_licm))) {
                xae_pv_forbid(x.to_string())
            } else {
                true
            }
        } else {
            xae_pv_expr(x, None)
        };
        xae_pv_syms_or_exprs(tail(xs), allow_licm)
    }
}

/// Validates def/defun typed parameter lists (plain, (name type), or (name type pred)) against forbidden internal names.
pub fn xae_pv_typed_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        if (symbolp(ps) && al_truthy(&(xae_pv_bad_bind_p(ps.to_string(), None)))) {
            xae_pv_forbid(ps.to_string())
        } else {
            true
        }
    } else {
        let p = head(ps);
        let _a = (if symbolp(p) { if al_truthy(&(xae_pv_bad_bind_p(p.to_string(), None))) {
            xae_pv_forbid(p.to_string())
        } else {
            true
        } } else { (if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))) && tail(tail(tail(p))).is_none()) { {
            let _n = if symbolp(head(p)) {
                if al_truthy(&(xae_pv_bad_bind_p(head(p).to_string(), None))) {
                    xae_pv_forbid(head(p).to_string())
                } else {
                    true
                }
            } else {
                xae_pv_decl(head(p))
            };
            let _t = xae_pv_decl(head(tail(p)));
            xae_pv_expr(nth(2, p), None)
        } } else { (if pairp(p) { xae_pv_decl(p) } else { true }) }) });
        xae_pv_typed_params(tail(ps))
    }
}

/// Checks whether a def parameter list has valid bare-symbol, (name type), or (name type pred) entries.
pub fn xae_pv_param_list_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else {
        let p = head(ps);
        if (symbolp(p) ||
            (pairp(p) && symbolp(head(p)) && pairp(tail(p)) && tail(tail(p)).is_none()) ||
            (pairp(p) &&
                symbolp(head(p)) &&
                pairp(tail(p)) &&
                pairp(tail(tail(p))) &&
                tail(tail(tail(p))).is_none())) {
            xae_pv_param_list_p(tail(ps))
        } else {
            None
        }
    }
}

/// Fails closed when user source defines a name inside the `__xat_` namespace the trait lowering owns: such a
/// definition would silently take the place of a generated impl helper or specialization. Calls stay legal.
pub fn xae_pv_chk_xat_name(s: String) -> bool {
    let low = string_downcase(s);
    if (string_find(low, "__xat_", 0) >= 0) {
        xae_raise(concat("Trait error: forbidden internal compiler name ", low, ": the __xat_ prefix is reserved for trait lowering"))
    } else {
        true
    }
}

/// Validates a top-level def/defun name (or generic header), parameter list, optional -> return type, and body expressions;
/// a dotted parameter entry such as `(x i64 . 3)` gets the compiler frontend scan's improper-list diagnostic.
pub fn xae_pv_def_form(args: Val) -> Val {
    let fn_ = (if pairp(args) { xae_def_hdr_name(head(args)) } else { None });
    let _x = (if fn_.is_none() { true } else { xae_pv_chk_xat_name(fn_.to_string()) });
    if ((!fn_.is_none()) && pairp(tail(args)) && al_truthy(&(xae_pv_param_list_p(nth(1, args))))) {
        let _f = if al_truthy(&(xae_pv_bad_bind_p(fn_.to_string(), None))) {
            xae_pv_forbid(fn_.to_string())
        } else {
            true
        };
        let _tp = (if pairp(head(args)) { xae_pv_decl_list(tail(head(args))) } else { true });
        let _p = xae_pv_typed_params(nth(1, args));
        let rest = tail(tail(args));
        if (pairp(rest) && symbolp(head(rest)) && (head(rest).to_string() == "->") && pairp(tail(rest))) {
            let _r = xae_pv_decl(nth(1, rest));
            xae_pv_exprs(tail(tail(rest)), None)
        } else {
            xae_pv_exprs(rest, None)
        }
    } else {
        let _d = (if pairp(args) { xae_pv_chk_dotted_params(tail(args)) } else { true });
        xae_pv_exprs(args, None)
    }
}

/// Rejects a dotted entry in a proper def parameter list (the head of the forms after the def name) with the compiler's message.
pub fn xae_pv_chk_dotted_params(rest: Val) -> Val {
    if (pairp(rest) && al_truthy(&(xae_proper_list_p(head(rest))))) {
        xae_pv_chk_dotted_entries(head(rest))
    } else {
        true
    }
}

/// Walks parameter entries, raising "Malformed expression: improper argument list" at the first improper pair.
pub fn xae_pv_chk_dotted_entries(ps: Val) -> Val {
    if (!pairp(ps)) {
        true
    } else if (pairp(head(ps)) && (!al_truthy(&(xae_proper_list_p(head(ps)))))) {
        xae_raise("Malformed expression: improper argument list")
    } else {
        xae_pv_chk_dotted_entries(tail(ps))
    }
}

/// Body forms of one impl method clause, skipping its `-> Type` return annotation.
pub fn xae_pv_impl_body(after: Val) -> Val {
    if (pairp(after) &&
        symbolp(head(after)) &&
        (string_downcase(head(after).to_string()) == "->") &&
        pairp(tail(after))) {
        tail(tail(after))
    } else {
        after
    }
}

/// Validates the executable bodies of every impl method clause up front, like any other top-level code.
pub fn xae_pv_impl_clauses(cls: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        if (pairp(head(cls)) && (xae_pv_plen(head(cls), 0) >= 4)) {
            xae_pv_exprs(xae_pv_impl_body(tail(tail(tail(head(cls))))), None);
        } else {
            true;
        }
        xae_pv_impl_clauses(tail(cls))
    }
}

/// Up-front validation of a Wave-T9C declaration: a trait block holds signatures and (Wave-T11) default method
/// bodies, an impl holds method bodies; every body is validated like any other top-level code.
pub fn xae_pv_trait_form(hn: Val, args: Val) -> Val {
    if (hn == "trait") {
        xae_pv_impl_clauses(xae_pv_def_items(xae_trait_body_items((if pairp(args) { tail(args) } else { None })), None))
    } else {
        xae_pv_impl_clauses(xae_pv_def_items((if pairp(args) { tail(args) } else { None }), None))
    }
}

/// The `(def ...)` default-method items of a trait body.
pub fn xae_pv_def_items(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if (pairp(head(xs)) && al_truthy(&(xae_impl_def_head_p(head(head(xs)))))) {
        xae_pv_def_items(tail(xs), cons(head(xs), acc))
    } else {
        xae_pv_def_items(tail(xs), acc)
    }
}

/// Dispatches AST validation for lambda, bind, setq/defvar, top-level defs, struct/data/type, export, and module forms.
pub fn xae_pv_form_b(hn: Val, args: Val, istop: Val) -> Val {
    if (hn == "lambda") {
        if pairp(args) {
            let _a = xae_pv_typed_params(head(args));
            let after = tail(args);
            if (pairp(after) &&
                symbolp(head(after)) &&
                (string_downcase(head(after).to_string()) == "->") &&
                pairp(tail(after))) {
                let _r = xae_pv_decl(head(tail(after)));
                xae_pv_exprs(tail(tail(after)), None)
            } else {
                xae_pv_exprs(after, None)
            }
        } else {
            xae_pv_exprs(args, None)
        }
    } else if ((hn == "mv-let") || (hn == "bind")) {
        if pairp(args) {
            let _a = xae_pv_typed_params(head(args));
            xae_pv_exprs(tail(args), None)
        } else {
            xae_pv_exprs(args, None)
        }
    } else if ((hn == "setq") || (hn == "defvar")) {
        if (pairp(args) && symbolp(head(args))) {
            if al_truthy(&(xae_pv_bad_bind_p(head(args).to_string(), (hn == "setq")))) {
                xae_pv_forbid(head(args).to_string())
            } else {
                xae_pv_exprs(tail(args), None)
            }
        } else {
            xae_pv_exprs(args, None)
        }
    } else if (al_truthy(&(istop)) && (hn == "progn")) {
        xae_pv_exprs(args, true)
    } else if (al_truthy(&(istop)) &&
        ((hn == "defun") || (hn == "def") || (hn == "def-") || (hn == "defun-local"))) {
        xae_pv_def_form(args)
    } else if (al_truthy(&(istop)) && ((hn == "defstruct") || (hn == "struct") || (hn == "data"))) {
        xae_pv_decl_list(args)
    } else if (al_truthy(&(istop)) && ((hn == "trait") || (hn == "impl"))) {
        xae_pv_trait_form(hn, args)
    } else if ((hn == "pack-dyn") && pairp(args)) {
        xae_pv_decl(head(args));
        xae_pv_exprs(tail(args), None)
    } else if (al_truthy(&(istop)) && (hn == "type")) {
        let n = xae_pv_plen(args, 0);
        if (!(n == 2)) {
            xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
        } else {
            let _h = xae_parse_type_alias_hdr(head(args));
            xae_pv_decl_list(args)
        }
    } else if (al_truthy(&(istop)) && (hn == "export")) {
        xae_pv_syms_or_exprs(args, None)
    } else if (al_truthy(&(istop)) && (hn == "module")) {
        xae_pv_exprs((if pairp(args) { tail(args) } else { args }), true)
    } else {
        xae_pv_exprs(args, None)
    }
}

/// Walks elements of a quasiquote list during up-front program validation.
pub fn xae_pv_qq_list(xs: Val, depth: Val) -> Val {
    if pairp(xs) {
        let _a = xae_pv_qq_walk(head(xs), depth);
        xae_pv_qq_list(tail(xs), depth)
    } else if xs.is_none() {
        true
    } else {
        xae_pv_qq_walk(xs, depth)
    }
}

/// Walks elements of a quasiquote vector during up-front program validation.
pub fn xae_pv_qq_vec(v: Val, i: Val, n: Val, depth: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let _a = xae_pv_qq_walk(al_at(v, i), depth);
        xae_pv_qq_vec(v, al_wrap((i + 1)), n, depth)
    }
}

/// Tracks quasiquote nesting depth so only depth-0 unquote/unquote-splicing holes are validated as code.
pub fn xae_pv_qq_walk(e: Val, depth: Val) -> Val {
    if vecp(e) {
        xae_pv_qq_vec(e, 0, e.len(), depth)
    } else if pairp(e).is_none() {
        true
    } else {
        let hd = head(e);
        let tl = tail(e);
        if symbolp(hd) {
            let hn = string_downcase(hd.to_string());
            if (((hn == "unquote") || (hn == "unquote-splicing")) && pairp(tl) && tail(tl).is_none()) {
                if (depth == 0) {
                    xae_pv_expr(head(tl), None)
                } else {
                    xae_pv_qq_walk(head(tl), al_wrap((depth - 1)))
                }
            } else if ((hn == "quasiquote") && pairp(tl) && tail(tl).is_none()) {
                xae_pv_qq_walk(head(tl), al_wrap((depth + 1)))
            } else {
                let _a = xae_pv_qq_walk(hd, depth);
                xae_pv_qq_list(tl, depth)
            }
        } else {
            let _a = xae_pv_qq_walk(hd, depth);
            xae_pv_qq_list(tl, depth)
        }
    }
}

/// Duplicate binder / case-key checks (mirror of the compiler's xa-chk-dup-form; same messages)
/// Extracts the bare symbol name from a plain or (name ...) binder form for duplicate-binder checking.
pub fn xae_pv_binder_name(b: Val) -> Val {
    if symbolp(b) {
        b
    } else if (pairp(b) && symbolp(head(b))) {
        head(b)
    } else {
        None
    }
}

/// Rejects case-insensitive duplicate parameter or variable names in def/lambda/bind/mv-let forms.
pub fn xae_pv_dup_binders(xs: Val, seen: Val, what: Val, ctx: Val) -> Val {
    if pairp(xs).is_none() {
        true
    } else {
        let nm = xae_pv_binder_name(head(xs));
        if nm.is_none() {
            xae_pv_dup_binders(tail(xs), seen, what, ctx)
        } else {
            let key = string_downcase(nm.to_string());
            if seen.contains_key(key) {
                xae_raise(concat("Duplicate ", what, " ", nm.to_string(), " in ", ctx))
            } else {
                xae_pv_dup_binders(tail(xs), map_put(seen, key, true), what, ctx)
            }
        }
    }
}

/// Rejects case-insensitive duplicate binding names in let and par-let forms.
pub fn xae_pv_dup_let_bnds(bnds: Val, seen: Val, hn: Val) -> Val {
    if pairp(bnds).is_none() {
        true
    } else {
        let b = head(bnds);
        let nm = (if pairp(b) { xae_pv_binder_name(head(b)) } else { xae_pv_binder_name(b) });
        if nm.is_none() {
            xae_pv_dup_let_bnds(tail(bnds), seen, hn)
        } else {
            let key = string_downcase(nm.to_string());
            if seen.contains_key(key) {
                xae_raise(concat("Duplicate binding ", nm.to_string(), " in ", hn))
            } else {
                xae_pv_dup_let_bnds(tail(bnds), map_put(seen, key, true), hn)
            }
        }
    }
}

/// Encodes a case datum with a type prefix (y:/n:/s:/o:) so distinct types with matching string forms do not collide.
pub fn xae_pv_case_key_tag(k: Val) -> Val {
    if k.is_none() {
        "o:nil"
    } else if symbolp(k) {
        concat("y:", string_downcase(k.to_string()))
    } else if numberp(k) {
        concat("n:", k.to_string())
    } else if stringp(k) {
        concat("s:", k)
    } else {
        concat("o:", k.to_string())
    }
}

/// Checks a clause's case keys against already-seen tags, raising on duplicate case keys.
pub fn xae_pv_case_keys(ks: Val, seen: Val) -> Val {
    if pairp(ks).is_none() {
        seen
    } else {
        let tag = xae_pv_case_key_tag(head(ks));
        if seen.contains_key(tag) {
            xae_raise(concat("Duplicate case key ", (if head(ks).is_none() { "nil" } else { head(ks).to_string() })))
        } else {
            xae_pv_case_keys(tail(ks), map_put(seen, tag, true))
        }
    }
}

/// Scans all non-else clauses of a case form to reject duplicate datum keys across arms.
pub fn xae_pv_case_dups(cls: Val, seen: Val) -> Val {
    if pairp(cls).is_none() {
        true
    } else {
        let cl = head(cls);
        if (pairp(cl) && xae_pv_case_else_p(head(cl)).is_none()) {
            let hd = head(cl);
            xae_pv_case_dups(tail(cls), xae_pv_case_keys((if pairp(hd) { hd } else { (if hd.is_none() { None } else { vec![hd] }) }), seen))
        } else {
            xae_pv_case_dups(tail(cls), seen)
        }
    }
}

/// Dispatches up-front duplicate binder and duplicate case-key checks for binding and case forms.
pub fn xae_pv_dup_form(hn: Val, args: Val) -> Val {
    if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
        let fn_ = (if pairp(args) { xae_def_hdr_name(head(args)) } else { None });
        if ((!fn_.is_none()) && pairp(tail(args))) {
            xae_pv_dup_binders(nth(1, args), HashMap::new(), "parameter", fn_.to_string())
        } else {
            true
        }
    } else if (hn == "lambda") {
        if pairp(args) {
            xae_pv_dup_binders(head(args), HashMap::new(), "parameter", "lambda")
        } else {
            true
        }
    } else if ((hn == "bind") || (hn == "mv-let")) {
        if pairp(args) {
            xae_pv_dup_binders(head(args), HashMap::new(), "variable", hn)
        } else {
            true
        }
    } else if ((hn == "let") || (hn == "par-let")) {
        if pairp(args) {
            xae_pv_dup_let_bnds(head(args), HashMap::new(), hn)
        } else {
            true
        }
    } else if ((hn == "case") && pairp(args)) {
        xae_pv_case_dups(tail(args), HashMap::new())
    } else {
        true
    }
}

/// Validates one special form or call expression for shape, duplicates, forbidden ops, and sub-expressions.
pub fn xae_pv_form(hd: Val, hn: Val, args: Val, istop: Val) -> Val {
    let _shape = xae_pv_shape_form(hn, args);
    let _dup = (if (hn == "quote") { true } else { xae_pv_dup_form(hn, args) });
    if (hn == "quote") {
        true
    } else if (hn == "quasiquote") {
        if (pairp(args) && tail(args).is_none()) {
            xae_pv_qq_walk(head(args), 0)
        } else {
            xae_raise("quasiquote expects 1 arg")
        }
    } else if (hn == "__xa_vec_lit") {
        if (xae_pv_plen(args, 0) < 0) {
            xae_raise("Malformed vector literal: improper argument list")
        } else {
            true
        }
    } else if al_truthy(&(xae_pv_bad_op_head_p(hn))) {
        xae_pv_forbid(hd.to_string())
    } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
        if pairp(args) {
            let _a = xae_pv_let_bnds(head(args));
            xae_pv_exprs(tail(args), None)
        } else {
            xae_pv_exprs(args, None)
        }
    } else if (hn == "cond") {
        xae_pv_clauses_all(args)
    } else if (hn == "case") {
        if pairp(args) {
            let _a = xae_pv_expr(head(args), None);
            xae_pv_clauses_bodies(tail(args))
        } else {
            xae_pv_exprs(args, None)
        }
    } else if (hn == "match") {
        if pairp(args) {
            let _a = xae_pv_expr(head(args), None);
            let _d = xae_t18_walk_cls_dflts(
                tail(args),
                (|e| {
                    xae_pv_expr(e, None)
                })
            );
            xae_pv_clauses_bodies(tail(args))
        } else {
            xae_pv_exprs(args, None)
        }
    } else if (hn == "recv-match") {
        xae_t18_walk_cls_dflts(
            args,
            (|e| {
                xae_pv_expr(e, None)
            })
        );
        xae_pv_recv_clauses(args)
    } else if ((hn == "if-some") || (hn == "when-some")) {
        xae_t18_pv_some(hn, args)
    } else if ((hn == "if-match") || (hn == "when-match")) {
        xae_t18_pv_ifmatch(hn, args)
    } else {
        xae_pv_form_b(hn, args, istop)
    }
}

/// Recursively validates a single expression node for forbidden symbols and malformed special forms.
pub fn xae_pv_expr(e: Val, istop: Val) -> Val {
    if symbolp(e) {
        if (e.is_none().is_none() && al_truthy(&(xae_pv_bad_val_sym_p(e.to_string())))) {
            xae_pv_forbid(e.to_string())
        } else {
            true
        }
    } else if pairp(e).is_none() {
        true
    } else if symbolp(head(e)) {
        xae_pv_form(head(e), string_downcase(head(e).to_string()), tail(e), istop)
    } else {
        xae_pv_exprs(e, None)
    }
}

/// Entry point running full up-front compiler-parity program validation across top-level forms.
pub fn xae_prevalidate(forms: Val) -> Val {
    xae_pv_exprs(forms, true)
}

/// Pre-macro internal-op scan (runs even when defmacro is present so unexpanded
/// defmacro bodies, discarded macro args, and def/def- __xam_* names are checked).
/// Walks a quasiquote list during the pre-macro internal-op scan.
pub fn xae_pvi_qq_list(xs: Val, depth: Val) -> Val {
    if pairp(xs) {
        let _a = xae_pvi_qq_walk(head(xs), depth);
        xae_pvi_qq_list(tail(xs), depth)
    } else if xs.is_none() {
        true
    } else {
        xae_pvi_qq_walk(xs, depth)
    }
}

/// Walks a quasiquote vector during the pre-macro internal-op scan.
pub fn xae_pvi_qq_vec(v: Val, i: Val, n: Val, depth: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let _a = xae_pvi_qq_walk(al_at(v, i), depth);
        xae_pvi_qq_vec(v, al_wrap((i + 1)), n, depth)
    }
}

/// Tracks quasiquote nesting depth during the pre-macro scan to check depth-0 unquote holes for forbidden ops.
pub fn xae_pvi_qq_walk(e: Val, depth: Val) -> Val {
    if vecp(e) {
        xae_pvi_qq_vec(e, 0, e.len(), depth)
    } else if pairp(e).is_none() {
        true
    } else {
        let hd = head(e);
        let tl = tail(e);
        if symbolp(hd) {
            let hn = string_downcase(hd.to_string());
            if (((hn == "unquote") || (hn == "unquote-splicing")) && pairp(tl) && tail(tl).is_none()) {
                if (depth == 0) {
                    xae_pvi_expr(head(tl))
                } else {
                    xae_pvi_qq_walk(head(tl), al_wrap((depth - 1)))
                }
            } else if ((hn == "quasiquote") && pairp(tl) && tail(tl).is_none()) {
                xae_pvi_qq_walk(head(tl), al_wrap((depth + 1)))
            } else {
                let _a = xae_pvi_qq_walk(hd, depth);
                xae_pvi_qq_list(tl, depth)
            }
        } else {
            let _a = xae_pvi_qq_walk(hd, depth);
            xae_pvi_qq_list(tl, depth)
        }
    }
}

/// Checks let/par-let/let* bindings for forbidden __xa_/__xam_ symbols before macro expansion runs.
pub fn xae_pvi_let_bnds(bnds: Val) -> Val {
    if pairp(bnds) {
        let b = head(bnds);
        let _a = (if pairp(b) { {
            let v = head(b);
            let _n = (if symbolp(v) { if al_truthy(&(xae_pv_bad_bind_p(v.to_string(), true))) {
                xae_pv_forbid(v.to_string())
            } else {
                true
            } } else { (if (pairp(v) && symbolp(head(v))) { {
                let _h = if al_truthy(&(xae_pv_bad_bind_p(head(v).to_string(), true))) {
                    xae_pv_forbid(head(v).to_string())
                } else {
                    true
                };
                xae_pv_decl_list(tail(v))
            } } else { (if pairp(v) { xae_pv_decl(v) } else { true }) }) });
            xae_pvi_list(tail(b))
        } } else { (if (symbolp(b) && al_truthy(&(xae_pv_bad_bind_p(b.to_string(), true)))) { xae_pv_forbid(b.to_string()) } else { true }) });
        xae_pvi_let_bnds(tail(bnds))
    } else {
        true
    }
}

/// Runs the pre-macro internal-op scan across every form in a list.
pub fn xae_pvi_list(xs: Val) -> Val {
    if pairp(xs) {
        let _a = xae_pvi_expr(head(xs));
        xae_pvi_list(tail(xs))
    } else if xs.is_none() {
        true
    } else {
        xae_pvi_expr(xs)
    }
}

/// Rejects forbidden internal prefixes in defmacro parameter lists before macro registration.
pub fn xae_pvi_mac_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if symbolp(ps) {
        let low = string_downcase(ps.to_string());
        if (al_truthy(&(xae_pv_xa_pfx_p(low))) ||
            al_truthy(&(xae_mac_xam_pfx_p(low))) ||
            al_truthy(&(xae_pv_internal_op_p(low)))) {
            xae_pv_forbid(ps.to_string())
        } else {
            true
        }
    } else if pairp(ps) {
        let _a = xae_pvi_mac_params(head(ps));
        xae_pvi_mac_params(tail(ps))
    } else {
        true
    }
}

/// Rejects forbidden internal prefixes in def/defun parameter names, types, and refinement predicates pre-macro.
pub fn xae_pvi_def_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if symbolp(ps) {
        if al_truthy(&(xae_pv_bad_bind_p(ps.to_string(), None))) {
            xae_pv_forbid(ps.to_string())
        } else {
            true
        }
    } else if pairp(ps) {
        let p = head(ps);
        let _a = (if symbolp(p) { if al_truthy(&(xae_pv_bad_bind_p(p.to_string(), None))) {
            xae_pv_forbid(p.to_string())
        } else {
            true
        } } else { (if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) { {
            let _n = if symbolp(head(p)) {
                if al_truthy(&(xae_pv_bad_bind_p(head(p).to_string(), None))) {
                    xae_pv_forbid(head(p).to_string())
                } else {
                    true
                }
            } else {
                xae_pv_decl(head(p))
            };
            let _t = xae_pv_decl(head(tail(p)));
            xae_pvi_list(tail(tail(p)))
        } } else { (if pairp(p) { xae_pv_decl(p) } else { true }) }) });
        xae_pvi_def_params(tail(ps))
    } else {
        true
    }
}

/// Pre-macro AST walker rejecting forbidden internal ops and malformed quote/quasiquote/vector literals even in unexpanded code.
pub fn xae_pvi_expr(e: Val) -> Val {
    if symbolp(e) {
        if ((!e.is_none()) && al_truthy(&(xae_pv_bad_val_sym_p(e.to_string())))) {
            xae_pv_forbid(e.to_string())
        } else {
            true
        }
    } else if (!pairp(e)) {
        true
    } else if symbolp(head(e)) {
        let hd = head(e);
        let hn = string_downcase(hd.to_string());
        let tl = tail(e);
        if (hn == "quote") {
            if (pairp(tl) && tail(tl).is_none()) {
                true
            } else {
                xae_raise("Malformed quote: expects 1 argument")
            }
        } else if (hn == "__xa_vec_lit") {
            if (xae_pv_plen(tl, 0) < 0) {
                xae_raise("Malformed vector literal: improper argument list")
            } else {
                true
            }
        } else if (hn == "quasiquote") {
            if (pairp(tl) && tail(tl).is_none()) {
                xae_pvi_qq_walk(head(tl), 0)
            } else {
                xae_raise("quasiquote expects 1 arg")
            }
        } else if al_truthy(&(xae_pv_bad_op_head_p(hn))) {
            xae_pv_forbid(hd.to_string())
        } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
            if pairp(tl) {
                let _a = xae_pvi_let_bnds(head(tl));
                xae_pvi_list(tail(tl))
            } else {
                xae_pvi_list(tl)
            }
        } else if (hn == "defmacro") {
            let _n = if (pairp(tl) && symbolp(head(tl)) && al_truthy(&(xae_pv_bad_bind_p(head(tl).to_string(), None)))) {
                xae_pv_forbid(head(tl).to_string())
            } else {
                true
            };
            if (pairp(tl) && pairp(tail(tl))) {
                let _p = xae_pvi_mac_params(head(tail(tl)));
                xae_pvi_list(tail(tail(tl)))
            } else {
                xae_pvi_list((if pairp(tl) { tail(tl) } else { tl }))
            }
        } else if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
            let fn_ = (if pairp(tl) { xae_def_hdr_name(head(tl)) } else { None });
            let _n = if ((!fn_.is_none()) && al_truthy(&(xae_pv_bad_bind_p(fn_.to_string(), None)))) {
                xae_pv_forbid(fn_.to_string())
            } else {
                true
            };
            let _tp = (if (pairp(tl) && pairp(head(tl))) { xae_pv_decl_list(tail(head(tl))) } else { true });
            if (pairp(tl) && pairp(tail(tl))) {
                let _p = xae_pvi_def_params(head(tail(tl)));
                xae_pvi_list(tail(tail(tl)))
            } else {
                xae_pvi_list((if pairp(tl) { tail(tl) } else { tl }))
            }
        } else {
            xae_pvi_list(tl)
        }
    } else {
        xae_pvi_list(e)
    }
}

/// Pre-macro internal-op scan for one top-level form, treating only top-level/module/progn `(type ...)` as declarations.
pub fn xae_pvi_top(e: Val) -> Val {
    if (pairp(e) && symbolp(head(e))) {
        let hn = string_downcase(head(e).to_string());
        let tl = tail(e);
        if (hn == "type") {
            xae_pv_decl_list(tl)
        } else if (hn == "progn") {
            xae_pvi_top_list(tl)
        } else if ((hn == "module") && pairp(tl)) {
            xae_pvi_top_list(tail(tl))
        } else {
            xae_pvi_expr(e)
        }
    } else {
        xae_pvi_expr(e)
    }
}

/// Runs the top-level pre-macro internal-op scan across a sequence of top-level forms.
pub fn xae_pvi_top_list(xs: Val) -> Val {
    if pairp(xs) {
        let _a = xae_pvi_top(head(xs));
        xae_pvi_top_list(tail(xs))
    } else if xs.is_none() {
        true
    } else {
        xae_pvi_expr(xs)
    }
}

/// Entry point running the pre-macro internal-op scan over a raw program before defmacro expansion.
pub fn xae_pvi_forms(forms: Val) -> Val {
    xae_pvi_top_list(forms)
}

/// Evaluates a sequence of top-level forms in order, threading genv and returning the final form's value.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_forms_loop(forms: Val, genv: Val, last: Val) -> Val {
    if forms.is_none() {
        (last, genv)
    } else {
        let (v, ng) = xae_eval(head(forms), genv);
        xae_eval_forms_loop(tail(forms), ng, v)
    }
}

/// Adds one non-&rest parameter or binding symbol into a macro-shadowing lexical map.
pub fn xae_mac_bind_one(p: Val, lex: Val) -> Val {
    let s = (if pairp(p) { head(p) } else { p });
    if (symbolp(s) && (!s.is_none()) && (!(al_eq(s, sym("&rest"))))) {
        map_put(lex, string_downcase(s.to_string()), true)
    } else {
        lex
    }
}

/// Adds a proper or dotted parameter list into a macro-shadowing lexical map.
pub fn xae_mac_bind_ps(ps: Val, lex: Val) -> Val {
    if ps.is_none() {
        lex
    } else if pairp(ps) {
        xae_mac_bind_ps(tail(ps), xae_mac_bind_one(head(ps), lex))
    } else {
        xae_mac_bind_one(ps, lex)
    }
}

/// Fast-path check testing whether a program (including inside modules) defines any defmacro.
pub fn xae_has_defmacro_p(forms: Val) -> Val {
    if (!pairp(forms)) {
        None
    } else if (pairp(head(forms)) && symbolp(head(head(forms)))) {
        let hn = string_downcase(head(head(forms)).to_string());
        if (hn == "defmacro") {
            true
        } else if ((hn == "module") && pairp(tail(head(forms))) && pairp(tail(tail(head(forms))))) {
            al_or(xae_has_defmacro_p(tail(tail(head(forms)))), || xae_has_defmacro_p(tail(forms)))
        } else {
            xae_has_defmacro_p(tail(forms))
        }
    } else {
        xae_has_defmacro_p(tail(forms))
    }
}

/// Detects !cap annotations on defmacro bodies so impure macros can be rejected.
pub fn xae_mac_cap_spec_p(x: Val) -> Val {
    al_or(xae_sym_bang_p(x), || (if pairp(x) { xae_sym_bang_p(head(x)) } else { None }))
}

/// Checks whether a symbol carries the reserved __xam_ internal macro-expander prefix.
pub fn xae_mac_xam_pfx_p(s: Val) -> Val {
    let low = string_downcase(s);
    (
        (low.len() >= 6) &&
        ((&low[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_")
    )
}

/// Lists special forms, contract/proof keywords, and reserved prefixes that cannot be named by defmacro.
pub fn xae_mac_reserved_p(hn: Val) -> Val {
    (
        (hn == "nil") ||
        (
            (hn == "t") ||
            (
                (hn == "quote") ||
                (
                    (hn == "quasiquote") ||
                    (
                        (hn == "unquote") ||
                        (
                            (hn == "unquote-splicing") ||
                            (
                                (hn == "if") ||
                                (
                                    (hn == "cond") ||
                                    (
                                        (hn == "case") ||
                                        (
                                            (hn == "match") ||
                                            (
                                                (hn == "recv-match") ||
                                                (
                                                    (hn == "if-some") ||
                                                    (
                                                        (hn == "when-some") ||
                                                        (
                                                            (hn == "if-match") ||
                                                            (
                                                                (hn == "when-match") ||
                                                                (
                                                                    (hn == "let") ||
                                                                    (
                                                                        (hn == "let*") ||
                                                                        (
                                                                            (hn == "par-let") ||
                                                                            (
                                                                                (hn == "mv-let") ||
                                                                                (
                                                                                    (hn == "bind") ||
                                                                                    (
                                                                                        (hn == "lambda") ||
                                                                                        (
                                                                                            (hn == "progn") ||
                                                                                            (
                                                                                                (hn == "and") ||
                                                                                                (
                                                                                                    (hn == "or") ||
                                                                                                    (
                                                                                                        (hn == "def") ||
                                                                                                        (
                                                                                                            (hn == "defun") ||
                                                                                                            (
                                                                                                                (hn == "def-") ||
                                                                                                                (
                                                                                                                    (hn == "defun-local") ||
                                                                                                                    (
                                                                                                                        (hn == "defmacro") ||
                                                                                                                        (
                                                                                                                            (hn == "struct") ||
                                                                                                                            (
                                                                                                                                (hn == "defstruct") ||
                                                                                                                                (
                                                                                                                                    (hn == "data") ||
                                                                                                                                    (
                                                                                                                                        (hn == "newtype") ||
                                                                                                                                        (
                                                                                                                                            (hn == "type") ||
                                                                                                                                            (
                                                                                                                                                (hn == "trait") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "impl") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "pack-dyn") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "module") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "import") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "export") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "law") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "bidi-law") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "verify-theorem") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "requires") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (hn == "ensures") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (hn == "decreases") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (hn == "setq") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (hn == "defvar") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (hn == "while") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (hn == "with-arena") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (hn == "catch-return") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (hn == "return-val") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (hn == "values") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (hn == "future") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (hn == "map") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (hn == "->>") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (hn.len() >= 5) &&
                                                                                                                                                                                                                                            ((&hn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
                                                                                                                                                                                                                                        ) ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (hn.len() >= 6) &&
                                                                                                                                                                                                                                                ((&hn[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_")
                                                                                                                                                                                                                                            ) ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (hn.len() >= 7) &&
                                                                                                                                                                                                                                                    ((&hn[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
                                                                                                                                                                                                                                                ) ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (hn.len() >= 8) &&
                                                                                                                                                                                                                                                    ((&hn[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-pvec-")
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
}

/// Parses the numeric expansion id out of a __mg_<id>_... gensym name (bounded 61-bit fixnum), returning -1 if malformed or overflow.
pub fn xae_mac_mgid_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let c = al_at(s, i);
        if (c == 95) {
            if (i > 5) {
                acc
            } else {
                -1
            }
        } else if ((c >= 48) && (c <= 57)) {
            let d = al_wrap((c - 48));
            if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                -1
            } else {
                xae_mac_mgid_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
            }
        } else {
            -1
        }
    }
}

/// Collects all __mg_<id>_... gensym symbols passed into a macro via its arguments as legitimate pass-throughs.
pub fn xae_mac_mg_collect(stk: Vec<Val>, am: XaeStrSet) -> XaeStrSet {
    if stk.is_none() {
        am
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let s = string_downcase(x.to_string());
            if ((s.len() >= 7) &&
                ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__mg_") &&
                (xae_mac_mgid_loop(s, 5, s.len(), 0) >= 0)) {
                xae_mac_mg_collect(rem, map_put(am, s, true))
            } else {
                xae_mac_mg_collect(rem, am)
            }
        } else if pairp(x) {
            xae_mac_mg_collect(cons(head(x), cons(tail(x), rem)), am)
        } else if vecp(x) {
            xae_mac_mg_collect(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), am)
        } else {
            xae_mac_mg_collect(rem, am)
        }
    }
}

/// Macro output may only contain gensym-prefixed (__mg_<id>_...) symbols that this expansion generated itself
/// (id == its own expansion id) or that were handed to it in its arguments; anything else is a forged name.
/// Inserts a list of allowed keys into a membership set map.
pub fn xae_mac_ids_put<K>(ids: Vec<K>, am: HashMap<K, bool>) -> HashMap<K, bool> {
    if ids.is_none() {
        am
    } else {
        xae_mac_ids_put(tail(ids), map_put(am, head(ids), true))
    }
}

/// a name derived from a received/defined gensym: the full name followed by a suffix whose first character is not alphanumeric
pub fn xae_mac_derived_p(s: String, am: XaeStrSet, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let c = al_at(s, i);
        (!(((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 122)) || ((c >= 65) && (c <= 90))))
    })) {
        if am.contains_key((&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) {
            true
        } else {
            xae_mac_derived_p(s, am, al_wrap((i + 1)), n)
        }
    } else {
        xae_mac_derived_p(s, am, al_wrap((i + 1)), n)
    }
}

/// Checks whether a lowercased symbol name already appears anywhere in a macro's call arguments (pass-through check).
pub fn xae_mac_sym_in_loop(stk: Vec<Val>, target: String) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if (string_downcase(x.to_string()) == target) {
                true
            } else {
                xae_mac_sym_in_loop(rem, target)
            }
        } else if pairp(x) {
            xae_mac_sym_in_loop(cons(head(x), cons(tail(x), rem)), target)
        } else if al_truthy(&(xae_raw_struct_p(x))) {
            xae_mac_sym_in_loop(cons(xae_raw_struct_inner(x), rem), target)
        } else if vecp(x) {
            xae_mac_sym_in_loop(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), target)
        } else {
            xae_mac_sym_in_loop(rem, target)
        }
    }
}

/// Audits macro expansion output, rejecting emitted __xa_/__xam_ internals, another module's private symbols not passed
/// in args, forged/colliding __mg_ gensyms and values with no source syntax; returns the gensym map.
pub fn xae_mac_chk_out_loop(stk: Vec<Val>, args: Val, mid: Val, am: Val, dids: XaeStrList, gm: HashMap<String, Val>, privmap: XaeStrMap, mac_own: Val) -> HashMap<String, Val> {
    if stk.is_none() {
        gm
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let s = string_downcase(x.to_string());
            if (((s.len() >= 5) &&
                    ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")) ||
                ((s.len() >= 6) &&
                    ((&s[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_"))) {
                xae_raise(concat("Macro output cannot emit internal symbol ", x.to_string()))
            } else if ((privmap.len() > 0) &&
                al_truthy(&({
                    let pm = privmap.get(s);
                    (
                        (!pm.is_none()) &&
                        (
                            (mac_own.is_none() || (!(pm == mac_own))) &&
                            (!(al_truthy(&(xae_mac_sym_in_loop(vec![args], s)))))
                        )
                    )
                }))) {
                let pm = privmap.get(s);
                xae_raise(concat("Module error: symbol ", (&s[al_wrap((pm.len() + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " is not exported by module ", pm))
            } else if ((s.len() >= 7) &&
                ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__mg_")) {
                let id = xae_mac_mgid_loop(s, 5, s.len(), 0);
                if (id < 0) {
                    xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own)
                } else if (id == mid) {
                    xae_mac_chk_out_loop(rem, args, mid, am, dids, map_put(gm, s, mid), privmap, mac_own)
                } else {
                    let am2 = if numberp(am) {
                        xae_mac_ids_put(dids, xae_mac_mg_collect(vec![args], HashMap::new()))
                    } else {
                        am
                    };
                    if am2.contains_key(s) {
                        xae_mac_chk_out_loop(rem, args, mid, am2, dids, gm, privmap, mac_own)
                    } else if (al_truthy(&(xae_mac_derived_p(s, am2, 7, s.len()))) &&
                        al_truthy(&({
                            let ow = gm.get(s);
                            (ow.is_none() || (ow == mid))
                        }))) {
                        xae_mac_chk_out_loop(rem, args, mid, am2, dids, map_put(gm, s, mid), privmap, mac_own)
                    } else {
                        xae_raise(concat("Macro output cannot emit reserved gensym symbol ", x.to_string()))
                    }
                }
            } else {
                xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own)
            }
        } else if pairp(x) {
            if (symbolp(head(x)) &&
                al_truthy(&({
                    let sh = string_downcase(head(x).to_string());
                    ((sh == "__xa_vec_lit") || (!xae_shielded_bi_alias_name(sh).is_none()))
                }))) {
                xae_mac_chk_out_loop(cons(tail(x), rem), args, mid, am, dids, gm, privmap, mac_own)
            } else {
                xae_mac_chk_out_loop(cons(head(x), cons(tail(x), rem)), args, mid, am, dids, gm, privmap, mac_own)
            }
        } else if al_truthy(&(xae_raw_struct_p(x))) {
            xae_mac_chk_out_loop(cons(xae_raw_struct_inner(x), rem), args, mid, am, dids, gm, privmap, mac_own)
        } else if vecp(x) {
            xae_mac_chk_out_loop(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), args, mid, am, dids, gm, privmap, mac_own)
        } else if (x.is_none() || numberp(x) || f64p(x) || stringp(x)) {
            xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own)
        } else {
            xae_raise(concat("Macro output cannot contain a value with no source syntax: ", (if al_truthy(&(xae_futurep(x))) { "#<future>" } else { format_sexp(x) })))
        }
    }
}

/// Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xae-mac-chk-progn-defmacro`.
pub fn xae_mac_tag_forms(xs: Val, in_pg: Val, stk: Val) -> Val {
    if pairp(xs) {
        xae_mac_tag_forms(tail(xs), in_pg, cons(cons(in_pg, head(xs)), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(cons(in_pg, xs), stk)
    }
}

/// Splices every proper `progn` nested in forms the macro expander walks, as the compiler's walker splices each progn
/// it reaches (`__xam_tl`); only a top-level progn mentioning a macro of the current wave enters it (a user progn that
/// mentions none stays one top-level expression, see `xae-chk-top-progn-decls`).
pub fn xae_mac_flat_progns(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if ((xae_top_head(head(xs)) == "progn") && al_truthy(&(xae_proper_list_p(head(xs))))) {
        xae_mac_flat_progns(append(tail(head(xs)), tail(xs)), acc)
    } else {
        xae_mac_flat_progns(tail(xs), cons(head(xs), acc))
    }
}

/// Top-level-only declaration heads: one directly inside a top-level progn that is no macro-expansion container is
/// compiled as a call of that unbound name (a top-level user function of the same name is called instead).
pub fn xae_progn_decl_head_p(hn: String, defs: XaeStrSet) -> bool {
    (
        (!defs.contains_key(hn)) &&
        (
            (hn == "def") ||
            (
                (hn == "def-") ||
                (
                    (hn == "defun") ||
                    (
                        (hn == "defun-local") ||
                        (
                            (hn == "struct") ||
                            (
                                (hn == "defstruct") ||
                                (
                                    (hn == "data") ||
                                    ((hn == "type") || ((hn == "export") || ((hn == "extern-c") || (hn == "export-c"))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Names of the top-level definitions among `forms` (module-wrapped ones included), lowercased.
pub fn xae_top_def_names(forms: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(forms)) {
        acc
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        let nm = if (al_truthy(&(xae_impl_def_head_p((if pairp(f) { head(f) } else { None })))) && pairp(tail(f))) {
            xae_def_hdr_name(head(tail(f)))
        } else {
            None
        };
        xae_top_def_names(tail(forms), if (symbolp(nm) && (!nm.is_none())) {
            map_put(acc, string_downcase(nm.to_string()), true)
        } else {
            acc
        })
    }
}

/// Rejects a declaration inside a user-written top-level or module-level `(progn ...)` left after macro expansion. The
/// compiler splices a progn only when its macro expander walks it (it mentions a macro); any other progn is one
/// top-level expression, so `(progn (def f () 1))` fails with `Unbound variable: def` instead of defining `f`.
pub fn xae_chk_top_progn_decls(forms: Val, defs: XaeStrSet) -> bool {
    if (!pairp(forms)) {
        true
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        if ((xae_top_head(f) == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
            xae_chk_progn_body(tail(f), defs);
        } else {
            true;
        }
        xae_chk_top_progn_decls(tail(forms), defs)
    }
}

/// Walks the elements of a non-spliced progn, nested progns included, for a top-level-only declaration head.
pub fn xae_chk_progn_body(xs: Val, defs: XaeStrSet) -> bool {
    if (!pairp(xs)) {
        true
    } else {
        let x = head(xs);
        let hn = xae_top_head(x);
        if ((hn == "progn") && al_truthy(&(xae_proper_list_p(x)))) {
            xae_chk_progn_body(append(tail(x), tail(xs)), defs)
        } else if al_truthy(&(xae_progn_decl_head_p(hn, defs))) {
            xae_raise(concat("Unbound variable: ", hn))
        } else {
            xae_chk_progn_body(tail(xs), defs)
        }
    }
}

/// Rejects a user `defmacro`, `trait`, or `impl` inside a top-level or module-level `(progn ...)` with the compiler's
/// diagnostic (`xa-umac-chk-progn-defmacro-loop`); macro-emitted progns are spliced and collected later.
pub fn xae_mac_chk_progn_defmacro(stk: Val) -> Val {
    if (!pairp(stk)) {
        true
    } else {
        let it = head(stk);
        let f = tail(it);
        let rem = tail(stk);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (al_truthy(&(head(it))) && (hn == "defmacro")) {
                xae_raise(concat("defmacro must be a top-level form, not inside (progn ...): ", format_sexp(head(tail(f)))))
            } else if (al_truthy(&(head(it))) && ((hn == "trait") || (hn == "impl"))) {
                xae_raise(concat("Trait error: ", hn, " must be a top-level form, not inside (progn ...)"))
            } else if ((hn == "module") && pairp(tail(tail(f)))) {
                xae_mac_chk_progn_defmacro(xae_mac_tag_forms(tail(tail(f)), head(it), rem))
            } else if (hn == "progn") {
                xae_mac_chk_progn_defmacro(xae_mac_tag_forms(tail(f), true, rem))
            } else {
                xae_mac_chk_progn_defmacro(rem)
            }
        } else {
            xae_mac_chk_progn_defmacro(rem)
        }
    }
}

/// Verifies user source code contains no forbidden __xam_ internal macro symbols.
pub fn xae_mac_chk_no_xam(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if al_truthy(&(xae_mac_xam_pfx_p(x.to_string()))) {
                xae_raise(concat("Forbidden internal macro symbol in user code: ", x.to_string()))
            } else {
                xae_mac_chk_no_xam(rem)
            }
        } else if pairp(x) {
            xae_mac_chk_no_xam(cons(head(x), cons(tail(x), rem)))
        } else if vecp(x) {
            xae_mac_chk_no_xam(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem))
        } else {
            xae_mac_chk_no_xam(rem)
        }
    }
}

/// Parses defmacro fixed and &rest/dotted parameters, rejecting reserved, internal, and duplicate names.
pub fn xae_mac_parse_params(ps: Val, seen: Val, fixed: Val, mname: Val) -> Val {
    if ps.is_none() {
        cons(reverse(fixed), None)
    } else if symbolp(ps) {
        let pn = string_downcase(ps.to_string());
        if ((pn == "nil") ||
            (pn == "t") ||
            (pn == "&rest") ||
            al_truthy(&(xae_mac_xam_pfx_p(pn))) ||
            al_truthy(&(xae_pv_bad_bind_p(pn, None)))) {
            xae_raise(concat("Invalid defmacro rest parameter in ", mname))
        } else if seen.contains_key(pn) {
            xae_raise(concat("Duplicate defmacro parameter ", pn, " in ", mname))
        } else {
            cons(reverse(fixed), ps)
        }
    } else if pairp(ps) {
        let p = head(ps);
        let tl = tail(ps);
        if (symbolp(p).is_none() || p.is_none() || al_eq(p, true)) {
            xae_raise(concat("Invalid defmacro parameter in ", mname))
        } else {
            let pn = string_downcase(p.to_string());
            if (pn == "&rest") {
                if ((!pairp(tl)) ||
                    (!tail(tl).is_none()) ||
                    (!symbolp(head(tl))) ||
                    head(tl).is_none() ||
                    al_eq(head(tl), true)) {
                    xae_raise(concat("Malformed &rest parameter in defmacro ", mname))
                } else {
                    let rn = string_downcase(head(tl).to_string());
                    if ((rn == "&rest") ||
                        al_truthy(&(xae_mac_xam_pfx_p(rn))) ||
                        al_truthy(&(xae_pv_bad_bind_p(rn, None)))) {
                        xae_raise(concat("Invalid &rest parameter name in defmacro ", mname))
                    } else if seen.contains_key(rn) {
                        xae_raise(concat("Duplicate defmacro parameter ", rn, " in ", mname))
                    } else {
                        cons(reverse(fixed), head(tl))
                    }
                }
            } else if (al_truthy(&(xae_mac_xam_pfx_p(pn))) || al_truthy(&(xae_pv_bad_bind_p(pn, None)))) {
                xae_raise(concat("Invalid defmacro parameter ", pn, " in ", mname))
            } else if seen.contains_key(pn) {
                xae_raise(concat("Duplicate defmacro parameter ", pn, " in ", mname))
            } else {
                xae_mac_parse_params(tl, map_put(seen, pn, true), cons(p, fixed), mname)
            }
        }
    } else {
        xae_raise(concat("Malformed parameter list in defmacro ", mname))
    }
}

/// Rewrites auto-gensym foo# symbols inside quasiquoted vectors within a defmacro body.
pub fn xae_mac_rw_gs_vec(v: Val, i: Val, n: Val, depth: Val, acc: Val) -> Val {
    if (i >= n) {
        apply(vec, reverse(acc))
    } else {
        xae_mac_rw_gs_vec(v, al_wrap((i + 1)), n, depth, cons(xae_mac_rw_gs(al_at(v, i), true, depth), acc))
    }
}

/// Rewrites depth-0 quasiquoted foo# symbols into ,(sym (cat "__mg_" (str __xam_mid) "_foo")) hygiene forms.
pub fn xae_mac_rw_gs(form: Val, in_qq: Val, depth: Val) -> Val {
    if symbolp(form) {
        if (al_truthy(&(in_qq)) && (depth == 0)) {
            let st = form.to_string();
            let n = st.len();
            if ((n >= 2) && (al_at(st, al_wrap((n - 1))) == 35)) {
                vec![
                    sym("unquote"),
                    vec![
                        sym("sym"),
                        vec![
                            sym("cat"),
                            "__mg_",
                            vec![sym("str"), sym("__xam_mid")],
                            concat("_", (&st[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                        ]
                    ]
                ]
            } else {
                form
            }
        } else {
            form
        }
    } else if vecp(form) {
        if al_truthy(&(in_qq)) {
            xae_mac_rw_gs_vec(form, 0, form.len(), depth, None)
        } else {
            form
        }
    } else if (!pairp(form)) {
        form
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (!al_truthy(&(in_qq))) {
            if (symbolp(hd) &&
                al_truthy(&({
                    let hn = string_downcase(hd.to_string());
                    ((hn == "quote") || (hn == "__xa_vec_lit"))
                }))) {
                form
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tl) &&
                tail(tl).is_none()) {
                vec![hd, xae_mac_rw_gs(head(tl), true, 0)]
            } else {
                cons(xae_mac_rw_gs(hd, None, 0), xae_mac_rw_gs(tl, None, 0))
            }
        } else if (symbolp(hd) &&
            al_truthy(&({
                let hn = string_downcase(hd.to_string());
                ((hn == "unquote") || (hn == "unquote-splicing"))
            })) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                vec![hd, xae_mac_rw_gs(head(tl), None, 0)]
            } else {
                vec![hd, xae_mac_rw_gs(head(tl), true, al_wrap((depth - 1)))]
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            vec![hd, xae_mac_rw_gs(head(tl), true, al_wrap((depth + 1)))]
        } else {
            cons(xae_mac_rw_gs(hd, true, depth), xae_mac_rw_gs(tl, true, depth))
        }
    }
}

/// Parses the numeric expansion id from a __mg_<id>_... symbol (bounded 61-bit fixnum), returning -1 on overflow.
pub fn xae_mac_parse_mg_id(s: String, i: i64, n: i64, acc: i64) -> i64 {
    xae_mac_mgid_loop(s, i, n, acc)
}

/// Collects all pre-existing __mg_<id>_... symbol names embedded in a defmacro's own definition body.
pub fn xae_mac_mg_ids(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let s = string_downcase(x.to_string());
            let n = s.len();
            let v = if ((n > 6) &&
                    ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__mg_")) {
                xae_mac_parse_mg_id(s, 5, n, 0)
            } else {
                -1
            };
            xae_mac_mg_ids(rem, (if (v >= 0) { cons(s, acc) } else { acc }))
        } else if pairp(x) {
            xae_mac_mg_ids(cons(head(x), cons(tail(x), rem)), acc)
        } else if vecp(x) {
            xae_mac_mg_ids(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), acc)
        } else {
            xae_mac_mg_ids(rem, acc)
        }
    }
}

/// Finds the highest __mg_<id>_... expansion id already present in source so fresh gensym ids never collide.
pub fn xae_mac_max_mg(stk: Val, best: Val) -> Val {
    if stk.is_none() {
        best
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let s = string_downcase(x.to_string());
            let n = s.len();
            if ((n > 6) &&
                ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__mg_")) {
                let v = xae_mac_parse_mg_id(s, 5, n, 0);
                xae_mac_max_mg(rem, (if (v > best) { v } else { best }))
            } else {
                xae_mac_max_mg(rem, best)
            }
        } else if pairp(x) {
            xae_mac_max_mg(cons(head(x), cons(tail(x), rem)), best)
        } else if vecp(x) {
            xae_mac_max_mg(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), best)
        } else {
            xae_mac_max_mg(rem, best)
        }
    }
}

/// Checks whether any depth-0 unquote hole inside a quasiquoted vector references a macro in mset.
pub fn xae_mac_uses_code_qq_vec(v: Val, i: Val, n: Val, depth: Val, mset: Val, lex: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xae_mac_uses_code_qq(al_at(v, i), depth, mset, lex))) {
        true
    } else {
        xae_mac_uses_code_qq_vec(v, al_wrap((i + 1)), n, depth, mset, lex)
    }
}

/// Walks a quasiquote template to detect unshadowed macro references inside evaluated unquote holes.
pub fn xae_mac_uses_code_qq(form: Val, depth: Val, mset: Val, lex: Val) -> Val {
    if vecp(form) {
        xae_mac_uses_code_qq_vec(form, 0, form.len(), depth, mset, lex)
    } else if (!pairp(form)) {
        None
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) &&
            al_truthy(&({
                let hn = string_downcase(hd.to_string());
                ((hn == "unquote") || (hn == "unquote-splicing"))
            })) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                xae_mac_uses_code(vec![cons(head(tl), lex)], mset)
            } else {
                xae_mac_uses_code_qq(head(tl), al_wrap((depth - 1)), mset, lex)
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            xae_mac_uses_code_qq(head(tl), al_wrap((depth + 1)), mset, lex)
        } else {
            al_or(xae_mac_uses_code_qq(hd, depth, mset, lex), || xae_mac_uses_code_qq(tl, depth, mset, lex))
        }
    }
}

/// Pushes each sub-expression paired with the current lexical map onto the macro-usage search work stack.
pub fn xae_mac_push_lex(xs: Val, lex: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xae_mac_push_lex(tail(xs), lex, cons(cons(head(xs), lex), stk))
    } else {
        cons(cons(xs, lex), stk)
    }
}

/// Pushes let/let*/par-let initializers with appropriate shadowing maps onto the macro-usage work stack.
pub fn xae_mac_uses_let_bnds(bnds: Val, lex: Val, blex: Val, is_star: Val, stk: Val) -> Val {
    if (!pairp(bnds)) {
        cons(stk, blex)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            xae_mac_uses_let_bnds(tail(bnds), lex, xae_mac_bind_one(head(b), blex), is_star, cons(cons(head(tail(b)), (if al_truthy(&(is_star)) { blex } else { lex })), stk))
        } else {
            let nb = (if pairp(b) { xae_mac_bind_one(head(b), blex) } else { xae_mac_bind_one(b, blex) });
            xae_mac_uses_let_bnds(tail(bnds), lex, nb, is_star, stk)
        }
    }
}

/// Pushes case clause bodies (skipping literal keys) onto the macro-usage work stack.
pub fn xae_mac_uses_case_cls(cls: Val, lex: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        xae_mac_uses_case_cls(tail(cls), lex, (if pairp(cl) { xae_mac_push_lex(tail(cl), lex, stk) } else { stk }))
    }
}

/// Pushes match/recv-match arm bodies (and :after timeouts) with pattern-bound shadowing onto the work stack.
pub fn xae_mac_uses_match_cls(cls: Val, isrecv: Val, lex: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        if (!pairp(cl)) {
            xae_mac_uses_match_cls(tail(cls), isrecv, lex, stk)
        } else {
            let pat = head(cl);
            let crem = tail(cl);
            if (al_truthy(&(isrecv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (string_downcase(head(pat).to_string()) == ":after") &&
                pairp(tail(pat))) {
                xae_mac_uses_match_cls(tail(cls), isrecv, lex, cons(cons(head(tail(pat)), lex), xae_mac_push_lex(crem, lex, stk)))
            } else {
                let nlex = xae_mac_clause_pat_lex(pat, lex);
                let s0 = xae_t18_mac_uses_pat_dflts(pat, lex, stk);
                xae_mac_uses_match_cls(tail(cls), isrecv, lex, xae_mac_push_lex(crem, nlex, s0))
            }
        }
    }
}

/// Scope-aware check testing whether an AST contains any unshadowed reference to a macro in mset.
pub fn xae_mac_uses_code(stk: Val, mset: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let x = head(it);
        let lex = tail(it);
        if symbolp(x) {
            let sn = string_downcase(x.to_string());
            if (mset.contains_key(sn) && (!lex.contains_key(sn))) {
                true
            } else {
                xae_mac_uses_code(rem, mset)
            }
        } else if (!pairp(x)) {
            xae_mac_uses_code(rem, mset)
        } else if (!symbolp(head(x))) {
            xae_mac_uses_code(xae_mac_push_lex(x, lex, rem), mset)
        } else {
            let hd = head(x);
            let tl = tail(x);
            let hn = string_downcase(head(x).to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xae_mac_uses_code(rem, mset)
            } else if ((hn == "quasiquote") && pairp(tl) && tail(tl).is_none()) {
                if al_truthy(&(xae_mac_uses_code_qq(head(tl), 0, mset, lex))) {
                    true
                } else {
                    xae_mac_uses_code(rem, mset)
                }
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(tl)) {
                let pr = xae_mac_uses_let_bnds(head(tl), lex, lex, (hn == "let*"), rem);
                xae_mac_uses_code(xae_mac_push_lex(tail(tl), tail(pr), head(pr)), mset)
            } else if (((hn == "mv-let") || (hn == "bind")) && pairp(tl) && pairp(tail(tl))) {
                let nlex = xae_mac_bind_ps(head(tl), lex);
                xae_mac_uses_code(cons(cons(head(tail(tl)), lex), xae_mac_push_lex(tail(tail(tl)), nlex, rem)), mset)
            } else if ((hn == "lambda") && pairp(tl)) {
                let after = tail(tl);
                let body = if (pairp(after) &&
                        symbolp(head(after)) &&
                        (string_downcase(head(after).to_string()) == "->") &&
                        pairp(tail(after))) {
                    tail(tail(after))
                } else {
                    after
                };
                xae_mac_uses_code(xae_mac_push_lex(body, xae_mac_bind_ps(head(tl), lex), rem), mset)
            } else if ((hn == "case") && pairp(tl)) {
                xae_mac_uses_code(cons(cons(head(tl), lex), xae_mac_uses_case_cls(tail(tl), lex, rem)), mset)
            } else if ((hn == "match") && pairp(tl)) {
                xae_mac_uses_code(cons(cons(head(tl), lex), xae_mac_uses_match_cls(tail(tl), None, lex, rem)), mset)
            } else if (hn == "recv-match") {
                xae_mac_uses_code(xae_mac_uses_match_cls(tl, true, lex, rem), mset)
            } else if (((hn == "if-some") || (hn == "when-some")) && pairp(tl)) {
                xae_mac_uses_code(xae_t18_mac_uses_some(hn, tl, lex, rem), mset)
            } else if (((hn == "if-match") || (hn == "when-match")) &&
                pairp(tl) &&
                pairp(tail(tl)) &&
                pairp(tail(tail(tl)))) {
                xae_mac_uses_code(xae_t18_mac_uses_ifmatch(hn, tl, lex, rem), mset)
            } else {
                xae_mac_uses_code(cons(cons(hd, lex), xae_mac_push_lex(tl, lex, rem)), mset)
            }
        }
    }
}

/// Fast syntactic pre-check testing whether any symbol in an AST matches a registered macro name.
pub fn xae_mac_uses_any(stk: Vec<Val>, mset: XaeStrSet) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if mset.contains_key(string_downcase(x.to_string())) {
                true
            } else {
                xae_mac_uses_any(rem, mset)
            }
        } else if pairp(x) {
            xae_mac_uses_any(cons(head(x), cons(tail(x), rem)), mset)
        } else if vecp(x) {
            xae_mac_uses_any(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), mset)
        } else {
            xae_mac_uses_any(rem, mset)
        }
    }
}

/// Pre-scans top-level defmacro forms to validate names, purity, uniqueness, and parameters before expansion.
pub fn xae_mac_collect_set(forms: Vec<Val>, acc: XaeStrSet) -> XaeStrSet {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "defmacro")) {
            if ((!al_truthy(&(xae_proper_list_p(f)))) ||
                (xae_proper_list_len_loop(f, 0) < 4) ||
                (!symbolp(head(tail(f))))) {
                xae_raise("Malformed defmacro")
            } else {
                let mn = string_downcase(head(tail(f)).to_string());
                let body = tail(tail(tail(f)));
                if al_truthy(&(xae_mac_reserved_p(mn))) {
                    xae_raise(concat("Cannot define defmacro with reserved name: ", mn))
                } else if acc.contains_key(mn) {
                    xae_raise(concat("Duplicate defmacro: ", mn))
                } else if (pairp(tail(body)) && al_truthy(&(xae_mac_cap_spec_p(head(body))))) {
                    xae_raise(concat("defmacro must be pure; capability annotations are not allowed on ", mn))
                } else {
                    let _p = xae_mac_parse_params(nth(2, f), HashMap::new(), None, mn);
                    xae_mac_collect_set(tail(forms), map_put(acc, mn, true))
                }
            }
        } else {
            xae_mac_collect_set(tail(forms), acc)
        }
    }
}

/// Binds macro call arguments to fixed parameters and an optional &rest parameter, raising on arity mismatch.
pub fn xae_mac_bind_args(fixed: Val, rest_sym: Val, args: Val, lenv: Val, mname: Val) -> Val {
    if fixed.is_none() {
        if rest_sym.is_none() {
            if args.is_none() {
                lenv
            } else {
                xae_raise(concat("Macro ", mname, " arity mismatch"))
            }
        } else {
            cons(cons(rest_sym, args), lenv)
        }
    } else if (!pairp(args)) {
        xae_raise(concat("Macro ", mname, " expects more arguments"))
    } else {
        xae_mac_bind_args(tail(fixed), rest_sym, tail(args), cons(cons(head(fixed), head(args)), lenv), mname)
    }
}

/// Executes one defmacro invocation in the sandboxed macro env with a fresh __xam_mid and audits its output against gm.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_apply(mrec: Val, args: Val, mid: Val, menv: Val, gm: Val) -> Val {
    let mname = al_at(mrec, 0);
    let fixed = al_at(mrec, 1);
    let rest_sym = al_at(mrec, 2);
    let body = al_at(mrec, 3);
    let lenv0 = vec![cons(sym("__xam_mid"), mid)];
    let nargs = xae_proper_list_len_loop(args, 0);
    let nfix = xae_proper_list_len_loop(fixed, 0);
    let _arity = (if (nargs < 0) { true } else { (if (rest_sym.is_none() && (!(nargs == nfix))) { xae_raise(concat("Macro ", mname, " expects ", nfix.to_string(), " arg(s)")) } else { (if ((!rest_sym.is_none()) && (nargs < nfix)) { xae_raise(concat("Macro ", mname, " expects at least ", nfix.to_string(), " arg(s)")) } else { true }) }) });
    let lenv = xae_mac_bind_args(fixed, rest_sym, args, lenv0, mname);
    let (res, _ng) = xae_eval_nt(body, lenv, menv);
    let gm2 = xae_mac_chk_out_loop(vec![res], args, mid, 0, al_vec_get_or(mrec, 4, None), gm, al_vec_get_or(mrec, 5, HashMap::new()), al_vec_get_or(mrec, 6, None));
    (res, gm2)
}

/// Macro-expands a list of expressions left-to-right, preserving any improper tail for downstream validation.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_list(xs: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        (xae_rev_append_tail(acc, xs), mid, tot)
    } else {
        let (v, m1, t1) = xae_mac_exp_expr(head(xs), mmap, lex, 0, mid, tot, menv);
        xae_mac_exp_list(tail(xs), mmap, lex, m1, t1, menv, cons(v, acc))
    }
}

/// Macro-expands unquote holes inside a quasiquoted vector literal.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_qq_vec(v: Val, i: Val, n: Val, depth: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (i >= n) {
        (apply(vec, reverse(acc)), mid, tot)
    } else {
        let (ev, m1, t1) = xae_mac_exp_qq(al_at(v, i), depth, mmap, lex, mid, tot, menv);
        xae_mac_exp_qq_vec(v, al_wrap((i + 1)), n, depth, mmap, lex, m1, t1, menv, cons(ev, acc))
    }
}

/// Macro-expands only depth-0 unquote/unquote-splicing holes inside quasiquote templates.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_qq(form: Val, depth: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val) -> Val {
    if vecp(form) {
        xae_mac_exp_qq_vec(form, 0, form.len(), depth, mmap, lex, mid, tot, menv, None)
    } else if (!pairp(form)) {
        (form, mid, tot)
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) &&
            al_truthy(&({
                let hn = string_downcase(hd.to_string());
                ((hn == "unquote") || (hn == "unquote-splicing"))
            })) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                let (v, m1, t1) = xae_mac_exp_expr(head(tl), mmap, lex, 0, mid, tot, menv);
                (vec![hd, v], m1, t1)
            } else {
                let (v, m1, t1) = xae_mac_exp_qq(head(tl), al_wrap((depth - 1)), mmap, lex, mid, tot, menv);
                (vec![hd, v], m1, t1)
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            let (v, m1, t1) = xae_mac_exp_qq(head(tl), al_wrap((depth + 1)), mmap, lex, mid, tot, menv);
            (vec![hd, v], m1, t1)
        } else {
            let (a, m1, t1) = xae_mac_exp_qq(hd, depth, mmap, lex, mid, tot, menv);
            let (d, m2, t2) = xae_mac_exp_qq(tl, depth, mmap, lex, m1, t1, menv);
            (cons(a, d), m2, t2)
        }
    }
}

/// Macro-expands let/let*/par-let initializers while tracking shadowing and preserving any improper tail for validation.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_let_bnds(bnds: Val, mmap: Val, lex: Val, blex: Val, is_star: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        (xae_rev_append_tail(acc, bnds), blex, mid, tot)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            let (v, m1, t1) = xae_mac_exp_expr(head(tail(b)), mmap, (if al_truthy(&(is_star)) { blex } else { lex }), 0, mid, tot, menv);
            xae_mac_exp_let_bnds(tail(bnds), mmap, lex, xae_mac_bind_one(head(b), blex), is_star, m1, t1, menv, cons(vec![head(b), v], acc))
        } else if (pairp(b) && tail(b).is_none()) {
            xae_mac_exp_let_bnds(tail(bnds), mmap, lex, xae_mac_bind_one(head(b), blex), is_star, mid, tot, menv, cons(b, acc))
        } else if symbolp(b) {
            xae_mac_exp_let_bnds(tail(bnds), mmap, lex, xae_mac_bind_one(b, blex), is_star, mid, tot, menv, cons(b, acc))
        } else {
            xae_mac_exp_let_bnds(tail(bnds), mmap, lex, blex, is_star, mid, tot, menv, cons(b, acc))
        }
    }
}

/// Macro-expands test and body forms across all clauses of a cond expression, preserving any improper tail.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_cond(cls: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        (xae_rev_append_tail(acc, cls), mid, tot)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let (ncl, m1, t1) = xae_mac_exp_list(cl, mmap, lex, mid, tot, menv, None);
            xae_mac_exp_cond(tail(cls), mmap, lex, m1, t1, menv, cons(ncl, acc))
        } else {
            xae_mac_exp_cond(tail(cls), mmap, lex, mid, tot, menv, cons(cl, acc))
        }
    }
}

/// Macro-expands body expressions of case clauses while leaving datum keys unexpanded and preserving improper tails.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_case(cls: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        (xae_rev_append_tail(acc, cls), mid, tot)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let (nb, m1, t1) = xae_mac_exp_list(tail(cl), mmap, lex, mid, tot, menv, None);
            xae_mac_exp_case(tail(cls), mmap, lex, m1, t1, menv, cons(cons(head(cl), nb), acc))
        } else {
            xae_mac_exp_case(tail(cls), mmap, lex, mid, tot, menv, cons(cl, acc))
        }
    }
}

/// Pushes all elements (and dotted tail) of a pattern list onto the pattern-binder extraction stack.
pub fn xae_mac_push_any(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xae_mac_push_any(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Extracts pattern-bound variable names into the lexical map so macro calls shadowed by match vars are skipped; a
/// nested `else` binds like any name (a bare top-level `else` head is handled by `xae-mac-clause-pat-lex`).
pub fn xae_mac_pat_lex(stk: Val, lex: Val) -> Val {
    if stk.is_none() {
        lex
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || al_eq(p, true) || numberp(p) || stringp(p)) {
            xae_mac_pat_lex(rem, lex)
        } else if symbolp(p) {
            let s = string_downcase(p.to_string());
            if (s == "_") {
                xae_mac_pat_lex(rem, lex)
            } else {
                xae_mac_pat_lex(rem, map_put(lex, s, true))
            }
        } else if pairp(p) {
            if (symbolp(head(p)) && (al_eq(head(p), sym("quote")) || al_eq(head(p), sym("__xa_vec_lit")))) {
                xae_mac_pat_lex(rem, lex)
            } else if al_truthy(&(xae_t18_ty_pat_p(p))) {
                xae_mac_pat_lex((if pairp(tail(p)) { cons(head(tail(p)), rem) } else { rem }), lex)
            } else if al_truthy(&(xae_t18_rec_pat_p(p))) {
                let it = xae_t18_rec_extract_items(tail(p), None, None);
                xae_mac_pat_lex(xae_mac_push_any(tail(it), rem), xae_t18_add_binders_set(head(it), lex))
            } else {
                xae_mac_pat_lex(xae_mac_push_any(tail(p), rem), lex)
            }
        } else {
            xae_mac_pat_lex(rem, lex)
        }
    }
}

/// Shadowing scope of one clause pattern: a bare top-level `else` catch-all binds nothing, mirroring the compiler.
pub fn xae_mac_clause_pat_lex(pat: Val, lex: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        lex
    } else {
        xae_mac_pat_lex(vec![pat], lex)
    }
}

/// Macro-expands match/recv-match guards, bodies, and :after timeouts under per-arm scopes, preserving improper tails.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_match(cls: Val, isrecv: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        (xae_rev_append_tail(acc, cls), mid, tot)
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && pairp(tail(cl)))) {
            xae_mac_exp_match(tail(cls), isrecv, mmap, lex, mid, tot, menv, cons(cl, acc))
        } else {
            let pat = head(cl);
            let crem = tail(cl);
            if (al_truthy(&(isrecv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (string_downcase(head(pat).to_string()) == ":after") &&
                pairp(tail(pat))) {
                let (nt, m1, t1) = xae_mac_exp_expr(head(tail(pat)), mmap, lex, 0, mid, tot, menv);
                let (nb, m2, t2) = xae_mac_exp_list(crem, mmap, lex, m1, t1, menv, None);
                xae_mac_exp_match(tail(cls), isrecv, mmap, lex, m2, t2, menv, cons(cons(vec![head(pat), nt], nb), acc))
            } else {
                let (npat, m0, t0) = xae_t18_mac_exp_pat(pat, mmap, lex, mid, tot, menv);
                let nlex = xae_mac_clause_pat_lex(npat, lex);
                if (symbolp(head(crem)) &&
                    (string_downcase(head(crem).to_string()) == ":when") &&
                    pairp(tail(crem)) &&
                    pairp(tail(tail(crem)))) {
                    let (ng, m1, t1) = xae_mac_exp_expr(head(tail(crem)), mmap, nlex, 0, m0, t0, menv);
                    let (nb, m2, t2) = xae_mac_exp_list(tail(tail(crem)), mmap, nlex, m1, t1, menv, None);
                    xae_mac_exp_match(tail(cls), isrecv, mmap, lex, m2, t2, menv, cons(cons(npat, cons(head(crem), cons(ng, nb))), acc))
                } else {
                    let (nb, m1, t1) = xae_mac_exp_list(crem, mmap, nlex, m0, t0, menv, None);
                    xae_mac_exp_match(tail(cls), isrecv, mmap, lex, m1, t1, menv, cons(cons(npat, nb), acc))
                }
            }
        }
    }
}

/// Macro-expands ->> pipeline steps, preserving any improper tail for downstream validation.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_tsteps(sts: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(sts)) {
        (xae_rev_append_tail(acc, sts), mid, tot)
    } else {
        let st = head(sts);
        if (pairp(st) && symbolp(head(st))) {
            let (na, m1, t1) = xae_mac_exp_list(tail(st), mmap, lex, mid, tot, menv, None);
            xae_mac_exp_tsteps(tail(sts), mmap, lex, m1, t1, menv, cons(cons(head(st), na), acc))
        } else if (pairp(st) && pairp(head(st)) && al_truthy(&(xae_proper_list_p(st)))) {
            let (ns, m1, t1) = xae_mac_exp_list(st, mmap, lex, mid, tot, menv, None);
            xae_mac_exp_tsteps(tail(sts), mmap, lex, m1, t1, menv, cons(ns, acc))
        } else {
            xae_mac_exp_tsteps(tail(sts), mmap, lex, mid, tot, menv, cons(st, acc))
        }
    }
}

/// Core recursive macro expander enforcing lexical shadowing, depth limit (256), and total count limit (200,000).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_expr(expr: Val, mmap: Val, lex: Val, step: Val, mid: Val, tot: Val, menv: Val) -> Val {
    if (!pairp(expr)) {
        (expr, mid, tot)
    } else if ((step == 0) && (!(al_truthy(&(xae_mac_uses_any(vec![expr], mmap)))))) {
        (expr, mid, tot)
    } else if (!al_truthy(&(xae_proper_list_p(expr)))) {
        if (symbolp(head(expr)) &&
            al_truthy(&({
                let hn = string_downcase(head(expr).to_string());
                (mmap.contains_key(hn) && (!lex.contains_key(hn)))
            }))) {
            xae_raise(concat("Malformed macro call: improper argument list in ", head(expr).to_string()))
        } else {
            (expr, mid, tot)
        }
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            xae_mac_exp_list(expr, mmap, lex, mid, tot, menv, None)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                (expr, mid, tot)
            } else if ((hn == "quasiquote") && pairp(args) && tail(args).is_none()) {
                let (v, m1, t1) = xae_mac_exp_qq(head(args), 0, mmap, lex, mid, tot, menv);
                (vec![hd, v], m1, t1)
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(args)) {
                let (nb, blex, m1, t1) = xae_mac_exp_let_bnds(head(args), mmap, lex, lex, (hn == "let*"), mid, tot, menv, None);
                let (nbody, m2, t2) = xae_mac_exp_list(tail(args), mmap, blex, m1, t1, menv, None);
                (cons(hd, cons(nb, nbody)), m2, t2)
            } else if (((hn == "bind") || (hn == "mv-let")) && pairp(args) && pairp(tail(args))) {
                let (np, m1, t1) = xae_mac_exp_expr(head(tail(args)), mmap, lex, 0, mid, tot, menv);
                let (nbody, m2, t2) = xae_mac_exp_list(tail(tail(args)), mmap, xae_mac_bind_ps(head(args), lex), m1, t1, menv, None);
                (cons(hd, cons(head(args), cons(np, nbody))), m2, t2)
            } else if ((hn == "lambda") && pairp(args)) {
                let after = tail(args);
                let hasret = (
                    pairp(after) &&
                    (
                        symbolp(head(after)) &&
                        ((string_downcase(head(after).to_string()) == "->") && pairp(tail(after)))
                    )
                );
                let nlex = xae_mac_bind_ps(head(args), lex);
                if al_truthy(&(hasret)) {
                    let (nbody, m1, t1) = xae_mac_exp_list(tail(tail(after)), mmap, nlex, mid, tot, menv, None);
                    (cons(hd, cons(head(args), cons(head(after), cons(head(tail(after)), nbody)))), m1, t1)
                } else {
                    let (nbody, m1, t1) = xae_mac_exp_list(after, mmap, nlex, mid, tot, menv, None);
                    (cons(hd, cons(head(args), nbody)), m1, t1)
                }
            } else if (hn == "cond") {
                let (ncls, m1, t1) = xae_mac_exp_cond(args, mmap, lex, mid, tot, menv, None);
                (cons(hd, ncls), m1, t1)
            } else if ((hn == "case") && pairp(args)) {
                let (nk, m1, t1) = xae_mac_exp_expr(head(args), mmap, lex, 0, mid, tot, menv);
                let (ncls, m2, t2) = xae_mac_exp_case(tail(args), mmap, lex, m1, t1, menv, None);
                (cons(hd, cons(nk, ncls)), m2, t2)
            } else if ((hn == "match") && pairp(args)) {
                let (ns, m1, t1) = xae_mac_exp_expr(head(args), mmap, lex, 0, mid, tot, menv);
                let (ncls, m2, t2) = xae_mac_exp_match(tail(args), None, mmap, lex, m1, t1, menv, None);
                (cons(hd, cons(ns, ncls)), m2, t2)
            } else if (hn == "recv-match") {
                let (ncls, m1, t1) = xae_mac_exp_match(args, true, mmap, lex, mid, tot, menv, None);
                (cons(hd, ncls), m1, t1)
            } else if (((hn == "if-some") || (hn == "when-some")) && pairp(args)) {
                xae_t18_mac_exp_some(hd, hn, args, mmap, lex, mid, tot, menv)
            } else if (((hn == "if-match") || (hn == "when-match")) &&
                pairp(args) &&
                pairp(tail(args)) &&
                pairp(tail(tail(args)))) {
                xae_t18_mac_exp_ifmatch(hd, hn, args, mmap, lex, mid, tot, menv)
            } else if ((hn == "->>") && pairp(args)) {
                let (nf, m1, t1) = xae_mac_exp_expr(head(args), mmap, lex, 0, mid, tot, menv);
                let (nsts, m2, t2) = xae_mac_exp_tsteps(tail(args), mmap, lex, m1, t1, menv, None);
                (cons(hd, cons(nf, nsts)), m2, t2)
            } else if (mmap.contains_key(hn) && (!lex.contains_key(hn))) {
                if (step >= 256) {
                    xae_raise(concat("Macro expansion depth limit exceeded in ", hn))
                } else if (head(tot) >= 200000) {
                    xae_raise("Macro expansion count limit exceeded")
                } else {
                    let (ex, gm2) = xae_mac_apply(mmap.get(hn), args, mid, menv, tail(tot));
                    xae_mac_exp_expr(xae_mres_out(ex, mmap.get(hn), lex), mmap, lex, al_wrap((step + 1)), (mid + 1), cons(al_wrap((head(tot) + 1)), gm2), menv)
                }
            } else {
                let (na, m1, t1) = xae_mac_exp_list(args, mmap, lex, mid, tot, menv, None);
                (cons(hd, na), m1, t1)
            }
        }
    }
}

/// Repeatedly expands a top-level macro call until its head is no longer a macro, enforcing depth/count limits; each
/// output of a macro of the module the call sits in resolves against `lex` (xae-mres-out).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_top_mac(f: Val, mmap: Val, step: Val, mid: Val, tot: Val, menv: Val, lex: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && mmap.contains_key(string_downcase(head(f).to_string()))) {
        let hn = string_downcase(head(f).to_string());
        if (!al_truthy(&(xae_proper_list_p(f)))) {
            xae_raise(concat("Malformed macro call in ", hn))
        } else if (step >= 256) {
            xae_raise(concat("Macro expansion depth limit exceeded in ", hn))
        } else if (head(tot) >= 200000) {
            xae_raise("Macro expansion count limit exceeded")
        } else {
            let (ex, gm2) = xae_mac_apply(mmap.get(hn), tail(f), mid, menv, tail(tot));
            xae_mac_exp_top_mac(xae_mres_out(ex, mmap.get(hn), lex), mmap, al_wrap((step + 1)), (mid + 1), cons(al_wrap((head(tot) + 1)), gm2), menv, lex)
        }
    } else {
        (f, mid, tot)
    }
}

/// Macro-expands inline refinement predicates on typed (name type pred) parameters.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_params(ps: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        (reverse(acc), mid, tot)
    } else {
        let p = head(ps);
        if (pairp(p) && (xae_proper_list_len_loop(p, 0) == 3)) {
            let (np, m1, t1) = xae_mac_exp_expr(nth(2, p), mmap, lex, 0, mid, tot, menv);
            xae_mac_exp_params(tail(ps), mmap, lex, m1, t1, menv, cons(vec![head(p), head(tail(p)), np], acc))
        } else {
            xae_mac_exp_params(tail(ps), mmap, lex, mid, tot, menv, cons(p, acc))
        }
    }
}

/// Re-wraps macro-expanded forms emitted inside a module body with __xa_mod_top ownership tags.
pub fn xae_mac_wrap_mtop_onto(own: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_mac_wrap_mtop_onto(own, tail(xs), cons(vec![sym("__xa_mod_top"), own, head(xs)], acc))
    }
}

/// Checks whether a 2-element return-type form (t0 p0) carries a refinement predicate eligible for macro expansion rather than a compound type constructor.
pub fn xae_mac_ret_refinement_p(rawret: Val) -> bool {
    if (pairp(rawret) && (xae_proper_list_len_loop(rawret, 0) == 2) && pairp(head(tail(rawret)))) {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        if (symbolp(t0) && (!t0.is_none())) {
            let ts = string_downcase(t0.to_string());
            if ((ts == "values") ||
                (ts == "fn") ||
                (ts == "function") ||
                (ts == "struct") ||
                (ts == "?") ||
                (ts == "tuple")) {
                None
            } else if ((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "map") ||
                (ts == "!map") ||
                (ts == "pair") ||
                (ts == "future")) {
                al_or(xae_ret_mentions_result_p(p0), || xae_ret_pred_head_p(p0))
            } else {
                true
            }
        } else {
            true
        }
    } else {
        None
    }
}

/// Expands user macros inside every `def` member of an impl block (its parameters, return refinement and body),
/// leaving any other member for the impl validation to reject, as the compiler expands an impl method once Pass A
/// has lowered it to an ordinary definition.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_impl_members(ms: Val, mmap: Val, mid: Val, tot: Val, menv: Val, acc: Val, own: Val, cmap: Val) -> Val {
    if (!pairp(ms)) {
        (reverse(acc), mid, tot)
    } else {
        let m = head(ms);
        if (pairp(m) && al_truthy(&(xae_impl_def_head_p(head(m))))) {
            let (out, m1, t1) = xae_mac_exp_top_loop(vec![m], mmap, mid, tot, menv, None, own, cmap);
            xae_mac_exp_impl_members(tail(ms), mmap, m1, t1, menv, xae_rev_append(out, acc), own, cmap)
        } else {
            xae_mac_exp_impl_members(tail(ms), mmap, mid, tot, menv, cons(m, acc), own, cmap)
        }
    }
}

/// Expands top-level forms (splicing progn outputs, rejecting emitted modules and imports, and expanding defs/laws).
/// `own` names the module whose `__xa_mod_top` form is being expanded (nil elsewhere) and `cmap` is the wave's
/// resolution candidate map (xae-mres-cands): together they seed the module context of each definition and expression.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_exp_top_loop(todo: Val, mmap: Val, mid: Val, tot: Val, menv: Val, acc: Val, own: Val, cmap: Val) -> Val {
    if todo.is_none() {
        (reverse(acc), mid, tot)
    } else {
        let f = head(todo);
        let rem = tail(todo);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                xae_raise("Macro expansion cannot emit (module ...) declarations")
            } else if (hn == "import") {
                xae_raise("Macro expansion cannot emit (import ...) declarations")
            } else if (hn == "defmacro") {
                if (pairp(tail(f)) &&
                    symbolp(head(tail(f))) &&
                    mmap.contains_key(string_downcase(head(tail(f)).to_string()))) {
                    xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, acc, own, cmap)
                } else if (al_truthy(&(xae_mac_uses_any(vec![f], mmap))) && (xae_proper_list_len_loop(f, 0) >= 4)) {
                    let mlex = xae_mac_bind_ps(nth(2, f), HashMap::new());
                    let (nb, m1, t1) = xae_mac_exp_list(tail(tail(tail(f))), mmap, mlex, mid, tot, menv, None);
                    xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, cons(cons(head(f), cons(head(tail(f)), cons(nth(2, f), nb))), acc), own, cmap)
                } else {
                    xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)
                }
            } else if mmap.contains_key(hn) {
                let (ef, m1, t1) = xae_mac_exp_top_mac(f, mmap, 0, mid, tot, menv, xae_mres_ctx(own, cmap));
                if (pairp(ef) &&
                    symbolp(head(ef)) &&
                    (string_downcase(head(ef).to_string()) == "progn") &&
                    al_truthy(&(xae_proper_list_p(ef)))) {
                    xae_mac_exp_top_loop(append(xae_mac_flat_progns(tail(ef), None), rem), mmap, m1, t1, menv, acc, own, cmap)
                } else {
                    xae_mac_exp_top_loop(cons(ef, rem), mmap, m1, t1, menv, acc, own, cmap)
                }
            } else if ((hn == "progn") &&
                al_truthy(&(xae_proper_list_p(f))) &&
                al_truthy(&(xae_mac_uses_any(vec![f], mmap)))) {
                xae_mac_exp_top_loop(append(xae_mac_flat_progns(tail(f), None), rem), mmap, mid, tot, menv, acc, own, cmap)
            } else if (((hn == "impl") || (hn == "trait")) &&
                al_truthy(&(xae_proper_list_p(f))) &&
                pairp(tail(f)) &&
                al_truthy(&(xae_mac_uses_any(vec![f], mmap)))) {
                let (ms, m1, t1) = xae_mac_exp_impl_members(tail(tail(f)), mmap, mid, tot, menv, None, own, cmap);
                xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, cons(cons(head(f), cons(head(tail(f)), ms)), acc), own, cmap)
            } else if ((hn == "struct") ||
                (hn == "defstruct") ||
                (hn == "data") ||
                (hn == "type") ||
                (hn == "export") ||
                (hn == "extern-c") ||
                (hn == "export-c") ||
                (hn == "trait") ||
                (hn == "impl")) {
                xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)
            } else if (!(al_truthy(&(xae_mac_uses_any(vec![f], mmap))))) {
                xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)
            } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) == 3)) {
                let own2 = head(tail(f));
                let inn = nth(2, f);
                let (eout, m1, t1) = xae_mac_exp_top_loop(vec![inn], mmap, mid, tot, menv, None, own2, cmap);
                xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, xae_mac_wrap_mtop_onto(own2, eout, acc), own, cmap)
            } else if (((hn == "law") || (hn == "bidi-law") || (hn == "verify-theorem")) &&
                (xae_proper_list_len_loop(f, 0) == 5)) {
                let lex = xae_mac_bind_ps(nth(2, f), xae_mres_ctx(own, cmap));
                let (e1, m1, t1) = xae_mac_exp_expr(nth(3, f), mmap, lex, 0, mid, tot, menv);
                let (e2, m2, t2) = xae_mac_exp_expr(nth(4, f), mmap, lex, 0, m1, t1, menv);
                xae_mac_exp_top_loop(rem, mmap, m2, t2, menv, cons(vec![head(f), head(tail(f)), nth(2, f), e1, e2], acc), own, cmap)
            } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                pairp(tail(tail(tail(f))))) {
                let ps = nth(2, f);
                let lex = xae_mac_bind_ps(ps, xae_mres_ctx(xae_mres_def_mod(own, head(tail(f))), cmap));
                let after = tail(tail(tail(f)));
                let has_ret = (
                    pairp(after) &&
                    (
                        symbolp(head(after)) &&
                        (
                            (string_downcase(head(after).to_string()) == "->") &&
                            (pairp(tail(after)) && pairp(tail(tail(after))))
                        )
                    )
                );
                let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
                let has_cap = if pairp(after1) {
                    (if pairp(tail(after1)) { xae_mac_cap_spec_p(head(after1)) } else { None })
                } else {
                    None
                };
                let body = (if al_truthy(&(has_cap)) { tail(after1) } else { after1 });
                let (nps, m0, t0) = xae_mac_exp_params(ps, mmap, lex, mid, tot, menv, None);
                let (nret, m1, t1) = if (al_truthy(&(has_ret)) && al_truthy(&(xae_mac_ret_refinement_p(head(tail(after)))))) {
    {
        let (rp, mr, tr) = xae_mac_exp_expr(head(tail(head(tail(after)))), mmap, map_put(lex, "result", true), 0, m0, t0, menv);
        (vec![head(head(tail(after))), rp], mr, tr)
    }
} else {
    ((if al_truthy(&(has_ret)) { head(tail(after)) } else { None }), m0, t0)
};
                let (nb, m2, t2) = xae_mac_exp_list(body, mmap, lex, m1, t1, menv, None);
                let wcap = (if al_truthy(&(has_cap)) { cons(head(after1), nb) } else { nb });
                let wret = (if al_truthy(&(has_ret)) { cons(head(after), cons(nret, wcap)) } else { wcap });
                let nf = cons(head(f), cons(head(tail(f)), cons(nps, wret)));
                xae_mac_exp_top_loop(rem, mmap, m2, t2, menv, cons(nf, acc), own, cmap)
            } else {
                let (ef, m1, t1) = xae_mac_exp_expr(f, mmap, xae_mres_ctx(own, cmap), 0, mid, tot, menv);
                xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, cons(ef, acc), own, cmap)
            }
        } else {
            xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)
        }
    }
}

/// Checks whether a def/defun carries a capability annotation so impure helpers are excluded from the macro env.
pub fn xae_mac_def_has_cap_p(f: Val) -> Val {
    let after = tail(tail(tail(f)));
    let has_ret = (
        pairp(after) &&
        (
            symbolp(head(after)) &&
            (
                (string_downcase(head(after).to_string()) == "->") &&
                (pairp(tail(after)) && pairp(tail(tail(after))))
            )
        )
    );
    let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
    if pairp(after1) {
        (if pairp(tail(after1)) { xae_mac_cap_spec_p(head(after1)) } else { None })
    } else {
        None
    }
}

/// Single pass marking helper functions as blocked if they reference any currently blocked macro or helper.
pub fn xae_mac_blocked_pass(forms: Val, blocked: Val, changed: Val) -> Val {
    if forms.is_none() {
        cons(blocked, changed)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && (!xae_def_hdr_name(head(tail(f))).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                pairp(tail(tail(f))) &&
                pairp(tail(tail(tail(f))))) {
                let nm = string_downcase(xae_def_hdr_name(head(tail(f))).to_string());
                let hlex = xae_mac_bind_ps(nth(2, f), HashMap::new());
                if ((!blocked.contains_key(nm)) &&
                    al_truthy(&(xae_mac_uses_code(xae_mac_push_lex(tail(tail(tail(f))), hlex, None), blocked)))) {
                    xae_mac_blocked_pass(tail(forms), map_put(blocked, nm, true), true)
                } else {
                    xae_mac_blocked_pass(tail(forms), blocked, changed)
                }
            } else {
                xae_mac_blocked_pass(tail(forms), blocked, changed)
            }
        } else {
            xae_mac_blocked_pass(tail(forms), blocked, changed)
        }
    }
}

/// Computes the transitive closure of definitions depending on active macros so wave expansion orders dependencies.
pub fn xae_mac_blocked_closure(forms: Val, blocked: Val) -> Val {
    let r = xae_mac_blocked_pass(forms, blocked, None);
    if al_truthy(&(tail(r))) {
        xae_mac_blocked_closure(forms, head(r))
    } else {
        head(r)
    }
}

/// Evaluates a pure helper or type form into the sandboxed macro env, skipping forms that depend on unexpanded macro types.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_try_eval(f: Val, menv: Val) -> Val {
    let res = catch_return(|| {
        let (_v, ng) = xae_eval(f, menv);
        cons(xae_ok_sentinel, ng)
    });
    if (pairp(res) && al_eq(head(res), xae_ok_sentinel)) {
        tail(res)
    } else {
        menv
    }
}

/// Registers unblocked defmacros (consuming `mac:` authcounts and rejecting forged `/` macros) and evaluates pure helpers into the macro env.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_prep_wave(forms: Val, blocked: Val, menv: Val, mmap: Val, privmap: Val, hasauth: Val, authcounts: Val) -> Val {
    if forms.is_none() {
        (menv, mmap, authcounts)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "defmacro") {
                let mname = string_downcase(head(tail(f)).to_string());
                let raw_body = tail(tail(tail(f)));
                let body0 = (if tail(raw_body).is_none() { head(raw_body) } else { cons(sym("progn"), raw_body) });
                let mlex = xae_mac_bind_ps(nth(2, f), HashMap::new());
                if al_truthy(&(xae_mac_uses_code(vec![cons(body0, mlex)], blocked))) {
                    xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
                } else {
                    let _nx = xae_mac_chk_no_xam(vec![f]);
                    let ps = xae_mac_parse_params(nth(2, f), HashMap::new(), None, mname);
                    let body1 = xae_mac_rw_gs(body0, None, 0);
                    let own0 = xae_mod_priv_of_fn(mname);
                    let mkey = (if ((!own0.is_none()) && al_truthy(&(hasauth))) { concat("mac:", mname) } else { "" });
                    let has_mkey = ((mkey.len() > 0) && authcounts.contains_key(mkey));
                    let mcnt = (if al_truthy(&(has_mkey)) { authcounts.get(mkey) } else { 0 });
                    let _redef = if (al_truthy(&(has_mkey)) && (mcnt <= 0)) {
                        xae_raise(concat("Module error: identifier cannot contain '/': ", head(tail(f)).to_string()))
                    } else {
                        true
                    };
                    let mac_own = (if (al_truthy(&(has_mkey)) && (mcnt > 0)) { own0 } else { None });
                    let ac2 = (if mac_own.is_none() { authcounts } else { map_put(authcounts, mkey, al_wrap((mcnt - 1))) });
                    xae_mac_prep_wave(tail(forms), blocked, menv, map_put(mmap, mname, vec![mname, head(ps), tail(ps), body1, xae_mac_mg_ids(vec![body0], None), privmap, mac_own]), privmap, hasauth, ac2)
                }
            } else if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
                let fnm = (if pairp(tail(f)) { xae_def_hdr_name(head(tail(f))) } else { None });
                let nm = (if (!fnm.is_none()) { string_downcase(fnm.to_string()) } else { "" });
                if (al_truthy(&(xae_mac_xam_pfx_p(nm))) ||
                    al_truthy(&(xae_mac_def_has_cap_p(f))) ||
                    (pairp(tail(tail(f))) &&
                        pairp(tail(tail(tail(f)))) &&
                        al_truthy(&(xae_mac_uses_code(xae_mac_push_lex(tail(tail(tail(f))), xae_mac_bind_ps(nth(2, f), HashMap::new()), None), blocked))))) {
                    xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
                } else {
                    xae_mac_prep_wave(tail(forms), blocked, xae_mac_try_eval(f, menv), mmap, privmap, hasauth, authcounts)
                }
            } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
                if al_truthy(&(xae_mac_uses_code(vec![cons(f, HashMap::new())], blocked))) {
                    xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
                } else {
                    xae_mac_prep_wave(tail(forms), blocked, xae_mac_try_eval(f, menv), mmap, privmap, hasauth, authcounts)
                }
            } else {
                xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
            }
        } else {
            xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
        }
    }
}

/// Rejects programs that define the same symbol as both a function and a defmacro.
pub fn xae_mac_chk_fn_clash(forms: Val, mset: Val) -> Val {
    if (!pairp(forms)) {
        true
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && (!xae_def_hdr_name(head(tail(f))).is_none())) {
            let hn = string_downcase(head(f).to_string());
            let nm = string_downcase(xae_def_hdr_name(head(tail(f))).to_string());
            if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                mset.contains_key(nm)) {
                xae_raise(concat("Name defined as both a function and a macro: ", nm))
            } else {
                xae_mac_chk_fn_clash(tail(forms), mset)
            }
        } else {
            xae_mac_chk_fn_clash(tail(forms), mset)
        }
    }
}

/// Iterates multi-wave macro expansion (up to 16 meta-passes), consuming `mac:` authcounts per wave, enforcing
/// per-expansion module privacy, and returning `(values final-forms remaining-authcounts)`.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_mac_run_waves_acc(forms: Val, start_id: Val, pass_num: Val, seen_macs: Val, unqual: Val, privmap: Val, hasauth: Val, authcounts: Val) -> Val {
    let seen2 = xae_trait_macro_names(forms, seen_macs);
    let _tchk = if al_truthy(&(xae_has_trait_p(forms))) {
        {
            if (seen2.len() > 0) {
                xae_trait_chk_macros(forms, seen2);
            } else {
                true;
            }
            if (unqual.len() > 0) {
                xae_trait_chk_unqual_imports(forms, unqual);
            } else {
                true;
            }
            if (unqual.len() > 0) {
                xae_trait_chk_unqual_names(forms, unqual)
            } else {
                true
            }
        }
    } else {
        true
    };
    if (!al_truthy(&(xae_has_defmacro_p(forms)))) {
        (forms, authcounts)
    } else if (pass_num >= 16) {
        xae_raise("Macro expansion meta-pass limit exceeded (max 16)")
    } else {
        let all_mset = xae_mac_collect_set(forms, HashMap::new());
        let _clash = xae_mac_chk_fn_clash(forms, all_mset);
        let blocked = xae_mac_blocked_closure(forms, all_mset);
        let menv0 = xae_make_pure_env();
        let menv1 = xae_genv_with_structs(menv0, xae_prescan_type_decls_soft(forms, xae_genv_structs(menv0)));
        let (menv, mmap, ac2) = xae_mac_prep_wave(forms, blocked, menv1, HashMap::new(), privmap, hasauth, authcounts);
        if (mmap.len() == 0) {
            xae_raise("Macro dependency cycle: no defmacro can expand without another active defmacro")
        } else {
            let (nforms, nid, _tot) = xae_mac_exp_top_loop(forms, mmap, start_id, cons(0, xae_mac_mg_collect(vec![forms], HashMap::new())), menv, None, None, xae_mres_cands(forms));
            xae_mac_run_waves_acc(nforms, nid, al_wrap((pass_num + 1)), seen2, unqual, privmap, hasauth, ac2)
        }
    }
}

/// Rejects a top-level `(export ...)` of a private module symbol (impl helpers and specializations included, through
/// `xae-mod-priv-hit`) with the compiler's `xa-mod-chk-export-priv` diagnostic.
pub fn xae_mod_chk_export_priv(syms: Val, privmap: XaeStrMap) -> bool {
    if (!pairp(syms)) {
        true
    } else if (symbolp(head(syms)) &&
        (!head(syms).is_none()) &&
        (!((xae_mod_priv_hit(string_downcase(head(syms).to_string()), privmap)).is_none()))) {
        xae_raise(concat("Module error: cannot export private module symbol ", head(syms).to_string()))
    } else {
        xae_mod_chk_export_priv(tail(syms), privmap)
    }
}

/// Normalize f64 literals in code position -> (quote <f64>) before macro expansion
/// (matching the compiler's xa-norm-vec-lits AST view while keeping vecp as vecp).
/// Iteratively scans an AST to check whether any f64 literal is present before running normalization.
pub fn xae_nfl_has_f64(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        if pairp(x) {
            xae_nfl_has_f64(cons(head(x), cons(tail(x), tail(stk))))
        } else if vecp(x) {
            xae_nfl_has_f64(xae_push_vec_work(x, al_wrap((x.len() - 1)), tail(stk)))
        } else if f64p(x) {
            true
        } else {
            xae_nfl_has_f64(tail(stk))
        }
    }
}

/// Pushes vector elements in index order paired with their normalization mode onto the iterative f64-literal stack.
pub fn xae_nfl_push_vec_elems(v: Val, i: Val, mode: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xae_nfl_push_vec_elems(v, al_wrap((i - 1)), mode, cons(cons(mode, al_at(v, i)), acc))
    }
}

/// Collects pair-chain elements in reverse order for iterative f64-literal AST traversal.
pub fn xae_nfl_rev_kids(x: Val, acc: Val) -> Val {
    if pairp(x) {
        xae_nfl_rev_kids(tail(x), cons(head(x), acc))
    } else {
        acc
    }
}

/// Pushes reversed list children onto the f64-literal normalization stack with distinct modes for positions 0, 1, and >=2.
pub fn xae_nfl_pk3(rev: Val, i: Val, ma: Val, mb: Val, mc: Val, stk: Val) -> Val {
    if rev.is_none() {
        stk
    } else {
        let m = (if (i == 0) { ma } else { (if (i == 1) { mb } else { mc }) });
        xae_nfl_pk3(tail(rev), al_wrap((i - 1)), ma, mb, mc, cons(cons(m, head(rev)), stk))
    }
}

/// Counts cons cells along the spine of a possibly improper list for iterative f64-literal reconstruction.
pub fn xae_nfl_list_len(x: Val, n: Val) -> Val {
    if pairp(x) {
        xae_nfl_list_len(tail(x), al_wrap((n + 1)))
    } else {
        n
    }
}

/// Returns the terminating tail (nil or dotted cdr) of a pair chain for f64-literal reconstruction.
pub fn xae_nfl_list_tail(x: Val) -> Val {
    if pairp(x) {
        xae_nfl_list_tail(tail(x))
    } else {
        x
    }
}

/// Pops n reconstructed child values from a value stack onto a target tail (list or dotted atom).
pub fn xae_nfl_pop_n(n: i64, vals: Vec<Val>, acc: Val) -> (Val, Val) {
    if (n == 0) {
        cons(acc, vals)
    } else {
        xae_nfl_pop_n(al_wrap((n - 1)), tail(vals), cons(head(vals), acc))
    }
}

/// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
pub fn xae_nfl_same_p(a: Val, b: Val) -> Val {
    if al_eq(a, b) {
        true
    } else if (pairp(a) && pairp(b) && al_eq(head(a), head(b))) {
        xae_nfl_same_p(tail(a), tail(b))
    } else {
        None
    }
}

/// True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq`.
pub fn xae_nfl_vec_same_p(xs: Val, v: Val, i: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        if al_eq(head(xs), al_at(v, i)) {
            xae_nfl_vec_same_p(tail(xs), v, al_wrap((i + 1)))
        } else {
            None
        }
    }
}

/// Wraps an f64 literal as (quote x) in code position, leaves it bare in quoted data and quasiquote templates, and rejects it as a case key.
pub fn xae_nfl_f64_atom(kind: Val, x: Val) -> Val {
    if ((kind == 4) || (kind >= 10)) {
        x
    } else if (kind == 6) {
        xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)")
    } else {
        vec![sym("quote"), x]
    }
}

/// Keeps case-key rejection mode and quasiquote nesting mode inside vectors while treating other vector contents as quoted data.
pub fn xae_nfl_vec_mode(kind: Val) -> Val {
    if (kind == 6) {
        kind
    } else if (kind >= 10) {
        kind
    } else {
        4
    }
}

/// Selects child traversal modes (code, quoted data, quasiquote template, case clause, case key) based on parent mode and head symbol.
pub fn xae_nfl_modes(kind: Val, hn: Val) -> Val {
    if (kind == 4) {
        vec![4, 4, 4]
    } else if (kind == 6) {
        vec![6, 6, 6]
    } else if (kind == 5) {
        vec![6, 1, 1]
    } else if (hn == "quote") {
        vec![1, 4, 4]
    } else if (hn == "quasiquote") {
        vec![1, 10, 10]
    } else if (hn == "case") {
        vec![1, 1, 5]
    } else if (hn == "__xa_vec_lit") {
        vec![4, 4, 4]
    } else {
        vec![1, 1, 1]
    }
}

/// Schedules child normalization for a pair inside a quasiquote template (kind >= 10), keeping __xa_vec_lit
/// elements at kind, stepping depth on 1-arg unquote/unquote-splicing/quasiquote, and walking ordinary pairs cons-by-cons.
pub fn xae_nfl_visit_qq_pair(kind: Val, x: Val, stk: Val, vals: Val) -> Val {
    let hd = head(x);
    let tl = tail(x);
    let hn = (if symbolp(hd) { string_downcase(hd.to_string()) } else { "" });
    if (hn == "__xa_vec_lit") {
        let n = xae_nfl_list_len(x, 0);
        let dtl = xae_nfl_list_tail(x);
        let stk1 = if (!dtl.is_none()) {
            cons(cons(kind, dtl), cons(cons(7, cons(n, x)), stk))
        } else {
            cons(cons(2, vec![n, None, x]), stk)
        };
        xae_nfl_loop(xae_nfl_pk3(xae_nfl_rev_kids(x, None), al_wrap((n - 1)), kind, kind, kind, stk1), vals)
    } else if (((hn == "unquote") || (hn == "unquote-splicing")) && pairp(tl) && tail(tl).is_none()) {
        let nk = (if (kind == 10) { 1 } else { al_wrap((kind - 1)) });
        xae_nfl_loop(cons(cons(1, hd), cons(cons(nk, head(tl)), cons(cons(2, vec![2, None, x]), stk))), vals)
    } else if ((hn == "quasiquote") && pairp(tl) && tail(tl).is_none()) {
        xae_nfl_loop(cons(cons(1, hd), cons(cons(al_wrap((kind + 1)), head(tl)), cons(cons(2, vec![2, None, x]), stk))), vals)
    } else {
        xae_nfl_loop(cons(cons(kind, hd), cons(cons(kind, tl), cons(cons(8, x), stk))), vals)
    }
}

/// Expands a pair node into child work items and a reconstruction frame on the iterative f64-literal normalizer stack.
pub fn xae_nfl_visit_pair(kind: Val, x: Val, stk: Val, vals: Val) -> Val {
    if (kind >= 10) {
        xae_nfl_visit_qq_pair(kind, x, stk, vals)
    } else {
        let n = xae_nfl_list_len(x, 0);
        let tl = xae_nfl_list_tail(x);
        let hn = (if symbolp(head(x)) { string_downcase(head(x).to_string()) } else { "" });
        let md = xae_nfl_modes(kind, hn);
        let stk1 = if ((!tl.is_none()) && ((kind == 4) || ((kind == 6) && f64p(tl)))) {
            cons(cons(nth(2, md), tl), cons(cons(7, cons(n, x)), stk))
        } else {
            cons(cons(2, vec![n, tl, x]), stk)
        };
        xae_nfl_loop(xae_nfl_pk3(xae_nfl_rev_kids(x, None), al_wrap((n - 1)), head(md), nth(1, md), nth(2, md), stk1), vals)
    }
}

/// Dispatches a single node (pair, vector, f64, or other atom) during iterative f64-literal normalization.
pub fn xae_nfl_visit(kind: Val, x: Val, stk: Val, vals: Val) -> Val {
    if pairp(x) {
        xae_nfl_visit_pair(kind, x, stk, vals)
    } else if vecp(x) {
        let n = x.len();
        xae_nfl_loop(xae_nfl_push_vec_elems(x, al_wrap((n - 1)), xae_nfl_vec_mode(kind), cons(cons(3, cons(n, x)), stk)), vals)
    } else if f64p(x) {
        xae_nfl_loop(stk, cons(xae_nfl_f64_atom(kind, x), vals))
    } else {
        xae_nfl_loop(stk, cons(x, vals))
    }
}

/// Iterative stack machine normalizing code-position f64 literals to (quote <f64>) and rejecting float case keys,
/// reusing unchanged pairs and vectors by identity (`eq`) so shared datums never split.
pub fn xae_nfl_loop(stk: Val, vals: Val) -> Val {
    if stk.is_none() {
        head(vals)
    } else {
        let fr = head(stk);
        let kind = head(fr);
        let x = tail(fr);
        if (kind == 2) {
            let pr = xae_nfl_pop_n(head(x), vals, nth(1, x));
            xae_nfl_loop(tail(stk), cons(
                (if al_truthy(&(xae_nfl_same_p(head(pr), nth(2, x)))) { nth(2, x) } else { head(pr) }),
                tail(pr)
            ))
        } else if (kind == 3) {
            let pr = xae_nfl_pop_n(head(x), vals, None);
            xae_nfl_loop(tail(stk), cons(
                if al_truthy(&(xae_nfl_vec_same_p(head(pr), tail(x), 0))) {
                    tail(x)
                } else {
                    apply(vec, head(pr))
                },
                tail(pr)
            ))
        } else if (kind == 7) {
            let pr = xae_nfl_pop_n(head(x), tail(vals), head(vals));
            xae_nfl_loop(tail(stk), cons((if al_truthy(&(xae_nfl_same_p(head(pr), tail(x)))) { tail(x) } else { head(pr) }), tail(pr)))
        } else if (kind == 8) {
            let a = head(tail(vals));
            let d = head(vals);
            xae_nfl_loop(tail(stk), cons((if (al_eq(a, head(x)) && al_eq(d, tail(x))) { x } else { cons(a, d) }), tail(tail(vals))))
        } else {
            xae_nfl_visit(kind, x, tail(stk), vals)
        }
    }
}

/// Fast-path entry normalizing code-position f64 literals only when the program actually contains an f64 value.
pub fn xae_norm_f64_lits(forms: Val) -> Val {
    if al_truthy(&(xae_nfl_has_f64(vec![forms]))) {
        xae_nfl_loop(vec![cons(1, forms)], None)
    } else {
        forms
    }
}

/// macro-time helper copies only serve the macro expansion: drop them from the expanded program
pub fn xae_mh_copy_form_p(f: Val) -> Val {
    let fnm = if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
        xae_def_hdr_name(head(tail(f)))
    } else {
        None
    };
    if (!fnm.is_none()) {
        if al_truthy(&({
                let hn = string_downcase(head(f).to_string());
                ((hn == "def") || ((hn == "defun") || ((hn == "def-") || (hn == "defun-local"))))
            })) {
            (string_find(string_downcase(fnm.to_string()), "/__xa_mh_", 0) >= 0)
        } else {
            None
        }
    } else {
        None
    }
}

/// Strips temporary /__xa_mh_* macro-time helper copies out of the form list after macro expansion completes.
pub fn xae_mh_strip_loop(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else if al_truthy(&(xae_mh_copy_form_p(head(forms)))) {
        xae_mh_strip_loop(tail(forms), acc)
    } else {
        xae_mh_strip_loop(tail(forms), cons(head(forms), acc))
    }
}

