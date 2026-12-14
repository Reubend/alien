// [Alien pure view (rust) | 212 fns, 0 structs | 1 effectful]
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

/// Construct a normalized extern-c declaration record: (extern-c alien-name c-sym params-typed ret-type).
pub fn xa_ffi_mk_extern(alien_name: Val, c_sym: Val, params_typed: Val, ret_type: Val) -> Val {
    vec![sym("extern-c"), alien_name, c_sym, params_typed, ret_type]
}

/// Construct a normalized export-c declaration record: (export-c c-sym alien-fn params-typed ret-type [on-error]).
pub fn xa_ffi_mk_export(c_sym: Val, alien_fn: Val, params_typed: Val, ret_type: Val) -> Val {
    vec![sym("export-c"), c_sym, alien_fn, params_typed, ret_type]
}

/// Construct a normalized export-c declaration record with an optional non-zero integer error sentinel at slot 5.
pub fn xa_ffi_mk_export_err(c_sym: Val, alien_fn: Val, params_typed: Val, ret_type: Val, on_error: Val) -> Val {
    if (on_error.is_none() || (on_error == 0)) {
        vec![sym("export-c"), c_sym, alien_fn, params_typed, ret_type]
    } else {
        vec![sym("export-c"), c_sym, alien_fn, params_typed, ret_type, on_error]
    }
}

/// Return the Alien-side binding name of an extern-c declaration.
pub fn xa_ffi_ext_alien_name(d: Val) -> Val {
    nth(1, d)
}

/// Return the logical C linker symbol name of an extern-c declaration.
pub fn xa_ffi_ext_c_sym(d: Val) -> Val {
    nth(2, d)
}

/// Return the typed parameter list ((name . ffi-ty) ...) of an extern-c declaration.
pub fn xa_ffi_ext_params(d: Val) -> Val {
    nth(3, d)
}

/// Return the FFI return type string of an extern-c declaration.
pub fn xa_ffi_ext_ret(d: Val) -> Val {
    nth(4, d)
}

/// Return the logical C linker symbol name of an export-c declaration.
pub fn xa_ffi_exp_c_sym(d: Val) -> Val {
    nth(1, d)
}

/// Return the target Alien function name of an export-c declaration.
pub fn xa_ffi_exp_alien_fn(d: Val) -> Val {
    nth(2, d)
}

/// Return the typed parameter list ((name . ffi-ty) ...) of an export-c declaration.
pub fn xa_ffi_exp_params(d: Val) -> Val {
    nth(3, d)
}

/// Return the FFI return type string of an export-c declaration.
pub fn xa_ffi_exp_ret(d: Val) -> Val {
    nth(4, d)
}

/// Return the compile-time integer error sentinel of an export-c declaration (default 0).
pub fn xa_ffi_exp_on_error(d: Val) -> Val {
    let t5 = tail(tail(tail(tail(tail(d)))));
    if pairp(t5) {
        head(t5)
    } else {
        0
    }
}

/// Check whether an ASCII byte code is a valid C identifier leading character (`A-Z`, `a-z`, `_`).
pub fn xa_ffi_c_ident_start_p(c: Val) -> Val {
    (((c >= 65) && (c <= 90)) || (((c >= 97) && (c <= 122)) || (c == 95)))
}

/// Check whether an ASCII byte code is a valid C identifier continuation character (`A-Z`, `a-z`, `0-9`, `_`).
pub fn xa_ffi_c_ident_cont_p(c: Val) -> Val {
    al_or(xa_ffi_c_ident_start_p(c), || ((c >= 48) && (c <= 57)))
}

/// Tail-recursively verify every character in `s` from index `i` to `n` is a valid C identifier continuation.
pub fn xa_ffi_c_ident_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_ffi_c_ident_cont_p(al_at(s, i)))) {
        xa_ffi_c_ident_loop(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Return true when `s` is a non-empty string matching `^[A-Za-z_][A-Za-z0-9_]*$`.
pub fn xa_ffi_c_ident_p(s: Val) -> Val {
    if (stringp(s).is_none() || (s.len() == 0)) {
        None
    } else if al_truthy(&(xa_ffi_c_ident_start_p(al_at(s, 0)))) {
        xa_ffi_c_ident_loop(s, 1, s.len())
    } else {
        None
    }
}

/// Return the first internal linker namespace matched by a C symbol spelling, or nil.
pub fn xa_ffi_internal_sym_prefix(s: Val, prefixes: Val) -> Val {
    if prefixes.is_none() {
        None
    } else {
        let p = head(prefixes);
        if ((s.len() >= p.len()) &&
            ((&s[0..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == p)) {
            p
        } else {
            xa_ffi_internal_sym_prefix(s, tail(prefixes))
        }
    }
}

/// Keep foreign declarations distinct from backend/runtime symbols, including after target mangling; a symbol in the
/// rt_/xa_/acr_ runtime namespaces also names that namespace in the diagnostic.
pub fn xa_ffi_check_c_symbol_namespace(s: Val) -> Val {
    let p = xa_ffi_internal_sym_prefix(s, vec![
        "__alien_",
        "__xa_",
        "rt_",
        "xfn_",
        "xclo_",
        "xstr_",
        "xsym_",
        "xsymn_",
        "xbig_",
        "xbign_",
        "xen_",
        "xq_"
    ]);
    let ip = xa_ffi_internal_prefix(s);
    if p.is_none() {
        true
    } else if ip.is_none() {
        panic!("{}", concat("FFI error: C symbol uses reserved internal prefix ", concat(p, concat(": ", s))));
    } else {
        panic!("{}", concat("FFI error: C symbol uses reserved internal prefix ", concat(p, concat(": ", concat(s, concat(" (the internal runtime namespace ", concat(ip, ")")))))));
    }
}

/// Return true when `--lib-prefix` is empty or a valid C identifier.
pub fn xa_ffi_lib_prefix_valid_p(pfx: Val) -> Val {
    if stringp(pfx) {
        (if (pfx.len() == 0) { true } else { xa_ffi_c_ident_p(pfx) })
    } else {
        None
    }
}

/// Tail-recursively compute the length of a proper list, returning -1 for improper lists.
pub fn xa_ffi_list_len_loop(xs: Val, n: Val) -> Val {
    if xs.is_none() {
        n
    } else if pairp(xs) {
        xa_ffi_list_len_loop(tail(xs), al_wrap((n + 1)))
    } else {
        -1
    }
}

/// Return the length of proper list `xs`, or -1 if `xs` is improper.
pub fn xa_ffi_list_len(xs: Val) -> Val {
    xa_ffi_list_len_loop(xs, 0)
}

/// Test whether string `s` appears in string list `xs`.
pub fn xa_ffi_str_in_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xa_ffi_str_in_p(s, tail(xs))
    }
}

/// Normalize an FFI type token to its ABI spelling, including `int` as an alias for `i64`.
pub fn xa_ffi_type_tok(x: Val) -> Val {
    let ty = (if symbolp(x) { string_downcase(x.to_string()) } else { (if stringp(x) { string_downcase(x) } else { None }) });
    if (ty == "int") {
        "i64"
    } else {
        ty
    }
}

/// Return true when `ty` is in the closed atomic FFI parameter type subset (excludes `void` and `c-fn`).
pub fn xa_ffi_atomic_param_type_valid_p(ty: Val) -> Val {
    (
        stringp(ty) &&
        (
            (ty == "i64") ||
            (
                (ty == "u64") ||
                (
                    (ty == "i32") ||
                    (
                        (ty == "u32") ||
                        (
                            (ty == "f64") ||
                            (
                                (ty == "f32") ||
                                (
                                    (ty == "bool") ||
                                    ((ty == "c-ptr") || ((ty == "c-str") || ((ty == "c-bytes") || (ty == "c-mut-bytes"))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Return true when `ty` is a valid FFI parameter type (atomic or structured `c-fn` callback).
pub fn xa_ffi_param_type_valid_p(ty: Val) -> Val {
    al_or(xa_ffi_atomic_param_type_valid_p(ty), || xa_ffi_c_fn_ty_p(ty))
}

/// Return true when `ty` is in the closed FFI return type subset (excludes `c-str` and `c-fn`).
pub fn xa_ffi_ret_type_valid_p(ty: Val) -> Val {
    (
        stringp(ty) &&
        (
            (ty == "i64") ||
            (
                (ty == "u64") ||
                (
                    (ty == "i32") ||
                    (
                        (ty == "u32") ||
                        ((ty == "f64") || ((ty == "f32") || ((ty == "bool") || ((ty == "c-ptr") || (ty == "void")))))
                    )
                )
            )
        )
    )
}

/// Return the parameter list `((name . ffi-ty) ...)` of a structured `(c-fn ...)` type AST.
pub fn xa_ffi_c_fn_params(fty: Val) -> Val {
    nth(1, fty)
}

/// Return the return type string of a structured `(c-fn ...)` type AST.
pub fn xa_ffi_c_fn_ret(fty: Val) -> Val {
    nth(2, fty)
}

/// Return true when raw S-expression `x` has head symbol `c-fn` (case-insensitive).
pub fn xa_ffi_raw_c_fn_form_p(x: Val) -> Val {
    (pairp(x) && (symbolp(head(x)) && (string_downcase(head(x).to_string()) == "c-fn")))
}

/// Return true when FFI type `ty` is passed/returned in a floating-point register (`f64` or `f32`).
pub fn xa_ffi_type_is_fpr_p(ty: Val) -> Val {
    (stringp(ty) && ((ty == "f64") || (ty == "f32")))
}

/// Map an FFI boundary type (atomic string or `c-fn`) to its gradual-type normal form. Only `i32`/`u32` values always
/// fit the 61-bit fixnum `1` (int/i64); `i64`, `u64`, `c-ptr` and `c-fn` words marshal to a BigInt outside
/// [-2^60, 2^60-1], so they normalize to `0` (any) and never get a fixnum guard; else `"f64"`, `"bool"`, `"str"`.
pub fn xa_ffi_type_to_alien_norm(ty: Val) -> Val {
    if al_truthy(&(xa_ffi_c_fn_ty_p(ty))) {
        0
    } else if ((ty == "i32") || (ty == "u32")) {
        1
    } else if ((ty == "f64") || (ty == "f32")) {
        "f64"
    } else if (ty == "bool") {
        "bool"
    } else if ((ty == "c-str") || (ty == "c-bytes")) {
        "str"
    } else if (ty == "c-mut-bytes") {
        "mut-bytes"
    } else {
        0
    }
}

/// Extract the lowercased atomic raw type symbol string from `raw-ty`, or nil if absent/compound.
pub fn xa_ffi_raw_type_atom(raw_ty: Val) -> Val {
    if raw_ty.is_none() {
        None
    } else if symbolp(raw_ty) {
        string_downcase(raw_ty.to_string())
    } else if stringp(raw_ty) {
        string_downcase(raw_ty)
    } else {
        None
    }
}

/// Check exact §3.2 Alien type compatibility between an FFI boundary type and an Alien param/return annotation. `any`,
/// unannotated, and exact `int` (`norm-ty = "int"`) targets carry the full 64-bit range of `i64`/`u64`/`c-ptr` (BigInt
/// outside the fixnum range); `i64` and `fixnum` (`norm-ty = 1`) are the 61-bit checked form, rejected for `u64`/`c-ptr`.
pub fn xa_ffi_alien_type_compat_p(ffi_ty: Val, norm_ty: Val, raw_ty: Val, is_ret_p: Val) -> Val {
    let ratom = xa_ffi_raw_type_atom(raw_ty);
    if (al_truthy(&(is_ret_p)) && (ffi_ty == "void")) {
        true
    } else if ((norm_ty == 0) && (ratom.is_none() || (ratom == "any"))) {
        true
    } else if (ffi_ty == "i64") {
        (
            ((norm_ty == 1) || (norm_ty == "int")) &&
            (ratom.is_none() || ((ratom == "int") || ((ratom == "i64") || (ratom == "fixnum"))))
        )
    } else if ((ffi_ty == "u64") || (ffi_ty == "c-ptr")) {
        ((norm_ty == "int") && (ratom.is_none() || (ratom == "int")))
    } else if ((ffi_ty == "i32") || (ffi_ty == "u32")) {
        (
            ((norm_ty == 1) || (norm_ty == "int")) &&
            (ratom.is_none() || ((ratom == "i64") || ((ratom == "int") || (ratom == "fixnum"))))
        )
    } else if ((ffi_ty == "f64") || (ffi_ty == "f32")) {
        (norm_ty == "f64")
    } else if (ffi_ty == "bool") {
        (norm_ty == "bool")
    } else if ((ffi_ty == "c-str") || (ffi_ty == "c-bytes")) {
        (norm_ty == "str")
    } else if (ffi_ty == "c-mut-bytes") {
        (norm_ty == "mut-bytes")
    } else {
        None
    }
}

/// Parse and validate a structured `(c-fn ((p0 ty0) ...) -> ret-ty)` callback type (non-nested atomic members only in v2.0).
pub fn xa_ffi_parse_c_fn_type(raw: Val, ctx: Val) -> Val {
    if (pairp(raw).is_none() || (!(xa_ffi_list_len(raw) == 4))) {
        panic!("{}", concat("FFI error in ", concat(ctx, ": c-fn type requires (c-fn ((p0 ty0) ...) -> ret-ty)")));
    } else {
        let raw_ps = nth(1, raw);
        let arrow = nth(2, raw);
        let raw_ret = nth(3, raw);
        if (xa_ffi_list_len(raw_ps) < 0) {
            panic!("{}", concat("FFI error in ", concat(ctx, ": c-fn parameter list must be a proper list")));
        } else if (xa_ffi_list_len(raw_ps) > 16) {
            panic!("{}", concat("FFI error in ", concat(ctx, ": c-fn has too many parameters (max 16)")));
        } else if (symbolp(arrow).is_none() || (!(arrow.to_string() == "->"))) {
            panic!("{}", concat("FFI error in ", concat(ctx, ": c-fn expected -> before return type")));
        } else if al_truthy(&(xa_ffi_raw_c_fn_form_p(raw_ret))) {
            panic!("{}", concat("FFI error in ", concat(ctx, ": nested c-fn return types are not supported in v2.0")));
        } else {
            let ps = xa_ffi_parse_params_loop_opts(raw_ps, None, None, concat(ctx, " c-fn"), None, true);
            let rty = xa_ffi_type_tok(raw_ret);
            if ((rty == "c-str") || (rty == "c-bytes") || (rty == "c-mut-bytes")) {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": ", concat(rty, " is param-only and disallowed as c-fn return type")))));
            } else if xa_ffi_ret_type_valid_p(rty).is_none() {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": invalid c-fn return type ", raw_ret.to_string()))));
            } else {
                vec![sym("c-fn"), ps, rty]
            }
        }
    }
}

/// Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)`, optionally allowing `c-fn`.
pub fn xa_ffi_parse_params_loop_opts(ps: Val, seen: Val, acc: Val, ctx: Val, allow_cfn: Val, in_cfn: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        if (pairp(p).is_none() || (!(xa_ffi_list_len(p) == 2)) || symbolp(head(p)).is_none()) {
            panic!("{}", concat("FFI error in ", concat(ctx, ": parameter must be (name type)")));
        } else {
            let pnm = head(p).to_string();
            let raw_ty = nth(1, p);
            if al_truthy(&(xa_ffi_str_in_p(pnm, seen))) {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": duplicate parameter name ", pnm))));
            } else if al_truthy(&(xa_ffi_raw_c_fn_form_p(raw_ty))) {
                if al_truthy(&(in_cfn)) {
                    panic!("{}", concat("FFI error in ", concat(ctx, ": nested c-fn callback types are not supported in v2.0")));
                } else if allow_cfn.is_none() {
                    panic!("{}", concat("FFI error in ", concat(ctx, ": c-fn callback types are only allowed in extern-c parameters in v2.0")));
                } else {
                    let cfn = xa_ffi_parse_c_fn_type(raw_ty, ctx);
                    xa_ffi_parse_params_loop_opts(tail(ps), cons(pnm, seen), cons(cons(pnm, cfn), acc), ctx, allow_cfn, in_cfn)
                }
            } else {
                let ty = xa_ffi_type_tok(raw_ty);
                if (ty == "void") {
                    panic!("{}", concat("FFI error in ", concat(ctx, ": void is only allowed as a return type")));
                } else if (((ty == "c-bytes") || (ty == "c-mut-bytes")) &&
                    (al_truthy(&(allow_cfn)) || al_truthy(&(in_cfn)))) {
                    panic!("{}", concat("FFI error in ", concat(ctx, concat(": ", concat(ty, " is only supported in export-c parameters in v1")))));
                } else if xa_ffi_atomic_param_type_valid_p(ty).is_none() {
                    panic!("{}", concat("FFI error in ", concat(ctx, concat(": invalid FFI parameter type ", raw_ty.to_string()))));
                } else {
                    xa_ffi_parse_params_loop_opts(tail(ps), cons(pnm, seen), cons(cons(pnm, ty), acc), ctx, allow_cfn, in_cfn)
                }
            }
        }
    }
}

/// Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)` (atomic types only).
pub fn xa_ffi_parse_params_loop(ps: Val, seen: Val, acc: Val, ctx: Val) -> Val {
    xa_ffi_parse_params_loop_opts(ps, seen, acc, ctx, None, None)
}

/// Return true when downcased name `low` is a special form, a definition or reader form, or a reserved keyword (`if`,
/// `let`, `quote`, `lambda`, `setq`, `while`, `def`, `defmacro`, `match`, `fn`, ...): such a form is dispatched before
/// any call, so an extern-c binding of that name could never be called.
pub fn xa_ffi_special_form_name_p(low: Val) -> Val {
    xa_ffi_str_in_p(low, vec![
        "quote",
        "quasiquote",
        "unquote",
        "unquote-splicing",
        "if",
        "cond",
        "case",
        "match",
        "recv-match",
        "let",
        "let*",
        "par-let",
        "mv-let",
        "bind",
        "lambda",
        "fn",
        "progn",
        "and",
        "or",
        "def",
        "def-",
        "defun",
        "defun-local",
        "defmacro",
        "struct",
        "defstruct",
        "data",
        "module",
        "import",
        "export",
        "setq",
        "defvar",
        "while",
        "with-arena",
        "catch-return",
        "return-val",
        "values",
        "future",
        "->>",
        "extern-c",
        "export-c",
        "ffi-callback"
    ])
}

/// Parse and validate a top-level `(extern-c alien-name "c_sym" ((p0 ty0) ...) -> ret-ty)` form.
pub fn xa_ffi_parse_extern(form: Val) -> Val {
    if (pairp(form).is_none() || (!(xa_ffi_list_len(form) == 6))) {
        panic!("{}", "FFI error: extern-c requires (extern-c alien-name \"c_sym\" ((p0 ty0) ...) -> ret-ty)");
    } else {
        let aname_sym = nth(1, form);
        let c_sym = nth(2, form);
        let raw_ps = nth(3, form);
        let arrow = nth(4, form);
        let raw_ret = nth(5, form);
        if (symbolp(aname_sym).is_none() || aname_sym.is_none() || al_eq(aname_sym, true)) {
            panic!("{}", "FFI error: extern-c alien-name must be a non-reserved symbol");
        } else if (string_downcase(aname_sym.to_string()) == "ffi-callback") {
            panic!("{}", "FFI error: extern-c alien-name ffi-callback is a reserved form");
        } else if al_truthy(&(xa_ffi_special_form_name_p(string_downcase(aname_sym.to_string())))) {
            panic!("{}", concat("FFI error: extern-c alien-name ", concat(aname_sym.to_string(), " is a special form or reserved keyword (the form would shadow every call)")));
        } else if al_truthy(&({
            let low = string_downcase(aname_sym.to_string());
            (
                (low.len() >= 5) &&
                ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
            )
        })) {
            panic!("{}", concat("FFI error: extern-c alien-name cannot start with __xa_: ", aname_sym.to_string()));
        } else if xa_ffi_c_ident_p(c_sym).is_none() {
            panic!("{}", concat("FFI error: extern-c C symbol must be a valid C identifier: ", c_sym.to_string()));
        } else if (xa_ffi_list_len(raw_ps) < 0) {
            panic!("{}", concat("FFI error in extern-c ", concat(aname_sym.to_string(), ": parameter list must be a proper list")));
        } else if (xa_ffi_list_len(raw_ps) > 16) {
            panic!("{}", concat("FFI error in extern-c ", concat(aname_sym.to_string(), concat(": too many parameters (", concat(xa_ffi_list_len(raw_ps).to_string(), ", max 16)")))));
        } else if (symbolp(arrow).is_none() || (!(arrow.to_string() == "->"))) {
            panic!("{}", concat("FFI error in extern-c ", concat(aname_sym.to_string(), ": expected -> before return type")));
        } else if al_truthy(&(xa_ffi_raw_c_fn_form_p(raw_ret))) {
            panic!("{}", concat("FFI error in extern-c ", concat(aname_sym.to_string(), ": c-fn is not allowed as a return type in v2.0")));
        } else {
            let _ns = xa_ffi_check_c_symbol_namespace(c_sym);
            let ctx = concat("extern-c ", aname_sym.to_string());
            let params = xa_ffi_parse_params_loop_opts(raw_ps, None, None, ctx, true, None);
            let rty = xa_ffi_type_tok(raw_ret);
            if ((rty == "c-str") || (rty == "c-bytes") || (rty == "c-mut-bytes")) {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": ", concat(rty, " is param-only and disallowed as return type in v1")))));
            } else if xa_ffi_ret_type_valid_p(rty).is_none() {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": invalid FFI return type ", raw_ret.to_string()))));
            } else {
                xa_ffi_mk_extern(aname_sym.to_string(), c_sym, params, rty)
            }
        }
    }
}

/// Return true when FFI return type `rty` supports a custom integer/pointer `:on-error` sentinel.
pub fn xa_ffi_on_error_ret_valid_p(rty: Val) -> Val {
    (
        stringp(rty) &&
        ((rty == "i64") || ((rty == "u64") || ((rty == "i32") || ((rty == "u32") || (rty == "c-ptr")))))
    )
}

/// Return true when integer `v` fits in the exact signed or unsigned range of FFI return type `rty`.
pub fn xa_ffi_on_error_in_range_p(rty: Val, v: Val) -> Val {
    if (rty == "i32") {
        ((v >= -2147483648) && (v <= 2147483647))
    } else if (rty == "u32") {
        ((v >= 0) && (v <= 4294967295))
    } else if (rty == "i64") {
        ((v >= -9223372036854775808) && (v <= 9223372036854775807))
    } else if ((rty == "u64") || (rty == "c-ptr")) {
        ((v >= 0) && (v <= 18446744073709551615i128))
    } else {
        None
    }
}

