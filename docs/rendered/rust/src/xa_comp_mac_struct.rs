// [Alien pure view (rust) | 101 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Scans a string slice for any ASCII uppercase byte (`A`–`Z`) so frontend and macro scanners can skip
/// `string-downcase` on already-lowercase identifiers.
pub fn xa_str_has_upper_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if ((c >= 65) && (c <= 90)) {
            true
        } else {
            xa_str_has_upper_p(s, al_wrap((i + 1)), n)
        }
    }
}

/// Records any `__xm_`, `__pl_`, or `__th_` symbol (case-insensitively) into the used-name AVL set so
/// macro gensyms never collide with user identifiers.
pub fn xa_mac_used_sym(item: Val, names: Val) -> Val {
    let raw = item.to_string();
    let n = raw.len();
    if ((n >= 5) && (al_at(raw, 0) == 95) && (al_at(raw, 1) == 95) && (al_at(raw, 4) == 95)) {
        let name = string_downcase(raw);
        let pfx = (&name[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((pfx == "__xm_") || (pfx == "__pl_") || (pfx == "__th_")) {
            xa_avl_put(name, true, names)
        } else {
            names
        }
    } else {
        names
    }
}

/// Inner list-walking step of `xa-mac-used-names` that checks the 5-char `__*_` prefix inline before calling `xa-mac-used-sym`.
pub fn xa_mac_used_list(xs: Val, rest: Val, names: Val) -> Val {
    if pairp(xs) {
        let hd = head(xs);
        let tl = tail(xs);
        if symbolp(hd) {
            let raw = hd.to_string();
            if ((raw.len() >= 5) && (al_at(raw, 0) == 95) && (al_at(raw, 1) == 95) && (al_at(raw, 4) == 95)) {
                xa_mac_used_list(tl, rest, xa_mac_used_sym(hd, names))
            } else {
                xa_mac_used_list(tl, rest, names)
            }
        } else if pairp(hd) {
            xa_mac_used_list(tl, cons(hd, rest), names)
        } else {
            xa_mac_used_list(tl, rest, names)
        }
    } else if symbolp(xs) {
        let raw = xs.to_string();
        if ((raw.len() >= 5) && (al_at(raw, 0) == 95) && (al_at(raw, 1) == 95) && (al_at(raw, 4) == 95)) {
            xa_mac_used_names(rest, xa_mac_used_sym(xs, names))
        } else {
            xa_mac_used_names(rest, names)
        }
    } else {
        xa_mac_used_names(rest, names)
    }
}

/// Explicit-stack scan recording existing `__xm_`/`__pl_`/`__th_` user symbols so macro gensyms never collide.
pub fn xa_mac_used_names(stk: Val, names: Val) -> Val {
    if stk.is_none() {
        names
    } else {
        let item = head(stk);
        let rest = tail(stk);
        if pairp(item) {
            xa_mac_used_list(item, rest, names)
        } else if symbolp(item) {
            let raw = item.to_string();
            if ((raw.len() >= 5) && (al_at(raw, 0) == 95) && (al_at(raw, 1) == 95) && (al_at(raw, 4) == 95)) {
                xa_mac_used_names(rest, xa_mac_used_sym(item, names))
            } else {
                xa_mac_used_names(rest, names)
            }
        } else {
            xa_mac_used_names(rest, names)
        }
    }
}

/// Generates a hygienic macro symbol with the requested prefix, realizing a lazy used-name set on first gensym.
pub fn xa_mac_gensym_pfx(pfx: Val, gid: Val) -> Val {
    let u0 = tail(gid);
    let used = if (pairp(u0) && al_eq(head(u0), sym("lazy"))) {
        xa_mac_used_names(tail(u0), None)
    } else {
        u0
    };
    let name = concat(pfx, head(gid).to_string());
    let next = cons((head(gid) + 1), used);
    if al_truthy(&(xa_avl_get(name, used))) {
        xa_mac_gensym_pfx(pfx, next)
    } else {
        cons(string_to_symbol(name), next)
    }
}

/// Generates a fresh `__xm_<n>` hygienic macro temporary symbol.
pub fn xa_mac_gensym(gid: Val) -> Val {
    xa_mac_gensym_pfx("__xm_", gid)
}

/// Checks whether a `let`/`let*` binding list contains any typed `((x T) init)` binder needing desugaring.
pub fn xa_mac_bnds_typed_p(bnds: Val) -> Val {
    if pairp(bnds).is_none() {
        None
    } else if (pairp(head(bnds)) && pairp(head(head(bnds)))) {
        true
    } else {
        xa_mac_bnds_typed_p(tail(bnds))
    }
}

/// Extracts the variable symbol from a plain `(x init)` or typed `((x T) init)` binding entry.
pub fn xa_mac_bnd_var(b: Val) -> Val {
    let v = head(b);
    if pairp(v) {
        head(v)
    } else {
        v
    }
}

/// Tests even list length to recognize `(map k1 v1 ...)` map-literal sugar.
pub fn xa_mac_even_len_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else if pairp(tail(xs)).is_none() {
        None
    } else {
        xa_mac_even_len_p(tail(tail(xs)))
    }
}

/// Desugars alternating key/value pairs from `(map ...)` into shadow-proof nested `(__xa_b_map-put ...)` calls.
pub fn xa_mac_build_map_put(kvs: Val, acc: Val) -> Val {
    if (kvs.is_none() || tail(kvs).is_none()) {
        acc
    } else {
        xa_mac_build_map_put(tail(tail(kvs)), vec![sym("__xa_b_map-put"), acc, head(kvs), head(tail(kvs))])
    }
}

/// Case-normalized fallback for `xa-mac-has-match-loop` that detects macro-expandable forms on mixed-case
/// or `_`-prefixed heads and resumes the worklist scan.
pub fn xa_mac_has_match_str(hn: Val, args: Val, rem: Val) -> Val {
    if ((hn == "match") ||
        (hn == "bind") ||
        (hn == "recv-match") ||
        (hn == "par-let") ||
        (hn == "future") ||
        (hn == "->>") ||
        (hn == "quasiquote") ||
        (hn == "unquote") ||
        (hn == "unquote-splicing")) {
        true
    } else if ((hn == "quote") || (hn == "__xa_vec_lit")) {
        xa_mac_has_match_loop(rem)
    } else if ((hn == "map") && al_truthy(&(xa_mac_even_len_p(args)))) {
        true
    } else if ((hn == "let") || (hn == "let*")) {
        if pairp(args).is_none() {
            xa_mac_has_match_loop(rem)
        } else if al_truthy(&(xa_mac_bnds_typed_p(head(args)))) {
            true
        } else {
            xa_mac_has_match_loop(xa_ffi_push_any(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
        }
    } else if (hn == "mv-let") {
        if pairp(args).is_none() {
            xa_mac_has_match_loop(rem)
        } else {
            xa_mac_has_match_loop(xa_ffi_push_any(tail(args), rem))
        }
    } else if (hn == "lambda") {
        if pairp(args).is_none() {
            xa_mac_has_match_loop(rem)
        } else {
            xa_mac_has_match_loop(xa_ffi_push_any(nth(4, xa_parse_lambda_hdr(args)), rem))
        }
    } else if (hn == "case") {
        if pairp(args).is_none() {
            xa_mac_has_match_loop(rem)
        } else {
            xa_mac_has_match_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)))
        }
    } else if (hn == "cond") {
        xa_mac_has_match_loop(xa_leaf_cond_push(args, rem))
    } else if (hn == "__xa_setq") {
        if (pairp(args) && pairp(tail(args))) {
            xa_mac_has_match_loop(cons(nth(1, args), rem))
        } else {
            xa_mac_has_match_loop(rem)
        }
    } else {
        xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
    }
}