/// Validate the optional trailing `:on-error <const-int>` clause of an 8-element `export-c` form.
pub fn xa_ffi_parse_export_on_error(form: Val, ctx: Val, rty: Val) -> Val {
    let kw = nth(6, form);
    let val = nth(7, form);
    if (symbolp(kw).is_none() || (!(string_downcase(kw.to_string()) == ":on-error"))) {
        panic!("{}", concat("FFI error in ", concat(ctx, concat(": unknown export-c option ", concat(kw.to_string(), " (expected :on-error <const-int>)")))));
    } else if xa_ffi_on_error_ret_valid_p(rty).is_none() {
        panic!("{}", concat("FFI error in ", concat(ctx, concat(": :on-error is only allowed on integer/pointer return types (i64, int, u64, i32, u32, c-ptr), not ", rty))));
    } else if (numberp(val).is_none() || f64p(val)) {
        panic!("{}", concat("FFI error in ", concat(ctx, concat(": :on-error value must be a compile-time integer literal, got ", val.to_string()))));
    } else if (xa_ffi_on_error_in_range_p(rty, val)).is_none() {
        panic!("{}", concat("FFI error in ", concat(ctx, concat(": :on-error value ", concat(val.to_string(), concat(" is out of range for return type ", rty))))));
    } else {
        val
    }
}

/// Parse and validate a top-level `(export-c "c_sym" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])` form.
pub fn xa_ffi_parse_export(form: Val) -> Val {
    let flen = (if pairp(form) { xa_ffi_list_len(form) } else { -1 });
    if (!((flen == 6) || (flen == 8))) {
        panic!("{}", "FFI error: export-c requires (export-c \"c_sym\" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])");
    } else {
        let c_sym = nth(1, form);
        let afn_sym = nth(2, form);
        let raw_ps = nth(3, form);
        let arrow = nth(4, form);
        let raw_ret = nth(5, form);
        if xa_ffi_c_ident_p(c_sym).is_none() {
            panic!("{}", concat("FFI error: export-c C symbol must be a valid C identifier: ", c_sym.to_string()));
        } else if (symbolp(afn_sym).is_none() || afn_sym.is_none() || al_eq(afn_sym, true)) {
            panic!("{}", "FFI error: export-c target function must be a non-reserved symbol");
        } else if (xa_ffi_list_len(raw_ps) < 0) {
            panic!("{}", concat("FFI error in export-c ", concat(c_sym, ": parameter list must be a proper list")));
        } else if (xa_ffi_list_len(raw_ps) > 16) {
            panic!("{}", concat("FFI error in export-c ", concat(c_sym, concat(": too many parameters (", concat(xa_ffi_list_len(raw_ps).to_string(), ", max 16)")))));
        } else if (symbolp(arrow).is_none() || (!(arrow.to_string() == "->"))) {
            panic!("{}", concat("FFI error in export-c ", concat(c_sym, ": expected -> before return type")));
        } else if al_truthy(&(xa_ffi_raw_c_fn_form_p(raw_ret))) {
            panic!("{}", concat("FFI error in export-c ", concat(c_sym, ": c-fn is not allowed as a return type in v2.0")));
        } else {
            let _ns = xa_ffi_check_c_symbol_namespace(c_sym);
            let ctx = concat("export-c ", c_sym);
            let params = xa_ffi_parse_params_loop_opts(raw_ps, None, None, ctx, None, None);
            let rty = xa_ffi_type_tok(raw_ret);
            if ((rty == "c-str") || (rty == "c-bytes") || (rty == "c-mut-bytes")) {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": ", concat(rty, " is param-only and disallowed as return type in v1")))));
            } else if xa_ffi_ret_type_valid_p(rty).is_none() {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": invalid FFI return type ", raw_ret.to_string()))));
            } else {
                let on_err = (if (flen == 8) { xa_ffi_parse_export_on_error(form, ctx, rty) } else { 0 });
                xa_ffi_mk_export_err(c_sym, afn_sym.to_string(), params, rty, on_err)
            }
        }
    }
}

/// Parse and validate a compile-time `(ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)` expression form.
pub fn xa_ffi_parse_callback(form: Val) -> Val {
    if (pairp(form).is_none() || (!(xa_ffi_list_len(form) == 5))) {
        panic!("{}", "FFI error: ffi-callback requires (ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)");
    } else {
        let afn_sym = nth(1, form);
        let raw_ps = nth(2, form);
        let arrow = nth(3, form);
        let raw_ret = nth(4, form);
        if (pairp(afn_sym) &&
            symbolp(head(afn_sym)) &&
            (string_downcase(head(afn_sym).to_string()) == "lambda")) {
            panic!("{}", "FFI error: ffi-callback target must be a top-level def function (lambdas/closures are not allowed)");
        } else if (symbolp(afn_sym).is_none() || afn_sym.is_none() || al_eq(afn_sym, true)) {
            panic!("{}", "FFI error: ffi-callback target must be a top-level def function symbol");
        } else if (xa_ffi_list_len(raw_ps) < 0) {
            panic!("{}", concat("FFI error in ffi-callback ", concat(afn_sym.to_string(), ": parameter list must be a proper list")));
        } else if (xa_ffi_list_len(raw_ps) > 16) {
            panic!("{}", concat("FFI error in ffi-callback ", concat(afn_sym.to_string(), concat(": too many parameters (", concat(xa_ffi_list_len(raw_ps).to_string(), ", max 16)")))));
        } else if (symbolp(arrow).is_none() || (!(arrow.to_string() == "->"))) {
            panic!("{}", concat("FFI error in ffi-callback ", concat(afn_sym.to_string(), ": expected -> before return type")));
        } else if al_truthy(&(xa_ffi_raw_c_fn_form_p(raw_ret))) {
            panic!("{}", concat("FFI error in ffi-callback ", concat(afn_sym.to_string(), ": c-fn is not allowed as a return type in v2.0")));
        } else {
            let ctx = concat("ffi-callback ", afn_sym.to_string());
            let params = xa_ffi_parse_params_loop_opts(raw_ps, None, None, ctx, None, true);
            let rty = xa_ffi_type_tok(raw_ret);
            if ((rty == "c-str") || (rty == "c-bytes") || (rty == "c-mut-bytes")) {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": ", concat(rty, " is param-only and disallowed as return type in v1")))));
            } else if xa_ffi_ret_type_valid_p(rty).is_none() {
                panic!("{}", concat("FFI error in ", concat(ctx, concat(": invalid FFI return type ", raw_ret.to_string()))));
            } else {
                vec![sym("ffi-callback"), afn_sym.to_string(), params, rty]
            }
        }
    }
}

/// Tail-recursively count GPR and FPR arguments in a typed FFI parameter list.
pub fn xa_ffi_count_regs_loop(params: Val, gpr: Val, fpr: Val) -> Val {
    if params.is_none() {
        cons(gpr, fpr)
    } else {
        let ty = tail(head(params));
        if al_truthy(&(xa_ffi_type_is_fpr_p(ty))) {
            xa_ffi_count_regs_loop(tail(params), gpr, al_wrap((fpr + 1)))
        } else {
            xa_ffi_count_regs_loop(tail(params), al_wrap((gpr + 1)), fpr)
        }
    }
}

/// Enforce FFI v2 C ABI parameter limits (0..16 parameters on all targets).
pub fn xa_ffi_check_abi_regs(params: Val, isa: Val, ctx: Val) -> Val {
    let n = xa_ffi_list_len(params);
    if (n > 16) {
        panic!("{}", concat("FFI error in ", concat(ctx, concat(": too many parameters (", concat(n.to_string(), ", max 16)")))));
    } else {
        true
    }
}

/// Return the 5 core C lifecycle export names with `--lib-prefix` applied (used on Win64 and Wasm32).
pub fn xa_ffi_lifecycle_names_core(lib_pfx: Val) -> Val {
    vec![
        concat(lib_pfx, "alien_abi_version"),
        concat(lib_pfx, "alien_lib_init"),
        concat(lib_pfx, "alien_lib_thread_detach"),
        concat(lib_pfx, "alien_lib_shutdown"),
        concat(lib_pfx, "alien_last_error")
    ]
}

/// Return the 13 R2 ext-bytes runtime routine names rooted by POSIX `--lib` lifecycle wrappers.
pub fn xa_ffi_eb_rt_roots() -> Val {
    vec![
        "rt_lib_ext_bytes_registry_init",
        "rt_lib_ext_bytes_bind_registry",
        "rt_lib_ext_bytes_disable_host_reg",
        "rt_lib_ext_bytes_set_va_cap",
        "rt_lib_ext_bytes_va_reserve",
        "rt_lib_ext_bytes_va_release",
        "rt_lib_ext_bytes_va_quarantine_raw",
        "rt_lib_ext_bytes_register",
        "rt_lib_ext_bytes_pin",
        "rt_lib_ext_bytes_unpin",
        "rt_lib_ext_bytes_revoke",
        "rt_lib_ext_bytes_force_revoke_tag",
        "rt_lib_ext_bytes_force_revoke_thread"
    ]
}

/// Return true when `tgt-desc` supports the 13 POSIX native R2 ext-bytes host-mapping lifecycle exports.
pub fn xa_ffi_tgt_has_eb_host_p(tgt_desc: Val) -> Val {
    (
        tgt_desc.is_none() ||
        ((!al_truthy(&(xa_tgt_wasm_p(tgt_desc)))) && (!al_truthy(&(xa_tgt_win64_abi_p(tgt_desc)))))
    )
}

/// Return the 18 logical C lifecycle export names (5 core + 13 R2 ext-bytes) with `--lib-prefix` applied.
pub fn xa_ffi_lifecycle_names(lib_pfx: Val) -> Val {
    xa_append_fast(
        xa_ffi_lifecycle_names_core(lib_pfx),
        vec![
            concat(lib_pfx, "alien_ext_bytes_registry_init"),
            concat(lib_pfx, "alien_ext_bytes_bind_registry"),
            concat(lib_pfx, "alien_ext_bytes_disable_host_reg"),
            concat(lib_pfx, "alien_ext_bytes_set_va_cap"),
            concat(lib_pfx, "alien_ext_bytes_va_reserve"),
            concat(lib_pfx, "alien_ext_bytes_va_release"),
            concat(lib_pfx, "alien_ext_bytes_va_quarantine_raw"),
            concat(lib_pfx, "alien_ext_bytes_register"),
            concat(lib_pfx, "alien_ext_bytes_pin"),
            concat(lib_pfx, "alien_ext_bytes_unpin"),
            concat(lib_pfx, "alien_ext_bytes_revoke"),
            concat(lib_pfx, "alien_ext_bytes_force_revoke_tag"),
            concat(lib_pfx, "alien_ext_bytes_force_revoke_thread")
        ]
    )
}

/// Target-aware lifecycle export list: 18 names on POSIX native targets, 5 core names on Win64 and Wasm32.
pub fn xa_ffi_lifecycle_names_for_tgt(lib_pfx: Val, tgt_desc: Val) -> Val {
    if al_truthy(&(xa_ffi_tgt_has_eb_host_p(tgt_desc))) {
        xa_ffi_lifecycle_names(lib_pfx)
    } else {
        xa_ffi_lifecycle_names_core(lib_pfx)
    }
}

/// Normalize a logical C symbol name to its target linker symbol name by prepending `sym-pfx`.
pub fn xa_ffi_norm_sym(sym_pfx: Val, c_name: Val) -> Val {
    concat(sym_pfx, c_name)
}

/// Compare two FFI types (atomic strings or structured `c-fn` ASTs) for structural equality (ignoring param names).
pub fn xa_ffi_type_eq_p(t1: Val, t2: Val) -> Val {
    if (al_truthy(&(xa_ffi_c_fn_ty_p(t1))) && al_truthy(&(xa_ffi_c_fn_ty_p(t2)))) {
        xa_ffi_sigs_equal_p(xa_ffi_c_fn_params(t1), xa_ffi_c_fn_ret(t1), xa_ffi_c_fn_params(t2), xa_ffi_c_fn_ret(t2))
    } else {
        (t1 == t2)
    }
}

/// Compare two FFI parameter lists for structurally identical boundary type sequences.
pub fn xa_ffi_param_types_eq_p(p1: Val, p2: Val) -> Val {
    if (p1.is_none() && p2.is_none()) {
        true
    } else if (p1.is_none() || p2.is_none()) {
        None
    } else if al_truthy(&(xa_ffi_type_eq_p(tail(head(p1)), tail(head(p2))))) {
        xa_ffi_param_types_eq_p(tail(p1), tail(p2))
    } else {
        None
    }
}

/// Return true when two FFI declarations have structurally identical C parameter types and return type.
pub fn xa_ffi_sigs_equal_p(p1: Val, r1: Val, p2: Val, r2: Val) -> Val {
    (if al_truthy(&(xa_ffi_type_eq_p(r1, r2))) { xa_ffi_param_types_eq_p(p1, p2) } else { None })
}

/// Return the internal runtime namespace prefix ("rt_", "xa_" or "acr_") that C symbol s starts with, or nil:
/// the compiled object defines its runtime routines, trampolines and globals under these prefixes.
pub fn xa_ffi_internal_prefix(s: Val) -> Val {
    if ((s.len() >= 3) &&
        ((&s[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_")) {
        "rt_"
    } else if ((s.len() >= 3) &&
        ((&s[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa_")) {
        "xa_"
    } else if ((s.len() >= 4) &&
        ((&s[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "acr_")) {
        "acr_"
    } else {
        None
    }
}

/// Test whether s is a core libc/libm/loader symbol that a library export must never interpose process-wide.
pub fn xa_ffi_libc_reserved_p(s: Val) -> Val {
    xa_ffi_str_in_p(s, vec![
        "malloc",
        "free",
        "calloc",
        "realloc",
        "reallocarray",
        "posix_memalign",
        "aligned_alloc",
        "memalign",
        "valloc",
        "pvalloc",
        "malloc_usable_size",
        "memcpy",
        "memmove",
        "memset",
        "memcmp",
        "memchr",
        "strlen",
        "strnlen",
        "strcmp",
        "strncmp",
        "strcpy",
        "strncpy",
        "strcat",
        "strdup",
        "strndup",
        "strchr",
        "strrchr",
        "strstr",
        "abort",
        "exit",
        "_exit",
        "_Exit",
        "atexit",
        "at_quick_exit",
        "quick_exit",
        "errno",
        "environ",
        "getauxval",
        "dlopen",
        "dlsym",
        "dlclose",
        "dlerror",
        "dladdr",
        "signal",
        "sigaction",
        "sigprocmask",
        "raise",
        "fork",
        "vfork",
        "execve",
        "execvp",
        "system",
        "getpid",
        "gettid",
        "syscall",
        "setjmp",
        "longjmp",
        "sigsetjmp",
        "siglongjmp",
        "printf",
        "fprintf",
        "sprintf",
        "snprintf",
        "puts",
        "fputs",
        "fwrite",
        "fread",
        "fflush",
        "fopen",
        "fclose",
        "stdin",
        "stdout",
        "stderr",
        "_init",
        "_fini"
    ])
}

/// Explain why an export-c C symbol is reserved (internal runtime namespace, C-reserved identifier, the pthread or
/// runtime-import namespace, or a core libc name whose global definition would interpose the host process), or nil.
pub fn xa_ffi_export_reserved_why(s: Val, pal_imports: Val) -> Val {
    let ip = xa_ffi_internal_prefix(s);
    if (!ip.is_none()) {
        concat("the internal runtime namespace ", ip)
    } else if ((s.len() >= 2) &&
        ((&s[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__")) {
        "a reserved C identifier (leading __)"
    } else if ((s.len() >= 2) && (al_at(s, 0) == 95) && (al_at(s, 1) >= 65) && (al_at(s, 1) <= 90)) {
        "a reserved C identifier (leading _ and an uppercase letter)"
    } else if ((s.len() >= 8) &&
        ((&s[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "pthread_")) {
        "the pthread namespace the runtime imports"
    } else if al_truthy(&(xa_ffi_str_in_p(s, pal_imports))) {
        "a libc/libSystem symbol the Alien runtime imports"
    } else if al_truthy(&(xa_ffi_libc_reserved_p(s))) {
        "a core libc/loader symbol (a global definition would interpose it)"
    } else if ((s.len() >= 1) && (al_at(s, 0) == 95) && (!(s == "_start"))) {
        "a reserved C file-scope identifier (leading _)"
    } else {
        None
    }
}

/// Return the first reserved-name explanation (`<symbol> is reserved: <why>`) among the generated lifecycle symbol
/// names, or nil.
pub fn xa_ffi_lifecycle_reserved_loop(names: Val) -> Val {
    if names.is_none() {
        None
    } else {
        let why = xa_ffi_export_reserved_why(head(names), None);
        if why.is_none() {
            xa_ffi_lifecycle_reserved_loop(tail(names))
        } else {
            concat(head(names), concat(" is reserved: ", why))
        }
    }
}

/// Explain why `--lib-prefix` pfx is reserved, or nil: a leading underscore is reserved for C file-scope identifiers
/// (and turns into a double underscore in Apple Mach-O names), and every generated lifecycle symbol (pfx +
/// alien_lib_init, ...) must pass the export-c reserved-name rules (runtime rt_/xa_/acr_ namespaces, __, _[A-Z],
/// pthread_).
pub fn xa_ffi_lib_prefix_reserved_why(pfx: Val) -> Val {
    if ((!stringp(pfx)) || (pfx.len() == 0)) {
        None
    } else if (al_at(pfx, 0) == 95) {
        "a leading underscore is reserved for C file-scope identifiers"
    } else {
        xa_ffi_lifecycle_reserved_loop(xa_ffi_lifecycle_names(pfx))
    }
}

/// Seed a symbol collision map with a list of normalized reserved/lifecycle symbol names.
pub fn xa_ffi_seed_sym_map(names: Val, sym_pfx: Val, tag: Val, tbl: Val) -> Val {
    if names.is_none() {
        tbl
    } else {
        let nsym = xa_ffi_norm_sym(sym_pfx, head(names));
        let hit = xa_sb_get_val(nsym, tbl);
        if (!hit.is_none()) {
            panic!("{}", concat("FFI error: linker symbol collision on ", nsym));
        } else {
            xa_ffi_seed_sym_map(tail(names), sym_pfx, tag, xa_sb_put(nsym, cons(tag, head(names)), tbl))
        }
    }
}

/// Validate all `(extern-c ...)` declarations for ABI limits, internal runtime namespaces (an rt_/xa_/acr_ import
/// would bind to the object's own routine with the C ABI), duplicate or function-shadowing Alien bindings, and linker
/// symbol collisions.
pub fn xa_ffi_validate_externs_loop(exts: Val, isa: Val, sym_pfx: Val, funs: Val, tbl: Val) -> Val {
    if exts.is_none() {
        tbl
    } else {
        let d = head(exts);
        let anm = xa_ffi_ext_alien_name(d);
        let csym = xa_ffi_ext_c_sym(d);
        let ps = xa_ffi_ext_params(d);
        let rty = xa_ffi_ext_ret(d);
        let nsym = xa_ffi_norm_sym(sym_pfx, csym);
        let akey = concat(" ?extern-c-binding:", string_downcase(anm));
        let ahit = xa_sb_get_val(akey, tbl);
        let ip = xa_ffi_internal_prefix(csym);
        let _ns = (if ip.is_none() { xa_ffi_check_c_symbol_namespace(nsym) } else { true });
        let _rok = xa_ffi_check_abi_regs(ps, isa, concat("extern-c ", anm));
        let hit = xa_sb_get_val(nsym, tbl);
        if (!ip.is_none()) {
            panic!("{}", concat("FFI error: extern-c symbol ", concat(csym, concat(" uses the internal runtime namespace ", ip))));
        } else if ((!ahit.is_none()) &&
            (!((head(ahit) == csym) && al_truthy(&(xa_ffi_sigs_equal_p(ps, rty, nth(1, ahit), nth(2, ahit))))))) {
            panic!("{}", concat("FFI error: duplicate extern-c binding ", concat(anm, " with a different C symbol or signature")));
        } else if ((!funs.is_none()) && (!((xa_sb_get_val(string_downcase(anm), funs)).is_none()))) {
            panic!("{}", concat("FFI error: extern-c binding ", concat(anm, " collides with a defined function")));
        } else if hit.is_none() {
            xa_ffi_validate_externs_loop(tail(exts), isa, sym_pfx, funs, xa_sb_put(akey, vec![csym, ps, rty], xa_sb_put(nsym, vec![sym("extern-c"), ps, rty, anm], tbl)))
        } else if al_eq(head(hit), sym("extern-c")) {
            if al_truthy(&(xa_ffi_sigs_equal_p(ps, rty, nth(1, hit), nth(2, hit)))) {
                xa_ffi_validate_externs_loop(tail(exts), isa, sym_pfx, funs, xa_sb_put(akey, vec![csym, ps, rty], tbl))
            } else {
                panic!("{}", concat("FFI error: conflicting extern-c signatures for C symbol ", csym));
            }
        } else {
            panic!("{}", concat("FFI error: extern-c symbol collides with ", concat(head(hit).to_string(), concat(" symbol ", nsym))));
        }
    }
}

/// Return true when object-CLI flag `a` consumes a following value argument after `--`.
pub fn xa_ffi_cli_obj_val_flag_p(a: Val) -> Val {
    xa_ffi_str_in_p(a, vec![
        "--target",
        "--out-obj",
        "--gc-size",
        "--lib-prefix",
        "--emit-header",
        "--emit-modulemap",
        "--minos",
        "--sdk-version",
        "--caps",
        "--file",
        "--aln-manifest",
        "--wasm-min-pages",
        "--wasm-max-pages",
        "--wasm-stack-size",
        "--debug-comp-dir",
        "--debug-src",
        "--debug-rt",
        "--debug-rt-root"
    ])
}

/// Scan compiler argv after `--` for `--strict-c-abi`, skipping values of value-taking object flags.
pub fn xa_ffi_cli_strict_c_abi_after_dd_p(argv: Val, seen_dd: Val) -> Val {
    if (!pairp(argv)) {
        None
    } else {
        let a = head(argv);
        let rest = tail(argv);
        if (!al_truthy(&(seen_dd))) {
            xa_ffi_cli_strict_c_abi_after_dd_p(rest, (a == "--"))
        } else if (a == "--strict-c-abi") {
            true
        } else if al_truthy(&(xa_ffi_cli_obj_val_flag_p(a))) {
            if pairp(rest) {
                xa_ffi_cli_strict_c_abi_after_dd_p(tail(rest), true)
            } else {
                None
            }
        } else {
            xa_ffi_cli_strict_c_abi_after_dd_p(rest, true)
        }
    }
}

/// Return true when `--strict-c-abi` was passed after `--` in the compiler process argv (nil under Stage-0 VM).
// !caps: (!io !try)
pub fn xa_ffi_cli_strict_c_abi_p() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(r[0], sym("ok")) && pairp(r[1])) {
        xa_ffi_cli_strict_c_abi_after_dd_p(tail(r[1]), None)
    } else {
        None
    }
}

/// Return true when C FFI parameter type `fty` is `i64` (int64_t) targeting a narrow 61-bit Alien `i64`/`fixnum` param.
pub fn xa_ffi_strict_i64_narrow_p(fty: Val, nty: Val, raw_ty: Val) -> Val {
    if (fty == "i64") {
        if (nty == 1) {
            true
        } else {
            {
                let ratom = xa_ffi_raw_type_atom(raw_ty);
                ((ratom == "i64") || (ratom == "fixnum"))
            }
        }
    } else {
        None
    }
}

/// Raise an actionable `--strict-c-abi` diagnostic for a narrow 61-bit Alien parameter paired with C `i64`.
pub fn xa_ffi_strict_i64_err(ctx: Val, idx: Val, afn: Val, raw_ty: Val) -> Val {
    let ratom = xa_ffi_raw_type_atom(raw_ty);
    let disp = (if ((ratom == "i64") || (ratom == "fixnum")) { ratom } else { "i64" });
    panic!("{}", concat("FFI error in ", concat(ctx, concat(": --strict-c-abi rejects narrow 61-bit Alien parameter ", concat(idx.to_string(), concat(" (", concat(disp, concat(") of ", concat(afn, " for C i64 (int64_t); declare the Alien parameter as full 64-bit int (or narrow the C ABI type to i32/u32)")))))))));
}

/// Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types, enforcing
/// `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
pub fn xa_ffi_check_exp_params_loop_opts(ffi_ps: Val, norm_ps: Val, raw_ps: Val, idx: Val, csym: Val, afn: Val, strict_p: Val) -> Val {
    if ffi_ps.is_none() {
        true
    } else {
        let fty = tail(head(ffi_ps));
        let nty = (if pairp(norm_ps) { head(norm_ps) } else { 0 });
        let rty = (if pairp(raw_ps) { head(raw_ps) } else { None });
        if (al_truthy(&(strict_p)) && al_truthy(&(xa_ffi_strict_i64_narrow_p(fty, nty, rty)))) {
            xa_ffi_strict_i64_err(concat("export-c ", csym), idx, afn, rty)
        } else if al_truthy(&(xa_ffi_alien_type_compat_p(fty, nty, rty, None))) {
            xa_ffi_check_exp_params_loop_opts(tail(ffi_ps), (if pairp(norm_ps) { tail(norm_ps) } else { None }), (if pairp(raw_ps) { tail(raw_ps) } else { None }), al_wrap((idx + 1)), csym, afn, strict_p)
        } else {
            panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": parameter ", concat(idx.to_string(), concat(" of ", concat(afn, concat(" is incompatible with FFI type ", fty))))))));
        }
    }
}

/// Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types.
pub fn xa_ffi_check_exp_params_loop(ffi_ps: Val, norm_ps: Val, raw_ps: Val, idx: Val, csym: Val, afn: Val) -> Val {
    xa_ffi_check_exp_params_loop_opts(ffi_ps, norm_ps, raw_ps, idx, csym, afn, None)
}

/// Detect optional-arity markers even when parsed as ordinary parameter names.
pub fn xa_ffi_optional_param_p(ps: Val) -> Val {
    if pairp(ps) {
        if (string_downcase(head(ps).to_string()) == "&optional") {
            true
        } else {
            xa_ffi_optional_param_p(tail(ps))
        }
    } else {
        None
    }
}

/// Use scanner metadata to detect variadic functions even after &rest was normalized to a list parameter.
pub fn xa_ffi_fixed_target_p(afn: Val, frec: Val, stypes: Val) -> Val {
    (
        (xa_sb_get(concat(" ?rest:", afn), stypes)).is_none() &&
        (!(al_truthy(&(xa_ffi_optional_param_p(nth(2, frec))))))
    )
}

/// Validate all `(export-c ...)` declarations against target functions, ABI limits, reserved names (internal runtime
/// namespaces, C-reserved identifiers, pthread/runtime imports and core libc symbols), and linker symbol uniqueness.
pub fn xa_ffi_validate_exports_loop(exps: Val, mod_: Val, isa: Val, sym_pfx: Val, funs: Val, ftypes: Val, stypes: Val, utbl: Val, pal_imports: Val, tbl: Val) -> Val {
    if exps.is_none() {
        tbl
    } else {
        let d = head(exps);
        let csym = xa_ffi_exp_c_sym(d);
        let afn = xa_ffi_exp_alien_fn(d);
        let ps = xa_ffi_exp_params(d);
        let rty = xa_ffi_exp_ret(d);
        let on_err = xa_ffi_exp_on_error(d);
        let strict_p = xa_cmod_strict_c_abi_p(mod_);
        let nsym = xa_ffi_norm_sym(sym_pfx, csym);
        let _ns = if xa_ffi_internal_prefix(csym).is_none() {
            xa_ffi_check_c_symbol_namespace(nsym)
        } else {
            true
        };
        let why = xa_ffi_export_reserved_why(csym, pal_imports);
        let _why = if why.is_none() {
            true
        } else {
            panic!("{}", concat("FFI error: export-c symbol ", concat(csym, concat(" is reserved: ", why))))
        };
        let _rok = xa_ffi_check_abi_regs(ps, isa, concat("export-c ", csym));
        let _werr = if ((isa == "wasm32") && (rty == "c-ptr") && (on_err > 4294967295)) {
            panic!("{}", concat("FFI error in export-c ", concat(csym, ": :on-error value for wasm32 c-ptr must fit in u32 [0, 4294967295]")))
        } else {
            true
        };
        let hit = xa_sb_get_val(nsym, tbl);
        if (!hit.is_none()) {
            panic!("{}", concat("FFI error: export-c symbol collides with ", concat(head(hit).to_string(), concat(" symbol ", nsym))));
        } else {
            let frec = xa_sb_get_val(afn, funs);
            if frec.is_none() {
                panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": undefined target function ", afn))));
            } else if (!(al_truthy(&(xa_ffi_fixed_target_p(afn, frec, stypes))))) {
                panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": target must have fixed arity (no &rest or &optional): ", afn))));
            } else if ((!((xa_sb_get_val(concat(" ?gfntp:", afn), stypes)).is_none())) ||
                (!((xa_sb_get_val(concat(" ?gfneff:", afn), stypes)).is_none()))) {
                panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": target function ", concat(afn, " cannot be generic")))));
            } else if al_truthy(&({
                let rc = xa_cmod_declared_retcnt(afn, mod_);
                (numberp(rc) && (!(rc == 1)))
            })) {
                panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": target function ", concat(afn, " cannot return multiple values")))));
            } else if (!(nth(1, frec) == xa_ffi_list_len(ps))) {
                panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": arity mismatch for ", concat(afn, concat(" (expected ", concat((nth(1, frec)).to_string(), concat(", got ", concat(xa_ffi_list_len(ps).to_string(), ")")))))))));
            } else if (!((xa_sb_get_val(afn, utbl)).is_none())) {
                panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": target function ", concat(afn, " cannot use affine !T types")))));
            } else {
                let ft = (if ftypes.is_none() { None } else { xa_sb_get_val(afn, ftypes) });
                let norm_ps = (if pairp(ft) { head(ft) } else { None });
                let norm_ret = (if pairp(ft) { tail(ft) } else { 0 });
                let raw_rec = (if stypes.is_none() { None } else { xa_sb_get_val(concat(" ?ffi_raw:", afn), stypes) });
                let raw_ps = (if pairp(raw_rec) { head(raw_rec) } else { None });
                let raw_ret = (if pairp(raw_rec) { tail(raw_rec) } else { None });
                let _pok = xa_ffi_check_exp_params_loop_opts(ps, norm_ps, raw_ps, 0, csym, afn, strict_p);
                if (xa_ffi_alien_type_compat_p(rty, norm_ret, raw_ret, true)).is_none() {
                    panic!("{}", concat("FFI error in export-c ", concat(csym, concat(": return type of ", concat(afn, concat(" is incompatible with FFI type ", rty))))));
                } else {
                    xa_ffi_validate_exports_loop(tail(exps), mod_, isa, sym_pfx, funs, ftypes, stypes, utbl, pal_imports, xa_sb_put(nsym, vec![sym("export-c"), ps, rty, afn], tbl))
                }
            }
        }
    }
}

/// Reject any function whose declared capabilities intersect deny-mask (the target's denied set, plus ffi on builds
/// that are not --out-obj); sound because functions are pure by default (declared caps cover every inferred use).
pub fn xa_ffi_check_denied_caps_loop(names: Val, fncaps: Val, deny_mask: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let fn_ = head(names);
        let cs = xa_sb_get_val(fn_, fncaps);
        let caps = (if pairp(cs) { head(cs) } else { None });
        let cmask = xa_caps_to_mask(caps);
        let bad = (cmask & deny_mask);
        if (!(bad == 0)) {
            panic!("{}", concat("Target error in ", concat(fn_, concat(": capability not supported on target: ", head(xa_mask_to_caps(bad))))));
        } else {
            xa_ffi_check_denied_caps_loop(tail(names), fncaps, deny_mask)
        }
    }
}

/// Build a canonical structural type key string for an FFI parameter list (ignoring parameter names).
pub fn xa_ffi_param_types_key_loop(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let ty = tail(head(ps));
        let ts = if al_truthy(&(xa_ffi_c_fn_ty_p(ty))) {
            concat("cfn(", concat(xa_ffi_sig_type_key(xa_ffi_c_fn_params(ty), xa_ffi_c_fn_ret(ty)), ")"))
        } else {
            ty.to_string()
        };
        let nacc = (if (acc.len() == 0) { ts } else { concat(acc, concat(",", ts)) });
        xa_ffi_param_types_key_loop(tail(ps), nacc)
    }
}

/// Build a canonical structural signature key string for `(params -> ret)` (ignoring parameter names).
pub fn xa_ffi_sig_type_key(params: Val, rty: Val) -> Val {
    concat(xa_ffi_param_types_key_loop(params, ""), concat("->", rty.to_string()))
}

/// Build a deterministic deduplication key for a `(ffi-callback afn params -> ret)` descriptor.
pub fn xa_ffi_cb_sig_key(afn: Val, params: Val, rty: Val) -> Val {
    concat(afn, concat("|", xa_ffi_sig_type_key(params, rty)))
}

/// Sanitize an Alien function name into a lowercase C/assembler symbol suffix for callback labels.
pub fn xa_ffi_cb_sanitize_fn(s: Val) -> Val {
    if (stringp(s) && (s.len() > 0)) {
        string_downcase(xa_ffi_sanitize_param_loop(s, 0, s.len(), ""))
    } else {
        "fn"
    }
}

/// Return true when `e` is a pair whose head is the (reader-downcased) symbol `nm`.
pub fn xa_ffi_head_is_p(e: Val, nm: Val) -> Val {
    (pairp(e) && al_eq(head(e), nm))
}

/// Join sanitized C parameter names of `ps` with commas (the canonical `__xa_ffi_cb` name field).
pub fn xa_ffi_cb_names_loop(ps: Val, idx: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let nm = xa_ffi_c_param_name(head(head(ps)), idx);
        let nacc = (if (idx == 0) { nm } else { concat(acc, concat(",", nm)) });
        xa_ffi_cb_names_loop(tail(ps), al_wrap((idx + 1)), nacc)
    }
}

/// Encode a parsed `(ffi-callback afn params rty)` into the opaque canonical `(__xa_ffi_cb "afn" "names" "sig")` form.
pub fn xa_ffi_cb_encode(cb: Val) -> Val {
    vec![
        sym("__xa_ffi_cb"),
        nth(1, cb),
        xa_ffi_cb_names_loop(nth(2, cb), 0, ""),
        xa_ffi_sig_type_key(nth(2, cb), nth(3, cb))
    ]
}

/// Return true when `e` is a canonical `(__xa_ffi_cb "afn" "names" "sig")` form with three string operands.
pub fn xa_ffi_cb_canon_p(e: Val) -> Val {
    if al_truthy(&(xa_ffi_head_is_p(e, sym("__xa_ffi_cb")))) {
        (
            (xa_ffi_list_len(e) == 4) &&
            (stringp(nth(1, e)) && (stringp(nth(2, e)) && stringp(nth(3, e))))
        )
    } else {
        None
    }
}

/// Split string `s` on byte `sep` from index `i`, collecting the reversed field list into `acc`.
pub fn xa_ffi_split_loop(s: Val, sep: Val, i: Val, start: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == sep) {
        xa_ffi_split_loop(s, sep, al_wrap((i + 1)), al_wrap((i + 1)), n, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xa_ffi_split_loop(s, sep, al_wrap((i + 1)), start, n, acc)
    }
}

/// Split string `s` on byte `sep`, returning nil for the empty string.
pub fn xa_ffi_split(s: Val, sep: Val) -> Val {
    if (s.len() == 0) {
        None
    } else {
        xa_ffi_split_loop(s, sep, 0, 0, s.len(), None)
    }
}

/// Zip callback parameter names and atomic type strings into `((name . ty) ...)`, failing closed on mismatch.
pub fn xa_ffi_cb_zip_loop(names: Val, tys: Val, acc: Val) -> Val {
    if (names.is_none() && tys.is_none()) {
        reverse(acc)
    } else if (names.is_none() || tys.is_none()) {
        panic!("{}", "FFI error: malformed internal ffi-callback descriptor");
    } else if xa_ffi_atomic_param_type_valid_p(head(tys)).is_none() {
        panic!("{}", concat("FFI error: invalid ffi-callback parameter type ", head(tys)));
    } else {
        xa_ffi_cb_zip_loop(tail(names), tail(tys), cons(cons(head(names), head(tys)), acc))
    }
}

/// Decode a canonical `(__xa_ffi_cb ...)` form back into the parsed `(ffi-callback afn params rty)` shape.
pub fn xa_ffi_cb_decode(e: Val) -> Val {
    let afn = nth(1, e);
    let sig = nth(3, e);
    let ai = string_find(sig, "->", 0);
    if (ai.is_none() || (ai < 0)) {
        panic!("{}", "FFI error: malformed internal ffi-callback signature");
    } else {
        let tys = xa_ffi_split((&sig[0..ai] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 44);
        let rty = (&sig[al_wrap((ai + 2))..sig.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let ps = xa_ffi_cb_zip_loop(xa_ffi_split(nth(2, e), 44), tys, None);
        if xa_ffi_ret_type_valid_p(rty).is_none() {
            panic!("{}", concat("FFI error: invalid ffi-callback return type ", rty));
        } else {
            vec![sym("ffi-callback"), afn, ps, rty]
        }
    }
}

/// Push elements of proper list `xs` onto worklist `stk` in left-to-right evaluation order.
pub fn xa_ffi_push_list_ltr(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_ffi_push_list_ltr(tail(xs), cons(head(xs), stk))
    }
}

/// Push every element (including an improper dotted tail) of `xs` onto worklist `stk`.
pub fn xa_ffi_push_any(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xa_ffi_push_any(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Iteratively test whether any raw `(ffi-callback ...)` form occurs outside quoted data in worklist `stk`.
pub fn xa_ffi_cb_has_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_ffi_cb_has_p(rem)
        } else if (al_truthy(&(xa_ffi_head_is_p(e, sym("quote")))) ||
            al_truthy(&(xa_ffi_head_is_p(e, sym("__xa_vec_lit"))))) {
            xa_ffi_cb_has_p(rem)
        } else if al_truthy(&(xa_ffi_head_is_p(e, sym("ffi-callback")))) {
            true
        } else {
            xa_ffi_cb_has_p(xa_ffi_push_any(e, rem))
        }
    }
}

/// Rewrite one expression, replacing raw `(ffi-callback ...)` forms in expression positions by canonical `__xa_ffi_cb`
/// forms (binders, `case` keys and quoted data are never rewritten); returns `(expr . afns)`.
pub fn xa_ffi_cb_rw_expr(e: Val, afns: Val) -> Val {
    if pairp(e).is_none() {
        cons(e, afns)
    } else if (al_truthy(&(xa_ffi_head_is_p(e, sym("quote")))) ||
        al_truthy(&(xa_ffi_head_is_p(e, sym("__xa_vec_lit"))))) {
        cons(e, afns)
    } else if al_truthy(&(xa_ffi_head_is_p(e, sym("ffi-callback")))) {
        let cb = xa_ffi_parse_callback(e);
        cons(xa_ffi_cb_encode(cb), cons(nth(1, cb), afns))
    } else if ((al_truthy(&(xa_ffi_head_is_p(e, sym("let")))) ||
            al_truthy(&(xa_ffi_head_is_p(e, sym("let*"))))) &&
        pairp(tail(e))) {
        let rb = xa_ffi_cb_rw_bnds(nth(1, e), None, afns);
        let rr = xa_ffi_cb_rw_list(tail(tail(e)), None, tail(rb));
        cons(cons(head(e), cons(head(rb), head(rr))), tail(rr))
    } else if ((al_truthy(&(xa_ffi_head_is_p(e, sym("lambda")))) ||
            al_truthy(&(xa_ffi_head_is_p(e, sym("mv-let")))) ||
            al_truthy(&(xa_ffi_head_is_p(e, sym("__xa_setq"))))) &&
        pairp(tail(e))) {
        let rr = xa_ffi_cb_rw_list(tail(tail(e)), None, afns);
        cons(cons(head(e), cons(nth(1, e), head(rr))), tail(rr))
    } else if (al_truthy(&(xa_ffi_head_is_p(e, sym("case")))) && pairp(tail(e))) {
        let rk = xa_ffi_cb_rw_list(vec![nth(1, e)], None, afns);
        let rc = xa_ffi_cb_rw_clauses(tail(tail(e)), true, None, tail(rk));
        cons(cons(head(e), cons(head(head(rk)), head(rc))), tail(rc))
    } else if al_truthy(&(xa_ffi_head_is_p(e, sym("cond")))) {
        let rc = xa_ffi_cb_rw_clauses(tail(e), None, None, afns);
        cons(cons(head(e), head(rc)), tail(rc))
    } else {
        xa_ffi_cb_rw_list(e, None, afns)
    }
}

/// Rewrite `let`/`let*` bindings: binder names and type annotations are kept, only each binding's RHS is rewritten.
pub fn xa_ffi_cb_rw_bnds(bnds: Val, out: Val, afns: Val) -> Val {
    if bnds.is_none() {
        cons(reverse(out), afns)
    } else if pairp(bnds).is_none() {
        cons(xa_ffi_append_tail(reverse(out), bnds), afns)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && (xa_ffi_list_len(b) >= 2)) {
            let rb = reverse(b);
            let rr = xa_ffi_cb_rw_expr(head(rb), afns);
            xa_ffi_cb_rw_bnds(tail(bnds), cons(reverse(cons(head(rr), tail(rb))), out), tail(rr))
        } else {
            xa_ffi_cb_rw_bnds(tail(bnds), cons(b, out), afns)
        }
    }
}

/// Rewrite `case` (`keep-head` t: clause keys kept) or `cond` (every clause element is an expression) clauses.
pub fn xa_ffi_cb_rw_clauses(cls: Val, keep_head: Val, out: Val, afns: Val) -> Val {
    if cls.is_none() {
        cons(reverse(out), afns)
    } else if pairp(cls).is_none() {
        cons(xa_ffi_append_tail(reverse(out), cls), afns)
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_ffi_cb_rw_clauses(tail(cls), keep_head, cons(cl, out), afns)
        } else if al_truthy(&(keep_head)) {
            let rr = xa_ffi_cb_rw_list(tail(cl), None, afns);
            xa_ffi_cb_rw_clauses(tail(cls), keep_head, cons(cons(head(cl), head(rr)), out), tail(rr))
        } else {
            let rr = xa_ffi_cb_rw_list(cl, None, afns);
            xa_ffi_cb_rw_clauses(tail(cls), keep_head, cons(head(rr), out), tail(rr))
        }
    }
}

/// Rewrite each element of (possibly improper) list `xs` via `xa-ffi-cb-rw-expr`, accumulating reversed output.
pub fn xa_ffi_cb_rw_list(xs: Val, out: Val, afns: Val) -> Val {
    if xs.is_none() {
        cons(reverse(out), afns)
    } else if pairp(xs) {
        let r = xa_ffi_cb_rw_expr(head(xs), afns);
        xa_ffi_cb_rw_list(tail(xs), cons(head(r), out), tail(r))
    } else {
        let r = xa_ffi_cb_rw_expr(xs, afns);
        cons(xa_ffi_append_tail(reverse(out), head(r)), tail(r))
    }
}

/// Rebuild proper list `xs` with improper dotted tail `tl` (used for dotted forms during callback rewriting).
pub fn xa_ffi_append_tail(xs: Val, tl: Val) -> Val {
    if xs.is_none() {
        tl
    } else {
        xa_ffi_append_tail_loop(reverse(xs), tl)
    }
}

/// Tail-recursively cons reversed elements `rxs` onto tail `acc`.
pub fn xa_ffi_append_tail_loop(rxs: Val, acc: Val) -> Val {
    if rxs.is_none() {
        acc
    } else {
        xa_ffi_append_tail_loop(tail(rxs), cons(head(rxs), acc))
    }
}

/// Rewrite all raw `(ffi-callback ...)` forms in expression list `body`; returns `(new-body . target-fn-names)`.
pub fn xa_ffi_cb_rewrite_body(body: Val) -> Val {
    if (xa_ffi_cb_has_p(xa_ffi_push_any(body, None))).is_none() {
        cons(body, None)
    } else {
        xa_ffi_cb_rw_list(body, None, None)
    }
}