/// Fast-path scan detecting whether an AST contains sugar forms (`match`, `bind`, `->>`, quasiquote, typed `let`, etc.).
pub fn xa_mac_has_match_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if pairp(expr).is_none() {
            xa_mac_has_match_loop(rem)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_mac_has_match_loop(xa_ffi_push_any(expr, rem))
            } else if al_truthy(&(xa_str_in(hd.to_string(), "if-some", "when-some", "if-match", "when-match"))) {
                true
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("match") || __xar_case_k == sym("bind") || __xar_case_k == sym("recv-match") || __xar_case_k == sym("par-let") || __xar_case_k == sym("future") || __xar_case_k == sym("->>") || __xar_case_k == sym("quasiquote") || __xar_case_k == sym("unquote") || __xar_case_k == sym("unquote-splicing") {
                    true
                } else if __xar_case_k == sym("quote") {
                    xa_mac_has_match_loop(rem)
                } else if __xar_case_k == sym("map") {
                    if al_truthy(&(xa_mac_even_len_p(args))) {
                        true
                    } else {
                        xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
                    }
                } else if __xar_case_k == sym("let") || __xar_case_k == sym("let*") {
                    if pairp(args).is_none() {
                        xa_mac_has_match_loop(rem)
                    } else if al_truthy(&(xa_mac_bnds_typed_p(head(args)))) {
                        true
                    } else {
                        xa_mac_has_match_loop(xa_ffi_push_any(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
                    }
                } else if __xar_case_k == sym("mv-let") {
                    if pairp(args).is_none() {
                        xa_mac_has_match_loop(rem)
                    } else {
                        xa_mac_has_match_loop(xa_ffi_push_any(tail(args), rem))
                    }
                } else if __xar_case_k == sym("lambda") {
                    if pairp(args).is_none() {
                        xa_mac_has_match_loop(rem)
                    } else {
                        xa_mac_has_match_loop(xa_ffi_push_any(nth(4, xa_parse_lambda_hdr(args)), rem))
                    }
                } else if __xar_case_k == sym("case") {
                    if pairp(args).is_none() {
                        xa_mac_has_match_loop(rem)
                    } else {
                        xa_mac_has_match_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)))
                    }
                } else if __xar_case_k == sym("cond") {
                    xa_mac_has_match_loop(xa_leaf_cond_push(args, rem))
                } else {
                    let raw = hd.to_string();
                    let n = raw.len();
                    if ((n < 3) || (n > 16)) {
                        xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
                    } else {
                        match al_at(raw, 0) {
                            95 | 66 | 67 | 70 | 76 | 77 | 80 | 81 | 82 | 85 => {
                                xa_mac_has_match_str(string_downcase(raw), args, rem)
                            }
                            98 | 99 | 102 | 108 | 109 | 112 | 113 | 114 | 117 => {
                                if al_truthy(&(xa_str_has_upper_p(raw, 1, n))) {
                                    xa_mac_has_match_str(string_downcase(raw), args, rem)
                                } else {
                                    xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
                                }
                            }
                            _ => {
                                xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Checks whether a `defun` signature tail begins with `-> <ret-type>` followed by body forms.
pub fn xa_defun_has_ret_p(rest: Val) -> Val {
    (
        pairp(rest) &&
        (
            symbolp(head(rest)) &&
            ((head(rest).to_string() == "->") && (pairp(tail(rest)) && pairp(tail(tail(rest)))))
        )
    )
}

/// Parses a `lambda` argument tail `(params [-> RetType] body...)` into `(rawps pnames hasret rawret body)`.
pub fn xa_parse_lambda_hdr(args: Val) -> Val {
    if pairp(args).is_none() {
        vec![None, None, None, None, None]
    } else {
        let rawps = head(args);
        let pnames = xa_pure_param_names(rawps, None);
        let rest = tail(args);
        let hasret = xa_defun_has_ret_p(rest);
        let rawret = (if al_truthy(&(hasret)) { nth(1, rest) } else { None });
        let body = (if al_truthy(&(hasret)) { tail(tail(rest)) } else { rest });
        vec![rawps, pnames, hasret, rawret, body]
    }
}

/// Tests whether a datum is a `!`-prefixed annotation symbol (capability or uniqueness).
pub fn xa_sym_bang_p(x: Val) -> Val {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Separates an optional `!cap` or `(!c1 !c2)` capability annotation from a `defun` body.
pub fn xa_defun_split_cap(rest: Val) -> Val {
    if (pairp(rest) && pairp(tail(rest))) {
        let c0 = head(rest);
        if al_truthy(&(xa_sym_bang_p(c0))) {
            vec![true, c0, tail(rest)]
        } else if (pairp(c0) && al_truthy(&(xa_sym_bang_p(head(c0))))) {
            vec![true, c0, tail(rest)]
        } else {
            vec![None, None, rest]
        }
    } else {
        vec![None, None, rest]
    }
}

/// Parses a `defun` tail after its parameter list into `(has-ret raw-ret has-cap raw-cap body)`.
pub fn xa_split_defun_sig(rest: Val) -> Val {
    let hasret = xa_defun_has_ret_p(rest);
    let rawret = (if al_truthy(&(hasret)) { nth(1, rest) } else { None });
    let afterret = (if al_truthy(&(hasret)) { tail(tail(rest)) } else { rest });
    let cr = xa_defun_split_cap(afterret);
    vec![hasret, rawret, head(cr), nth(1, cr), nth(2, cr)]
}

/// Names a refinement predicate head (`(= result 1)`, `(and ...)`): the vocabulary that tells a refinement
/// apart from a nested type argument in a 2-element return spec.
pub fn xa_ret_pred_head_sym_p(hd: Val) -> Val {
    if symbolp(hd) {
        if (!hd.is_none()) {
            xa_str_in(
                string_downcase(hd.to_string()),
                "=",
                "<",
                ">",
                "<=",
                ">=",
                "fx=",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "f64=",
                "f64<",
                "f64>",
                "and",
                "or",
                "not",
                "eq",
                "equal",
                "null",
                "pairp",
                "vecp",
                "pvecp",
                "mapp",
                "numberp",
                "stringp",
                "symbolp",
                "futurep"
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether `hd` names a declared parameterized user type (a generic struct, ADT, or type alias) in the
/// caller's declaration context `ctx`: `(tbl stbl isstypes)` for the scanner's type table, `(env env)` for
/// module and template rewriting, `(ta sdmap tamap)` for the alias pass, or `nil` (no user types known).
/// The reader folds symbol case, so only the declarations can tell `(Box i64)` from a predicate call.
pub fn xa_ret_user_type_head_p(hd: Val, ctx: Val) -> Val {
    if (ctx.is_none() || hd.is_none() || symbolp(hd).is_none()) {
        None
    } else {
        let nm = string_downcase(hd.to_string());
        let k = head(ctx);
        if al_eq(k, sym("tbl")) {
            let td = xa_lookup_tdecl_info(nm, nth(1, ctx), nth(2, ctx));
            ((!td.is_none()) && (numberp(nth(1, td)) && (nth(1, td) > 0)))
        } else if al_eq(k, sym("env")) {
            let ar = xa_mod_type_arity(hd, nth(1, ctx));
            (numberp(ar) && (ar > 0))
        } else if al_eq(k, sym("ta")) {
            let sh = xa_avl_get(nm, nth(1, ctx));
            let ah = xa_avl_get(nm, nth(2, ctx));
            (
                ((!sh.is_none()) && (numberp(tail(sh)) && (tail(sh) > 0))) ||
                ((!ah.is_none()) && (pairp(tail(ah)) && (numberp(nth(0, tail(ah))) && (nth(0, tail(ah)) > 0))))
            )
        } else {
            None
        }
    }
}

/// Recognizes the shape of a closed union form `(or T1 T2 ...)`: a proper list with at least two arguments.
pub fn xa_ret_or_union_shape_p(p0: Val) -> Val {
    if pairp(p0) {
        if symbolp(head(p0)) {
            if (!head(p0).is_none()) {
                if (string_downcase(head(p0).to_string()) == "or") {
                    (if al_truthy(&(xa_asm_proper_list_p(p0))) { (xa_list_len(tail(p0)) >= 2) } else { None })
                } else {
                    None
                }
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

/// Explicit-stack check that every pending `(or ...)` argument reads as a type rather than as a predicate call: a bare
/// symbol (`i64`), a quoted symbol literal (`'get`), the nullable `nil` member, a builtin container application, an
/// application of a user type declared in `ctx` (see `xa-ret-user-type-head-p`), or a nested closed union, whose own
/// arguments are pushed in turn.
pub fn xa_ret_or_type_args_loop(stk: Val, ctx: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let a = head(stk);
        let rem = tail(stk);
        if (a.is_none() || symbolp(a)) {
            xa_ret_or_type_args_loop(rem, ctx)
        } else if pairp(a).is_none() {
            None
        } else if symbolp(head(a)).is_none() {
            None
        } else if al_truthy(&(xa_ret_or_union_shape_p(a))) {
            xa_ret_or_type_args_loop(xa_ffi_push_any(tail(a), rem), ctx)
        } else if al_truthy(&(xa_sym_type_quote_p(a))) {
            xa_ret_or_type_args_loop(rem, ctx)
        } else if al_truthy(&(xa_ret_pred_head_sym_p(head(a)))) {
            None
        } else if (al_truthy(&(xa_ret_user_type_head_p(head(a), ctx))) ||
            al_truthy(&(xa_str_in(
                string_downcase(head(a).to_string()),
                "list",
                "vec",
                "pvec",
                "!vec",
                "map",
                "!map",
                "pair",
                "tuple",
                "fn",
                "?",
                "pid",
                "future",
                "slice",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec",
                "!i64-vec",
                "!f64-vec",
                "!f32-vec",
                "!i32-vec",
                "!u8-vec",
                "record",
                "!record"
            )))) {
            xa_ret_or_type_args_loop(rem, ctx)
        } else {
            None
        }
    }
}

/// Recognizes a closed union TYPE argument `(or T1 T2 ...)` (nested unions and `nil` members included), so the `or`
/// refinement head never swallows the element type of `-> (<container> (or ...))`.
pub fn xa_ret_or_type_union_p(p0: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_ret_or_union_shape_p(p0))) {
        xa_ret_or_type_args_loop(tail(p0), ctx)
    } else {
        None
    }
}

/// Tests whether a 2-element return spec's second item starts with a known refinement predicate head,
/// distinguishing `(list (= x 999))` refinements from nested type arguments like `(list (or i64 str))` and
/// `(list (or (Box i64) str))` (whose user type `ctx` declares; see `xa-ret-user-type-head-p`).
pub fn xa_ret_pred_head_ctx_p(p0: Val, ctx: Val) -> Val {
    if pairp(p0) {
        if al_truthy(&(xa_ret_pred_head_sym_p(head(p0)))) {
            (xa_ret_or_type_union_p(p0, ctx)).is_none()
        } else {
            None
        }
    } else {
        None
    }
}

/// Context-free `xa-ret-pred-head-ctx-p`, for callers that know no user type declarations.
pub fn xa_ret_pred_head_p(p0: Val) -> Val {
    xa_ret_pred_head_ctx_p(p0, None)
}

/// Splits a return refinement `(T (pred result ...))` under optional local `tpset` while leaving generic return types intact.
/// A quoted datum is a singleton type, never a predicate: split, `(Port 'foo)` dropped `Port`'s refinement for an
/// always-true `'foo`, and `(i64 'foo)` compiled while every `lambda` return of that shape was rejected.
pub fn xa_split_ret_refinement_tp(rawret: Val, stbl: Val, isstypes: Val, tpset: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_asm_proper_list_p(rawret))) &&
        pairp(tail(rawret)) &&
        tail(tail(rawret)).is_none()) {
        let t0 = head(rawret);
        let p0 = nth(1, rawret);
        let res_is_tp = ((!tpset.is_none()) && (!((xa_sb_has_p("result", tpset)).is_none())));
        let ment_res = (if res_is_tp.is_none() { xa_ret_mentions_result_p(p0) } else { None });
        if (pairp(p0).is_none() || al_truthy(&(xa_sym_type_quote_p(p0)))) {
            cons(rawret, None)
        } else if symbolp(t0) {
            let ts = string_downcase(t0.to_string());
            if (al_truthy(&(xa_xif_lenvec_ret_p(rawret))) ||
                (ts == "values") ||
                (ts == "fn") ||
                (ts == "struct") ||
                (ts == "?") ||
                (ts == "tuple") ||
                (ts == "record") ||
                (ts == "!record")) {
                cons(rawret, None)
            } else {
                let td = xa_lookup_tdecl_info(ts, stbl, isstypes);
                if ((!td.is_none()) && (nth(1, td) > 0)) {
                    if ((nth(1, td) == 1) &&
                        ment_res.is_none() &&
                        al_truthy(&(xa_is_type_expr_loop(vec![cons(p0, true)], stbl, isstypes, tpset, true, true)))) {
                        cons(rawret, None)
                    } else if al_truthy(&(ment_res)) {
                        cons(t0, p0)
                    } else {
                        cons(rawret, None)
                    }
                } else if ((ts == "list") ||
                    (ts == "vec") ||
                    (ts == "pvec") ||
                    (ts == "!vec") ||
                    (ts == "future") ||
                    (ts == "pid")) {
                    if (al_truthy(&(ment_res)) ||
                        al_truthy(&(xa_ret_pred_head_ctx_p(p0, vec![sym("tbl"), stbl, isstypes])))) {
                        cons(t0, p0)
                    } else {
                        cons(rawret, None)
                    }
                } else {
                    cons(t0, p0)
                }
            }
        } else {
            cons(t0, p0)
        }
    } else {
        cons(rawret, None)
    }
}

/// Splits a return refinement `(T (pred result ...))` while leaving generic return types like `(list T)` intact.
pub fn xa_split_ret_refinement_in(rawret: Val, stbl: Val, isstypes: Val) -> Val {
    xa_split_ret_refinement_tp(rawret, stbl, isstypes, None)
}

/// Whitelist of valid capability annotation names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`,
/// `jit`, `try`, `dyn`, `ffi`).
pub fn xa_cap_name_valid_p(low: Val) -> Val {
    (
        (low == "io") ||
        (
            (low == "fs-ro") ||
            (
                (low == "fs-rw") ||
                (
                    (low == "fs") ||
                    (
                        (low == "net") ||
                        (
                            (low == "exec") ||
                            (
                                (low == "actors") ||
                                ((low == "jit") || ((low == "try") || ((low == "dyn") || (low == "ffi"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Formats a list of capability symbols into `(!c1 !c2)` syntax for diagnostics and metadata.
pub fn xa_fmt_cap_list_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        concat(acc, ")")
    } else {
        let sep = (if (acc.len() == 1) { "" } else { " " });
        xa_fmt_cap_list_loop(tail(xs), concat(acc, concat(sep, head(xs).to_string())))
    }
}

/// Validates one `!cap` or declared `!e` effect variable annotation against `effset`, returning `('cap . low)` or `('evar . low)`.
pub fn xa_parse_one_cap_in(sym_2: Val, effset: Val) -> Val {
    if symbolp(sym_2).is_none() {
        panic!("{}", concat("Unknown capability annotation: ", sym_2.to_string()));
    } else {
        let raw = sym_2.to_string();
        if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
            panic!("{}", concat("Unknown capability annotation: ", raw));
        } else {
            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if (low == "pure") {
                panic!("{}", "Capability error: functions are pure by default; !pure is removed");
            } else if al_truthy(&(xa_cap_name_valid_p(low))) {
                cons(sym("cap"), low)
            } else if ((!effset.is_none()) && al_truthy(&(xa_sb_has_p(low, effset)))) {
                cons(sym("evar"), low)
            } else {
                panic!("{}", concat("Unknown capability annotation: ", raw));
            }
        }
    }
}

/// Validates a list of `!cap`/`!e` capability annotations against `effset`, partitioning them into `(caps evars)`.
pub fn xa_parse_cap_list_in(xs: Val, effset: Val, caps: Val, evs: Val) -> Val {
    if xs.is_none() {
        vec![reverse(caps), reverse(evs)]
    } else if pairp(xs).is_none() {
        panic!("{}", "Unknown capability annotation: invalid capability list");
    } else {
        let pr = xa_parse_one_cap_in(head(xs), effset);
        if al_eq(head(pr), sym("evar")) {
            xa_parse_cap_list_in(tail(xs), effset, caps, cons(tail(pr), evs))
        } else {
            xa_parse_cap_list_in(tail(xs), effset, cons(tail(pr), caps), evs)
        }
    }
}

/// Parses a `defun` capability annotation allowing declared effect variables in `effset`, returning `(list (cons caps rawstr) evars)`.
pub fn xa_parse_fn_cap_spec_in(c0: Val, effset: Val) -> Val {
    if symbolp(c0) {
        let pr = xa_parse_one_cap_in(c0, effset);
        if al_eq(head(pr), sym("evar")) {
            vec![cons(None, c0.to_string()), vec![tail(pr)]]
        } else {
            vec![cons(vec![tail(pr)], c0.to_string()), None]
        }
    } else if pairp(c0) {
        let res = xa_parse_cap_list_in(c0, effset, None, None);
        let caps = nth(0, res);
        let evs = nth(1, res);
        if (caps.is_none() && evs.is_none()) {
            panic!("{}", "Unknown capability annotation: empty capability list");
        } else {
            vec![cons(caps, xa_fmt_cap_list_loop(c0, "(")), evs]
        }
    } else {
        panic!("{}", "Unknown capability annotation: invalid capability spec");
    }
}

/// Peels leading `requires`, `ensures`, and `decreases` contract clauses off a function body.
pub fn xa_split_defun_contracts(body: Val, reqs: Val, enss: Val, decs: Val) -> Val {
    if (pairp(body) && pairp(tail(body))) {
        let form = head(body);
        if (pairp(form) && symbolp(head(form))) {
            let hn = string_downcase(head(form).to_string());
            if (hn == "requires") {
                xa_split_defun_contracts(tail(body), xa_append_fast(reqs, tail(form)), enss, decs)
            } else if (hn == "ensures") {
                xa_split_defun_contracts(tail(body), reqs, xa_append_fast(enss, tail(form)), decs)
            } else if (hn == "decreases") {
                xa_split_defun_contracts(tail(body), reqs, enss, xa_append_fast(decs, tail(form)))
            } else {
                vec![reqs, enss, decs, body]
            }
        } else {
            vec![reqs, enss, decs, body]
        }
    } else {
        vec![reqs, enss, decs, body]
    }
}

/// Wraps a return expression in runtime `ensures` checks triggering `__xa_contract_fail` on failure.
pub fn xa_wrap_ensures_loop(revs: Val, fname: Val, acc: Val) -> Val {
    if revs.is_none() {
        acc
    } else {
        let msg = concat("Contract violation: ensures in ", fname);
        let nacc = vec![sym("if"), head(revs), acc, vec![sym("__xa_contract_fail"), msg]];
        xa_wrap_ensures_loop(tail(revs), fname, nacc)
    }
}

/// Wraps a function body in runtime `requires` precondition checks triggering `__xa_contract_fail`.
pub fn xa_wrap_requires_loop(revs: Val, fname: Val, acc: Val) -> Val {
    if revs.is_none() {
        acc
    } else {
        let msg = concat("Contract violation: requires in ", fname);
        let nacc = vec![sym("if"), head(revs), acc, vec![sym("__xa_contract_fail"), msg]];
        xa_wrap_requires_loop(tail(revs), fname, nacc)
    }
}

/// Wraps a function body in runtime non-negativity checks for `decreases` termination measures.
pub fn xa_wrap_decreases_loop(revs: Val, fname: Val, acc: Val) -> Val {
    if revs.is_none() {
        acc
    } else {
        let msg = concat("Contract violation: decreases < 0 in ", fname);
        let nacc = vec![
            sym("if"),
            vec![sym("__xa_contract_nonnegative"), head(revs), 0],
            acc,
            vec![sym("__xa_contract_fail"), msg]
        ];
        xa_wrap_decreases_loop(tail(revs), fname, nacc)
    }
}

/// Generates `(result __xa_cr1 ... __xa_cr<N-1>)` binder names for multi-value `ensures` contract checks.
pub fn xa_contract_result_names(n: Val, idx: Val, acc: Val) -> Val {
    if (idx >= n) {
        reverse(acc)
    } else {
        xa_contract_result_names(n, al_wrap((idx + 1)), cons(
            (if (idx == 0) { sym("result") } else { string_to_symbol(concat("__xa_cr", idx.to_string())) }),
            acc
        ))
    }
}

/// Emits a persistent vector update through the builtin closure, never the FBIP updater.
/// The predicate and nonempty guard make the same-element update total on valid input.
/// A `strbuf` has no `-ref`/`-set` pair and stays appendable when empty, so it is always cloned into a fresh builder
/// from a `strbuf-to-str` snapshot taken through the builtin closure (never the consuming FBIP `strbuf-to-str`).
pub fn xa_cc_copy_vec(v: Val, base: Val) -> Val {
    if (base == "strbuf") {
        vec![
            sym("if"),
            vec![sym("__xa_b_strbufp"), v],
            vec![
                sym("__xa_b_strbuf-push-str!"),
                vec![sym("__xa_b_strbuf-new"), 0],
                vec![sym("__xa_b_funcall"), sym("__xa_b_strbuf-to-str"), v]
            ],
            v
        ]
    } else {
        let pred = string_to_symbol(concat("__xa_b_", concat(base, "p")));
        let lenop = string_to_symbol(concat("__xa_b_", concat(base, "-len")));
        let refop = string_to_symbol(concat("__xa_b_", concat(base, "-ref")));
        let setop = string_to_symbol(concat("__xa_b_", concat(base, "-set")));
        let idx = if (base == "vec") {
            vec![sym("if"), vec![sym("__xa_b_fx>"), vec![lenop, v], 1], 1, 0]
        } else {
            0
        };
        vec![
            sym("if"),
            vec![sym("and"), vec![pred, v], vec![sym("__xa_b_fx>"), vec![lenop, v], 0]],
            vec![sym("__xa_b_funcall"), setop, v, idx, vec![refop, v, idx]],
            v
        ]
    }
}

/// Copy the body input, leaving the original handle in scope for `ensures`. Persistent insertion and
/// deletion of a fresh identity key give the body a new HAMT header; its older shared nodes are not FBIP-owned.
pub fn xa_cc_copy_map(v: Val) -> Val {
    let key = sym("__xa_cc_key");
    vec![
        sym("if"),
        vec![sym("__xa_b_mapp"), v],
        vec![
            sym("let"),
            vec![vec![key, vec![sym("lambda"), None, None]]],
            vec![sym("__xa_b_map-del"), vec![sym("__xa_b_funcall"), sym("__xa_b_map-put"), v, key, None], key]
        ],
        v
    ]
}

/// Recognizes a contract snapshot wrapper tag `(cc-copy <param-sym>)` carrying the original parameter symbol.
pub fn xa_cc_copy_tag_p(tag: Val) -> Val {
    (pairp(tag) && (al_eq(head(tag), sym("cc-copy")) && (pairp(tail(tag)) && symbolp(nth(1, tag)))))
}

/// Recognizes a contract wrapper's shared read `(__xa_uniq nil <param> cc-borrow)` of a `!T` parameter
/// (xa-cc-copy-bind, xa-cc-shared-binds). A `!T` cast of it is a non-copying rebind of the very object an `ensures`
/// reads after the body, so neither the type-annotation strip nor AIR lowering lets that rebind update it in place.
pub fn xa_cc_borrow_read_p(e: Val) -> Val {
    (
        pairp(e) &&
        (
            al_eq(head(e), sym("__xa_uniq")) &&
            (
                pairp(tail(e)) &&
                (
                    (nth(1, e)).is_none() &&
                    (
                        pairp(tail(tail(e))) &&
                        (
                            symbolp(nth(2, e)) &&
                            (
                                pairp(tail(tail(tail(e)))) &&
                                (al_eq(nth(3, e), sym("cc-borrow")) && tail(tail(tail(tail(e)))).is_none())
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Unions two parameter-provenance string lists without duplicates.
pub fn xa_cc_pset_union(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else if al_truthy(&(xa_air_dual_str_mem_p(head(a), b))) {
        xa_cc_pset_union(tail(a), b)
    } else {
        xa_cc_pset_union(tail(a), cons(head(a), b))
    }
}

/// Initializes provenance env mapping each `!T` parameter name to `(name)` and non-unique params to `nil`.
pub fn xa_cc_mut_init_env(params: Val, pu: Val, env: Val) -> Val {
    if params.is_none() {
        env
    } else {
        let nm = head(params).to_string();
        let u = (if pairp(pu) { head(pu) } else { None });
        let rpu = (if pairp(pu) { tail(pu) } else { None });
        xa_cc_mut_init_env(tail(params), rpu, xa_avl_put(nm, (if al_truthy(&(u)) { vec![nm] } else { None }), env))
    }
}

/// Shadows a list of local binder symbols in provenance `env` by mapping each to `nil`.
pub fn xa_cc_mut_shadow_syms(syms: Val, env: Val) -> Val {
    if syms.is_none() {
        env
    } else {
        xa_cc_mut_shadow_syms(tail(syms), xa_avl_put(head(syms).to_string(), None, env))
    }
}

/// Marks parameter provenances for every argument passed to a callee's `!T` parameter slot.
pub fn xa_cc_mut_mark_call(pvals: Val, pu: Val, mut_: Val) -> Val {
    if (pvals.is_none() || pu.is_none()) {
        mut_
    } else {
        let mut1 = (if stringp(head(pu)) { xa_str_list_to_avl(head(pvals), mut_) } else { mut_ });
        xa_cc_mut_mark_call(tail(pvals), tail(pu), mut1)
    }
}

/// Evaluates a sequence of forms in the contract mutation-provenance scan, forwarding only the final provenance.
pub fn xa_cc_mut_seq(forms: Val, env: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if forms.is_none() {
        xa_cc_mut_cont(None, mut_, kstk, state)
    } else if tail(forms).is_none() {
        xa_cc_mut_eval(head(forms), env, mut_, kstk, state)
    } else {
        xa_cc_mut_eval(head(forms), env, mut_, cons(vec![sym("seq"), tail(forms), env], kstk), state)
    }
}

/// Starts parallel `let` provenance evaluation, binding all evaluated RHS provenances before scanning `body`.
pub fn xa_cc_mut_eval_let(bnds: Val, body: Val, oenv: Val, cenv: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if bnds.is_none() {
        xa_cc_mut_seq(body, cenv, mut_, kstk, state)
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || pairp(tail(b0)).is_none()) {
            xa_cc_mut_eval_let(tail(bnds), body, oenv, cenv, mut_, kstk, state)
        } else {
            xa_cc_mut_eval(nth(1, b0), oenv, mut_, cons(vec![sym("let-bnd"), xa_mac_bnd_var(b0).to_string(), tail(bnds), body, oenv, cenv], kstk), state)
        }
    }
}

/// Starts sequential `let*` provenance evaluation, extending `cenv` after each binding RHS.
pub fn xa_cc_mut_eval_letstar(bnds: Val, body: Val, cenv: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if bnds.is_none() {
        xa_cc_mut_seq(body, cenv, mut_, kstk, state)
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || pairp(tail(b0)).is_none()) {
            xa_cc_mut_eval_letstar(tail(bnds), body, cenv, mut_, kstk, state)
        } else {
            xa_cc_mut_eval(nth(1, b0), cenv, mut_, cons(vec![sym("letstar-bnd"), xa_mac_bnd_var(b0).to_string(), tail(bnds), body, cenv], kstk), state)
        }
    }
}

/// Evaluates `cond` clauses in the mutation-provenance scan, unioning all arm provenances.
pub fn xa_cc_mut_eval_cond(cls: Val, env: Val, acc: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if cls.is_none() {
        xa_cc_mut_cont(acc, mut_, kstk, state)
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_cc_mut_eval_cond(tail(cls), env, acc, mut_, kstk, state)
        } else {
            xa_cc_mut_eval(head(cl), env, mut_, cons(vec![sym("cond-tst"), cl, tail(cls), env, acc], kstk), state)
        }
    }
}

/// Evaluates `case` clauses in the mutation-provenance scan, unioning all arm provenances.
pub fn xa_cc_mut_eval_case(cls: Val, env: Val, acc: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if cls.is_none() {
        xa_cc_mut_cont(acc, mut_, kstk, state)
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            xa_cc_mut_eval_case(tail(cls), env, acc, mut_, kstk, state)
        } else {
            xa_cc_mut_seq(tail(cl), env, mut_, cons(vec![sym("case-cl"), tail(cls), env, acc], kstk), state)
        }
    }
}

/// Evaluates `or` operands left-to-right in the mutation-provenance scan, unioning their provenances.
pub fn xa_cc_mut_eval_or(args: Val, env: Val, acc: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if args.is_none() {
        xa_cc_mut_cont(acc, mut_, kstk, state)
    } else {
        xa_cc_mut_eval(head(args), env, mut_, cons(vec![sym("or-arg"), tail(args), env, acc], kstk), state)
    }
}

/// Applies callee `!T` parameter and FBIP updater mutation effects once all call arguments are evaluated. The updated
/// container of an in-place SIMD/beam builtin (xa-uq-ro-upd-idx) counts as mutated like a `put`/`*-set` target.
pub fn xa_cc_mut_finish_call(hn: Val, pvals: Val, env: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    let is_bi = xa_bi_alias_p(hn);
    let bhn = (if al_truthy(&(is_bi)) { xa_bi_name(hn) } else { hn });
    let funs = nth(0, state);
    if (is_bi.is_none() && (!((xa_sb_has_p(hn, env)).is_none()))) {
        xa_cc_mut_cont(None, mut_, kstk, state)
    } else {
        let frec = if al_truthy(&(is_bi)) {
            None
        } else {
            {
                let fh0 = xa_sb_get_val(hn, funs);
                if fh0.is_none() {
                    xa_sb_get_val(string_downcase(hn), funs)
                } else {
                    fh0
                }
            }
        };
        if (!frec.is_none()) {
            let utbl = nth(1, state);
            let uhit = xa_uq_utbl_get(hn, utbl);
            let pu = (if (uhit.is_none() || tail(uhit).is_none()) { None } else { head(tail(uhit)) });
            let mut1 = xa_cc_mut_mark_call(pvals, pu, mut_);
            xa_cc_mut_cont(None, mut1, kstk, state)
        } else {
            let argc = xa_list_len(pvals);
            let tidx0 = xa_uq_upd_target_idx(bhn, argc);
            let tidx = (if (tidx0 >= 0) { tidx0 } else { xa_uq_ro_upd_idx(bhn, argc) });
            if (tidx >= 0) {
                let tp = nth(tidx, pvals);
                xa_cc_mut_cont(tp, xa_str_list_to_avl(tp, mut_), kstk, state)
            } else if ((bhn == "send") && (xa_list_len(pvals) == 2)) {
                xa_cc_mut_cont(None, xa_str_list_to_avl(nth(1, pvals), mut_), kstk, state)
            } else {
                xa_cc_mut_cont(None, mut_, kstk, state)
            }
        }
    }
}

/// Explicit-stack provenance evaluator tracking which `!T` parameters reach an FBIP updater or `!T` callee slot.
pub fn xa_cc_mut_eval(expr: Val, env: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if (expr.is_none() || numberp(expr) || stringp(expr) || al_eq(expr, true)) {
        xa_cc_mut_cont(None, mut_, kstk, state)
    } else if symbolp(expr) {
        xa_cc_mut_cont(xa_sb_get_val(expr.to_string(), env), mut_, kstk, state)
    } else if pairp(expr).is_none() {
        xa_cc_mut_cont(None, mut_, kstk, state)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_cc_mut_seq(expr, env, mut_, cons(vec![sym("discard-nil")], kstk), state)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == "function")) {
                xa_cc_mut_cont(None, mut_, kstk, state)
            } else if (hn == "__xa_uniq") {
                if pairp(tail(args)) {
                    xa_cc_mut_eval(nth(1, args), env, mut_, kstk, state)
                } else {
                    xa_cc_mut_cont(None, mut_, kstk, state)
                }
            } else if ((hn == "progn") || (hn == "with-arena") || (hn == "and")) {
                xa_cc_mut_seq(args, env, mut_, kstk, state)
            } else if (hn == "or") {
                xa_cc_mut_eval_or(args, env, None, mut_, kstk, state)
            } else if (hn == "let") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_cc_mut_cont(None, mut_, kstk, state)
                } else {
                    xa_cc_mut_eval_let(head(args), tail(args), env, env, mut_, kstk, state)
                }
            } else if (hn == "let*") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_cc_mut_cont(None, mut_, kstk, state)
                } else {
                    xa_cc_mut_eval_letstar(head(args), tail(args), env, mut_, kstk, state)
                }
            } else if (hn == "mv-let") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                    xa_cc_mut_cont(None, mut_, kstk, state)
                } else {
                    xa_cc_mut_eval(nth(1, args), env, mut_, cons(vec![sym("mvlet"), head(args), tail(tail(args)), env], kstk), state)
                }
            } else if (hn == "lambda") {
                if pairp(args).is_none() {
                    xa_cc_mut_cont(None, mut_, kstk, state)
                } else {
                    let lh = xa_parse_lambda_hdr(args);
                    let lenv = xa_cc_mut_shadow_syms(nth(1, lh), env);
                    xa_cc_mut_seq(nth(4, lh), lenv, mut_, cons(vec![sym("discard-nil")], kstk), state)
                }
            } else if (hn == "__xa_while") {
                xa_cc_mut_seq(args, env, mut_, cons(vec![sym("discard-nil")], kstk), state)
            } else if (hn == "__xa_setq") {
                if pairp(tail(args)) {
                    xa_cc_mut_eval(nth(1, args), env, mut_, kstk, state)
                } else {
                    xa_cc_mut_cont(None, mut_, kstk, state)
                }
            } else if (hn == "if") {
                let argc = xa_list_len(args);
                if ((argc < 2) || (argc > 3)) {
                    xa_cc_mut_seq(args, env, mut_, cons(vec![sym("discard-nil")], kstk), state)
                } else {
                    xa_cc_mut_eval(head(args), env, mut_, cons(
                        vec![sym("if-thn"), nth(1, args), (if (argc == 3) { nth(2, args) } else { None }), (argc == 3), env],
                        kstk
                    ), state)
                }
            } else if (hn == "cond") {
                xa_cc_mut_eval_cond(args, env, None, mut_, kstk, state)
            } else if (hn == "case") {
                if pairp(args).is_none() {
                    xa_cc_mut_cont(None, mut_, kstk, state)
                } else {
                    xa_cc_mut_eval(head(args), env, mut_, cons(vec![sym("case-key"), tail(args), env], kstk), state)
                }
            } else if ((hn == "catch-return") ||
                (hn == "return-val") ||
                (hn == "values") ||
                (hn == "__xa_par_run") ||
                (hn == "__xa_future") ||
                (hn == "__xa_par_vec") ||
                (hn == "__xa_par_ref")) {
                xa_cc_mut_seq(args, env, mut_, cons(vec![sym("discard-nil")], kstk), state)
            } else if args.is_none() {
                xa_cc_mut_finish_call(hn, None, env, mut_, kstk, state)
            } else {
                xa_cc_mut_eval(head(args), env, mut_, cons(vec![sym("call-arg"), hn, None, tail(args), env], kstk), state)
            }
        }
    }
}

/// Continuation machine for `xa-cc-mut-eval`, returning `(provenance . mutated-param-set)` when `kstk` empties.
pub fn xa_cc_mut_cont(pval: Val, mut_: Val, kstk: Val, state: Val) -> Val {
    if kstk.is_none() {
        cons(pval, mut_)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if al_eq(kind, sym("seq")) {
            xa_cc_mut_seq(nth(1, fr), nth(2, fr), mut_, rem, state)
        } else if al_eq(kind, sym("discard-nil")) {
            xa_cc_mut_cont(None, mut_, rem, state)
        } else if al_eq(kind, sym("let-bnd")) {
            let nenv = xa_avl_put(nth(1, fr), pval, nth(5, fr));
            xa_cc_mut_eval_let(nth(2, fr), nth(3, fr), nth(4, fr), nenv, mut_, rem, state)
        } else if al_eq(kind, sym("letstar-bnd")) {
            let nenv = xa_avl_put(nth(1, fr), pval, nth(4, fr));
            xa_cc_mut_eval_letstar(nth(2, fr), nth(3, fr), nenv, mut_, rem, state)
        } else if al_eq(kind, sym("mvlet")) {
            let nenv = xa_cc_mut_shadow_syms(nth(1, fr), nth(3, fr));
            xa_cc_mut_seq(nth(2, fr), nenv, mut_, rem, state)
        } else if al_eq(kind, sym("if-thn")) {
            xa_cc_mut_eval(nth(1, fr), nth(4, fr), mut_, cons(vec![sym("if-els"), nth(2, fr), nth(3, fr), nth(4, fr)], rem), state)
        } else if al_eq(kind, sym("if-els")) {
            if al_truthy(&(nth(2, fr))) {
                xa_cc_mut_eval(nth(1, fr), nth(3, fr), mut_, cons(vec![sym("if-done"), pval], rem), state)
            } else {
                xa_cc_mut_cont(pval, mut_, rem, state)
            }
        } else if al_eq(kind, sym("if-done")) {
            xa_cc_mut_cont(xa_cc_pset_union(nth(1, fr), pval), mut_, rem, state)
        } else if al_eq(kind, sym("cond-tst")) {
            let cl = nth(1, fr);
            if pairp(tail(cl)) {
                xa_cc_mut_seq(tail(cl), nth(3, fr), mut_, cons(vec![sym("cond-arm"), nth(2, fr), nth(3, fr), nth(4, fr)], rem), state)
            } else {
                xa_cc_mut_eval_cond(nth(2, fr), nth(3, fr), xa_cc_pset_union(nth(4, fr), pval), mut_, rem, state)
            }
        } else if al_eq(kind, sym("cond-arm")) {
            xa_cc_mut_eval_cond(nth(1, fr), nth(2, fr), xa_cc_pset_union(nth(3, fr), pval), mut_, rem, state)
        } else if al_eq(kind, sym("case-key")) {
            xa_cc_mut_eval_case(nth(1, fr), nth(2, fr), None, mut_, rem, state)
        } else if al_eq(kind, sym("case-cl")) {
            xa_cc_mut_eval_case(nth(1, fr), nth(2, fr), xa_cc_pset_union(nth(3, fr), pval), mut_, rem, state)
        } else if al_eq(kind, sym("or-arg")) {
            xa_cc_mut_eval_or(nth(1, fr), nth(2, fr), xa_cc_pset_union(nth(3, fr), pval), mut_, rem, state)
        } else {
            let ndone = cons(pval, nth(2, fr));
            let todo = nth(3, fr);
            let env = nth(4, fr);
            if todo.is_none() {
                xa_cc_mut_finish_call(nth(1, fr), reverse(ndone), env, mut_, rem, state)
            } else {
                xa_cc_mut_eval(head(todo), env, mut_, cons(vec![sym("call-arg"), nth(1, fr), ndone, tail(todo), env], rem), state)
            }
        }
    }
}

/// Checks whether any unique parameter appearing free in `ensures` was consumed in the body.
pub fn xa_cc_any_consumed_free_p(params: Val, pu: Val, dead: Val, free: Val, uid: Val) -> Val {
    if (params.is_none() || pu.is_none()) {
        None
    } else if (al_truthy(&(head(pu))) &&
        al_truthy(&(xa_uq_dead_has_p(uid, dead))) &&
        al_truthy(&(xa_sb_has_p(head(params).to_string(), free)))) {
        true
    } else {
        xa_cc_any_consumed_free_p(tail(params), tail(pu), dead, free, al_wrap((uid + 1)))
    }
}

/// Give the body a private input when it may mutate a handle, keeping the original alive for `ensures`.
/// Non-mutating moves only rebind ownership so pointer identity `(eq result p)` is preserved.
pub fn xa_cc_copy_bind(p: Val, base: Val, copy_p: Val) -> Val {
    let v = sym("__xa_cc_input");
    let borrow = vec![sym("__xa_uniq"), None, p, sym("cc-borrow")];
    let input = if al_truthy(&(copy_p)) {
        vec![
            sym("let"),
            vec![vec![v, borrow]],
            (if (base == "map") { xa_cc_copy_map(v) } else { xa_cc_copy_vec(v, base) })
        ]
    } else {
        borrow
    };
    vec![p, vec![sym("__xa_uniq"), base, input, vec![sym("cc-copy"), p]]]
}

/// Rebind postcondition inputs as shared. Even an update in a predicate must not mutate the original
/// handle or any HAMT nodes the body retained from it.
pub fn xa_cc_shared_binds(copies: Val, acc: Val) -> Val {
    if copies.is_none() {
        reverse(acc)
    } else {
        let p = head(head(copies));
        xa_cc_shared_binds(tail(copies), cons(vec![p, vec![sym("__xa_uniq"), None, p, sym("cc-borrow")]], acc))
    }
}

/// Copies only array/map values that may be mutated in place; non-mutating moves and direct returns only rebind ownership.
/// Postconditions still see the entry value and run after the body, in their original order.
pub fn xa_cc_copy_binds_loop(params: Val, pu: Val, dead: Val, val: Val, free: Val, mut_: Val, uid: Val, acc: Val) -> Val {
    if (params.is_none() || pu.is_none()) {
        reverse(acc)
    } else {
        let p = head(params);
        let base = head(pu);
        let ps = p.to_string();
        let consumed = xa_uq_dead_has_p(uid, dead);
        let returned = (pairp(val) && (al_eq(head(val), sym("uvar")) && (uid == nth(2, val))));
        let copy_p = (!((xa_sb_has_p(ps, mut_)).is_none()));
        let next = if (al_truthy(&(base)) &&
                (al_truthy(&(consumed)) || al_truthy(&(returned))) &&
                al_truthy(&(xa_sb_has_p(ps, free)))) {
            cons(xa_cc_copy_bind(p, base, copy_p), acc)
        } else {
            acc
        };
        xa_cc_copy_binds_loop(tail(params), tail(pu), dead, val, free, mut_, al_wrap((uid + 1)), next)
    }
}

/// Reuse the affine checker (including lexical shadowing and callee ownership) to detect moves and
/// potential in-place mutations in the body.
pub fn xa_cc_copy_binds(fname: Val, params: Val, pu0: Val, enss: Val, body: Val, results: Val, state: Val) -> Val {
    let pu = xa_bor_uniq_only(pu0);
    xa_cc_copy_binds_u(fname, params, pu, enss, body, results, state)
}

/// Worker of `xa-cc-copy-binds` over the owned (`!T`) slots only: a `&` borrow parameter is never mutated by its
/// callee, so a postcondition reading it needs no pre-state copy.
pub fn xa_cc_copy_binds_u(fname: Val, params: Val, pu: Val, enss: Val, body: Val, results: Val, state: Val) -> Val {
    if pu.is_none() {
        None
    } else {
        let pset = xa_o2_uniq_param_names(params, pu, None);
        let bnd = xa_sym_set_add_list(results, None);
        let free = head(xa_free_vars_loop(xa_push_exprs_with(bnd, None, enss), pset, None, None));
        if (xa_cc_any_free_p(params, pu, free)).is_none() {
            None
        } else {
            let bp = xa_uq_bind_params(params, pu, None, 1);
            let env = vec![head(bp), 0, 0, 0];
            let r = xa_uq_eval_seq(
                body,
                env,
                cons(None, None),
                tail(bp),
                None,
                vec![nth(0, state), nth(1, state), nth(2, state), fname, nth(3, state)]
            );
            let dead = nth(1, r);
            let mut_ = if al_truthy(&(xa_cc_any_consumed_free_p(params, pu, dead, free, 1))) {
                tail(xa_cc_mut_seq(body, xa_cc_mut_init_env(params, pu, None), None, None, state))
            } else {
                None
            };
            xa_cc_copy_binds_loop(params, pu, dead, head(r), free, mut_, 1, None)
        }
    }
}

/// Skip the ownership walk when no unique parameter appears free in a postcondition.
pub fn xa_cc_any_free_p(params: Val, pu: Val, free: Val) -> Val {
    if (params.is_none() || pu.is_none()) {
        None
    } else if (al_truthy(&(head(pu))) && al_truthy(&(xa_sb_has_p(head(params).to_string(), free)))) {
        true
    } else {
        xa_cc_any_free_p(tail(params), tail(pu), free)
    }
}

/// Lower runtime checks without moving postcondition evaluation across the body, guards, or earlier clauses.
pub fn xa_wrap_contracts_mv_uq(fname: Val, reqs: Val, enss: Val, decs: Val, body: Val, retcnt: Val, copies: Val, runiq: Val) -> Val {
    let body1 = if enss.is_none() {
        body
    } else {
        {
            let bexpr0 = (if tail(body).is_none() { head(body) } else { cons(sym("let"), cons(None, body)) });
            let ncap = (if (retcnt > 8) { 8 } else { retcnt });
            let results = (if (ncap <= 1) { None } else { xa_contract_result_names(ncap, 0, None) });
            let input = (if copies.is_none() { bexpr0 } else { vec![sym("let"), copies, bexpr0] });
            let bexpr = (if ((ncap <= 1) && (!runiq.is_none())) { vec![sym("__xa_uniq"), runiq, input] } else { input });
            let ret_expr = (if (ncap <= 1) { sym("result") } else { cons(sym("values"), results) });
            let checks0 = xa_wrap_ensures_loop(reverse(enss), fname, ret_expr);
            let checks = if copies.is_none() {
                checks0
            } else {
                vec![sym("let"), xa_cc_shared_binds(copies, None), checks0]
            };
            if (ncap <= 1) {
                vec![vec![sym("let"), vec![vec![sym("result"), bexpr]], checks]]
            } else {
                vec![vec![sym("mv-let"), results, bexpr, checks]]
            }
        }
    };
    let body2 = if decs.is_none() {
        body1
    } else {
        {
            let inner1 = (if tail(body1).is_none() { head(body1) } else { cons(sym("let"), cons(None, body1)) });
            vec![xa_wrap_decreases_loop(reverse(decs), fname, inner1)]
        }
    };
    if reqs.is_none() {
        body2
    } else {
        let inner2 = (if tail(body2).is_none() { head(body2) } else { cons(sym("let"), cons(None, body2)) });
        vec![xa_wrap_requires_loop(reverse(reqs), fname, inner2)]
    }
}

/// Checks whether any typed parameter default expression contains macro/sugar forms needing expansion.
pub fn xa_mac_params_need_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            if al_truthy(&(xa_mac_has_match_loop(vec![nth(2, p)]))) {
                true
            } else {
                xa_mac_params_need_p(tail(ps))
            }
        } else {
            xa_mac_params_need_p(tail(ps))
        }
    }
}

/// Checks whether a compound return-type or refinement expression contains sugar forms needing expansion.
pub fn xa_mac_ret_needs_p(hasret: Val, rawret: Val) -> Val {
    if hasret.is_none() {
        None
    } else if pairp(rawret) {
        xa_mac_has_match_loop(vec![rawret])
    } else {
        None
    }
}

/// Whole-program fast path deciding whether the struct/data/match/sugar expansion pass can be skipped. A `defun` /
/// `defun-local` carrying refinement syntax (`xa-ref-needs-p`) needs it too: the pass runs `xa-ref-desugar`, and a
/// module a user-macro expansion had already flattened into `defun`s skipped it, so every inline spec failed.
pub fn xa_mac_top_needs_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "defstruct") ||
                (hn == "struct") ||
                (hn == "data") ||
                (hn == "type") ||
                (hn == "trait") ||
                (hn == "impl") ||
                (hn == "def") ||
                (hn == "def-") ||
                (hn == "__xa_mod_priv_meta") ||
                (hn == "__xa_mod_top")) {
                true
            } else if ((hn == "export") ||
                (hn == "extern-c") ||
                (hn == "export-c") ||
                (hn == "__xa_type_meta") ||
                (hn == "__xa_struct_meta") ||
                (hn == "__xa_data_meta") ||
                (hn == "__xa_newtype_meta")) {
                xa_mac_top_needs_p(tail(forms))
            } else if ((hn == "defun") || (hn == "defun-local")) {
                let sig = xa_split_defun_sig(tail(tail(tail(f))));
                if (pairp(nth(1, f)) ||
                    al_truthy(&(xa_mac_has_match_loop(nth(4, sig)))) ||
                    al_truthy(&(nth(2, sig))) ||
                    al_truthy(&(xa_mac_params_need_p(nth(2, f)))) ||
                    al_truthy(&(xa_mac_ret_needs_p(head(sig), nth(1, sig)))) ||
                    al_truthy(&(xa_ref_needs_p(vec![f])))) {
                    true
                } else {
                    xa_mac_top_needs_p(tail(forms))
                }
            } else if al_truthy(&(xa_mac_has_match_loop(vec![f]))) {
                true
            } else if al_truthy(&(xa_ref_needs_p(vec![f]))) {
                true
            } else {
                xa_mac_top_needs_p(tail(forms))
            }
        } else if al_truthy(&(xa_mac_has_match_loop(vec![f]))) {
            true
        } else {
            xa_mac_top_needs_p(tail(forms))
        }
    }
}

/// Extracts the field name symbol from a bare `f` or typed `(f T)` struct/variant field specification.
pub fn xa_mac_field_name(spec: Val) -> Val {
    if pairp(spec) {
        head(spec)
    } else {
        spec
    }
}

/// Extracts and normalizes a field's optional type annotation within the active type and generic scope.
pub fn xa_mac_field_type_in(spec: Val, stbl: Val, tpset: Val) -> Val {
    if (pairp(spec) && pairp(tail(spec))) {
        let _vchk = xa_chk_not_values_type(nth(1, spec));
        xa_norm_type_in(nth(1, spec), stbl, None, tpset, None)
    } else {
        0
    }
}

/// Rejects a `(values ...)` annotation on a parameter, binder or field: it is only valid as a function return type.
pub fn xa_chk_not_values_type(rawt: Val) -> Val {
    if (pairp(rawt) && symbolp(head(rawt)) && (string_downcase(head(rawt).to_string()) == "values")) {
        panic!("{}", concat("Type error: (values ...) is only allowed as a return type, got ", format_sexp(rawt)));
    } else {
        true
    }
}

/// Heuristic identifying type expressions in 2-element lists to disambiguate `(defstruct S (x T))` vs
/// `(defstruct S (x y))`.
pub fn xa_mac_field_texpr_p_in(texpr: Val, stbl: Val, tpset: Val) -> Val {
    if al_truthy(&(xa_is_type_expr_loop(vec![cons(texpr, None)], stbl, None, tpset, None, true))) {
        true
    } else if (pairp(texpr) && al_truthy(&(xa_asm_proper_list_p(texpr))) && symbolp(head(texpr))) {
        true
    } else if symbolp(texpr) {
        let nm = string_downcase(texpr.to_string());
        if (string_find(nm, "/", 0) >= 0) {
            true
        } else if (!stbl.is_none()) {
            (
                (!((xa_sb_has_p(nm, stbl)).is_none())) ||
                (
                    (!((xa_sb_has_p(concat("__data_type:", nm), stbl)).is_none())) ||
                    (!((xa_sb_has_p(concat("__typ_decl:", nm), stbl)).is_none()))
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts field specs from either `(defstruct S (f1 f2))` or `(defstruct S (f1 T1) (f2 T2))` syntax.
pub fn xa_mac_struct_fields_in_with(form: Val, stbl: Val, tpset: Val) -> Val {
    let r2 = tail(tail(form));
    if r2.is_none() {
        None
    } else {
        let f0 = head(r2);
        if tail(r2).is_none() {
            if f0.is_none() {
                None
            } else if pairp(f0) {
                if (symbolp(head(f0)) &&
                    pairp(tail(f0)) &&
                    al_truthy(&(xa_ref_field_tail_ok_p(tail(tail(f0))))) &&
                    al_truthy(&(xa_mac_field_texpr_p_in(nth(1, f0), stbl, tpset)))) {
                    r2
                } else {
                    f0
                }
            } else {
                r2
            }
        } else {
            r2
        }
    }
}

/// Deterministic polynomial hash (mod 100000) seeding an ADT's variant discriminant base tag.
pub fn xa_data_str_hash(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_data_str_hash(s, (i + 1), n, al_mod(((acc * 31) + al_at(s, i)), 100000))
    }
}

/// Linear-probing allocator assigning each ADT a collision-free 64-tag discriminant range starting at 1000.
pub fn xa_data_alloc_base_loop(h: Val, cnt: Val, stbl: Val) -> Val {
    if (cnt >= 100000) {
        panic!("{}", "Data error: exhausted ADT tag space");
    } else {
        let base = (1000 + (h * 64));
        if (xa_sb_has_p(concat("__data_base:", base.to_string()), stbl)).is_none() {
            base
        } else {
            xa_data_alloc_base_loop(al_mod((h + 1), 100000), (cnt + 1), stbl)
        }
    }
}

/// Allocates a unique base integer tag for an ADT from its lowercased name. Under separate compilation the linker pins
/// the base (`__data_base_pin:<name>`, seeded from `__xa_data_base`) to the whole-program allocation, failing closed if
/// another type already holds that base in this unit.
pub fn xa_data_alloc_base_tag(tname: Val, stbl: Val) -> Val {
    let low = string_downcase(tname);
    let pin = xa_avl_get(concat("__data_base_pin:", low), stbl);
    if pin.is_none() {
        xa_data_alloc_base_loop(xa_data_str_hash(low, 0, low.len(), 7), 0, stbl)
    } else {
        let owner = xa_avl_get(concat("__data_base:", tail(pin).to_string()), stbl);
        if owner.is_none() {
            tail(pin)
        } else {
            panic!("{}", concat("Data error: pinned ADT tag base ", concat(tail(pin).to_string(), concat(" of ", concat(low, concat(" is taken by ", tail(owner)))))));
        }
    }
}

/// Collects and validates normalized field types for a struct or ADT variant.
pub fn xa_mac_struct_ftypes_in(fields: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        xa_mac_struct_ftypes_in(tail(fields), stbl, tpset, cons(xa_mac_field_type_in(head(fields), stbl, tpset), acc))
    }
}

/// Collects raw surface field type expressions for generic instantiation and static typechecking.
pub fn xa_mac_struct_rawftypes(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let sp = head(fields);
        let rt = (if (pairp(sp) && pairp(tail(sp))) { nth(1, sp) } else { 0 });
        xa_mac_struct_rawftypes(tail(fields), cons(rt, acc))
    }
}

/// Validates that every struct/variant field spec is either a bare symbol or a 2-element
/// proper list `(field type)` with a symbol name, rejecting malformed or duplicate fields.
pub fn xa_mac_validate_fields(fields: Val, pfx: Val, ctx: Val, seen: Val) -> Val {
    if fields.is_none() {
        true
    } else if (!pairp(fields)) {
        panic!("{}", concat(pfx, concat(": malformed field list in ", ctx)));
    } else {
        let sp = head(fields);
        if (!(symbolp(sp) ||
            (pairp(sp) &&
                symbolp(head(sp)) &&
                pairp(tail(sp)) &&
                al_truthy(&(xa_ref_field_tail_ok_p(tail(tail(sp)))))))) {
            panic!("{}", concat(pfx, concat(": invalid field specification in ", ctx)));
        } else {
            let fnm = string_downcase((if pairp(sp) { head(sp) } else { sp }).to_string());
            let _b = (if pairp(sp) { xa_bor_chk_not_here(nth(1, sp)) } else { true });
            if (!((xa_sb_has_p(fnm, seen)).is_none())) {
                panic!("{}", concat(pfx, concat(": duplicate field name ", concat(fnm, concat(" in ", ctx)))));
            } else {
                xa_mac_validate_fields(tail(fields), pfx, ctx, xa_sb_put(fnm, true, seen))
            }
        }
    }
}

/// Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
/// excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
pub fn xa_mac_promotable_builtin_p(s: Val) -> Val {
    if al_truthy(&(al_or(xa_builtin_type_name_p(s), || xa_numeric_type_name_p(s)))) {
        (xa_str_in(
            s,
            "type",
            "module",
            "import",
            "struct",
            "data",
            "values",
            "_",
            "t",
            "nil",
            "?",
            "tuple",
            "or",
            "record",
            "dyn"
        )).is_none()
    } else {
        None
    }
}

/// Opus-R479 / Neon-R479b: Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type
/// (newtype, struct, data, or type alias), an in-scope value generic type parameter, or a nullary builtin value
/// type to the equivalent `(name type)` spec with the lowercase type as the field name. A bare-symbol spec in
/// `(struct Box (OrderId))`, `(data MyBox (B OrderId))` or `(data (Box a) (B a))` otherwise reads as the FIELD
/// NAME with NO type annotation, so the generated constructor's parameter `(def mkbox (OrderId) ...)` accepts
/// ANY value and a later read casts into `OrderId` under gradual typing - a silent newtype forgery
/// (`(take (B 42))` of the sort R434 sealed for `apply`). Form-head keywords, compound-only type constructors,
/// parameterized (arity > 0) declared types, and non-type names keep their untyped field meaning, and improper
/// field-list tails are preserved verbatim so `xa-mac-validate-fields` still rejects malformed dotted lists.
pub fn xa_mac_rewrite_fields_type_promote(fields: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else if (!pairp(fields)) {
        xa_rev_prepend(acc, fields)
    } else {
        let sp = head(fields);
        let bare = (symbolp(sp) && ((!sp.is_none()) && (!(al_eq(sp, true)))));
        if bare.is_none() {
            xa_mac_rewrite_fields_type_promote(tail(fields), stbl, tpset, cons(sp, acc))
        } else {
            let fnm = string_downcase(sp.to_string());
            let td = xa_avl_get(concat("__typ_decl:", fnm), stbl);
            let nt = (if td.is_none() { xa_avl_get(concat(" ?ntmeta:", fnm), stbl) } else { None });
            let prom = (if (!td.is_none()) { (nth(1, tail(td)) == 0) } else { (if (!nt.is_none()) { (nth(1, tail(nt)) == 0) } else { (if ((!((xa_sb_has_p(fnm, tpset)).is_none())) && (fnm.len() > 0) && (!(al_at(fnm, 0) == 33))) { true } else { xa_mac_promotable_builtin_p(fnm) }) }) });
            xa_mac_rewrite_fields_type_promote(tail(fields), stbl, tpset, cons((if al_truthy(&(prom)) { vec![string_to_symbol(fnm), sp] } else { sp }), acc))
        }
    }
}

/// Validates up to 64 ADT variants (forbidding `nil`/`t`/`_`) and constructs variant tag and field metadata.
pub fn xa_mac_data_build_vmeta_in(tname: Val, vars: Val, base: Val, idx: Val, acc: Val, racc: Val, stbl: Val, tpset: Val) -> Val {
    if vars.is_none() {
        cons(reverse(acc), reverse(racc))
    } else if (!pairp(vars)) {
        panic!("{}", concat("Data error: malformed data declaration in ", tname));
    } else if (idx >= 64) {
        panic!("{}", concat("Data error: too many variants (max 64) in ", tname));
    } else {
        let v = head(vars);
        if (!(symbolp(v) || (pairp(v) && al_truthy(&(xa_asm_proper_list_p(v))) && symbolp(head(v))))) {
            panic!("{}", concat("Data error: invalid variant spec in ", tname));
        } else {
            let vname = (if symbolp(v) { string_downcase(v.to_string()) } else { string_downcase(head(v).to_string()) });
            if al_truthy(&(xa_str_in(vname, "nil", "t", "_", "record", ":"))) {
                panic!("{}", concat("Data error: reserved variant name ", vname));
            } else {
                let fspecs0 = (if pairp(v) { tail(v) } else { None });
                let fspecs = xa_mac_rewrite_fields_type_promote(fspecs0, stbl, tpset, None);
                let _fchk = xa_mac_validate_fields(fspecs, "Data error", concat(tname, concat("/", vname)), None);
                let fnames = xa_mac_struct_fnames(fspecs, None);
                let ftypes = xa_mac_struct_ftypes_in(fspecs, stbl, tpset, None);
                let rawftypes = xa_mac_struct_rawftypes(fspecs, None);
                let entry = vec![vname, (base + idx), fnames, ftypes];
                xa_mac_data_build_vmeta_in(tname, tail(vars), base, (idx + 1), cons(entry, acc), cons(cons(vname, rawftypes), racc), stbl, tpset)
            }
        }
    }
}

/// Registers every ADT variant in the macro table under `"__data_var:<vname>"`, rejecting duplicate variant names.
pub fn xa_mac_data_put_vars(vmeta: Val, tname: Val, base: Val, allv: Val, stbl: Val) -> Val {
    if vmeta.is_none() {
        stbl
    } else {
        let ent = head(vmeta);
        let vname = head(ent);
        let vkey = concat("__data_var:", vname);
        if (!((xa_sb_has_p(vkey, stbl)).is_none())) {
            panic!("{}", concat("Data error: duplicate variant name ", vname));
        } else {
            let tagk = nth(1, ent);
            let fnames = nth(2, ent);
            let ftypes = nth(3, ent);
            let vrec = vec![tname, base, tagk, fnames, ftypes, allv];
            xa_mac_data_put_vars(tail(vmeta), tname, base, allv, xa_avl_put(vkey, vrec, stbl))
        }
    }
}

/// Rejects a user `struct`/`data` name that is empty, starts with `!`, or is a builtin type name, which annotations
/// would never resolve to (`i64` stays the builtin) yet generated constructors and guards would silently use.
pub fn xa_chk_user_type_name(nm: Val, pfx: Val) -> Val {
    if ((nm.len() == 0) || (al_at(nm, 0) == 33) || al_truthy(&(xa_builtin_type_name_p(nm)))) {
        panic!("{}", concat(pfx, concat(": cannot redefine builtin type ", nm)));
    } else {
        let _b = xa_bor_chk_type_name(nm);
        xa_rec_chk_decl_name(nm)
    }
}

/// Recognizes builtin names used in compiler-generated struct/ADT helpers that must switch to `__xa_b_*` if shadowed.
pub fn xa_mac_shad_bi_p(nm: Val) -> Val {
    xa_str_in(
        nm,
        "vec",
        "vecp",
        "vec-len",
        "vec-ref",
        "vec-set",
        "eq",
        "fx=",
        "numberp",
        ">=",
        "<",
        "error"
    )
}

/// Marks a shadowed builtin name inside `stbl` so generated struct/ADT helpers emit its unshadowable `__xa_b_` alias.
pub fn xa_mac_mark_shad_bi(nm: Val, stbl: Val) -> Val {
    if ((!nm.is_none()) && al_truthy(&(xa_mac_shad_bi_p(nm)))) {
        xa_avl_put(concat("__shad_bi:", nm), true, stbl)
    } else {
        stbl
    }
}

/// Records accessor and updater names that can shadow builtins in generated helpers.
pub fn xa_mac_mark_field_shad(owner: Val, fields: Val, isstruct: Val, stbl: Val) -> Val {
    if pairp(fields).is_none() {
        stbl
    } else {
        let field = xa_mac_field_name(head(fields));
        let name = (if symbolp(field) { string_downcase(field.to_string()) } else { None });
        let s1 = if name.is_none() {
            stbl
        } else {
            xa_mac_mark_shad_bi(concat(owner, concat("-", name)), stbl)
        };
        let s2 = if (al_truthy(&(isstruct)) && al_truthy(&(name))) {
            xa_mac_mark_shad_bi(concat(owner, concat("-with-", name)), s1)
        } else {
            s1
        };
        xa_mac_mark_field_shad(owner, tail(fields), isstruct, s2)
    }
}

/// Records variant constructor, predicate and accessor names that shadow generated helper builtins.
pub fn xa_mac_mark_data_shad(vars: Val, stbl: Val) -> Val {
    if pairp(vars).is_none() {
        stbl
    } else {
        let v = head(vars);
        let vs = (if symbolp(v) { string_downcase(v.to_string()) } else { (if (pairp(v) && symbolp(head(v))) { string_downcase(head(v).to_string()) } else { None }) });
        let s1 = xa_mac_mark_shad_bi(vs, stbl);
        let s2 = (if vs.is_none() { s1 } else { xa_mac_mark_shad_bi(concat(vs, "-p"), s1) });
        let s3 = if (al_truthy(&(vs)) && pairp(v)) {
            xa_mac_mark_field_shad(vs, tail(v), None, s2)
        } else {
            s2
        };
        xa_mac_mark_data_shad(tail(vars), s3)
    }
}

/// Returns the builtin symbol `nm`, or its unshadowable `__xa_b_<nm>` alias whenever user code shadows `nm`.
pub fn xa_mac_bi_sym(nm: Val, stbl: Val) -> Val {
    if (!((xa_sb_has_p(concat("__shad_bi:", nm), stbl)).is_none())) {
        string_to_symbol(concat("__xa_b_", nm))
    } else {
        string_to_symbol(nm)
    }
}

/// Pass 1 of type collection: registers struct/data headers, cross-module metas, and generic type params for
/// mutual recursion.
pub fn xa_mac_collect_hdrs(forms: Val, stbl: Val, alltp: Val) -> Val {
    if forms.is_none() {
        xa_avl_put("__all_tparams", alltp, stbl)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = head(f).to_string();
            if ((hn == "defstruct") || (hn == "struct")) {
                if pairp(tail(f)).is_none() {
                    panic!("{}", "Struct error: expected struct name");
                } else {
                    let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                    let nstr = nth(0, hinfo);
                    let _bchk = xa_chk_user_type_name(nstr, "Struct error");
                    let _dupchk = (if (!((xa_sb_has_p(concat("__data_type:", nstr), stbl)).is_none())) { panic!("{}", concat("Struct error: type ", concat(nstr, " conflicts with existing data type"))) } else { (if (!((xa_sb_has_p(concat("__typ_decl:", nstr), stbl)).is_none())) { panic!("{}", concat("Struct error: duplicate struct type ", nstr)) } else { true }) });
                    let ntparams = nth(1, hinfo);
                    let tparams = nth(2, hinfo);
                    let st1 = xa_avl_put(concat("__typ_decl:", nstr), vec![None, ntparams, tparams], stbl);
                    xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(tparams, alltp))
                }
            } else if (hn == "data") {
                if pairp(tail(f)).is_none() {
                    panic!("{}", "Data error: expected type name");
                } else {
                    let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                    let tname = nth(0, hinfo);
                    let _bchk = xa_chk_user_type_name(tname, "Data error");
                    let ntparams = nth(1, hinfo);
                    let tparams = nth(2, hinfo);
                    if (!((xa_sb_has_p(concat("__data_type:", tname), stbl)).is_none())) {
                        panic!("{}", concat("Data error: duplicate data type ", tname));
                    } else if (!((xa_sb_has_p(concat("__typ_decl:", tname), stbl)).is_none())) {
                        panic!("{}", concat("Data error: type ", concat(tname, " conflicts with existing struct type")));
                    } else {
                        let base = xa_data_alloc_base_tag(tname, stbl);
                        let st0 = xa_avl_put(concat("__data_base:", base.to_string()), tname, stbl);
                        let st1 = xa_avl_put(concat("__data_type:", tname), vec![tname, base, None, ntparams, tparams, None], st0);
                        let st2 = xa_avl_put(concat("__typ_decl:", tname), vec![true, ntparams, tparams], st1);
                        let st3 = xa_mac_mark_data_shad(tail(tail(f)), st2);
                        xa_mac_collect_hdrs(tail(forms), st3, xa_str_list_to_avl(tparams, alltp))
                    }
                }
            } else if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
                let fnm = (if pairp(tail(f)) { xa_def_hdr_name(nth(1, f)) } else { None });
                let st1 = (if fnm.is_none() { stbl } else { xa_mac_mark_shad_bi(string_downcase(fnm.to_string()), stbl) });
                xa_mac_collect_hdrs(tail(forms), st1, alltp)
            } else if (hn == "__xa_struct_meta") {
                let nstr = nth(1, f);
                let ntparams = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
                let tparams = (if pairp(tail(tail(tail(tail(tail(tail(f))))))) { nth(6, f) } else { None });
                let st1 = xa_avl_put(concat("__typ_decl:", nstr), vec![None, ntparams, tparams], stbl);
                xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(tparams, alltp))
            } else if ((hn == "__xa_newtype_meta") && al_truthy(&(xa_nt_meta_form_p(f)))) {
                let st1 = xa_avl_put(concat("__typ_decl:", nth(1, f)), vec![None, nth(2, f), nth(3, f)], stbl);
                xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(xa_nt_plain_tps(nth(3, f), None), alltp))
            } else if (hn == "__xa_data_meta") {
                let tname = nth(1, f);
                let ntparams = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
                let tparams = (if pairp(tail(tail(tail(tail(tail(f)))))) { nth(5, f) } else { None });
                let st1 = xa_avl_put(concat("__typ_decl:", tname), vec![true, ntparams, tparams], stbl);
                xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(tparams, alltp))
            } else {
                xa_mac_collect_hdrs(tail(forms), stbl, alltp)
            }
        } else {
            xa_mac_collect_hdrs(tail(forms), stbl, alltp)
        }
    }
}