/// Iteratively walk expression worklist `stk` to collect and deduplicate callback descriptors `(lbl afn ps rty)`.
pub fn xa_ffi_collect_cbs_loop(stk: Val, seen: Val, idx: Val, acc: Val) -> Val {
    if stk.is_none() {
        cons(reverse(acc), seen)
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_ffi_collect_cbs_loop(rem, seen, idx, acc)
        } else if (al_truthy(&(xa_ffi_head_is_p(e, sym("quote")))) ||
            al_truthy(&(xa_ffi_head_is_p(e, sym("__xa_vec_lit"))))) {
            xa_ffi_collect_cbs_loop(rem, seen, idx, acc)
        } else if al_truthy(&(xa_ffi_cb_canon_p(e))) {
            let cb = xa_ffi_cb_decode(e);
            let afn = nth(1, cb);
            let ps = nth(2, cb);
            let rty = nth(3, cb);
            let key = xa_ffi_cb_sig_key(afn, ps, rty);
            if seen.contains_key(key) {
                xa_ffi_collect_cbs_loop(rem, seen, idx, acc)
            } else {
                let lbl = concat("__alien_cb_", concat(idx.to_string(), concat("_", xa_ffi_cb_sanitize_fn(afn))));
                let desc = vec![lbl, afn, ps, rty];
                xa_ffi_collect_cbs_loop(rem, map_put(seen, key, lbl), al_wrap((idx + 1)), cons(desc, acc))
            }
        } else {
            xa_ffi_collect_cbs_loop(xa_ffi_push_any_ltr(e, rem), seen, idx, acc)
        }
    }
}

/// Push all elements (and any dotted tail) of `xs` onto `stk` so they pop in left-to-right order.
pub fn xa_ffi_push_any_ltr(xs: Val, stk: Val) -> Val {
    xa_ffi_push_list_ltr(xa_ffi_push_any(xs, None), stk)
}

/// Collect expression roots from all compiled functions in `funord` followed by top-level forms `tops`.
pub fn xa_ffi_cmod_all_exprs_loop(names: Val, funs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let hit = xa_sb_get(head(names), funs);
        if hit.is_none() {
            xa_ffi_cmod_all_exprs_loop(tail(names), funs, acc)
        } else {
            xa_ffi_cmod_all_exprs_loop(tail(names), funs, xa_ffi_push_list_ltr(nth(3, tail(hit)), acc))
        }
    }
}

/// Collect `(descs . key-to-label-map)` deterministically across all functions and top-level forms in `cmod`.
pub fn xa_ffi_collect_callbacks_full(cmod: Val) -> Val {
    if (cmod.is_none() || xa_ffi_cmod_cb_used_p(cmod).is_none()) {
        cons(None, HashMap::new())
    } else {
        let fexprs = xa_ffi_cmod_all_exprs_loop(xa_cmod_xcmfunord(cmod), xa_cmod_xcmfuns(cmod), None);
        let all_rev = xa_ffi_push_list_ltr(xa_cmod_xcmtops(cmod), fexprs);
        let stk0 = reverse(all_rev);
        xa_ffi_collect_cbs_loop(stk0, HashMap::new(), 0, None)
    }
}

/// Return true when the scanner recorded at least one `ffi-callback` in `cmod` (the `" ?ffi_cb_used"` stypes marker).
pub fn xa_ffi_cmod_cb_used_p(cmod: Val) -> Val {
    let tt = xa_cmod_typtbl(cmod);
    (
        pairp(tt) &&
        (pairp(tail(tt)) && (!((xa_sb_get_val(" ?ffi_cb_used", head(tail(tt)))).is_none())))
    )
}

/// Collect `(descs . key-to-label-map)` deterministically from a raw top-level form list (AIR forms-lowering path).
pub fn xa_ffi_collect_callbacks_forms(forms: Val) -> Val {
    xa_ffi_collect_cbs_loop(forms, HashMap::new(), 0, None)
}

/// Build a map from `(xa-ffi-cb-sig-key afn params rty)` to `"__alien_cb_<N>_<fn>"` for `cmod`.
pub fn xa_ffi_collect_callback_map(cmod: Val) -> Val {
    tail(xa_ffi_collect_callbacks_full(cmod))
}

/// Return the callback label for parsed callback `cb` from key map `cb-map`, or nil when unregistered.
pub fn xa_ffi_cb_label_of(cb: Val, cb_map: Val) -> Val {
    if cb_map.is_none() {
        None
    } else {
        cb_map.get(xa_ffi_cb_sig_key(nth(1, cb), nth(2, cb), nth(3, cb)))
    }
}

/// Convert internal `((name . ty) ...)` callback params into the frozen `((name ty) ...)` descriptor format.
pub fn xa_ffi_cb_params_2list(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_ffi_cb_params_2list(tail(ps), cons(vec![head(head(ps)), tail(head(ps))], acc))
    }
}

/// Convert internal callback descriptors into the frozen `(cb-label alien-fn-name ((name ty) ...) ret-ty)` format.
pub fn xa_ffi_cb_descs_frozen(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        xa_ffi_cb_descs_frozen(tail(ds), cons(vec![nth(0, d), nth(1, d), xa_ffi_cb_params_2list(nth(2, d), None), nth(3, d)], acc))
    }
}

/// Check every callback parameter type against the target Alien function's normalized and raw parameter types,
/// enforcing `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
pub fn xa_ffi_check_cb_params_loop_opts(ffi_ps: Val, norm_ps: Val, raw_ps: Val, idx: Val, afn: Val, strict_p: Val) -> Val {
    if ffi_ps.is_none() {
        true
    } else {
        let fty = tail(head(ffi_ps));
        let nty = (if pairp(norm_ps) { head(norm_ps) } else { 0 });
        let rty = (if pairp(raw_ps) { head(raw_ps) } else { None });
        if (al_truthy(&(strict_p)) && al_truthy(&(xa_ffi_strict_i64_narrow_p(fty, nty, rty)))) {
            xa_ffi_strict_i64_err(concat("ffi-callback ", afn), idx, afn, rty)
        } else if al_truthy(&(xa_ffi_alien_type_compat_p(fty, nty, rty, None))) {
            xa_ffi_check_cb_params_loop_opts(tail(ffi_ps), (if pairp(norm_ps) { tail(norm_ps) } else { None }), (if pairp(raw_ps) { tail(raw_ps) } else { None }), al_wrap((idx + 1)), afn, strict_p)
        } else {
            panic!("{}", concat("FFI error in ffi-callback ", concat(afn, concat(": parameter ", concat(idx.to_string(), concat(" of ", concat(afn, concat(" is incompatible with FFI type ", fty))))))));
        }
    }
}

/// Check every callback parameter type against the target Alien function's normalized and raw parameter types.
pub fn xa_ffi_check_cb_params_loop(ffi_ps: Val, norm_ps: Val, raw_ps: Val, idx: Val, afn: Val) -> Val {
    xa_ffi_check_cb_params_loop_opts(ffi_ps, norm_ps, raw_ps, idx, afn, None)
}

/// Validate all collected callback descriptors against their target top-level Alien `def` functions.
pub fn xa_ffi_validate_callbacks_loop(cbs: Val, mod_: Val, isa: Val, funs: Val, ftypes: Val, stypes: Val, utbl: Val) -> Val {
    if cbs.is_none() {
        true
    } else {
        let d = head(cbs);
        let afn = nth(1, d);
        let ps = nth(2, d);
        let rty = nth(3, d);
        let _rok = xa_ffi_check_abi_regs(ps, isa, concat("ffi-callback ", afn));
        let frec = xa_sb_get_val(afn, funs);
        if frec.is_none() {
            panic!("{}", concat("FFI error in ffi-callback: target must be a defined top-level def function: ", afn));
        } else if (!(al_truthy(&(xa_ffi_fixed_target_p(afn, frec, stypes))))) {
            panic!("{}", concat("FFI error in ffi-callback: target must have fixed arity (no &rest or &optional): ", afn));
        } else if ((!((xa_sb_get_val(concat(" ?gfntp:", afn), stypes)).is_none())) ||
            (!((xa_sb_get_val(concat(" ?gfneff:", afn), stypes)).is_none()))) {
            panic!("{}", concat("FFI error in ffi-callback: target function ", concat(afn, " cannot be generic")));
        } else if al_truthy(&({
            let rc = xa_cmod_declared_retcnt(afn, mod_);
            (numberp(rc) && (!(rc == 1)))
        })) {
            panic!("{}", concat("FFI error in ffi-callback: target function ", concat(afn, " cannot return multiple values")));
        } else if (!(nth(1, frec) == xa_ffi_list_len(ps))) {
            panic!("{}", concat("FFI error in ffi-callback: arity mismatch for ", concat(afn, concat(" (expected ", concat((nth(1, frec)).to_string(), concat(", got ", concat(xa_ffi_list_len(ps).to_string(), ")")))))));
        } else if (!((xa_sb_get_val(afn, utbl)).is_none())) {
            panic!("{}", concat("FFI error in ffi-callback: target function ", concat(afn, " cannot use affine !T types")));
        } else {
            let ft = (if ftypes.is_none() { None } else { xa_sb_get_val(afn, ftypes) });
            let norm_ps = (if pairp(ft) { head(ft) } else { None });
            let norm_ret = (if pairp(ft) { tail(ft) } else { 0 });
            let raw_rec = (if stypes.is_none() { None } else { xa_sb_get_val(concat(" ?ffi_raw:", afn), stypes) });
            let raw_ps = (if pairp(raw_rec) { head(raw_rec) } else { None });
            let raw_ret = (if pairp(raw_rec) { tail(raw_rec) } else { None });
            let _pok = xa_ffi_check_cb_params_loop_opts(ps, norm_ps, raw_ps, 0, afn, xa_cmod_strict_c_abi_p(mod_));
            if (xa_ffi_alien_type_compat_p(rty, norm_ret, raw_ret, true)).is_none() {
                panic!("{}", concat("FFI error in ffi-callback ", concat(afn, concat(": return type of ", concat(afn, concat(" is incompatible with FFI type ", rty))))));
            } else {
                xa_ffi_validate_callbacks_loop(tail(cbs), mod_, isa, funs, ftypes, stypes, utbl)
            }
        }
    }
}

/// Find callback-typed parameters that require static call-site verification.
pub fn xa_ffi_has_c_fn_param_p(ps: Val) -> Val {
    if pairp(ps) {
        al_or(xa_ffi_c_fn_ty_p(tail(head(ps))), || xa_ffi_has_c_fn_param_p(tail(ps)))
    } else {
        None
    }
}

/// Map every extern-c Alien name to its complete parameter list: the call-site checker verifies c-fn arguments of direct
/// calls and rejects any extern-c binding used as a first-class value.
pub fn xa_ffi_extern_params_map_loop(exts: Val, tbl: Val) -> Val {
    if exts.is_none() {
        tbl
    } else {
        let d = head(exts);
        xa_ffi_extern_params_map_loop(tail(exts), map_put(tbl, xa_ffi_ext_alien_name(d), xa_ffi_ext_params(d)))
    }
}

/// Reject extern-c binding nm used as a value: it names a C symbol with no closure object, so it can only be called
/// directly (a direct call is also what lets the checker verify c-fn callback arguments).
pub fn xa_ffi_first_class_extern_err(nm: Val, ps: Val) -> Val {
    if al_truthy(&(xa_ffi_has_c_fn_param_p(ps))) {
        panic!("{}", concat("FFI error: extern-c with c-fn parameters requires a direct call: ", nm));
    } else {
        panic!("{}", concat("FFI error: extern-c ", concat(nm, " is not a first-class function value; call it directly (wrap the call in a lambda or def to pass it as a function)")));
    }
}

/// Raise the standard callback signature mismatch error for parameter `idx` of extern-c `ext-name`.
pub fn xa_ffi_cb_mismatch_err(ext_name: Val, idx: Val, cb: Val, exp_ps: Val, exp_rty: Val) -> Val {
    panic!("{}", concat("FFI error in call to extern-c ", concat(ext_name, concat(" parameter ", concat(idx.to_string(), concat(": ffi-callback signature mismatch (got ", concat(xa_ffi_sig_type_key(nth(2, cb), nth(3, cb)), concat(", expected ", concat(xa_ffi_sig_type_key(exp_ps, exp_rty), ")")))))))));
}

/// Collect the possible result expressions of a cond with an unshadowed final `t` clause.
pub fn xa_ffi_cb_cond_results(cls: Val, env: Val, acc: Val) -> Val {
    if (cls.is_none() || (!pairp(head(cls)))) {
        None
    } else {
        let cl = head(cls);
        let res = xa_ffi_last_elem(cl);
        let out = cons(res, acc);
        if tail(cls).is_none() {
            if (al_eq(head(cl), true) && (!env.contains_key("t"))) {
                out
            } else {
                None
            }
        } else {
            xa_ffi_cb_cond_results(tail(cls), env, out)
        }
    }
}

/// Prove every possible result has one known callback ABI; nil means this flow cannot be checked.
pub fn xa_ffi_cb_prove_loop(stk: Val, env: Val, proven: Val) -> Val {
    if stk.is_none() {
        proven
    } else {
        let e = head(stk);
        let rem = tail(stk);
        let cb = (if al_truthy(&(xa_ffi_cb_canon_p(e))) { xa_ffi_cb_decode(e) } else { (if (symbolp(e) && (!e.is_none()) && env.contains_key(e.to_string())) { env.get(e.to_string()) } else { None }) });
        if pairp(cb) {
            if (proven.is_none() ||
                al_truthy(&(xa_ffi_sigs_equal_p(nth(2, cb), nth(3, cb), nth(2, proven), nth(3, proven))))) {
                xa_ffi_cb_prove_loop(rem, env, cb)
            } else {
                None
            }
        } else if (pairp(e) && al_eq(head(e), sym("if")) && (xa_ffi_list_len(e) == 4)) {
            xa_ffi_cb_prove_loop(cons(nth(2, e), cons(nth(3, e), rem)), env, proven)
        } else if (pairp(e) && al_eq(head(e), sym("cond"))) {
            let rs = xa_ffi_cb_cond_results(tail(e), env, None);
            if al_truthy(&(rs)) {
                xa_ffi_cb_prove_loop(xa_rev_prepend(rs, rem), env, proven)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Require a proven callback ABI at each c-fn parameter, not merely an integer address.
pub fn xa_ffi_check_ext_call_args(ext_name: Val, args: Val, params: Val, idx: Val, cb_env: Val) -> Val {
    if (args.is_none() || params.is_none()) {
        true
    } else {
        let arg = head(args);
        let fty = tail(head(params));
        if al_truthy(&(xa_ffi_c_fn_ty_p(fty))) {
            let exp_ps = xa_ffi_c_fn_params(fty);
            let exp_rty = xa_ffi_c_fn_ret(fty);
            let cb = xa_ffi_cb_prove_loop(vec![arg], cb_env, None);
            if (al_truthy(&(xa_ffi_head_is_p(arg, sym("lambda")))) ||
                al_truthy(&(xa_ffi_head_is_p(arg, sym("fn"))))) {
                panic!("{}", concat("FFI error in call to extern-c ", concat(ext_name, concat(" parameter ", concat(idx.to_string(), ": lambda/closure cannot be passed as c-fn callback; use (ffi-callback top-level-fn ...)")))));
            } else if cb.is_none() {
                panic!("{}", concat("FFI error in call to extern-c ", concat(ext_name, concat(" parameter ", concat(idx.to_string(), ": ffi-callback passed to c-fn parameter must be statically known on every path")))));
            } else if (!(al_truthy(&(xa_ffi_sigs_equal_p(nth(2, cb), nth(3, cb), exp_ps, exp_rty))))) {
                xa_ffi_cb_mismatch_err(ext_name, idx, cb, exp_ps, exp_rty)
            } else {
                xa_ffi_check_ext_call_args(ext_name, tail(args), tail(params), al_wrap((idx + 1)), cb_env)
            }
        } else {
            xa_ffi_check_ext_call_args(ext_name, tail(args), tail(params), al_wrap((idx + 1)), cb_env)
        }
    }
}

/// Pair each initializer with its actual lexical scope and record proven, immutable callback aliases.
pub fn xa_ffi_cb_env_bind_loop(bnds: Val, cur_env: Val, orig_env: Val, seq_p: Val, stk: Val) -> Val {
    if pairp(bnds).is_none() {
        cons(cur_env, stk)
    } else {
        let b = head(bnds);
        if (pairp(b) && symbolp(head(b)) && (!head(b).is_none()) && pairp(tail(b))) {
            let vn = head(b).to_string();
            let rhs = xa_ffi_last_elem(b);
            let lookup_env = (if al_truthy(&(seq_p)) { cur_env } else { orig_env });
            let mutated = cur_env.get(sym("ffi-mutated"));
            let cb = if al_truthy(&(xa_avl_get(vn, mutated))) {
                None
            } else {
                xa_ffi_cb_prove_loop(vec![rhs], lookup_env, None)
            };
            let nenv = map_put(cur_env, vn, (if al_truthy(&(cb)) { cb } else { true }));
            xa_ffi_cb_env_bind_loop(tail(bnds), nenv, orig_env, seq_p, cons(cons(rhs, lookup_env), stk))
        } else if (symbolp(b) && (!b.is_none())) {
            xa_ffi_cb_env_bind_loop(tail(bnds), map_put(cur_env, b.to_string(), true), orig_env, seq_p, stk)
        } else {
            xa_ffi_cb_env_bind_loop(tail(bnds), cur_env, orig_env, seq_p, stk)
        }
    }
}

/// Mark every symbol bound by a lambda/def/mv-let parameter list as a plain (non-callback) local in `env`.
pub fn xa_ffi_cb_env_unbind_params(ps: Val, env: Val) -> Val {
    if ps.is_none() {
        env
    } else if symbolp(ps) {
        map_put(env, ps.to_string(), true)
    } else if pairp(ps) {
        let p = head(ps);
        let nm = (if symbolp(p) { p } else { (if (pairp(p) && symbolp(head(p))) { head(p) } else { None }) });
        xa_ffi_cb_env_unbind_params(tail(ps), (if nm.is_none() { env } else { map_put(env, nm.to_string(), true) }))
    } else {
        env
    }
}

/// Push `(expr . cb-env)` items for a list of expressions onto the call-site checker worklist.
pub fn xa_ffi_push_env_exprs(xs: Val, cb_env: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xa_ffi_push_env_exprs(tail(xs), cb_env, cons(cons(head(xs), cb_env), stk))
    } else {
        cons(cons(xs, cb_env), stk)
    }
}

/// Reject a callback form whose target name is shadowed by a local binding (closures can never be C callbacks).
pub fn xa_ffi_check_cb_target_local(e: Val, cb_env: Val) -> Val {
    let cb = xa_ffi_cb_decode(e);
    if cb_env.contains_key(nth(1, cb)) {
        panic!("{}", concat("FFI error in ffi-callback: target ", concat(nth(1, cb), " is a local binding (lambdas/closures are not allowed); it must name a top-level def function")));
    } else {
        true
    }
}

/// Iteratively verify all call sites in `stk` (the scanner has already expanded `->>` into direct calls): `c-fn`
/// callback signatures at `extern-c` calls, callback targets, and that every extern-c binding is only called directly.
pub fn xa_ffi_check_cb_calls_loop(stk: Val, ext_map: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let item = head(stk);
        let e = head(item);
        let cb_env = tail(item);
        let rem = tail(stk);
        if pairp(e).is_none() {
            if (symbolp(e) &&
                (!e.is_none()) &&
                ext_map.contains_key(e.to_string()) &&
                (!cb_env.contains_key(e.to_string()))) {
                xa_ffi_first_class_extern_err(e.to_string(), ext_map.get(e.to_string()))
            } else {
                xa_ffi_check_cb_calls_loop(rem, ext_map)
            }
        } else {
            let hd = head(e);
            let args = tail(e);
            if (symbolp(hd).is_none() || hd.is_none()) {
                xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(e, cb_env, rem), ext_map)
            } else {
                let hn = string_downcase(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_ffi_check_cb_calls_loop(rem, ext_map)
                } else if al_truthy(&(xa_ffi_cb_canon_p(e))) {
                    let _ok = xa_ffi_check_cb_target_local(e, cb_env);
                    xa_ffi_check_cb_calls_loop(rem, ext_map)
                } else if ((hn == "case") && pairp(args)) {
                    xa_ffi_check_cb_calls_loop(cons(cons(head(args), cb_env), xa_ffi_push_case_bodies(tail(args), cb_env, rem)), ext_map)
                } else if (hn == "cond") {
                    xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(xa_leaf_cond_push(args, None), cb_env, rem), ext_map)
                } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                    pairp(args) &&
                    al_truthy(&(xa_ffi_list_len_ok_p(head(args))))) {
                    let bound = xa_ffi_cb_env_bind_loop(head(args), cb_env, cb_env, (hn == "let*"), rem);
                    xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(tail(args), head(bound), tail(bound)), ext_map)
                } else if ((hn == "lambda") && pairp(args)) {
                    xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(tail(args), xa_ffi_cb_env_unbind_params(head(args), cb_env), rem), ext_map)
                } else if ((hn == "mv-let") && pairp(args) && pairp(tail(args))) {
                    xa_ffi_check_cb_calls_loop(cons(
                        cons(nth(1, args), cb_env),
                        xa_ffi_push_env_exprs(tail(tail(args)), xa_ffi_cb_env_unbind_params(head(args), cb_env), rem)
                    ), ext_map)
                } else if (ext_map.contains_key(hd.to_string()) && (!cb_env.contains_key(hd.to_string()))) {
                    let _ok = xa_ffi_check_ext_call_args(hd.to_string(), args, ext_map.get(hd.to_string()), 0, cb_env);
                    xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(args, cb_env, rem), ext_map)
                } else {
                    xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(args, cb_env, rem), ext_map)
                }
            }
        }
    }
}

/// Push the body expressions (never the keys) of every `case` clause onto the checker worklist.
pub fn xa_ffi_push_case_bodies(cls: Val, cb_env: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        xa_ffi_push_case_bodies(tail(cls), cb_env, (if pairp(cl) { xa_ffi_push_env_exprs(tail(cl), cb_env, stk) } else { stk }))
    }
}

/// Return true when `xs` is a proper (possibly empty) list.
pub fn xa_ffi_list_len_ok_p(xs: Val) -> Val {
    (xa_ffi_list_len(xs) >= 0)
}

/// Collect the top-level function bodies of `mod` into checker worklist items paired with an empty callback env.
pub fn xa_ffi_cmod_env_items_loop(names: Val, funs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let hit = xa_sb_get(head(names), funs);
        if hit.is_none() {
            xa_ffi_cmod_env_items_loop(tail(names), funs, acc)
        } else {
            let frec = tail(hit);
            let body = nth(3, frec);
            let env0 = xa_ffi_cb_env_unbind_params(nth(2, frec), xa_ffi_cb_body_env(body));
            xa_ffi_cmod_env_items_loop(tail(names), funs, xa_ffi_push_env_exprs(body, env0, acc))
        }
    }
}