/// Pass 2 of type collection: validates struct fields and ADT variants against all headers and fills the macro table.
pub fn xa_mac_collect_bodies(forms: Val, stbl: Val) -> Val {
    if forms.is_none() {
        stbl
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = head(f).to_string();
            if al_truthy(&(xa_nt_carrier_p(f))) {
                xa_mac_collect_bodies(tail(forms), stbl)
            } else if ((hn == "defstruct") || (hn == "struct")) {
                let _pchk = if (al_truthy(&(xa_asm_proper_list_p(f))) && pairp(tail(f))) {
                    true
                } else {
                    panic!("{}", "Struct error: malformed struct form")
                };
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let nstr = nth(0, hinfo);
                let ntparams = nth(1, hinfo);
                let tparams = nth(2, hinfo);
                let tpset = xa_str_list_to_avl(tparams, None);
                let fields0 = xa_mac_struct_fields_in_with(f, stbl, tpset);
                let fields = xa_mac_rewrite_fields_type_promote(fields0, stbl, tpset, None);
                let _fchk = xa_mac_validate_fields(fields, "Struct error", nstr, None);
                let ftypes = xa_mac_struct_ftypes_in(fields, stbl, tpset, None);
                let isf64raw = (if (ntparams == 0) { xa_typ_all_f64_fields_p(ftypes) } else { None });
                let isi64raw = if al_truthy(&(isf64raw)) {
                    None
                } else {
                    (if (ntparams == 0) { xa_typ_all_i64_fields_p(ftypes) } else { None })
                };
                let rk = (if al_truthy(&(isf64raw)) { sym("f64") } else { (if al_truthy(&(isi64raw)) { sym("i64") } else { None }) });
                let tag = string_to_symbol(concat("__struct_", nstr));
                let nf = xa_list_len(fields);
                let st1 = xa_mac_mark_field_shad(nstr, fields, true, stbl);
                let st2 = (if rk.is_none() { st1 } else { xa_avl_put(concat("__struct_raw:", nstr), rk, st1) });
                xa_mac_collect_bodies(tail(forms), xa_avl_put(nstr, cons(tag, nf), st2))
            } else if (hn == "data") {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                let tname = nth(0, hinfo);
                let ntparams = nth(1, hinfo);
                let tparams = nth(2, hinfo);
                let tpset = xa_str_list_to_avl(tparams, None);
                let drec = tail(xa_avl_get(concat("__data_type:", tname), stbl));
                let base = nth(1, drec);
                let vres = xa_mac_data_build_vmeta_in(tname, tail(tail(f)), base, 0, None, None, stbl, tpset);
                let vmeta = head(vres);
                let rawvars = tail(vres);
                let __th_1 = stbl;
                let __th_2 = xa_avl_put(
                    concat("__data_type:", tname),
                    vec![tname, base, vmeta, ntparams, tparams, rawvars],
                    __th_1
                );
                let __th_3 = xa_mac_data_put_vars(vmeta, tname, base, vmeta, __th_2);
                xa_mac_collect_bodies(tail(forms), __th_3)
            } else {
                xa_mac_collect_bodies(tail(forms), stbl)
            }
        } else {
            xa_mac_collect_bodies(tail(forms), stbl)
        }
    }
}

/// Two-pass entry point collecting all `defstruct`/`struct`/`data` declarations before macro expansion.
pub fn xa_mac_collect_structs(forms: Val, stbl: Val) -> Val {
    let st1 = xa_mac_collect_hdrs(forms, stbl, None);
    xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, st1))
}

/// Extracts the ordered list of field name symbols from a struct or variant field-spec list.
pub fn xa_mac_struct_fnames(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        xa_mac_struct_fnames(tail(fields), cons(xa_mac_field_name(head(fields)), acc))
    }
}

/// Converts struct/variant field specs into typed formal parameters for the generated constructor.
pub fn xa_mac_struct_mk_params(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let sp = head(fields);
        let item = xa_ref_mk_param(sp);
        xa_mac_struct_mk_params(tail(fields), cons(item, acc))
    }
}

/// Rebuilds a struct around one replacement field so a functional updater never stores into a struct value,
/// which keeps the Wave-T12 write seal absolute: every `vec-set` / `put` into a declared type is rejected.
pub fn xa_mac_struct_update_fields(i: Val, count: Val, updated: Val, refop: Val, fts: Val, stbl: Val, acc: Val) -> Val {
    if (i > count) {
        reverse(acc)
    } else {
        xa_mac_struct_update_fields((i + 1), count, updated, refop, (if pairp(fts) { tail(fts) } else { None }), stbl, cons(
            if (i == updated) {
                sym("__xa_snv")
            } else {
                xa_nt_raw_read(refop, i, (if pairp(fts) { head(fts) } else { None }), stbl)
            },
            acc
        ))
    }
}