/// Conservatively forget aliases of any names assigned within the same function or top-level body.
pub fn xa_ffi_cb_body_env(body: Val) -> Val {
    map_put(HashMap::new(), sym("ffi-mutated"), xa_typ_scan_mset_loop(body, None))
}

/// Check all functions and top-level expressions of a module with callbacks or extern-c declarations.
pub fn xa_ffi_check_callback_call_sites(mod_: Val, exts: Val, cbs: Val) -> Val {
    let ext_map = xa_ffi_extern_params_map_loop(exts, HashMap::new());
    if (cbs.is_none() && (ext_map.len() == 0)) {
        true
    } else {
        let tops = xa_cmod_xcmtops(mod_);
        let fitems = xa_ffi_cmod_env_items_loop(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), None);
        xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(tops, xa_ffi_cb_body_env(tops), fitems), ext_map)
    }
}

/// Return the last element of non-empty proper list `xs` (the RHS of a plain or typed `let` binding).
pub fn xa_ffi_last_elem(xs: Val) -> Val {
    if pairp(tail(xs)).is_none() {
        head(xs)
    } else {
        xa_ffi_last_elem(tail(xs))
    }
}

/// Reject callbacks outside object mode and check targets and call sites before dead code can be removed.
pub fn xa_ffi_check_callbacks_early(mod_: Val) -> Val {
    let cbs = head(xa_ffi_collect_callbacks_full(mod_));
    let ffi = xa_cmod_ffi(mod_);
    let exts = (if pairp(ffi) { head(ffi) } else { None });
    if cbs.is_none() {
        if exts.is_none() {
            true
        } else {
            xa_ffi_check_callback_call_sites(mod_, exts, None)
        }
    } else if (!al_truthy(&(xa_cmod_out_obj_p(mod_)))) {
        panic!("{}", "FFI error: ffi-callback requires --out-obj <path.o>");
    } else {
        let td = xa_cmod_target_desc(mod_);
        let isa = (if td.is_none() { None } else { xa_tgt_isa(td) });
        let tt = xa_cmod_typtbl(mod_);
        let ftypes = (if tt.is_none() { None } else { head(tt) });
        let stypes = (if tt.is_none() { None } else { head(tail(tt)) });
        let _v = xa_ffi_validate_callbacks_loop(cbs, mod_, isa, xa_cmod_xcmfuns(mod_), ftypes, stypes, None);
        xa_ffi_check_callback_call_sites(mod_, exts, cbs)
    }
}

/// Run full §2.1, §3.3, and §6 static validation for FFI declarations, callbacks, `--lib-prefix`, target-denied caps, and `--out-elf` gates.
pub fn xa_ffi_validate_mod(mod_: Val) -> Val {
    let td = xa_cmod_target_desc(mod_);
    let isa = xa_tgt_isa(td);
    let sym_pfx = xa_tgt_sym_pfx(td);
    let out_obj_p = xa_cmod_out_obj_p(mod_);
    let lib_p = xa_cmod_lib_mode_p(mod_);
    let lib_pfx = xa_cmod_lib_prefix(mod_);
    let ffi = xa_cmod_ffi(mod_);
    let exts = (if pairp(ffi) { head(ffi) } else { None });
    let exps = (if pairp(ffi) { tail(ffi) } else { None });
    let cbs = head(xa_ffi_collect_callbacks_full(mod_));
    if xa_ffi_lib_prefix_valid_p(lib_pfx).is_none() {
        panic!("{}", concat("FFI error: invalid --lib-prefix identifier: ", lib_pfx.to_string()));
    } else if (al_truthy(&(lib_p)) && (!xa_ffi_lib_prefix_reserved_why(lib_pfx).is_none())) {
        panic!("{}", concat("FFI error: --lib-prefix ", concat(lib_pfx, concat(" is reserved: ", xa_ffi_lib_prefix_reserved_why(lib_pfx)))));
    } else if (al_truthy(&(lib_p)) && (!al_truthy(&(out_obj_p)))) {
        panic!("{}", "Target error: --lib requires --out-obj <path.o>");
    } else if (al_truthy(&(lib_p)) && (!xa_cmod_xcmglobord(mod_).is_none())) {
        panic!("{}", "FFI error: --lib mode forbids mutable defvar globals");
    } else if ((!al_truthy(&(out_obj_p))) && (!exts.is_none())) {
        panic!("{}", "FFI error: extern-c requires --out-obj <path.o> (not supported in static --out-elf mode)");
    } else if ((!al_truthy(&(out_obj_p))) && (!exps.is_none())) {
        panic!("{}", "FFI error: export-c requires --out-obj <path.o> (not supported in static --out-elf mode)");
    } else if ((!al_truthy(&(out_obj_p))) && (!cbs.is_none())) {
        panic!("{}", "FFI error: ffi-callback requires --out-obj <path.o> (not supported in static --out-elf mode)");
    } else {
        let eff_deny = xa_caps_eff_deny_mask(mod_);
        let _dok = if (eff_deny == 0) {
            true
        } else {
            xa_ffi_check_denied_caps_loop(xa_cmod_xcmfunord(mod_), xa_cmod_fncaps(mod_), eff_deny)
        };
        let has_ffi = if (!exts.is_none()) {
            true
        } else {
            (if (!exps.is_none()) { true } else { (if (!cbs.is_none()) { true } else { lib_p }) })
        };
        if has_ffi.is_none() {
            mod_
        } else {
            let t0 = xa_ffi_seed_sym_map(vec!["main", "_start"], sym_pfx, sym("reserved"), HashMap::new());
            let t1 = xa_ffi_seed_sym_map(xa_ffi_lifecycle_names(lib_pfx), sym_pfx, sym("lifecycle"), t0);
            let t2 = xa_ffi_validate_externs_loop(exts, isa, sym_pfx, xa_cmod_xcmfuns(mod_), t1);
            let tt = xa_cmod_typtbl(mod_);
            let ftypes = (if tt.is_none() { None } else { head(tt) });
            let stypes = (if tt.is_none() { None } else { head(tail(tt)) });
            let pal_imports = (if exps.is_none() { None } else { xa_air_rt_pal_import_names() });
            let _t3 = xa_ffi_validate_exports_loop(exps, mod_, isa, sym_pfx, xa_cmod_xcmfuns(mod_), ftypes, stypes, xa_cmod_utbl(mod_), pal_imports, t2);
            let _t4 = xa_ffi_validate_callbacks_loop(cbs, mod_, isa, xa_cmod_xcmfuns(mod_), ftypes, stypes, xa_cmod_utbl(mod_));
            let _t5 = if (exts.is_none() && cbs.is_none()) {
                true
            } else {
                xa_ffi_check_callback_call_sites(mod_, exts, cbs)
            };
            mod_
        }
    }
}

/// Tail-recursively collect and parse `(extern-c ...)` and `(export-c ...)` forms from a top-level form list.
pub fn xa_ffi_collect_decls_loop(forms: Val, exts: Val, exps: Val) -> Val {
    if forms.is_none() {
        cons(reverse(exts), reverse(exps))
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "extern-c") {
                xa_ffi_collect_decls_loop(rem, cons(xa_ffi_parse_extern(f), exts), exps)
            } else if (hn == "export-c") {
                xa_ffi_collect_decls_loop(rem, exts, cons(xa_ffi_parse_export(f), exps))
            } else {
                xa_ffi_collect_decls_loop(rem, exts, exps)
            }
        } else {
            xa_ffi_collect_decls_loop(rem, exts, exps)
        }
    }
}

/// Collect and parse all `(extern-c ...)` and `(export-c ...)` declarations from `forms`, returning `(externs . exports)`.
pub fn xa_ffi_collect_decls(forms: Val) -> Val {
    xa_ffi_collect_decls_loop(forms, None, None)
}

/// Convert an ASCII string to uppercase for deterministic C header include guards.
pub fn xa_ffi_upper_ascii_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        let ch = if ((c >= 97) && (c <= 122)) {
            (&"ABCDEFGHIJKLMNOPQRSTUVWXYZ"[al_wrap((c - 97))..al_wrap((c - 96))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        xa_ffi_upper_ascii_loop(s, al_wrap((i + 1)), n, concat(acc, ch))
    }
}

/// Return the uppercase ASCII version of string `s`.
pub fn xa_ffi_upper_ascii(s: Val) -> Val {
    xa_ffi_upper_ascii_loop(s, 0, s.len(), "")
}

/// Map an FFI boundary type string to its C99 type spelling for `--emit-header`.
pub fn xa_ffi_type_to_c99(ty: Val) -> Val {
    if (ty == "i64") {
        "int64_t"
    } else if (ty == "u64") {
        "uint64_t"
    } else if (ty == "i32") {
        "int32_t"
    } else if (ty == "u32") {
        "uint32_t"
    } else if (ty == "f64") {
        "double"
    } else if (ty == "f32") {
        "float"
    } else if (ty == "bool") {
        "bool"
    } else if (ty == "c-ptr") {
        "void *"
    } else if (ty == "c-str") {
        "const char *"
    } else if (ty == "c-bytes") {
        "const uint8_t *"
    } else if (ty == "c-mut-bytes") {
        "uint8_t *"
    } else if (ty == "void") {
        "void"
    } else {
        panic!("{}", concat("FFI error: unknown FFI type for C99 header: ", ty.to_string()));
    }
}

/// Recognize C/C++ keywords, predefined tokens and names supplied by the header's standard includes.
pub fn xa_ffi_c_keyword_p(s: Val) -> Val {
    xa_ffi_str_in_p(s, vec![
        "auto",
        "break",
        "case",
        "char",
        "const",
        "continue",
        "default",
        "do",
        "double",
        "else",
        "enum",
        "extern",
        "float",
        "for",
        "goto",
        "if",
        "inline",
        "int",
        "long",
        "register",
        "restrict",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "struct",
        "switch",
        "typedef",
        "union",
        "unsigned",
        "void",
        "volatile",
        "while",
        "bool",
        "true",
        "false",
        "class",
        "namespace",
        "template",
        "typename",
        "new",
        "delete",
        "operator",
        "private",
        "protected",
        "public",
        "virtual",
        "this",
        "try",
        "catch",
        "throw",
        "using",
        "nullptr",
        "alignas",
        "alignof",
        "and",
        "and_eq",
        "asm",
        "bitand",
        "bitor",
        "char8_t",
        "char16_t",
        "char32_t",
        "compl",
        "concept",
        "consteval",
        "constexpr",
        "constinit",
        "const_cast",
        "co_await",
        "co_return",
        "co_yield",
        "decltype",
        "dynamic_cast",
        "explicit",
        "export",
        "friend",
        "mutable",
        "noexcept",
        "not",
        "not_eq",
        "or",
        "or_eq",
        "reinterpret_cast",
        "requires",
        "static_assert",
        "static_cast",
        "thread_local",
        "typeid",
        "wchar_t",
        "xor",
        "xor_eq",
        "typeof",
        "typeof_unqual",
        "NULL",
        "offsetof",
        "max_align_t",
        "ptrdiff_t",
        "size_t",
        "nullptr_t",
        "intptr_t",
        "uintptr_t",
        "intmax_t",
        "uintmax_t",
        "rsize_t"
    ])
}

/// Recognize stdint typedef families without blocking unrelated private identifiers ending in `_t`.
pub fn xa_ffi_c_stdint_name_p(s: Val) -> Val {
    let p = xa_ffi_internal_sym_prefix(s, vec!["uint_fast", "int_fast", "uint_least", "int_least", "uint", "int"]);
    if al_truthy(&(p)) {
        xa_ffi_str_in_p((&s[p.len()..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), vec!["8_t", "16_t", "32_t", "64_t"])
    } else {
        None
    }
}

/// Reject implementation-reserved names, header typedefs/macros (`ExtBytesRegistry`, `EXT_BYTES_*`), and standard macros.
pub fn xa_ffi_c_header_reserved_p(s: Val) -> Val {
    if (al_at(s, 0) == 95) {
        true
    } else {
        if (s == "ExtBytesRegistry") {
            true
        } else {
            al_or(
                xa_ffi_c_keyword_p(s),
                || al_or(
                    xa_ffi_c_stdint_name_p(s),
                    || xa_ffi_internal_sym_prefix(s, vec![
                        "ALIEN_FFI_",
                        "ALIEN_EXT_BYTES_",
                        "EXT_BYTES_",
                        "INT8_",
                        "INT16_",
                        "INT32_",
                        "INT64_",
                        "UINT8_",
                        "UINT16_",
                        "UINT32_",
                        "UINT64_",
                        "INT_LEAST",
                        "UINT_LEAST",
                        "INT_FAST",
                        "UINT_FAST",
                        "INTPTR_",
                        "UINTPTR_",
                        "INTMAX_",
                        "UINTMAX_",
                        "PTRDIFF_",
                        "SIG_ATOMIC_",
                        "SIZE_",
                        "RSIZE_",
                        "WCHAR_",
                        "WINT_"
                    ])
                )
            )
        }
    }
}

/// Replace non-C-identifier characters in parameter name `s` with `_` for clean C99/C++ prototypes.
pub fn xa_ffi_sanitize_param_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        let ch = if al_truthy(&(xa_ffi_c_ident_cont_p(c))) {
            (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            "_"
        };
        xa_ffi_sanitize_param_loop(s, al_wrap((i + 1)), n, concat(acc, ch))
    }
}

/// Produce a valid, non-keyword C99/C++ parameter identifier from an Alien parameter name and index.
pub fn xa_ffi_c_param_name(raw: Val, idx: Val) -> Val {
    let s0 = if (stringp(raw) && (raw.len() > 0)) {
        xa_ffi_sanitize_param_loop(raw, 0, raw.len(), "")
    } else {
        concat("arg", idx.to_string())
    };
    let s1 = (if al_truthy(&(xa_ffi_c_ident_start_p(al_at(s0, 0)))) { s0 } else { concat("p_", s0) });
    if al_truthy(&(xa_ffi_c_header_reserved_p(s1))) {
        concat("p_", s1)
    } else {
        s1
    }
}

/// Format a C99 declaration pair (`type` + `name`) without a redundant space after `*`.
pub fn xa_ffi_c99_decl(cty: Val, name: Val) -> Val {
    let n = cty.len();
    if ((n > 0) && (al_at(cty, al_wrap((n - 1))) == 42)) {
        concat(cty, name)
    } else {
        concat(cty, concat(" ", name))
    }
}

/// Suffix a colliding C99 parameter candidate with _<k> until unique in seen.
pub fn xa_ffi_c99_dedup_param_k(cand: Val, k: Val, seen: Val) -> Val {
    let nm = concat(cand, concat("_", k.to_string()));
    if (!seen.contains_key(nm)) {
        nm
    } else {
        xa_ffi_c99_dedup_param_k(cand, al_wrap((k + 1)), seen)
    }
}

/// Resolve a sanitized C99 parameter name against seen names, appending _<idx> on collision.
pub fn xa_ffi_c99_dedup_param(base: Val, idx: Val, seen: Val) -> Val {
    if (!seen.contains_key(base)) {
        base
    } else {
        let cand = concat(base, concat("_", idx.to_string()));
        if (!seen.contains_key(cand)) {
            cand
        } else {
            xa_ffi_c99_dedup_param_k(cand, 1, seen)
        }
    }
}

/// Map an FFI boundary type (atomic or `c-fn` looked up in `cb-map`) to its C99 type spelling.
pub fn xa_ffi_type_to_c99_with_cb(ty: Val, cb_map: Val) -> Val {
    if al_truthy(&(xa_ffi_c_fn_ty_p(ty))) {
        let key = xa_ffi_sig_type_key(xa_ffi_c_fn_params(ty), xa_ffi_c_fn_ret(ty));
        if ((!cb_map.is_none()) && cb_map.contains_key(key)) {
            cb_map.get(key)
        } else {
            "void *"
        }
    } else {
        xa_ffi_type_to_c99(ty)
    }
}

/// Collect all callback typedef names recorded in `cb-map` into a set so parameter names never shadow typedefs.
// local
fn xa_ffi_cb_typedef_set_loop(ks: Val, cb_map: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_ffi_cb_typedef_set_loop(tail(ks), cb_map, map_put(acc, cb_map.get(head(ks)), true))
    }
}

/// Build a lookup set of emitted callback typedef names from `cb-map` (empty map when `cb-map` is nil).
// local
fn xa_ffi_cb_typedef_set(cb_map: Val) -> Val {
    if cb_map.is_none() {
        HashMap::new()
    } else {
        xa_ffi_cb_typedef_set_loop(map_keys(cb_map), cb_map, HashMap::new())
    }
}

/// Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty), resolving `c-fn` via `cb-map`.
pub fn xa_ffi_c99_params_loop_cb(ps: Val, idx: Val, seen: Val, cb_map: Val, acc: Val) -> Val {
    if ps.is_none() {
        if (idx == 0) {
            "void"
        } else {
            acc
        }
    } else {
        let p = head(ps);
        let cb_set = xa_ffi_cb_typedef_set(cb_map);
        let pnm_raw = xa_ffi_c_param_name(head(p), idx);
        let pnm0 = (if cb_set.contains_key(pnm_raw) { concat("p_", pnm_raw) } else { pnm_raw });
        let pnm = xa_ffi_c99_dedup_param(pnm0, idx, seen);
        let nseen0 = map_put(seen, pnm, true);
        let is_cb = ((tail(p) == "c-bytes") || (tail(p) == "c-mut-bytes"));
        let lnm0 = (if al_truthy(&(is_cb)) { concat(pnm, "_len") } else { "" });
        let lnm = if al_truthy(&(is_cb)) {
            xa_ffi_c99_dedup_param((if cb_set.contains_key(lnm0) { concat("p_", lnm0) } else { lnm0 }), idx, nseen0)
        } else {
            ""
        };
        let nseen = (if al_truthy(&(is_cb)) { map_put(nseen0, lnm, true) } else { nseen0 });
        let cty = xa_ffi_type_to_c99_with_cb(tail(p), cb_map);
        let decl = if al_truthy(&(is_cb)) {
            concat(xa_ffi_c99_decl(cty, pnm), concat(", ", xa_ffi_c99_decl("size_t", lnm)))
        } else {
            xa_ffi_c99_decl(cty, pnm)
        };
        let nacc = (if (idx == 0) { decl } else { concat(acc, concat(", ", decl)) });
        xa_ffi_c99_params_loop_cb(tail(ps), al_wrap((idx + 1)), nseen, cb_map, nacc)
    }
}

/// Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty).
pub fn xa_ffi_c99_params_loop(ps: Val, idx: Val, seen: Val, acc: Val) -> Val {
    xa_ffi_c99_params_loop_cb(ps, idx, seen, None, acc)
}

/// Generate a numbered callback typedef identifier, leaving user-exported names available unchanged.
pub fn xa_ffi_next_cb_typedef(pfx: Val, idx: Val, exports: Val) -> Val {
    let nm = concat(pfx, concat("cb_", concat(idx.to_string(), "_t")));
    if exports.contains_key(nm) {
        xa_ffi_next_cb_typedef(pfx, al_wrap((idx + 1)), exports)
    } else {
        cons(nm, al_wrap((idx + 1)))
    }
}

/// Collect structurally deduplicated C99 callback `typedef`s from one parameter list into `(cb-map idx lines-rev)`.
pub fn xa_ffi_collect_cb_typedefs_params(ps: Val, pfx: Val, cb_map: Val, idx: Val, lines_rev: Val, exports: Val) -> Val {
    if ps.is_none() {
        vec![cb_map, idx, lines_rev]
    } else {
        let ty = tail(head(ps));
        if al_truthy(&(xa_ffi_c_fn_ty_p(ty))) {
            let cps = xa_ffi_c_fn_params(ty);
            let crty = xa_ffi_c_fn_ret(ty);
            let key = xa_ffi_sig_type_key(cps, crty);
            if cb_map.contains_key(key) {
                xa_ffi_collect_cb_typedefs_params(tail(ps), pfx, cb_map, idx, lines_rev, exports)
            } else {
                let td = xa_ffi_next_cb_typedef(pfx, idx, exports);
                let td_name = head(td);
                let cb_map1 = map_put(cb_map, key, td_name);
                let ret_c = xa_ffi_type_to_c99(crty);
                let ps_c = xa_ffi_c99_params_loop_cb(cps, 0, HashMap::new(), cb_map1, "");
                let sep = (if ((ret_c.len() > 0) && (al_at(ret_c, al_wrap((ret_c.len() - 1))) == 42)) { "" } else { " " });
                let line = concat("typedef ", concat(ret_c, concat(sep, concat("(*", concat(td_name, concat(")(", concat(ps_c, ");\n")))))));
                xa_ffi_collect_cb_typedefs_params(tail(ps), pfx, cb_map1, tail(td), cons(line, lines_rev), exports)
            }
        } else {
            xa_ffi_collect_cb_typedefs_params(tail(ps), pfx, cb_map, idx, lines_rev, exports)
        }
    }
}

/// Collect structurally deduplicated C99 callback `typedef`s across a list of `extern-c` or `export-c` declarations.
pub fn xa_ffi_collect_cb_typedefs_decls(decls: Val, pfx: Val, cb_map: Val, idx: Val, lines_rev: Val, exports: Val) -> Val {
    if decls.is_none() {
        vec![cb_map, idx, lines_rev]
    } else {
        let d = head(decls);
        let ps = nth(3, d);
        let res = xa_ffi_collect_cb_typedefs_params(ps, pfx, cb_map, idx, lines_rev, exports);
        xa_ffi_collect_cb_typedefs_decls(tail(decls), pfx, nth(0, res), nth(1, res), nth(2, res), exports)
    }
}

/// Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for callback typedefs and
/// annotating non-zero `:on-error` sentinels with `<pfx>alien_last_error()`.
pub fn xa_ffi_emit_exports_loop_cb_pfx(exps: Val, cb_map: Val, pfx: Val, acc: Val) -> Val {
    if exps.is_none() {
        acc
    } else {
        let d = head(exps);
        let csym = xa_ffi_exp_c_sym(d);
        let ps = xa_ffi_exp_params(d);
        let rty = xa_ffi_exp_ret(d);
        let on_err = xa_ffi_exp_on_error(d);
        let ret_c = xa_ffi_type_to_c99(rty);
        let ps_c = xa_ffi_c99_params_loop_cb(ps, 0, HashMap::new(), cb_map, "");
        let note = if (on_err == 0) {
            ""
        } else {
            concat(" /* returns ", concat(on_err.to_string(), concat(" on runtime/lifecycle error; inspect ", concat(pfx, "alien_last_error() */"))))
        };
        let line = concat(xa_ffi_c99_decl(ret_c, csym), concat("(", concat(ps_c, concat(");", concat(note, "\n")))));
        xa_ffi_emit_exports_loop_cb_pfx(tail(exps), cb_map, pfx, concat(acc, line))
    }
}

/// Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for any callback typedefs.
pub fn xa_ffi_emit_exports_loop_cb(exps: Val, cb_map: Val, acc: Val) -> Val {
    xa_ffi_emit_exports_loop_cb_pfx(exps, cb_map, "", acc)
}

/// Format all `(export-c ...)` entries into C99 function prototype lines.
pub fn xa_ffi_emit_exports_loop(exps: Val, acc: Val) -> Val {
    xa_ffi_emit_exports_loop_cb(exps, None, acc)
}

/// Concatenate a list of strings in order into a single string.
pub fn xa_ffi_join_strs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_ffi_join_strs(tail(xs), concat(acc, head(xs)))
    }
}

/// Record public C export names and reject names that cannot be spelled unchanged in a portable header.
pub fn xa_ffi_header_export_names(exports: Val, seen: Val) -> Val {
    if exports.is_none() {
        seen
    } else {
        let nm = xa_ffi_exp_c_sym(head(exports));
        if al_truthy(&(xa_ffi_c_header_reserved_p(nm))) {
            panic!("{}", concat("FFI error: cannot emit header for reserved C/C++ export name: ", nm));
        } else {
            xa_ffi_header_export_names(tail(exports), map_put(seen, nm, true))
        }
    }
}

/// Hex-encode ASCII prefix bytes so case-distinct prefixes (e.g. `db_` vs `DB_`) get collision-free header guards.
// local
fn xa_ffi_hex_nibble(n: Val) -> Val {
    (&"0123456789ABCDEF"[n..al_wrap((n + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Tail-recursively hex-encode `s` from index `i` to `n`.
// local
fn xa_ffi_hex_encode_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_ffi_join_strs(reverse(acc), "")
    } else {
        let b = al_at(s, i);
        let hi = xa_ffi_hex_nibble(((b >> 4) & 15));
        let lo = xa_ffi_hex_nibble((b & 15));
        xa_ffi_hex_encode_loop(s, al_wrap((i + 1)), n, cons(concat(hi, lo), acc))
    }
}

/// Emit the shared versioned ExtBytesRegistry v1 typedef and constants wrapped in ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED.
// local
fn xa_ffi_emit_eb_registry_block() -> Val {
    xa_ffi_join_strs(vec![
        "#ifndef ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED\n",
        "#define ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED 1\n",
        "#define EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
        "#define ALIEN_EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
        "#define EXT_BYTES_REGISTRY_ABI_V1 1U\n",
        "#define EXT_BYTES_UNMAP_NONE 0U\n",
        "#define EXT_BYTES_UNMAP_MUNMAP 1U\n",
        "#define EXT_BYTES_REVOKE_RETRYABLE 0U\n",
        "#define EXT_BYTES_REVOKE_QUARANTINE 1U\n",
        "#define EXT_BYTES_OK 0\n",
        "#define EXT_BYTES_ERR_INVAL (-1)\n",
        "#define EXT_BYTES_ERR_BUSY (-2)\n",
        "#define EXT_BYTES_ERR_NOMEM (-3)\n",
        "#define EXT_BYTES_ERR_VA_CAP (-4)\n",
        "#define EXT_BYTES_ERR_RANGE (-5)\n",
        "#define EXT_BYTES_ERR_ALIGN (-6)\n",
        "#define EXT_BYTES_ERR_OVERLAP (-7)\n",
        "#define EXT_BYTES_ERR_OWNER_EXHAUSTED (-8)\n",
        "#define EXT_BYTES_ERR_GEN_EXHAUSTED (-9)\n",
        "#define EXT_BYTES_ERR_ACTIVE_FRAME (-10)\n",
        "#define EXT_BYTES_ERR_PINNED (-11)\n",
        "#define EXT_BYTES_ERR_INVALID_SLOT (-12)\n",
        "#define EXT_BYTES_ERR_UNMAP_FAILED (-13)\n",
        "#define EXT_BYTES_ERR_TABLE_FULL (-14)\n",
        "typedef struct ExtBytesRegistry {\n",
        "    uint64_t magic;\n",
        "    uint32_t abi_version;\n",
        "    uint32_t reg_size;\n",
        "    uint64_t va_lock;\n",
        "    uint64_t next_owner_id;\n",
        "    uint64_t next_gen;\n",
        "    uint64_t va_cap;\n",
        "    uint64_t va_reserved;\n",
        "    uint64_t r_ptr;\n",
        "    uint64_t r_len;\n",
        "    uint64_t r_cap;\n",
        "    uint64_t next_res_id;\n",
        "    uint64_t f_ptr;\n",
        "    uint64_t f_len;\n",
        "    uint64_t f_cap;\n",
        "    uint64_t reserved0;\n",
        "    uint64_t reserved1;\n",
        "} ExtBytesRegistry;\n",
        "#endif /* ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED */\n\n"
    ], "")
}

/// Target-aware C99/C++-compatible header emitter with explicit ext-bytes lifecycle toggle `has-eb`.
pub fn xa_ffi_emit_header_for_tgt_opts(exports: Val, externs: Val, lib_pfx: Val, tgt_desc: Val, has_eb: Val) -> Val {
    let pfx = (if lib_pfx.is_none() { "" } else { lib_pfx });
    if xa_ffi_lib_prefix_valid_p(pfx).is_none() {
        panic!("{}", concat("FFI error: invalid --lib-prefix identifier: ", pfx.to_string()));
    } else {
        let guard = if (pfx.len() > 0) {
            concat("ALIEN_FFI_HDR_", concat(xa_ffi_hex_encode_loop(pfx, 0, pfx.len(), None), "_H"))
        } else {
            "ALIEN_FFI_EXPORTS_H"
        };
        let export_names = xa_ffi_header_export_names(exports, HashMap::new());
        let cb_r1 = xa_ffi_collect_cb_typedefs_decls(externs, pfx, HashMap::new(), 0, None, export_names);
        let cb_r2 = xa_ffi_collect_cb_typedefs_decls(exports, pfx, nth(0, cb_r1), nth(1, cb_r1), nth(2, cb_r1), export_names);
        let cb_map = nth(0, cb_r2);
        let cb_lines = reverse(nth(2, cb_r2));
        let cb_sec = if cb_lines.is_none() {
            ""
        } else {
            concat("/* Callback function-pointer typedefs */\n", concat(xa_ffi_join_strs(cb_lines, ""), "\n"))
        };
        let hdr = xa_ffi_join_strs(vec![
            "/* Auto-generated by Alien (--emit-header). Do not edit by hand.\n",
            " *\n",
            " * Safety and ABI Contract (v1):\n",
            " * - c-str is param-only in v1 (disallowed as return values).\n",
            " * - ",
            pfx,
            "alien_last_error() returns a thread-local NUL-terminated UTF-8\n",
            " *   error string (or NULL) valid until the next Alien call or thread\n",
            " *   detach on the same thread.\n",
            " * - Throwing C++ exceptions, calling longjmp(), or POSIX thread\n",
            " *   cancellation across active Alien frames is Undefined Behavior.\n",
            " * - The host must quiesce all concurrent calls into this library and\n",
            " *   detach or join all worker threads before calling\n",
            " *   ",
            pfx,
            "alien_lib_shutdown() or dlclose().\n",
            " */\n#ifndef ",
            guard,
            "\n#define ",
            guard,
            "\n\n"
        ], "");
        let incs = concat("#include <stdint.h>\n#include <stddef.h>\n#include <stdbool.h>\n\n", "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n");
        let eb_reg = (if al_truthy(&(has_eb)) { xa_ffi_emit_eb_registry_block() } else { "" });
        let eb_life = if al_truthy(&(has_eb)) {
            xa_ffi_join_strs(vec![
                "/* Runtime Request R2 ext-bytes host mapping lifecycle exports */\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_registry_init(ExtBytesRegistry *reg, size_t reg_size, uint32_t abi_version);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_bind_registry(ExtBytesRegistry *reg);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_disable_host_reg(void);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_set_va_cap(uint64_t cap_bytes);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_va_reserve(uint64_t byte_len, uint64_t *out_res_id);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_va_release(uint64_t res_id);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_va_quarantine_raw(uint64_t res_id, uint64_t foot_lo, uint64_t foot_hi);\n",
                "int64_t ",
                pfx,
                "alien_ext_bytes_register(const void *base, size_t len, uint64_t owner_tag, uint32_t unmap_mode, uint64_t res_id);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_pin(int64_t slot_tok);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_unpin(int64_t slot_tok);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_revoke(int64_t slot_tok);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_force_revoke_tag(uint64_t owner_tag, uint32_t flags);\n",
                "int32_t ",
                pfx,
                "alien_ext_bytes_force_revoke_thread(uint32_t flags);\n\n"
            ], "")
        } else {
            "\n"
        };
        let life = xa_ffi_join_strs(vec![
            "/* Alien library lifecycle and error-reporting exports */\n",
            "uint32_t ",
            pfx,
            "alien_abi_version(void);\n",
            "int32_t ",
            pfx,
            "alien_lib_init(void);\n",
            "int32_t ",
            pfx,
            "alien_lib_thread_detach(void);\n",
            "int32_t ",
            pfx,
            "alien_lib_shutdown(void);\n",
            "const char *",
            pfx,
            "alien_last_error(void);\n",
            eb_life
        ], "");
        let body = if exports.is_none() {
            ""
        } else {
            concat("/* User-exported Alien functions (export-c) */\n", concat(xa_ffi_emit_exports_loop_cb_pfx(exports, cb_map, pfx, ""), "\n"))
        };
        let ftr = concat("#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", concat(guard, " */\n"));
        xa_ffi_join_strs(vec![hdr, incs, eb_reg, cb_sec, life, body, ftr], "")
    }
}

/// Target-aware C99/C++-compatible header emitter: omits the 13 POSIX R2 host-mapping exports on Win64 and Wasm32.
pub fn xa_ffi_emit_header_for_tgt(exports: Val, externs: Val, lib_pfx: Val, tgt_desc: Val) -> Val {
    xa_ffi_emit_header_for_tgt_opts(exports, externs, lib_pfx, tgt_desc, xa_ffi_tgt_has_eb_host_p(tgt_desc))
}

/// Emit a deterministic, C99/C++-compatible header with deduplicated callback typedefs, lifecycle exports, and user exports.
pub fn xa_ffi_emit_header_ext(exports: Val, externs: Val, lib_pfx: Val) -> Val {
    xa_ffi_emit_header_for_tgt(exports, externs, lib_pfx, None)
}

/// Emit a deterministic, C99/C++-compatible header declaring the 5 lifecycle exports and every `(export-c ...)` entry.
pub fn xa_ffi_emit_header(exports: Val, lib_pfx: Val) -> Val {
    xa_ffi_emit_header_ext(exports, None, lib_pfx)
}

/// Report whether an FFI type AST represents a structured `(c-fn ...)` callback type.
pub fn xa_ffi_c_fn_ty_p(fty: Val) -> Val {
    (pairp(fty) && (head(fty) == sym("c-fn")))
}

/// Extract the FFI type from a parameter entry of the form `(name . ty)`, `(name ty)`, or bare `ty`.
pub fn xa_ffi_param_ty_of(p: Val) -> Val {
    if al_truthy(&(xa_ffi_c_fn_ty_p(p))) {
        p
    } else if stringp(p) {
        p
    } else if pairp(p) {
        let d = tail(p);
        let ty = (if (pairp(d) && tail(d).is_none() && xa_ffi_c_fn_ty_p(d).is_none()) { head(d) } else { d });
        if symbolp(ty) {
            ty.to_string()
        } else {
            ty
        }
    } else {
        p.to_string()
    }
}

/// Return the natural C ABI scalar byte size for an FFI boundary type (`bool`=1, `i32`/`u32`/`f32`=4, 64-bit/ptr/`c-fn`=8).
pub fn xa_ffi_type_size(ty: Val) -> Val {
    if al_truthy(&(xa_ffi_c_fn_ty_p(ty))) {
        8
    } else if (ty == "bool") {
        1
    } else if ((ty == "i32") || (ty == "u32") || (ty == "f32")) {
        4
    } else {
        8
    }
}

/// Round non-negative byte offset `off` up to the next multiple of power-of-two `align`.
pub fn xa_ffi_align_up(off: Val, align: Val) -> Val {
    if (align <= 1) {
        off
    } else {
        let rem = (off & al_wrap((align - 1)));
        if (rem == 0) {
            off
        } else {
            al_wrap((off + al_wrap((align - rem))))
        }
    }
}

/// Classify Win64 x86-64 arguments: single positional slot 0..3 in regs, 4..15 at `[rsp + 32 + (slot - 4)*8]` (`c-bytes` takes 2 slots).
pub fn xa_ffi_classify_win64_at(ps: Val, idx: Val, pos: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let ty = xa_ffi_param_ty_of(head(ps));
        let sz = xa_ffi_type_size(ty);
        if ((ty == "c-bytes") || (ty == "c-mut-bytes")) {
            let p_cls = (if (pos < 4) { "gpr" } else { "stack" });
            let p_slot = (if (pos < 4) { pos } else { al_wrap((32 + al_wrap((al_wrap((pos - 4)) * 8)))) });
            let p1 = al_wrap((pos + 1));
            let l_cls = (if (p1 < 4) { "gpr" } else { "stack" });
            let l_slot = (if (p1 < 4) { p1 } else { al_wrap((32 + al_wrap((al_wrap((p1 - 4)) * 8)))) });
            xa_ffi_classify_win64_at(tail(ps), al_wrap((idx + 1)), al_wrap((pos + 2)), cons(vec![idx, "cbytes", cons(p_cls, p_slot), cons(l_cls, l_slot)], acc))
        } else {
            let cls = if (pos < 4) {
                (if al_truthy(&(xa_ffi_type_is_fpr_p(ty))) { "fpr" } else { "gpr" })
            } else {
                "stack"
            };
            let slot = (if (pos < 4) { pos } else { al_wrap((32 + al_wrap((al_wrap((pos - 4)) * 8)))) });
            xa_ffi_classify_win64_at(tail(ps), al_wrap((idx + 1)), al_wrap((pos + 1)), cons(vec![idx, cls, slot, sz], acc))
        }
    }
}

/// Wrapper for Win64 argument classification starting at positional slot `idx`.
pub fn xa_ffi_classify_win64_loop(ps: Val, idx: Val, acc: Val) -> Val {
    xa_ffi_classify_win64_at(ps, idx, idx, acc)
}

/// Classify independent-counter 8-byte-stack ABI arguments (SysV x86-64 with max-gpr=6; Linux AAPCS64 with max-gpr=8).
pub fn xa_ffi_classify_indep8_loop(ps: Val, idx: Val, gpr: Val, fpr: Val, stk_off: Val, max_gpr: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let ty = xa_ffi_param_ty_of(head(ps));
        let sz = xa_ffi_type_size(ty);
        let is_fpr = xa_ffi_type_is_fpr_p(ty);
        if ((ty == "c-bytes") || (ty == "c-mut-bytes")) {
            let p_cls = (if (gpr < max_gpr) { "gpr" } else { "stack" });
            let p_slot = (if (gpr < max_gpr) { gpr } else { stk_off });
            let g1 = (if (gpr < max_gpr) { al_wrap((gpr + 1)) } else { gpr });
            let s1 = (if (gpr < max_gpr) { stk_off } else { al_wrap((stk_off + 8)) });
            let l_cls = (if (g1 < max_gpr) { "gpr" } else { "stack" });
            let l_slot = (if (g1 < max_gpr) { g1 } else { s1 });
            let g2 = (if (g1 < max_gpr) { al_wrap((g1 + 1)) } else { g1 });
            let s2 = (if (g1 < max_gpr) { s1 } else { al_wrap((s1 + 8)) });
            xa_ffi_classify_indep8_loop(tail(ps), al_wrap((idx + 1)), g2, fpr, s2, max_gpr, cons(vec![idx, "cbytes", cons(p_cls, p_slot), cons(l_cls, l_slot)], acc))
        } else if (al_truthy(&(is_fpr)) && (fpr < 8)) {
            xa_ffi_classify_indep8_loop(tail(ps), al_wrap((idx + 1)), gpr, al_wrap((fpr + 1)), stk_off, max_gpr, cons(vec![idx, "fpr", fpr, sz], acc))
        } else if (is_fpr.is_none() && (gpr < max_gpr)) {
            xa_ffi_classify_indep8_loop(tail(ps), al_wrap((idx + 1)), al_wrap((gpr + 1)), fpr, stk_off, max_gpr, cons(vec![idx, "gpr", gpr, sz], acc))
        } else {
            xa_ffi_classify_indep8_loop(tail(ps), al_wrap((idx + 1)), gpr, fpr, al_wrap((stk_off + 8)), max_gpr, cons(vec![idx, "stack", stk_off, sz], acc))
        }
    }
}

/// Classify Apple arm64 (AAPCS64-Darwin) arguments: packed naturally-aligned fixed stack args, 8-byte variadic stack slots.
pub fn xa_ffi_classify_apple_a64_loop(ps: Val, idx: Val, gpr: Val, fpr: Val, stk_off: Val, nfixed: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let ty = xa_ffi_param_ty_of(head(ps));
        let sz = xa_ffi_type_size(ty);
        let is_fpr = xa_ffi_type_is_fpr_p(ty);
        let is_var = ((nfixed > 0) && (idx >= nfixed));
        if ((ty == "c-bytes") || (ty == "c-mut-bytes")) {
            let p_cls = (if (gpr < 8) { "gpr" } else { "stack" });
            let p_off = (if (gpr < 8) { gpr } else { xa_ffi_align_up(stk_off, 8) });
            let g1 = (if (gpr < 8) { al_wrap((gpr + 1)) } else { gpr });
            let s1 = (if (gpr < 8) { stk_off } else { al_wrap((p_off + 8)) });
            let l_cls = (if (g1 < 8) { "gpr" } else { "stack" });
            let l_off = (if (g1 < 8) { g1 } else { xa_ffi_align_up(s1, 8) });
            let g2 = (if (g1 < 8) { al_wrap((g1 + 1)) } else { g1 });
            let s2 = (if (g1 < 8) { s1 } else { al_wrap((l_off + 8)) });
            xa_ffi_classify_apple_a64_loop(tail(ps), al_wrap((idx + 1)), g2, fpr, s2, nfixed, cons(vec![idx, "cbytes", cons(p_cls, p_off), cons(l_cls, l_off)], acc))
        } else if al_truthy(&(is_var)) {
            let off = xa_ffi_align_up(stk_off, 8);
            xa_ffi_classify_apple_a64_loop(tail(ps), al_wrap((idx + 1)), gpr, fpr, al_wrap((off + 8)), nfixed, cons(vec![idx, "stack", off, 8], acc))
        } else if (al_truthy(&(is_fpr)) && (fpr < 8)) {
            xa_ffi_classify_apple_a64_loop(tail(ps), al_wrap((idx + 1)), gpr, al_wrap((fpr + 1)), stk_off, nfixed, cons(vec![idx, "fpr", fpr, sz], acc))
        } else if (is_fpr.is_none() && (gpr < 8)) {
            xa_ffi_classify_apple_a64_loop(tail(ps), al_wrap((idx + 1)), al_wrap((gpr + 1)), fpr, stk_off, nfixed, cons(vec![idx, "gpr", gpr, sz], acc))
        } else {
            let off = xa_ffi_align_up(stk_off, sz);
            xa_ffi_classify_apple_a64_loop(tail(ps), al_wrap((idx + 1)), gpr, fpr, al_wrap((off + sz)), nfixed, cons(vec![idx, "stack", off, sz], acc))
        }
    }
}

/// Classify FFI parameter list into `(list param-index class slot size)` entries for target descriptor `td` and `nfixed`.
pub fn xa_ffi_classify_args(params: Val, td: Val, nfixed: Val) -> Val {
    let nf = (if (numberp(nfixed) && (nfixed > 0)) { nfixed } else { 0 });
    if al_truthy(&(xa_tgt_win64_abi_p(td))) {
        xa_ffi_classify_win64_loop(params, 0, None)
    } else if al_truthy(&(xa_tgt_x64_p(td))) {
        xa_ffi_classify_indep8_loop(params, 0, 0, 0, 0, 6, None)
    } else if (al_truthy(&(xa_tgt_a64_p(td))) && al_truthy(&(xa_tgt_apple_p(td)))) {
        xa_ffi_classify_apple_a64_loop(params, 0, 0, 0, 0, nf, None)
    } else {
        xa_ffi_classify_indep8_loop(params, 0, 0, 0, 0, 8, None)
    }
}