/// Wraps a generated struct/ADT function name with generic type parameters when `tpsyms` is non-empty.
pub fn xa_mac_gen_hdr(sym0: Val, tpsyms: Val) -> Val {
    if tpsyms.is_none() {
        sym0
    } else {
        cons(sym0, tpsyms)
    }
}

/// Collects the `!e` effect-parameter symbols of a generated type header, in declaration order.
pub fn xa_mac_gen_eff_syms(tpsyms: Val, acc: Val) -> Val {
    if tpsyms.is_none() {
        reverse(acc)
    } else {
        xa_mac_gen_eff_syms(tail(tpsyms), (if stringp(xa_eff_token_name(head(tpsyms))) { cons(head(tpsyms), acc) } else { acc }))
    }
}

/// Capability annotation a generated struct/ADT helper carries: the type's own effect parameters, so an
/// effect-carrying field may be constructed, read, or updated without `!dyn`; `nil` when there are none.
pub fn xa_mac_gen_caps(tpsyms: Val) -> Val {
    let es = xa_mac_gen_eff_syms(tpsyms, None);
    if es.is_none() {
        None
    } else if tail(es).is_none() {
        head(es)
    } else {
        es
    }
}

/// Builds one generated struct/ADT helper `defun` with a return type, inserting the effect-parameter
/// capability annotation only when the type declares effect parameters. Used for the helpers that BIND an
/// effect-carrying field value (constructors and updaters), whose parameter would otherwise escape into the
/// built value without a declared effect variable.
pub fn xa_mac_gen_defun(sym0: Val, tpsyms: Val, params: Val, rett: Val, body: Val) -> Val {
    let caps = xa_mac_gen_caps(tpsyms);
    if caps.is_none() {
        vec![sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, sym("->"), rett, body]
    } else {
        vec![sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, sym("->"), rett, caps, body]
    }
}

/// Builds one generated struct/ADT READER `defun` (a field accessor) with a return type and no capability
/// annotation: reading a field is pure even when the type carries effect parameters, so
/// `(def get-name ((r (Router !io))) -> str (Router-name r))` stays a pure function. The `!e` parameters stay
/// in the header so the field type may still name them, which keeps CALLING the extracted callback checked.
pub fn xa_mac_gen_defun_pure(sym0: Val, tpsyms: Val, params: Val, rett: Val, body: Val) -> Val {
    vec![sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, sym("->"), rett, body]
}

/// Generates typed `<struct>-<field>` accessor and `<struct>-with-<field>` updater `defun`s using raw or boxed
/// ops; the updater rebuilds the value with the type's constructor op rather than storing into it.
pub fn xa_mac_struct_field_fns(nstr: Val, ptsym: Val, tpsyms: Val, fields: Val, idx: Val, accop: Val, mkop: Val, tag: Val, nf: Val, allf: Val, stbl: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        let sp = head(fields);
        let fstr = string_downcase(xa_mac_field_name(sp).to_string());
        let accsym = string_to_symbol(concat(nstr, concat("-", fstr)));
        let updsym = string_to_symbol(concat(nstr, concat("-with-", fstr)));
        let hastyp = (pairp(sp) && pairp(tail(sp)));
        let accfn = if al_truthy(&(hastyp)) {
            xa_mac_gen_defun_pure(accsym, tpsyms, vec![vec![sym("__xa_sv"), ptsym]], xa_ref_acc_ret(sp), xa_nt_raw_read(accop, idx, sp, stbl))
        } else {
            vec![
                sym("defun"),
                xa_mac_gen_hdr(accsym, tpsyms),
                vec![vec![sym("__xa_sv"), ptsym]],
                vec![accop, sym("__xa_sv"), idx]
            ]
        };
        let upd_body = cons(
            mkop,
            cons(vec![sym("quote"), tag], xa_mac_struct_update_fields(1, nf, idx, accop, allf, stbl, None))
        );
        let updfn = if al_truthy(&(hastyp)) {
            xa_mac_gen_defun(updsym, tpsyms, vec![vec![sym("__xa_sv"), ptsym], xa_ref_upd_param(sp, sym("__xa_snv"))], ptsym, upd_body)
        } else {
            vec![
                sym("defun"),
                xa_mac_gen_hdr(updsym, tpsyms),
                vec![vec![sym("__xa_sv"), ptsym], sym("__xa_snv")],
                sym("->"),
                ptsym,
                upd_body
            ]
        };
        xa_mac_struct_field_fns(nstr, ptsym, tpsyms, tail(fields), (idx + 1), accop, mkop, tag, nf, allf, stbl, cons(updfn, cons(accfn, acc)))
    }
}