/// Clang's modulemap lexer retains escapes in header names; reject ambiguous path bytes rather than changing the lookup path.
pub fn xa_ffi_modulemap_path_safe_p(path: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let c = al_at(path, i);
        if (c >= 32) {
            if (!(c == 127)) {
                if (!(c == 34)) {
                    (if (!(c == 92)) { xa_ffi_modulemap_path_safe_p(path, al_wrap((i + 1)), n) } else { None })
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
}

/// Return true when `mod-name` is a valid C identifier and not a reserved Clang/Swift modulemap directive keyword.
pub fn xa_ffi_modulemap_name_valid_p(mod_name: Val) -> Val {
    if al_truthy(&(xa_ffi_c_ident_p(mod_name))) {
        (!(al_truthy(&(xa_ffi_str_in_p(mod_name, vec![
            "module",
            "explicit",
            "framework",
            "extern",
            "export",
            "export_as",
            "use",
            "requires",
            "header",
            "umbrella",
            "textual",
            "private",
            "exclude",
            "link",
            "config_macros",
            "conflict"
        ])))))
    } else {
        None
    }
}

/// Emit a validated Clang/Swift `module.modulemap` referencing `hdr-file` for module `mod-name`.
pub fn xa_ffi_emit_modulemap(mod_name: Val, hdr_file: Val) -> Val {
    if (!al_truthy(&(xa_ffi_modulemap_name_valid_p(mod_name)))) {
        panic!("{}", concat("FFI error: invalid modulemap module name: ", mod_name.to_string()));
    } else if (stringp(hdr_file).is_none() || (hdr_file.len() == 0)) {
        panic!("{}", "FFI error: modulemap header path must be a non-empty string");
    } else if (!(al_truthy(&(xa_ffi_modulemap_path_safe_p(hdr_file, 0, hdr_file.len()))))) {
        panic!("{}", "FFI error: modulemap header path cannot contain quotes, backslashes, or control bytes");
    } else {
        concat("module ", concat(mod_name, concat(" {\n  header \"", concat(hdr_file, "\"\n  export *\n}\n"))))
    }
}

/// Collect static `ffi-callback` descriptors `(list cb-label alien-fn-name ((name ty) ...) ret-ty)` recorded in `cmod`.
pub fn xa_ffi_collect_callbacks(cmod: Val) -> Val {
    xa_ffi_cb_descs_frozen(head(xa_ffi_collect_callbacks_full(cmod)), None)
}

/// Map a whitelisted read-only string runtime builtin to its `no-tc` borrowed-descriptor-aware helper, or nil.
pub fn xa_ffi_cstr_rt_map(nm: Val) -> Val {
    if (nm == "rt_b_string_find") {
        "rt_lib_cstr_find"
    } else if (nm == "rt_b_bytes_find_byte") {
        "rt_lib_cstr_find_byte"
    } else if (nm == "rt_b_bytes_find_byte_in") {
        "rt_lib_cstr_find_byte_in"
    } else if (nm == "rt_b_string_eq_at") {
        "rt_lib_cstr_eq_at"
    } else if (nm == "rt_b_bytes_skip_ws") {
        "rt_lib_cstr_skip_ws"
    } else if (nm == "rt_b_bytes_find_json_special") {
        "rt_lib_cstr_find_json_special"
    } else if (nm == "rt_b_bytes_find_html_special") {
        "rt_lib_cstr_find_html_special"
    } else {
        None
    }
}

/// Report whether a whitelisted `rt_b_*` string builtin always returns a tagged fixnum (not a boolean).
pub fn xa_ffi_cstr_rt_fix_p(nm: Val) -> Val {
    xa_be_x64_leaf_in_p(
        nm,
        vec![
            "rt_b_string_find",
            "rt_b_bytes_find_byte",
            "rt_b_bytes_find_byte_in",
            "rt_b_bytes_skip_ws",
            "rt_b_bytes_find_json_special",
            "rt_b_bytes_find_html_special"
        ]
    )
}

/// Report whether runtime routine `nm` is a cold trap or arithmetic overflow fallback safe to convert into leaf bailout.
pub fn xa_ffi_cstr_rt_bail_p(nm: Val) -> Val {
    if stringp(nm) {
        al_or(
            (if (nm.len() >= 7) { string_eq_at(nm, 0, "rt_err_") } else { None }),
            || al_or(
                (if (nm.len() >= 11) { string_eq_at(nm, 0, "rt_w1d_err_") } else { None }),
                || xa_be_x64_leaf_in_p(
                    nm,
                    vec![
                        "rt_prim_oob",
                        "rt_prim_oob_val",
                        "rt_div_zero",
                        "rt_b_error",
                        "rt_sb_stack_err",
                        "rt_b_char_code_at",
                        "rt_b_string_length",
                        "rt_add2",
                        "rt_sub2",
                        "rt_mul2",
                        "rt_div2",
                        "rt_mod2",
                        "rt_b_lt",
                        "rt_b_le",
                        "rt_b_gt",
                        "rt_b_ge",
                        "rt_b_num_eq"
                    ]
                )
            )
        )
    } else {
        None
    }
}

/// Report whether an AIR-L fact list carries `(kind string)`.
// local
fn xa_ffi_cstr_facts_str_p(facts: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) &&
        (head(head(facts)).to_string() == "kind") &&
        pairp(tail(head(facts))) &&
        ((nth(1, head(facts))).to_string() == "string")) {
        true
    } else {
        xa_ffi_cstr_facts_str_p(tail(facts))
    }
}

/// Extract SSA variable name from operand `o`, or nil.
// local
fn xa_ffi_cstr_op_var(o: Val) -> Val {
    if (pairp(o) && al_eq(head(o), sym("var"))) {
        nth(1, o)
    } else {
        None
    }
}

/// Extract integer immediate value from operand `o`, or nil.
// local
fn xa_ffi_cstr_op_immi(o: Val) -> Val {
    if (pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1, o))) {
        nth(1, o)
    } else {
        None
    }
}

/// Extract symbol string from an `imm-sym` operand, or nil.
// local
fn xa_ffi_cstr_op_sym(o: Val) -> Val {
    if (pairp(o) && al_eq(head(o), sym("imm-sym"))) {
        (nth(1, o)).to_string()
    } else {
        None
    }
}

/// Report whether an AIR-L opcode is an allowed pure scalar instruction for `c-str` leaf closures.
// local
fn xa_ffi_cstr_air_op_ok_p(op: Val) -> Val {
    al_or(
        xa_be_x64_leaf_air_op_ok_p(op),
        || xa_be_x64_leaf_in_p(op, vec!["l.add.ovf", "l.sub.ovf", "l.mul.ovf"])
    )
}

/// Classify a string `l.load` / `l.loadx` instruction: returns `(cons kind base-op)` or nil if disallowed.
// local
fn xa_ffi_cstr_load_check(op: Val, args: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)).to_string() } else { "" });
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let nrem = xa_list_len(rem);
    if (((op == "l.load") || (op == "l.load.zext")) && (nrem == 2)) {
        let b = nth(0, rem);
        let d = xa_ffi_cstr_op_immi(nth(1, rem));
        if ((op == "l.load") && (mty == "i64") && (d == 6) && (!xa_ffi_cstr_op_var(b).is_none())) {
            cons(sym("len"), b)
        } else if ((mty == "i8") && numberp(d) && (d >= 14) && (!xa_ffi_cstr_op_var(b).is_none())) {
            cons(sym("byte"), b)
        } else {
            None
        }
    } else if (((op == "l.loadx") || (op == "l.loadx.zext")) && (nrem == 4)) {
        let b = nth(0, rem);
        let sc = xa_ffi_cstr_op_immi(nth(2, rem));
        let d = xa_ffi_cstr_op_immi(nth(3, rem));
        if ((mty == "i8") && (sc == 1) && numberp(d) && (d >= 14) && (!xa_ffi_cstr_op_var(b).is_none())) {
            cons(sym("bytex"), b)
        } else {
            None
        }
    } else {
        None
    }
}

/// Record fixnum, string, and borrowed-propagation rules for one pure instruction onto `st`.
/// `st` is `(defs fix-rules str-rules bs-rules lit-p load-bases ucalls has-bail)`.
// local
fn xa_ffi_cstr_add_inst_rules(op: Val, args: Val, facts: Val, d0: Val, fn_lbl_map: Val, idx: Val, st: Val) -> Val {
    let defs = nth(0, st);
    let fr = nth(1, st);
    let sr = nth(2, st);
    let br = nth(3, st);
    let lit = nth(4, st);
    let lbs = nth(5, st);
    let ucs = nth(6, st);
    let hb = nth(7, st);
    let a0 = (if pairp(args) { head(args) } else { None });
    if (op == "h.const") {
        if (pairp(a0) &&
            (al_eq(head(a0), sym("imm-i")) ||
                al_eq(head(a0), sym("imm-nil")) ||
                al_eq(head(a0), sym("imm-t")))) {
            vec![defs, xa_be_x64_leaf_inst_rule(op, args, d0, fr), sr, br, lit, lbs, ucs, hb]
        } else if (pairp(a0) &&
            al_eq(head(a0), sym("imm-data")) &&
            al_truthy(&(xa_ffi_cstr_facts_str_p(facts))) &&
            (!d0.is_none())) {
            vec![defs, fr, cons(cons(d0, None), sr), br, true, lbs, ucs, hb]
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_ffi_cstr_air_op_ok_p(op))) {
        let fr1 = xa_be_x64_leaf_inst_rule(op, args, d0, fr);
        let sr1 = (if d0.is_none() { sr } else { (if ((op == "h.refine") && pairp(a0)) { cons(cons(d0, vec![a0]), sr) } else { (if ((op == "l.select") && (xa_list_len(args) == 3)) { cons(cons(d0, tail(args)), sr) } else { sr }) }) });
        let br1 = (if d0.is_none() { br } else { (if ((op == "h.refine") && pairp(a0)) { cons(cons(d0, vec![a0]), br) } else { (if ((op == "l.select") && (xa_list_len(args) == 3)) { cons(cons(d0, tail(args)), br) } else { br }) }) });
        vec![defs, fr1, sr1, br1, lit, lbs, ucs, hb]
    } else if ((op == "l.load") || (op == "l.load.zext") || (op == "l.loadx") || (op == "l.loadx.zext")) {
        let lc = xa_ffi_cstr_load_check(op, args);
        if lc.is_none() {
            sym("fail")
        } else {
            vec![defs, fr, sr, br, lit, cons(tail(lc), lbs), ucs, hb]
        }
    } else if (op == "call.rt") {
        let rt = xa_ffi_cstr_op_sym(a0);
        if rt.is_none() {
            sym("fail")
        } else if (!xa_ffi_cstr_rt_map(rt).is_none()) {
            let fr1 = if ((!d0.is_none()) && al_truthy(&(xa_ffi_cstr_rt_fix_p(rt)))) {
                cons(cons(d0, None), fr)
            } else {
                fr
            };
            vec![defs, fr1, sr, br, lit, lbs, ucs, hb]
        } else if al_truthy(&(xa_ffi_cstr_rt_bail_p(rt))) {
            vec![defs, fr, sr, br, lit, lbs, ucs, true]
        } else {
            sym("fail")
        }
    } else if (op == "call") {
        let cnm = xa_ffi_cstr_op_sym(a0);
        let clbl = (if cnm.is_none() { None } else { xa_obj_resolve_fn_lbl(cnm, fn_lbl_map) });
        let hit = (if clbl.is_none() { None } else { idx.get(clbl) });
        let cargs = (if pairp(args) { tail(args) } else { None });
        if (hit.is_none() || (!(xa_list_len(cargs) == xa_list_len(xa_air_fn_params(head(hit)))))) {
            sym("fail")
        } else {
            let fr1 = (if d0.is_none() { fr } else { cons(cons(d0, vec![vec![sym("fn-ret"), clbl]]), fr) });
            vec![defs, fr1, sr, br, lit, lbs, cons(vec![clbl, cargs, d0, None], ucs), hb]
        }
    } else {
        sym("fail")
    }
}

/// Scan instructions `i..n-1` of one AIR-L block, returning updated block state or `'fail`.
// local
fn xa_ffi_cstr_scan_insts(insts: Val, i: Val, n: Val, fn_lbl_map: Val, idx: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins);
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let facts = xa_air_inst_facts(ins);
        let ndefs = xa_be_x64_leaf_add_defs(dsts, nth(0, st));
        if al_eq(ndefs, sym("fail")) {
            sym("fail")
        } else {
            let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
            let st1 = vec![ndefs, nth(1, st), nth(2, st), nth(3, st), nth(4, st), nth(5, st), nth(6, st), nth(7, st)];
            let st2 = xa_ffi_cstr_add_inst_rules(op, args, facts, d0, fn_lbl_map, idx, st1);
            if al_eq(st2, sym("fail")) {
                sym("fail")
            } else {
                xa_ffi_cstr_scan_insts(insts, al_wrap((i + 1)), n, fn_lbl_map, idx, st2)
            }
        }
    }
}

/// Scan all blocks of an AIR-L function into a summary record, omitting outgoing edges from unconditional bailout blocks.
/// `acc` is `(defs fr sr br lit lbs ucalls edges rets bpm pns bail-blks)`.
// local
fn xa_ffi_cstr_scan_blks(blks: Val, b: Val, nb: Val, entry: Val, fn_lbl_map: Val, idx: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let bname = xa_air_blk_name(blk);
        let bpm0 = nth(9, acc);
        let dup = ((b > 0) && (bpm0.contains_key(bname) || (bname == entry)));
        let bps = (if (b == 0) { None } else { xa_air_blk_params(blk) });
        let bnames = xa_be_x64_leaf_names(bps, None);
        let defs1 = xa_be_x64_leaf_add_defs(bps, nth(0, acc));
        let insts = xa_air_blk_insts(blk);
        let bst = if (al_truthy(&(dup)) || al_eq(defs1, sym("fail"))) {
            sym("fail")
        } else {
            xa_ffi_cstr_scan_insts(insts, 0, xa_air_v_ninsts(insts), fn_lbl_map, idx, vec![defs1, nth(1, acc), nth(2, acc), nth(3, acc), nth(4, acc), None, None, None])
        };
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm);
        let targs = xa_air_term_args(tm);
        if al_eq(bst, sym("fail")) {
            sym("fail")
        } else {
            let hb = nth(7, bst);
            let is_trap = ((top == "trap") || (top == "unreachable"));
            let is_bail = (if al_truthy(&(hb)) { hb } else { is_trap });
            let bpm = (if (b == 0) { bpm0 } else { map_put(bpm0, bname, bnames) });
            let pns = xa_rev_prepend(bnames, nth(10, acc));
            let lbs = (if al_truthy(&(is_bail)) { nth(5, acc) } else { xa_rev_prepend(nth(5, bst), nth(5, acc)) });
            let ucs = xa_rev_prepend(nth(6, bst), nth(6, acc));
            let bblks = (if al_truthy(&(is_bail)) { map_put(nth(11, acc), bname, true) } else { nth(11, acc) });
            let edges = nth(7, acc);
            let rets = nth(8, acc);
            if ((b == 0) && al_truthy(&(is_bail))) {
                sym("fail")
            } else if al_truthy(&(is_bail)) {
                xa_ffi_cstr_scan_blks(blks, al_wrap((b + 1)), nb, entry, fn_lbl_map, idx, vec![
                    nth(0, bst),
                    nth(1, bst),
                    nth(2, bst),
                    nth(3, bst),
                    nth(4, bst),
                    lbs,
                    ucs,
                    edges,
                    rets,
                    bpm,
                    pns,
                    bblks
                ])
            } else if ((top == "ret") && (xa_list_len(targs) == 1)) {
                xa_ffi_cstr_scan_blks(blks, al_wrap((b + 1)), nb, entry, fn_lbl_map, idx, vec![
                    nth(0, bst),
                    nth(1, bst),
                    nth(2, bst),
                    nth(3, bst),
                    nth(4, bst),
                    lbs,
                    ucs,
                    edges,
                    cons(head(targs), rets),
                    bpm,
                    pns,
                    bblks
                ])
            } else if ((top == "jump") &&
                (xa_list_len(targs) == 1) &&
                al_truthy(&(xa_be_x64_leaf_bref_p(head(targs)))) &&
                (!(nth(1, head(targs)) == entry))) {
                xa_ffi_cstr_scan_blks(blks, al_wrap((b + 1)), nb, entry, fn_lbl_map, idx, vec![
                    nth(0, bst),
                    nth(1, bst),
                    nth(2, bst),
                    nth(3, bst),
                    nth(4, bst),
                    lbs,
                    ucs,
                    cons(cons(nth(1, head(targs)), nth(2, head(targs))), edges),
                    rets,
                    bpm,
                    pns,
                    bblks
                ])
            } else if ((top == "br") &&
                (xa_list_len(targs) == 3) &&
                al_truthy(&(xa_be_x64_leaf_bref_p(nth(1, targs)))) &&
                al_truthy(&(xa_be_x64_leaf_bref_p(nth(2, targs)))) &&
                (!(nth(1, nth(1, targs)) == entry)) &&
                (!(nth(1, nth(2, targs)) == entry))) {
                xa_ffi_cstr_scan_blks(blks, al_wrap((b + 1)), nb, entry, fn_lbl_map, idx, vec![
                    nth(0, bst),
                    nth(1, bst),
                    nth(2, bst),
                    nth(3, bst),
                    nth(4, bst),
                    lbs,
                    ucs,
                    cons(
                        cons(nth(1, nth(1, targs)), nth(2, nth(1, targs))),
                        cons(cons(nth(1, nth(2, targs)), nth(2, nth(2, targs))), edges)
                    ),
                    rets,
                    bpm,
                    pns,
                    bblks
                ])
            } else if ((top == "tailcall.rt") && pairp(targs)) {
                let rt = xa_ffi_cstr_op_sym(head(targs));
                if rt.is_none() {
                    sym("fail")
                } else if (!xa_ffi_cstr_rt_map(rt).is_none()) {
                    let rets1 = (if al_truthy(&(xa_ffi_cstr_rt_fix_p(rt))) { rets } else { cons(vec![sym("non-fix")], rets) });
                    xa_ffi_cstr_scan_blks(blks, al_wrap((b + 1)), nb, entry, fn_lbl_map, idx, vec![
                        nth(0, bst),
                        nth(1, bst),
                        nth(2, bst),
                        nth(3, bst),
                        nth(4, bst),
                        lbs,
                        ucs,
                        edges,
                        rets1,
                        bpm,
                        pns,
                        bblks
                    ])
                } else if al_truthy(&(xa_ffi_cstr_rt_bail_p(rt))) {
                    if (b == 0) {
                        sym("fail")
                    } else {
                        xa_ffi_cstr_scan_blks(blks, al_wrap((b + 1)), nb, entry, fn_lbl_map, idx, vec![
                            nth(0, bst),
                            nth(1, bst),
                            nth(2, bst),
                            nth(3, bst),
                            nth(4, bst),
                            nth(5, acc),
                            ucs,
                            edges,
                            rets,
                            bpm,
                            pns,
                            map_put(nth(11, acc), bname, true)
                        ])
                    }
                } else {
                    sym("fail")
                }
            } else if ((top == "tailcall") && pairp(targs)) {
                let cnm = xa_ffi_cstr_op_sym(head(targs));
                let clbl = (if cnm.is_none() { None } else { xa_obj_resolve_fn_lbl(cnm, fn_lbl_map) });
                let hit = (if clbl.is_none() { None } else { idx.get(clbl) });
                let cargs = tail(targs);
                if (hit.is_none() || (!(xa_list_len(cargs) == xa_list_len(xa_air_fn_params(head(hit)))))) {
                    sym("fail")
                } else {
                    xa_ffi_cstr_scan_blks(blks, al_wrap((b + 1)), nb, entry, fn_lbl_map, idx, vec![
                        nth(0, bst),
                        nth(1, bst),
                        nth(2, bst),
                        nth(3, bst),
                        nth(4, bst),
                        lbs,
                        cons(vec![clbl, cargs, None, true], ucs),
                        edges,
                        cons(vec![sym("fn-ret"), clbl], rets),
                        bpm,
                        pns,
                        bblks
                    ])
                }
            } else {
                sym("fail")
            }
        }
    }
}

/// Seed parameter rules for boolean mask `mask` (`t` adds `(param-name)` to `rules`).
// local
fn xa_ffi_cstr_mask_rules(fps: Val, mask: Val, rules: Val) -> Val {
    if (fps.is_none() || mask.is_none()) {
        rules
    } else {
        xa_ffi_cstr_mask_rules(tail(fps), tail(mask), if al_truthy(&(head(mask))) {
            cons(cons(xa_air_v_param_name(head(fps)), None), rules)
        } else {
            rules
        })
    }
}

/// Report whether any operand in `os` is a variable marked in map `m`.
// local
fn xa_ffi_cstr_any_in_p(os: Val, m: Val) -> Val {
    if os.is_none() {
        None
    } else if al_truthy(&({
        let v = xa_ffi_cstr_op_var(head(os));
        (if (!v.is_none()) { m.get(v) } else { None })
    })) {
        true
    } else {
        xa_ffi_cstr_any_in_p(tail(os), m)
    }
}

/// One least-fixpoint sweep for borrowed-string membership `bsm` (union across all incoming sources).
// local
fn xa_ffi_cstr_bs_sweep(rules: Val, bsm: Val, changed: Val) -> Val {
    if rules.is_none() {
        cons(bsm, changed)
    } else {
        let r = head(rules);
        if ((!al_truthy(&(bsm.get(head(r))))) &&
            (tail(r).is_none() || al_truthy(&(xa_ffi_cstr_any_in_p(tail(r), bsm))))) {
            xa_ffi_cstr_bs_sweep(tail(rules), map_put(bsm, head(r), true), true)
        } else {
            xa_ffi_cstr_bs_sweep(tail(rules), bsm, changed)
        }
    }
}

/// Compute least fixpoint of `bsm` (every SSA name that may hold a borrowed `c-str` descriptor), or `'fail`.
// local
fn xa_ffi_cstr_bs_fix(rules: Val, bsm: Val, fuel: Val) -> Val {
    let r = xa_ffi_cstr_bs_sweep(rules, bsm, None);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (fuel <= 0) {
        sym("fail")
    } else {
        xa_ffi_cstr_bs_fix(rules, head(r), al_wrap((fuel - 1)))
    }
}

/// Check whether `(op a b)` is `(op v imm)` or `(op imm v)` with `v` in `m` and immediate equal to `k`.
// local
fn xa_ffi_cstr_bin_imm_p(args: Val, m: Val, k: Val) -> Val {
    if (!(xa_list_len(args) == 2)) {
        None
    } else {
        let v0 = xa_ffi_cstr_op_var(nth(0, args));
        let v1 = xa_ffi_cstr_op_var(nth(1, args));
        let i0 = xa_ffi_cstr_op_immi(nth(0, args));
        let i1 = xa_ffi_cstr_op_immi(nth(1, args));
        al_or(
            (if (!v0.is_none()) { (if al_truthy(&(m.get(v0))) { (i1 == k) } else { None }) } else { None }),
            || (if (!v1.is_none()) { (if al_truthy(&(m.get(v1))) { (i0 == k) } else { None }) } else { None })
        )
    }
}

/// Collect `bs-bits` (`l.val.bits` of borrowed `c-str`) and `bs-sub` (`(l.sub bits 2)`) sets across non-bailout blocks.
// local
fn xa_ffi_cstr_collect_bs_bits(insts: Val, i: Val, n: Val, bsm: Val, bb: Val, bs: Val) -> Val {
    if (i >= n) {
        cons(bb, bs)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins);
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        if ((op == "l.val.bits") &&
            (!d0.is_none()) &&
            pairp(args) &&
            al_truthy(&({
                let v = xa_ffi_cstr_op_var(head(args));
                (if (!v.is_none()) { bsm.get(v) } else { None })
            }))) {
            xa_ffi_cstr_collect_bs_bits(insts, al_wrap((i + 1)), n, bsm, map_put(bb, d0, true), bs)
        } else if ((op == "l.sub") &&
            (!d0.is_none()) &&
            (xa_list_len(args) == 2) &&
            al_truthy(&({
                let v = xa_ffi_cstr_op_var(nth(0, args));
                (if (!v.is_none()) { bb.get(v) } else { None })
            })) &&
            (xa_ffi_cstr_op_immi(nth(1, args)) == 2)) {
            xa_ffi_cstr_collect_bs_bits(insts, al_wrap((i + 1)), n, bsm, bb, map_put(bs, d0, true))
        } else {
            xa_ffi_cstr_collect_bs_bits(insts, al_wrap((i + 1)), n, bsm, bb, bs)
        }
    }
}