/// Expands `defstruct`/`struct` into `__xa_struct_meta`, constructor (raw-f64/raw-i64 when eligible),
/// predicate, and accessors.
pub fn xa_mac_expand_defstruct(form: Val, stbl: Val, acc: Val) -> Val {
    let hdr = nth(1, form);
    let hinfo = xa_parse_type_hdr(hdr, "Struct error");
    let nstr = nth(0, hinfo);
    let ntparams = nth(1, hinfo);
    let tparams = nth(2, hinfo);
    let tpsyms = (if pairp(hdr) { tail(hdr) } else { None });
    let tpset = xa_str_list_to_avl(tparams, None);
    let fields0 = xa_mac_struct_fields_in_with(form, stbl, tpset);
    let fields = xa_mac_rewrite_fields_type_promote(fields0, stbl, tpset, None);
    let tag = string_to_symbol(concat("__struct_", nstr));
    let nf = xa_list_len(fields);
    let fnames = xa_mac_struct_fnames(fields, None);
    let ftypes = xa_mac_struct_ftypes_in(fields, stbl, tpset, None);
    let rawftypes = xa_mac_struct_rawftypes(fields, None);
    let ptsym = hdr;
    let isf64raw = (if (ntparams == 0) { xa_typ_all_f64_fields_p(ftypes) } else { None });
    let isi64raw = if al_truthy(&(isf64raw)) {
        None
    } else {
        (if (ntparams == 0) { xa_typ_all_i64_fields_p(ftypes) } else { None })
    };
    let vrefop = xa_mac_bi_sym("vec-ref", stbl);
    let accop = (if al_truthy(&(isf64raw)) { sym("__xa_raw_f64_ref") } else { (if al_truthy(&(isi64raw)) { sym("__xa_raw_i64_ref") } else { vrefop }) });
    let mkop = (if al_truthy(&(isf64raw)) { sym("__xa_raw_f64_struct") } else { (if al_truthy(&(isi64raw)) { sym("__xa_raw_i64_struct") } else { xa_mac_bi_sym("vec", stbl) }) });
    let metafn = vec![sym("__xa_struct_meta"), nstr, nf, ftypes, ntparams, rawftypes, tparams];
    let mp = xa_split_mod_prefix(nstr);
    let mksym = string_to_symbol(concat(head(mp), concat("make-", tail(mp))));
    let predsym = string_to_symbol(concat(nstr, "-p"));
    let mkparams = xa_mac_struct_mk_params(fields, None);
    let mkbody = cons(mkop, cons(vec![sym("quote"), tag], fnames));
    let mkfn = xa_mac_gen_defun(mksym, tpsyms, mkparams, ptsym, mkbody);
    let predbody = (if al_truthy(&(isf64raw)) { vec![sym("__xa_raw_f64_struct_p"), sym("v"), nf, vec![sym("quote"), tag]] } else { (if al_truthy(&(isi64raw)) { vec![sym("__xa_raw_i64_struct_p"), sym("v"), nf, vec![sym("quote"), tag]] } else { vec![
        sym("and"),
        vec![sym("__xa_plain_vec_p"), sym("v")],
        vec![
            sym("and"),
            vec![xa_mac_bi_sym("fx=", stbl), vec![xa_mac_bi_sym("vec-len", stbl), sym("v")], (nf + 1)],
            vec![xa_mac_bi_sym("eq", stbl), vec![vrefop, sym("v"), 0], vec![sym("quote"), tag]]
        ]
    ] }) });
    let predfn = vec![sym("defun"), predsym, vec![sym("v")], sym("->"), sym("bool"), predbody];
    xa_mac_struct_field_fns(nstr, ptsym, tpsyms, fields, 1, accop, mkop, tag, nf, fields, stbl, cons(predfn, cons(mkfn, cons(metafn, acc))))
}

/// Generates tag-and-length-checked `<variant>-<field>` accessor `defun`s for each field of an ADT variant.
pub fn xa_mac_data_field_fns(vname: Val, tsym: Val, tpsyms: Val, tagk: Val, nf: Val, fspecs: Val, idx: Val, tpset: Val, stbl: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        acc
    } else {
        let sp = head(fspecs);
        let fstr = string_downcase(xa_mac_field_name(sp).to_string());
        let accsym = string_to_symbol(concat(vname, concat("-", fstr)));
        let ftyp = xa_mac_field_type_in(sp, None, tpset);
        let rawt = (if (pairp(sp) && pairp(tail(sp))) { nth(1, sp) } else { None });
        let istv = (
            (!tpset.is_none()) &&
            (symbolp(rawt) && (!((xa_sb_has_p(string_downcase(rawt.to_string()), tpset)).is_none())))
        );
        let hastyp = if pairp(sp) {
            if pairp(tail(sp)) {
                (if (!(ftyp == 0)) { true } else { (if al_truthy(&(istv)) { istv } else { pairp(rawt) }) })
            } else {
                None
            }
        } else {
            None
        };
        let vrefop = xa_mac_bi_sym("vec-ref", stbl);
        let chk = vec![
            sym("if"),
            vec![
                sym("and"),
                vec![xa_mac_bi_sym("vecp", stbl), sym("__xa_sx")],
                vec![
                    sym("and"),
                    vec![xa_mac_bi_sym("fx=", stbl), vec![xa_mac_bi_sym("vec-len", stbl), sym("__xa_sx")], (nf + 1)],
                    vec![xa_mac_bi_sym("eq", stbl), vec![vrefop, sym("__xa_sx"), 0], tagk]
                ]
            ],
            vec![vrefop, sym("__xa_sx"), idx],
            vec![sym("__xa_b_error"), concat("ADT accessor tag mismatch: ", concat(vname, concat("-", fstr)))]
        ];
        let accfn = if al_truthy(&(hastyp)) {
            xa_mac_gen_defun_pure(accsym, tpsyms, vec![vec![sym("__xa_sx"), tsym]], xa_ref_acc_ret(sp), chk)
        } else {
            vec![sym("defun"), xa_mac_gen_hdr(accsym, tpsyms), vec![vec![sym("__xa_sx"), tsym]], chk]
        };
        xa_mac_data_field_fns(vname, tsym, tpsyms, tagk, nf, tail(fspecs), (idx + 1), tpset, stbl, cons(accfn, acc))
    }
}

/// Generates variant constructors, `<variant>-p` predicates, and field accessors for all variants of an ADT.
pub fn xa_mac_data_expand_vars(vars: Val, tsym: Val, tpsyms: Val, base: Val, idx: Val, tpset: Val, stbl: Val, acc: Val) -> Val {
    if vars.is_none() {
        acc
    } else {
        let v = head(vars);
        let vname = (if symbolp(v) { string_downcase(v.to_string()) } else { string_downcase(head(v).to_string()) });
        let fspecs0 = (if symbolp(v) { None } else { tail(v) });
        let fspecs = xa_mac_rewrite_fields_type_promote(fspecs0, stbl, tpset, None);
        let tagk = (base + idx);
        let m = xa_list_len(fspecs);
        let fnames = xa_mac_struct_fnames(fspecs, None);
        let mkparams = xa_mac_struct_mk_params(fspecs, None);
        let vsym = string_to_symbol(vname);
        let vpredsym = string_to_symbol(concat(vname, "-p"));
        let mkbody = if (m == 0) {
            vec![sym("__xa_vec_lit"), tagk]
        } else {
            cons(xa_mac_bi_sym("vec", stbl), cons(tagk, fnames))
        };
        let mkfn = xa_mac_gen_defun(vsym, tpsyms, mkparams, tsym, mkbody);
        let vpredfn = vec![
            sym("defun"),
            vpredsym,
            vec![sym("x")],
            sym("->"),
            sym("bool"),
            vec![
                sym("if"),
                vec![xa_mac_bi_sym("vecp", stbl), sym("x")],
                vec![
                    sym("if"),
                    vec![xa_mac_bi_sym("fx=", stbl), vec![xa_mac_bi_sym("vec-len", stbl), sym("x")], (m + 1)],
                    vec![xa_mac_bi_sym("eq", stbl), vec![xa_mac_bi_sym("vec-ref", stbl), sym("x"), 0], tagk],
                    None
                ],
                None
            ]
        ];
        let acc1 = xa_mac_data_field_fns(vname, tsym, tpsyms, tagk, m, fspecs, 1, tpset, stbl, cons(vpredfn, cons(mkfn, acc)));
        xa_mac_data_expand_vars(tail(vars), tsym, tpsyms, base, (idx + 1), tpset, stbl, acc1)
    }
}

/// Expands a `data` ADT declaration into `__xa_data_meta`, tag-range predicate `<type>-p`, and all variant helpers.
pub fn xa_mac_expand_data(form: Val, stbl: Val, acc: Val) -> Val {
    let hdr = nth(1, form);
    let hinfo = xa_parse_type_hdr(hdr, "Data error");
    let tname = nth(0, hinfo);
    let dhit = xa_avl_get(concat("__data_type:", tname), stbl);
    let drec = tail(dhit);
    let base = nth(1, drec);
    let vmeta = nth(2, drec);
    let ntparams = nth(3, drec);
    let tparams = nth(4, drec);
    let tpsyms = (if pairp(hdr) { tail(hdr) } else { None });
    let rawvars = nth(5, drec);
    let tpset = xa_str_list_to_avl(tparams, None);
    let nvars = xa_list_len(vmeta);
    let tsym = hdr;
    let predsym = string_to_symbol(concat(tname, "-p"));
    let metafn = vec![sym("__xa_data_meta"), tname, base, vmeta, ntparams, tparams, rawvars];
    let geop = xa_mac_bi_sym(">=", stbl);
    let predfn = vec![
        sym("defun"),
        predsym,
        vec![sym("x")],
        sym("->"),
        sym("bool"),
        vec![
            sym("if"),
            vec![xa_mac_bi_sym("vecp", stbl), sym("x")],
            vec![
                sym("if"),
                vec![geop, vec![xa_mac_bi_sym("vec-len", stbl), sym("x")], 1],
                vec![
                    sym("let"),
                    vec![vec![sym("__dt"), vec![xa_mac_bi_sym("vec-ref", stbl), sym("x"), 0]]],
                    vec![
                        sym("if"),
                        vec![xa_mac_bi_sym("numberp", stbl), sym("__dt")],
                        vec![
                            sym("if"),
                            vec![geop, sym("__dt"), base],
                            vec![xa_mac_bi_sym("<", stbl), sym("__dt"), (base + nvars)],
                            None
                        ],
                        None
                    ]
                ],
                None
            ],
            None
        ]
    ];
    xa_mac_data_expand_vars(tail(tail(form)), tsym, tpsyms, base, 0, tpset, stbl, cons(predfn, cons(metafn, acc)))
}