/// Verify every instruction in a non-bailout block uses `bsm`, `bb`, and `bs` only in non-escaping, pointer-oblivious ops.
// local
fn xa_ffi_cstr_check_inst_uses(insts: Val, i: Val, n: Val, bsm: Val, bb: Val, bs: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins);
        let args = xa_air_inst_args(ins);
        let uses_bsm = xa_ffi_cstr_any_in_p(args, bsm);
        let uses_bb = xa_ffi_cstr_any_in_p(args, bb);
        let uses_bs = xa_ffi_cstr_any_in_p(args, bs);
        if (al_truthy(&(uses_bsm)) &&
            (!((op == "h.refine") ||
                (op == "l.val.bits") ||
                (op == "l.select") ||
                (op == "l.load") ||
                (op == "l.load.zext") ||
                (op == "l.loadx") ||
                (op == "l.loadx.zext") ||
                (op == "call.rt") ||
                (op == "call")))) {
            None
        } else if (al_truthy(&(uses_bsm)) &&
            (op == "l.select") &&
            al_truthy(&({
                let cv = xa_ffi_cstr_op_var(head(args));
                (if (!cv.is_none()) { bsm.get(cv) } else { None })
            }))) {
            None
        } else if (al_truthy(&(uses_bsm)) &&
            ((op == "l.loadx") || (op == "l.loadx.zext")) &&
            al_truthy(&({
                let rem = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
                    tail(args)
                } else {
                    args
                };
                let iv = xa_ffi_cstr_op_var(nth(1, rem));
                (if (!iv.is_none()) { bsm.get(iv) } else { None })
            }))) {
            None
        } else if (al_truthy(&(uses_bb)) &&
            (!(((op == "l.and") && al_truthy(&(xa_ffi_cstr_bin_imm_p(args, bb, 7)))) ||
                (((op == "l.eq") || (op == "l.ne")) && al_truthy(&(xa_ffi_cstr_bin_imm_p(args, bb, 7)))) ||
                ((op == "l.sub") &&
                    (xa_list_len(args) == 2) &&
                    al_truthy(&({
                        let v0 = xa_ffi_cstr_op_var(nth(0, args));
                        (if (!v0.is_none()) { bb.get(v0) } else { None })
                    })) &&
                    (xa_ffi_cstr_op_immi(nth(1, args)) == 2))))) {
            None
        } else if (al_truthy(&(uses_bs)) &&
            (!((op == "l.and") && al_truthy(&(xa_ffi_cstr_bin_imm_p(args, bs, 7)))))) {
            None
        } else {
            xa_ffi_cstr_check_inst_uses(insts, al_wrap((i + 1)), n, bsm, bb, bs)
        }
    }
}

/// Verify non-escape and pointer-identity obliviousness across all non-bailout blocks of `blks`.
// local
fn xa_ffi_cstr_check_blks_uses(blks: Val, b: Val, nb: Val, bblks: Val, bsm: Val, bb: Val, bs: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_v_ninsts(insts);
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm);
        let targs = xa_air_term_args(tm);
        if al_truthy(&(bblks.get(bname))) {
            xa_ffi_cstr_check_blks_uses(blks, al_wrap((b + 1)), nb, bblks, bsm, bb, bs)
        } else if (!(al_truthy(&(xa_ffi_cstr_check_inst_uses(insts, 0, ni, bsm, bb, bs))))) {
            None
        } else if ((top == "ret") &&
            (al_truthy(&(xa_ffi_cstr_any_in_p(targs, bsm))) ||
                al_truthy(&(xa_ffi_cstr_any_in_p(targs, bb))) ||
                al_truthy(&(xa_ffi_cstr_any_in_p(targs, bs))))) {
            None
        } else if ((top == "br") &&
            al_truthy(&({
                let cv = xa_ffi_cstr_op_var(head(targs));
                (if (!cv.is_none()) { al_or(bsm.get(cv), || al_or(bb.get(cv), || bs.get(cv))) } else { None })
            }))) {
            None
        } else if (((top == "jump") || (top == "br")) &&
            al_truthy(&({
                let ea = if (top == "jump") {
                    nth(2, head(targs))
                } else {
                    xa_append_fast(nth(2, nth(1, targs)), nth(2, nth(2, targs)))
                };
                al_or(xa_ffi_cstr_any_in_p(ea, bb), || xa_ffi_cstr_any_in_p(ea, bs))
            }))) {
            None
        } else if (((top == "tailcall") || (top == "tailcall.rt")) &&
            (al_truthy(&(xa_ffi_cstr_any_in_p(tail(targs), bb))) ||
                al_truthy(&(xa_ffi_cstr_any_in_p(tail(targs), bs))))) {
            None
        } else {
            xa_ffi_cstr_check_blks_uses(blks, al_wrap((b + 1)), nb, bblks, bsm, bb, bs)
        }
    }
}

/// Collect `bs-bits` and `bs-sub` maps over all non-bailout blocks in two passes (ensuring `bb` is complete before `bs`).
// local
fn xa_ffi_cstr_blks_bs_bits(blks: Val, b: Val, nb: Val, bblks: Val, bsm: Val, bb: Val, bs: Val) -> Val {
    if (b >= nb) {
        cons(bb, bs)
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let insts = xa_air_blk_insts(blk);
        let r = if al_truthy(&(bblks.get(xa_air_blk_name(blk)))) {
            cons(bb, bs)
        } else {
            xa_ffi_cstr_collect_bs_bits(insts, 0, xa_air_v_ninsts(insts), bsm, bb, bs)
        };
        xa_ffi_cstr_blks_bs_bits(blks, al_wrap((b + 1)), nb, bblks, bsm, head(r), tail(r))
    }
}

/// Build a boolean parameter mask indicating which call arguments are marked in map `m`.
// local
fn xa_ffi_cstr_args_mask(args: Val, m: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let v = xa_ffi_cstr_op_var(head(args));
        xa_ffi_cstr_args_mask(tail(args), m, cons(((!v.is_none()) && (!m.get(v).is_none())), acc))
    }
}

/// Build initial `(list bs-mask str-mask fix-mask)` for root export `params`.
// local
fn xa_ffi_cstr_root_masks(params: Val, bacc: Val, facc: Val) -> Val {
    if params.is_none() {
        let bm = reverse(bacc);
        vec![bm, bm, reverse(facc)]
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        xa_ffi_cstr_root_masks(tail(params), cons((fty == "c-str"), bacc), cons(xa_be_x64_leaf_int_fty_p(fty), facc))
    }
}

/// Merge two boolean masks componentwise: logical OR when `or-p` is true, logical AND otherwise.
// local
fn xa_ffi_cstr_merge_mask(a: Val, b: Val, or_p: Val, acc: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        reverse(acc)
    } else {
        xa_ffi_cstr_merge_mask(tail(a), tail(b), or_p, cons(
            if al_truthy(&(or_p)) {
                al_or(head(a), || head(b))
            } else {
                (if al_truthy(&(head(a))) { head(b) } else { None })
            },
            acc
        ))
    }
}

/// Verify one AIR-L function under `(bs-mask str-mask fix-mask)`, returning `(fr rets has-lit ucalls bsm sm fm-loc)` or `'fail`.
// local
fn xa_ffi_cstr_verify_one(fn_: Val, bs_mask: Val, str_mask: Val, fix_mask: Val, fn_lbl_map: Val, idx: Val) -> Val {
    let fps = xa_air_fn_params(fn_);
    let rets = xa_air_fn_rets(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blks);
    let b0 = (if (nb > 0) { xa_air_v_blk_at(blks, 0) } else { None });
    let defs0 = xa_be_x64_leaf_add_defs(fps, HashMap::new());
    let st = if (b0.is_none() ||
            al_eq(defs0, sym("fail")) ||
            (!al_truthy(&(xa_be_x64_leaf_all_val_p(fps)))) ||
            (!(pairp(rets) && tail(rets).is_none() && al_truthy(&(xa_air_v_type_is_p(head(rets), "val"))))) ||
            (!(xa_list_len(fps) == xa_list_len(bs_mask))) ||
            (!(xa_be_x64_leaf_names(xa_air_blk_params(b0), None) == xa_be_x64_leaf_names(fps, None)))) {
        sym("fail")
    } else {
        xa_ffi_cstr_scan_blks(blks, 0, nb, xa_air_blk_name(b0), fn_lbl_map, idx, vec![
            defs0,
            xa_ffi_cstr_mask_rules(fps, fix_mask, None),
            xa_ffi_cstr_mask_rules(fps, str_mask, None),
            xa_ffi_cstr_mask_rules(fps, bs_mask, None),
            None,
            None,
            None,
            None,
            None,
            HashMap::new(),
            None,
            HashMap::new()
        ])
    };
    let srcs = if al_eq(st, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_edge_srcs(nth(7, st), nth(9, st), HashMap::new())
    };
    let fr = if al_eq(srcs, sym("fail")) {
        None
    } else {
        xa_be_x64_leaf_bparam_rules(nth(10, st), srcs, nth(1, st))
    };
    let sr = if al_eq(srcs, sym("fail")) {
        None
    } else {
        xa_be_x64_leaf_bparam_rules(nth(10, st), srcs, nth(2, st))
    };
    let br = if al_eq(srcs, sym("fail")) {
        None
    } else {
        xa_be_x64_leaf_bparam_rules(nth(10, st), srcs, nth(3, st))
    };
    let sm = if al_eq(srcs, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_fm_fix(
            sr,
            xa_be_x64_leaf_fm_init(sr, HashMap::new()),
            al_wrap((xa_list_len(sr) + 1))
        )
    };
    let bsm = if al_eq(sm, sym("fail")) {
        sym("fail")
    } else {
        xa_ffi_cstr_bs_fix(br, HashMap::new(), al_wrap((xa_list_len(br) + 2)))
    };
    let fm_local = if al_eq(bsm, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_fm_fix(
            fr,
            xa_be_x64_leaf_fm_init(fr, HashMap::new()),
            al_wrap((xa_list_len(fr) + 1))
        )
    };
    if (al_eq(sm, sym("fail")) ||
        al_eq(bsm, sym("fail")) ||
        al_eq(fm_local, sym("fail")) ||
        (!(al_truthy(&(xa_be_x64_leaf_all_fix_p(nth(5, st), sm)))))) {
        sym("fail")
    } else {
        let bblks = nth(11, st);
        let p1 = xa_ffi_cstr_blks_bs_bits(blks, 0, nb, bblks, bsm, HashMap::new(), HashMap::new());
        let p2 = xa_ffi_cstr_blks_bs_bits(blks, 0, nb, bblks, bsm, head(p1), tail(p1));
        if (!(al_truthy(&(xa_ffi_cstr_check_blks_uses(blks, 0, nb, bblks, bsm, head(p2), tail(p2)))))) {
            sym("fail")
        } else {
            vec![fr, nth(8, st), nth(4, st), nth(6, st), bsm, sm, fm_local]
        }
    }
}

/// Enqueue call-site targets from `ucalls` onto `wl`, merging `(bs-mask str-mask fix-mask)` when a callee is revisited.
// local
fn xa_ffi_cstr_enq_calls(ucalls: Val, bsm: Val, sm: Val, fm_loc: Val, masks: Val, wl: Val, order: Val) -> Val {
    if ucalls.is_none() {
        vec![masks, wl, order]
    } else {
        let uc = head(ucalls);
        let clbl = nth(0, uc);
        let cargs = nth(1, uc);
        let nbm = xa_ffi_cstr_args_mask(cargs, bsm, None);
        let nsm = xa_ffi_cstr_args_mask(cargs, sm, None);
        let nfm = xa_ffi_cstr_args_mask(cargs, fm_loc, None);
        let prev = masks.get(clbl);
        if prev.is_none() {
            xa_ffi_cstr_enq_calls(tail(ucalls), bsm, sm, fm_loc, map_put(masks, clbl, vec![nbm, nsm, nfm]), cons(clbl, wl), cons(clbl, order))
        } else {
            let mbm = xa_ffi_cstr_merge_mask(nth(0, prev), nbm, true, None);
            let msm = xa_ffi_cstr_merge_mask(nth(1, prev), nsm, None, None);
            let mfm = xa_ffi_cstr_merge_mask(nth(2, prev), nfm, None, None);
            if ((mbm == nth(0, prev)) && (msm == nth(1, prev)) && (mfm == nth(2, prev))) {
                xa_ffi_cstr_enq_calls(tail(ucalls), bsm, sm, fm_loc, masks, wl, order)
            } else {
                xa_ffi_cstr_enq_calls(tail(ucalls), bsm, sm, fm_loc, map_put(masks, clbl, vec![mbm, msm, mfm]), cons(clbl, wl), order)
            }
        }
    }
}

/// Check operand `o` under fixnum map `fm` and closure return-fixnum map `fn-fm`.
// local
fn xa_ffi_cstr_op_fix_p(o: Val, fm: Val, fn_fm: Val) -> Val {
    if al_truthy(&(xa_be_x64_leaf_fix_opnd_p(o, fm))) {
        true
    } else if (pairp(o) && al_eq(head(o), sym("fn-ret"))) {
        (!((fn_fm.get(nth(1, o))).is_none()))
    } else {
        None
    }
}

/// Report whether every operand in `os` holds a tagged fixnum under `fm` and `fn-fm`.
// local
fn xa_ffi_cstr_all_op_fix_p(os: Val, fm: Val, fn_fm: Val) -> Val {
    if os.is_none() {
        true
    } else if al_truthy(&(xa_ffi_cstr_op_fix_p(head(os), fm, fn_fm))) {
        xa_ffi_cstr_all_op_fix_p(tail(os), fm, fn_fm)
    } else {
        None
    }
}

/// One sweep of `xa-ffi-cstr-fm-fix` with `fn-ret` dependencies.
// local
fn xa_ffi_cstr_fm_sweep(rules: Val, fm: Val, fn_fm: Val, changed: Val) -> Val {
    if rules.is_none() {
        cons(fm, changed)
    } else {
        let r = head(rules);
        if (al_truthy(&(fm.get(head(r)))) &&
            (!(al_truthy(&(xa_ffi_cstr_all_op_fix_p(tail(r), fm, fn_fm)))))) {
            xa_ffi_cstr_fm_sweep(tail(rules), map_put(fm, head(r), None), fn_fm, true)
        } else {
            xa_ffi_cstr_fm_sweep(tail(rules), fm, fn_fm, changed)
        }
    }
}

/// Greatest fixpoint for one function's fixnum map given closure `fn-fm`.
// local
fn xa_ffi_cstr_fm_fix(rules: Val, fm: Val, fn_fm: Val, fuel: Val) -> Val {
    let r = xa_ffi_cstr_fm_sweep(rules, fm, fn_fm, None);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (fuel <= 0) {
        sym("fail")
    } else {
        xa_ffi_cstr_fm_fix(rules, head(r), fn_fm, al_wrap((fuel - 1)))
    }
}

/// One greatest-fixpoint sweep across all verified functions in `order` for closure return-fixnum proof.
// local
fn xa_ffi_cstr_fn_fix_sweep(order: Val, summaries: Val, fn_fm: Val, changed: Val) -> Val {
    if order.is_none() {
        cons(fn_fm, changed)
    } else {
        let lbl = head(order);
        if (!al_truthy(&(fn_fm.get(lbl)))) {
            xa_ffi_cstr_fn_fix_sweep(tail(order), summaries, fn_fm, changed)
        } else {
            let sum_2 = summaries.get(lbl);
            let fr = nth(0, sum_2);
            let rets = nth(1, sum_2);
            let fm = xa_ffi_cstr_fm_fix(fr, xa_be_x64_leaf_fm_init(fr, HashMap::new()), fn_fm, al_wrap((xa_list_len(fr) + 1)));
            if ((!(al_eq(fm, sym("fail")))) && al_truthy(&(xa_ffi_cstr_all_op_fix_p(rets, fm, fn_fm)))) {
                xa_ffi_cstr_fn_fix_sweep(tail(order), summaries, fn_fm, changed)
            } else {
                xa_ffi_cstr_fn_fix_sweep(tail(order), summaries, map_put(fn_fm, lbl, None), true)
            }
        }
    }
}

/// Run closure return-fixnum greatest fixpoint over `order`.
// local
fn xa_ffi_cstr_fn_fix_all(order: Val, summaries: Val, fn_fm: Val, fuel: Val) -> Val {
    let r = xa_ffi_cstr_fn_fix_sweep(order, summaries, fn_fm, None);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (fuel <= 0) {
        HashMap::new()
    } else {
        xa_ffi_cstr_fn_fix_all(order, summaries, head(r), al_wrap((fuel - 1)))
    }
}

/// Seed `fn-fm` with `t` for every function label in `order`.
// local
fn xa_ffi_cstr_init_fn_fm(order: Val, m: Val) -> Val {
    if order.is_none() {
        m
    } else {
        xa_ffi_cstr_init_fn_fm(tail(order), map_put(m, head(order), true))
    }
}

/// Collect direct callee labels from call-site list `ucalls`.
// local
fn xa_ffi_cstr_uc_lbls(ucalls: Val, acc: Val) -> Val {
    if ucalls.is_none() {
        acc
    } else {
        xa_ffi_cstr_uc_lbls(tail(ucalls), cons(nth(0, head(ucalls)), acc))
    }
}

/// Report whether `target` is reachable from `wl` along call graph `cg` (all tail and non-tail edges).
// local
fn xa_ffi_cstr_cg_reaches_p(wl: Val, target: Val, cg: Val, seen: Val) -> Val {
    if wl.is_none() {
        None
    } else if (head(wl) == target) {
        true
    } else if al_truthy(&(seen.get(head(wl)))) {
        xa_ffi_cstr_cg_reaches_p(tail(wl), target, cg, seen)
    } else {
        xa_ffi_cstr_cg_reaches_p(xa_ffi_cstr_uc_lbls(cg.get(head(wl)), tail(wl)), target, cg, map_put(seen, head(wl), true))
    }
}

/// Verify no non-tail call edge of `u` lies on a cycle in `cg` (bounds total stack depth to O(|order|)).
// local
fn xa_ffi_cstr_u_acyclic_p(u: Val, ucalls: Val, cg: Val) -> Val {
    if ucalls.is_none() {
        true
    } else if al_truthy(&(nth(3, head(ucalls)))) {
        xa_ffi_cstr_u_acyclic_p(u, tail(ucalls), cg)
    } else if al_truthy(&(xa_ffi_cstr_cg_reaches_p(vec![nth(0, head(ucalls))], u, cg, HashMap::new()))) {
        None
    } else {
        xa_ffi_cstr_u_acyclic_p(u, tail(ucalls), cg)
    }
}

/// Verify the closure call graph has no cycle containing any stack-growing non-tail call.
// local
fn xa_ffi_cstr_cg_acyclic_p(order: Val, cg: Val) -> Val {
    if order.is_none() {
        true
    } else if al_truthy(&(xa_ffi_cstr_u_acyclic_p(head(order), cg.get(head(order)), cg))) {
        xa_ffi_cstr_cg_acyclic_p(tail(order), cg)
    } else {
        None
    }
}

/// Verify transitive closure of pure user functions from `flbl`; returns `(order summaries has-lit cg)` or nil.
// local
fn xa_ffi_cstr_verify_closure_wl(wl: Val, fn_lbl_map: Val, idx: Val, masks: Val, summaries: Val, order: Val, has_lit: Val, cg: Val, fuel: Val) -> Val {
    if wl.is_none() {
        vec![reverse(order), summaries, has_lit, cg]
    } else if ((fuel <= 0) || (xa_list_len(order) > 16)) {
        None
    } else {
        let lbl = head(wl);
        let hit = idx.get(lbl);
        let ms = masks.get(lbl);
        let res = if hit.is_none() {
            sym("fail")
        } else {
            xa_ffi_cstr_verify_one(head(hit), nth(0, ms), nth(1, ms), nth(2, ms), fn_lbl_map, idx)
        };
        if al_eq(res, sym("fail")) {
            None
        } else {
            let enq = xa_ffi_cstr_enq_calls(nth(3, res), nth(4, res), nth(5, res), nth(6, res), masks, tail(wl), order);
            let lit1 = (if al_truthy(&(has_lit)) { has_lit } else { nth(2, res) });
            xa_ffi_cstr_verify_closure_wl(nth(1, enq), fn_lbl_map, idx, nth(0, enq), map_put(summaries, lbl, vec![nth(0, res), nth(1, res)]), nth(2, enq), lit1, map_put(cg, lbl, nth(3, res)), al_wrap((fuel - 1)))
        }
    }
}

/// Run full AIR-L closure verification for export root `(flbl, params, ret-ty)`; returns `(order has-lit root-called)` or nil.
pub fn xa_ffi_cstr_air_closure_ok(flbl: Val, params: Val, ret_ty: Val, fn_lbl_map: Val, idx: Val) -> Val {
    let rm = xa_ffi_cstr_root_masks(params, None, None);
    let r = xa_ffi_cstr_verify_closure_wl(vec![flbl], fn_lbl_map, idx, map_put(HashMap::new(), flbl, rm), HashMap::new(), vec![flbl], None, HashMap::new(), 64);
    if r.is_none() {
        None
    } else {
        let order = nth(0, r);
        let sums = nth(1, r);
        let has_lit = nth(2, r);
        let cg = nth(3, r);
        let rcalled = xa_ffi_cstr_cg_reaches_p(xa_ffi_cstr_uc_lbls(cg.get(flbl), None), flbl, cg, HashMap::new());
        if (!(al_truthy(&(xa_ffi_cstr_cg_acyclic_p(order, cg))))) {
            None
        } else if (!al_truthy(&(xa_ffi_cstr_ret_fix_p(ret_ty)))) {
            vec![order, has_lit, rcalled]
        } else {
            let fn_fm = xa_ffi_cstr_fn_fix_all(order, sums, xa_ffi_cstr_init_fn_fm(order, HashMap::new()), al_wrap((xa_list_len(order) + 2)));
            if al_truthy(&(fn_fm.get(flbl))) {
                vec![order, has_lit, rcalled]
            } else {
                None
            }
        }
    }
}

