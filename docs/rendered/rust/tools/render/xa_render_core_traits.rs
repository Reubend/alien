// [Alien pure view (rust) | 162 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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

/// Return true when a type symbol or parameterized unique container carries Alien's leading `!` linear/unique ownership sigil.
pub fn xar_ty_is_unique_p(ty: Val) -> Val {
    if symbolp(ty) {
        let s = ty.to_string();
        ((s.len() > 1) && (al_at(s, 0) == 33))
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        if al_truthy(&(isb)) {
            al_or(xar_str_eq2(hn, "vec", "map"), || (hn == "record"))
        } else {
            None
        }
    } else {
        None
    }
}

/// Lowercased parameter name of one generic header element: a bare type parameter, or the head of a
/// Wave-T9C constrained group `(a Ord Show)`.
pub fn xar_tparam_elt_name(x: Val) -> String {
    if (pairp(x) && symbolp(head(x))) {
        string_downcase(head(x).to_string())
    } else {
        string_downcase(x.to_string())
    }
}

/// Collect the raw (case-preserving) names of a proper symbol list, used for Wave-T9C constraint
/// names so targets can render `A: Ord` with the declaration's own spelling.
pub fn xar_sym_raw_strs(xs: Val, acc: XarStrlist) -> XarStrlist {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        xar_sym_raw_strs(tail(xs), cons(head(xs).to_string(), acc))
    } else {
        reverse(acc)
    }
}

/// Constraint names declared on one generic header element, in source order, empty for an
/// unconstrained parameter.
pub fn xar_tparam_elt_constraints(x: Val) -> XarStrlist {
    if (pairp(x) && al_truthy(&(xar_proper_list_p(x))) && symbolp(head(x))) {
        xar_sym_raw_strs(tail(x), None)
    } else {
        None
    }
}

/// Extract lowercased generic type parameter names from a parameterized type header, accepting the
/// Wave-T9C constrained form `(a Ord)` beside a bare `a`.
pub fn xar_tparam_strs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        xar_tparam_strs(tail(xs), cons(xar_tparam_elt_name(head(xs)), acc))
    } else {
        reverse(acc)
    }
}

/// Split a `struct`/`data`/`type` header (plain symbol or `(Name T1 T2)`) into `(values sym raw-name
/// tparams)`.
pub fn xar_split_type_hdr(hdr: Val) -> Val {
    if (pairp(hdr) && symbolp(head(hdr))) {
        (head(hdr), head(hdr).to_string(), xar_tparam_strs(tail(hdr), None))
    } else {
        (hdr, (if symbolp(hdr) { hdr.to_string() } else { "" }), None)
    }
}

/// Return true when every element of a proper list is a symbol (validating generic type parameter lists).
pub fn xar_all_syms_p(xs: Val) -> bool {
    if al_truthy(&(xar_proper_list_p(xs))) {
        xar_all_p(
            xs,
            (|x| {
                symbolp(x)
            })
        )
    } else {
        None
    }
}

/// Recognize a Wave-T9C constrained generic header element `(a Ord Show)`: a type-parameter symbol
/// followed by at least one trait-constraint name.
pub fn xar_tparam_constrained_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xar_proper_list_p(x))) {
            if symbolp(head(x)) {
                if (!head(x).is_none()) {
                    if (!(al_eq(head(x), true))) {
                        (if pairp(tail(x)) { xar_all_syms_p(tail(x)) } else { None })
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
    } else {
        None
    }
}

/// Check whether a `def`/`def-`/`defun`/`defun-local` header is a symbol or a proper `(name tp1 ...)`
/// list whose parameters are bare symbols or Wave-T9C constrained groups.
pub fn xar_fn_hdr_p(hdr: Val) -> Val {
    if symbolp(hdr) {
        true
    } else {
        if pairp(hdr) {
            if al_truthy(&(xar_proper_list_p(hdr))) {
                if symbolp(head(hdr)) {
                    if (!head(hdr).is_none()) {
                        (if (!(al_eq(head(hdr), true))) { xar_t15_fn_hdr_tail_p(tail(hdr)) } else { None })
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
}

/// Build the `lowercased parameter -> constraint names` map of a generic header tail, the single
/// source every target renderer reads Wave-T9C bounds from.
pub fn xar_hdr_constraints_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        let cs = xar_tparam_elt_constraints(head(xs));
        xar_hdr_constraints_loop(tail(xs), (if cs.is_none() { acc } else { map_put(acc, xar_tparam_elt_name(head(xs)), cs) }))
    } else {
        acc
    }
}

/// Constraint map of a `def` header (empty when the declaration constrains nothing).
pub fn xar_hdr_constraints(hdr: Val) -> Val {
    if (pairp(hdr) && symbolp(head(hdr))) {
        xar_hdr_constraints_loop(xar_t15_header_params(hdr), HashMap::new())
    } else {
        HashMap::new()
    }
}

/// Constraint-name lists aligned with a declaration's value type parameters, so bound rendering
/// walks parameters and bounds in lockstep.
pub fn xar_tparam_bounds(tps: Val, cmap: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        xar_tparam_bounds(tail(tps), cmap, cons(al_map_get_or(cmap, head(tps), None), acc))
    }
}

/// True when at least one of a declaration's type parameters carries a Wave-T9C constraint.
pub fn xar_any_bounds_p(bounds: Val) -> bool {
    if bounds.is_none() {
        None
    } else if (!head(bounds).is_none()) {
        true
    } else {
        xar_any_bounds_p(tail(bounds))
    }
}

/// Split a function header (symbol or `(name tp1 ...)`) into `(values fn-sym raw-name tparams)`.
pub fn xar_split_fn_hdr(hdr: Val) -> Val {
    if (pairp(hdr) && symbolp(head(hdr))) {
        (head(hdr), head(hdr).to_string(), xar_tparam_strs(xar_t15_header_params(hdr), None))
    } else {
        (hdr, (if symbolp(hdr) { hdr.to_string() } else { "" }), None)
    }
}

/// Attach the active generic type-parameter set to an immutable symbol table copy for scoped type rendering.
pub fn xar_stbl_with_tpset(stbl: Val, tpset: Val) -> Val {
    if tpset.is_none() {
        stbl
    } else {
        map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__cur_tpset", tpset)
    }
}

/// Check whether a string already appears in a string list.
pub fn xar_str_in_list_p(s: String, xs: XarStrlist) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xar_str_in_list_p(s, tail(xs))
    }
}

/// Index one parameter's constraints by canonical trait key, preserving every parameter that carries
/// the same trait in declaration order so multi-parameter Rust call sites can pick the matching bound.
pub fn xar_bounds_add_traits(cs: Val, tvname: String, env: Val, stbl: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xar_bounds_add_traits(tail(cs), tvname, env, stbl, {
            let k = xar_resolve_trait_key_env(head(cs), env, stbl);
            let prev = al_map_get_or(acc, k, None);
            if al_truthy(&(xar_str_in_list_p(tvname, prev))) {
                acc
            } else {
                map_put(acc, k, xar_append_fast(prev, vec![tvname]))
            }
        })
    }
}

/// Walk a declaration's parameters and constraint lists in lockstep, building `trait-key -> rendered
/// parameter list`.
pub fn xar_stbl_bounds_map(tps: Val, bounds: Val, tpset: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        let tv = al_map_get_or(tpset, head(tps), head(tps));
        let cs = (if bounds.is_none() { None } else { head(bounds) });
        xar_stbl_bounds_map(tail(tps), (if bounds.is_none() { None } else { tail(bounds) }), tpset, env, stbl, (if cs.is_none() { acc } else { xar_bounds_add_traits(cs, tv, env, stbl, acc) }))
    }
}

/// Attach the enclosing declaration's Wave-T9C bounds to a symbol-table copy, resolving each trait
/// name in `env` so Rust call sites qualify module-scoped trait methods as `A::m(..)` too.
pub fn xar_stbl_with_bounds_in(stbl: Val, env: Val, tps: Val, bounds: Val, tpset: Val) -> Val {
    let m = xar_stbl_bounds_map(tps, bounds, tpset, env, stbl, HashMap::new());
    if (map_keys(m).len() == 0) {
        stbl
    } else {
        map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__cur_bounds", m)
    }
}

/// Attach top-level Wave-T9C bounds to a symbol-table copy when no module scope is active.
pub fn xar_stbl_with_bounds(stbl: Val, tps: Val, bounds: Val, tpset: Val) -> Val {
    xar_stbl_with_bounds_in(stbl, None, tps, bounds, tpset)
}

/// All rendered type parameters in scope whose bound declares a trait method resolved in `env`, in declaration order.
pub fn xar_cur_bound_tvs_in(raw: String, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        let bm = stbl.get("__cur_bounds");
        if bm.is_none() {
            None
        } else {
            let (tl, _mlow) = xar_method_trait_in(raw, env, stbl);
            if tl.is_none() {
                None
            } else {
                bm.get(tl)
            }
        }
    }
}

/// All rendered type parameters in scope whose bound declares a bare trait method, in declaration order.
pub fn xar_cur_bound_tvs(mlow: String, stbl: Val) -> Val {
    xar_cur_bound_tvs_in(mlow, None, stbl)
}

/// Unambiguous rendered type parameter whose bound declares a trait method resolved in `env`, or `nil`.
pub fn xar_cur_bound_tv_in(raw: String, env: Val, stbl: Val) -> Val {
    let tvs = xar_cur_bound_tvs_in(raw, env, stbl);
    if (pairp(tvs) && tail(tvs).is_none()) {
        head(tvs)
    } else {
        None
    }
}

/// Unambiguous rendered type parameter whose bound declares a bare trait method, or `nil`.
pub fn xar_cur_bound_tv(mlow: String, stbl: Val) -> Val {
    xar_cur_bound_tv_in(mlow, None, stbl)
}

/// Record typed parameter raw type expressions into `acc`, clearing untyped names so shadowing stays
/// accurate when Rust resolves trait dispatch arguments.
pub fn xar_stbl_put_param_tys_loop(params: Val, acc: Val) -> Val {
    if (!pairp(params)) {
        acc
    } else if (symbolp(head(params)) && (string_downcase(head(params).to_string()) == "&rest")) {
        xar_stbl_put_param_tys_loop(tail(params), acc)
    } else {
        let (psym, has_ty, ty, _hp, _pr) = xar_split_typed_param(head(params));
        let k = string_downcase(psym.to_string());
        xar_stbl_put_param_tys_loop(tail(params), (if al_truthy(&(has_ty)) { map_put(acc, k, ty) } else { map_put(acc, k, None) }))
    }
}

/// Attach the enclosing function's parameter type expressions to `stbl` for Rust trait-call dispatch
/// and non-Clone function-argument handling.
pub fn xar_stbl_with_param_tys(stbl: Val, params: Val) -> Val {
    let prev = if stbl.is_none() {
        HashMap::new()
    } else {
        al_map_get_or(stbl, "__cur_var_tys", HashMap::new())
    };
    map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__cur_var_tys", xar_stbl_put_param_tys_loop(params, prev))
}

/// Check whether a raw Alien type expression is a `(fn ...)` / `(function ...)` type (ignoring `!`).
pub fn xar_ty_is_fn_p(ty: Val) -> bool {
    if pairp(ty) {
        if symbolp(head(ty)) {
            {
                let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
                xar_str_eq2(hn, "fn", "function")
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Extract the compile-time length of a sized vector type (`(f64-vec N)`, `(vec T N)`, `(pvec T N)`),
/// or `-1` when the type is not length-indexed.
pub fn xar_ty_sized_len(ty: Val) -> i64 {
    if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        if al_truthy(&(xar_prim_vec_head_p(hn))) {
            xar_prim_vec_len(tail(ty))
        } else if ((hn == "vec") || (hn == "pvec")) {
            xar_vec_tail_len(tail(ty))
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Last element of a non-empty proper list, used to inspect the tail value of a `progn` expression.
pub fn xar_list_last(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (!pairp(tail(xs))) {
        head(xs)
    } else {
        xar_list_last(tail(xs))
    }
}

/// Best-effort inference of a call argument's raw Alien type expression from literals, tracked
/// parameter/local types, container indexing, primitive ops, and simple conditionals.
pub fn xar_infer_arg_ty(arg: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else if f64p(arg) {
        sym("f64")
    } else if numberp(arg) {
        sym("i64")
    } else if stringp(arg) {
        sym("str")
    } else if al_eq(arg, true) {
        sym("bool")
    } else if (symbolp(arg) && (!arg.is_none())) {
        let vt = stbl.get("__cur_var_tys");
        if vt.is_none() {
            None
        } else {
            vt.get(string_downcase(arg.to_string()))
        }
    } else if (pairp(arg) && symbolp(head(arg))) {
        let hn = string_downcase(head(arg).to_string());
        let args = tail(arg);
        if (hn == "__xar_t15_call") {
            nth(5, head(tail(arg)))
        } else if al_truthy(&(xar_t18b_dyn_form_p(hn))) {
            xar_t18b_marker_ty(arg)
        } else if ((hn == "cdr") && pairp(args)) {
            xar_t15_pair_item_type(head(args), 1, stbl)
        } else if (((hn == "at") ||
                (hn == "vec-ref") ||
                (hn == "pvec-ref") ||
                (hn == "vec-get-or") ||
                (hn == "pvec-get-or") ||
                (hn == "car") ||
                (hn == "list-head-or")) &&
            pairp(args)) {
            let cty = xar_infer_arg_ty(head(args), stbl);
            if (pairp(cty) && symbolp(head(cty)) && pairp(tail(cty))) {
                let (_isb, chn) = xar_strip_bang(string_downcase(head(cty).to_string()));
                if (((hn == "car") && (chn == "pair")) || (chn == "vec") || (chn == "pvec") || (chn == "list")) {
                    head(tail(cty))
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((hn == "if") && pairp(args) && pairp(tail(args))) {
            let t1 = xar_infer_arg_ty(head(tail(args)), stbl);
            if (!t1.is_none()) {
                t1
            } else if pairp(tail(tail(args))) {
                xar_infer_arg_ty(head(tail(tail(args))), stbl)
            } else {
                None
            }
        } else if ((hn == "progn") && pairp(args)) {
            xar_infer_arg_ty(xar_list_last(args), stbl)
        } else if ((hn == "fx+") ||
            (hn == "fx-") ||
            (hn == "fx*") ||
            (hn == "fx/") ||
            (hn == "fxmod") ||
            (hn == "fxand") ||
            (hn == "fxor") ||
            (hn == "fxxor") ||
            (hn == "fxshl") ||
            (hn == "fxshr") ||
            (hn == "+") ||
            (hn == "-") ||
            (hn == "*") ||
            (hn == "/") ||
            (hn == "mod") ||
            (hn == "len") ||
            (hn == "str-len") ||
            (hn == "vec-len") ||
            (hn == "pvec-len") ||
            (hn == "int")) {
            sym("i64")
        } else if ((hn == "f64+") ||
            (hn == "f64-") ||
            (hn == "f64*") ||
            (hn == "f64/") ||
            (hn == "f64-sqrt") ||
            (hn == "f64") ||
            (hn == "f64-fma") ||
            (hn == "f64-floor") ||
            (hn == "f64-ceil") ||
            (hn == "f64-trunc") ||
            (hn == "f32-fma") ||
            (hn == "f16-bits->f32")) {
            sym("f64")
        } else if (hn == "f32->f16-bits") {
            sym("i64")
        } else if ((hn == "cat") ||
            (hn == "str") ||
            (hn == "sub") ||
            (hn == "string-append") ||
            (hn == "substring")) {
            sym("str")
        } else if ((hn == "not") ||
            (hn == "=") ||
            (hn == "<") ||
            (hn == ">") ||
            (hn == "<=") ||
            (hn == ">=") ||
            (hn == "fx=") ||
            (hn == "fx<") ||
            (hn == "fx>") ||
            (hn == "fx<=") ||
            (hn == "fx>=") ||
            (hn == "f64=") ||
            (hn == "f64<") ||
            (hn == "f64>") ||
            (hn == "equal") ||
            (hn == "eq") ||
            (hn == "null")) {
            sym("bool")
        } else {
            None
        }
    } else {
        None
    }
}

/// Select the exact scalar float helper in the target's naming convention, rejecting invalid arity.
pub fn xar_fpx_helper(hn: String, n: i64, lang: String) -> String {
    let fma = xar_str_eq2(hn, "f64-fma", "f32-fma");
    if (!(n == (if al_truthy(&(fma)) { 3 } else { 1 }))) {
        panic!("{}", concat(hn, ": expected ", (if al_truthy(&(fma)) { "three operands" } else { "one operand" })));
    } else if (lang == "go") {
        match hn {
            "f64-fma" => {
                "alF64Fma"
            }
            "f32-fma" => {
                "alF32Fma"
            }
            "f64-floor" => {
                "alF64Floor"
            }
            "f64-ceil" => {
                "alF64Ceil"
            }
            "f64-trunc" => {
                "alF64Trunc"
            }
            "f16-bits->f32" => {
                "alF16Widen"
            }
            _ => {
                "alF16Narrow"
            }
        }
    } else {
        match hn {
            "f64-fma" => {
                "al_f64_fma"
            }
            "f32-fma" => {
                "al_f32_fma"
            }
            "f64-floor" => {
                "al_f64_floor"
            }
            "f64-ceil" => {
                "al_f64_ceil"
            }
            "f64-trunc" => {
                "al_f64_trunc"
            }
            "f16-bits->f32" => {
                "al_f16_widen"
            }
            _ => {
                "al_f16_narrow"
            }
        }
    }
}

/// Keep the exact builtin dispatch separate from ordinary target name mangling.
pub fn xar_fpx_builtin_p(hn: String) -> bool {
    al_or(
        xar_str_eq2(hn, "f64-fma", "f32-fma"),
        || al_or(
            xar_str_eq2(hn, "f16-bits->f32", "f32->f16-bits"),
            || al_or(xar_str_eq2(hn, "f64-floor", "f64-ceil"), || (hn == "f64-trunc"))
        )
    )
}

/// Update `__cur_var_tys` for parallel `let`/`par-let` bindings so local aliases propagate type
/// parameters and shadowed names never leak outer types.
pub fn xar_stbl_let_tys_loop(bnds: Val, outer_stbl: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        acc
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ity = (if al_truthy(&(has_ty)) { ty } else { xar_infer_arg_ty(rhs, outer_stbl) });
        xar_stbl_let_tys_loop(tail(bnds), outer_stbl, map_put(acc, string_downcase(sym_2.to_string()), ity))
    }
}

/// Update `__cur_var_tys` sequentially for `let*` bindings.
pub fn xar_stbl_letstar_tys_loop(bnds: Val, stbl: Val) -> Val {
    if (!pairp(bnds)) {
        stbl
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ity = (if al_truthy(&(has_ty)) { ty } else { xar_infer_arg_ty(rhs, stbl) });
        let vt = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
        let st2 = map_put(stbl, "__cur_var_tys", map_put(vt, string_downcase(sym_2.to_string()), ity));
        xar_stbl_letstar_tys_loop(tail(bnds), st2)
    }
}

/// Return an updated `stbl` carrying `let`/`par-let`/`let*` binding types when Rust trait bounds or
/// trait declarations are active, leaving `stbl` untouched otherwise.
pub fn xar_stbl_let_tys(stbl: Val, bnds: Val, is_star: bool, lang: String) -> Val {
    let st1 = if ((lang == "rust") &&
            (!stbl.is_none()) &&
            (stbl.contains_key("__cur_bounds") ||
                stbl.contains_key("__has_traits") ||
                stbl.contains_key("__xar_t18_rust_scope"))) {
        if al_truthy(&(is_star)) {
            xar_stbl_letstar_tys_loop(bnds, stbl)
        } else {
            {
                let vt = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
                map_put(stbl, "__cur_var_tys", xar_stbl_let_tys_loop(bnds, stbl, vt))
            }
        }
    } else {
        stbl
    };
    if (lang == "rust") {
        xar_t21_rust_bor_let_vars(st1, bnds, is_star)
    } else {
        st1
    }
}

/// Return an updated `stbl` recording lambda parameter types when Rust trait bounds or traits are active.
pub fn xar_stbl_lambda_tys(stbl: Val, params: Val, lang: String) -> Val {
    let st1 = if ((lang == "rust") &&
            (!stbl.is_none()) &&
            (stbl.contains_key("__cur_bounds") || stbl.contains_key("__has_traits"))) {
        xar_stbl_with_param_tys(stbl, params)
    } else {
        stbl
    };
    if (lang == "rust") {
        xar_t21_rust_bor_shadow(st1, params)
    } else {
        st1
    }
}

/// Update `__cur_var_tys` for `mv-let`/`bind` binders: declared binder types win, then element types
/// inferred from a direct `(values ...)` (or single-value) producer, else `nil` to clear shadowed outer types.
pub fn xar_stbl_mvlet_tys_loop(vars: Val, vals: Val, outer_stbl: Val, acc: Val) -> Val {
    if (!pairp(vars)) {
        acc
    } else {
        let (sym_2, has_ty, ty) = xar_split_let_lhs(head(vars));
        let has_v = pairp(vals);
        let ity = (if al_truthy(&(has_ty)) { ty } else { (if al_truthy(&(has_v)) { xar_infer_arg_ty(head(vals), outer_stbl) } else { None }) });
        let acc2 = if (symbolp(sym_2) && (!(sym_2.to_string() == "_"))) {
            map_put(acc, string_downcase(sym_2.to_string()), ity)
        } else {
            acc
        };
        xar_stbl_mvlet_tys_loop(tail(vars), (if al_truthy(&(has_v)) { tail(vals) } else { None }), outer_stbl, acc2)
    }
}

/// Return an updated `stbl` recording `mv-let`/`bind` binder types when Rust trait bounds or traits are active.
pub fn xar_stbl_mvlet_tys(stbl: Val, vars: Val, prod: Val, lang: String) -> Val {
    let st1 = if ((lang == "rust") &&
            (!stbl.is_none()) &&
            (stbl.contains_key("__cur_bounds") || stbl.contains_key("__has_traits")) &&
            al_truthy(&(xar_proper_list_p(vars)))) {
        {
            let vals = (if (pairp(prod) && symbolp(head(prod)) && (string_downcase(head(prod).to_string()) == "values")) { tail(prod) } else { (if (pairp(vars) && tail(vars).is_none()) { vec![prod] } else { None }) });
            let vt = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
            map_put(stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(vars, vals, stbl, vt))
        }
    } else {
        stbl
    };
    if ((lang == "rust") && al_truthy(&(xar_proper_list_p(vars)))) {
        xar_t21_rust_bor_shadow(st1, vars)
    } else {
        st1
    }
}

/// Propagate struct/ADT field types into constructor sub-patterns and clear/retype shadowed match binders.
pub fn xar_stbl_pat_tys_fields(args: Val, ftys: Val, env: Val, stbl: Val, vt: Val) -> Val {
    if (!pairp(args)) {
        vt
    } else {
        let ft = (if pairp(ftys) { head(ftys) } else { None });
        let frem = (if pairp(ftys) { tail(ftys) } else { None });
        xar_stbl_pat_tys_fields(tail(args), frem, env, stbl, xar_stbl_pat_tys_loop(head(args), ft, env, stbl, vt))
    }
}

/// Apply `xar-stbl-pat-tys-loop` across every branch of an `(or ...)` pattern.
pub fn xar_stbl_pat_tys_or(alts: Val, hint: Val, env: Val, stbl: Val, vt: Val) -> Val {
    if (!pairp(alts)) {
        vt
    } else {
        xar_stbl_pat_tys_or(tail(alts), hint, env, stbl, xar_stbl_pat_tys_loop(head(alts), hint, env, stbl, vt))
    }
}

/// Record every symbol bound by `pat` in `vt`, using `hint` or resolved struct/ADT field types so shadowed
/// names never retain an outer type-parameter binding inside match guards or bodies.
pub fn xar_stbl_pat_tys_loop(pat: Val, hint: Val, env: Val, stbl: Val, vt: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        vt
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl)))) {
            vt
        } else {
            map_put(vt, string_downcase(nm), hint)
        }
    } else if (!pairp(pat)) {
        vt
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
        vt
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            xar_stbl_pat_tys_or(args, hint, env, stbl, vt)
        } else {
            let ftys = xar_stbl_get_field_tys_in(hn, env, stbl);
            xar_stbl_pat_tys_fields(args, ftys, env, stbl, vt)
        }
    } else {
        vt
    }
}

/// Clear the transient match-scrutinee type hint on `stbl` before descending into an inner arm or `recv-match`.
pub fn xar_stbl_clear_match_scrut(stbl: Val) -> Val {
    if ((!stbl.is_none()) && stbl.contains_key("__cur_match_scrut_ty")) {
        map_put(stbl, "__cur_match_scrut_ty", None)
    } else {
        stbl
    }
}

/// Return an updated `stbl` carrying pattern binder types for a `match`/`recv-match` arm and clearing
/// shadowed Rust borrow-variable markers from `__cur_bor_vars`.
pub fn xar_stbl_pat_tys(stbl: Val, pat: Val, env: Val, lang: String) -> Val {
    let st1 = if ((lang == "rust") &&
            (!stbl.is_none()) &&
            (stbl.contains_key("__cur_bounds") || stbl.contains_key("__has_traits"))) {
        {
            let hint = stbl.get("__cur_match_scrut_ty");
            let __th_1 = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
            let __th_2 = xar_stbl_pat_tys_loop(pat, hint, env, stbl, __th_1);
            let __th_3 = map_put(stbl, "__cur_var_tys", __th_2);
            xar_stbl_clear_match_scrut(__th_3)
        }
    } else {
        stbl
    };
    if (lang == "rust") {
        xar_t21_rust_bor_shadow(st1, xar_t21_pat_binders(pat, None))
    } else {
        st1
    }
}

/// Collect all parameter indices of a trait method whose declared type is the trait's type variable.
pub fn xar_trait_dispatch_idxs_loop(params: Val, tyvar: String, i: i64, acc: Val) -> Val {
    if (!pairp(params)) {
        reverse(acc)
    } else {
        let (_ps, has_ty, ty) = xar_split_typed_item(head(params));
        xar_trait_dispatch_idxs_loop(tail(params), tyvar, al_wrap((i + 1)), if (al_truthy(&(has_ty)) && symbolp(ty) && (string_downcase(ty.to_string()) == tyvar)) {
            cons(i, acc)
        } else {
            acc
        })
    }
}

/// All parameter indices of trait method `mlow` declared with the trait's implementing type variable.
pub fn xar_trait_dispatch_idxs(mlow: String, tf: Val) -> Val {
    if tf.is_none() {
        vec![0]
    } else {
        let (_tr, tyvar) = xar_trait_hdr(tf);
        let decls = xar_filter(
            xar_trait_methods(tf),
            (|d| {
                (string_downcase(head(d).to_string()) == mlow)
            })
        );
        if (decls.is_none() || (tyvar == "")) {
            None
        } else {
            xar_trait_dispatch_idxs_loop(head(tail(head(decls))), tyvar, 0, None)
        }
    }
}

/// Resolve an inferred raw type expression to a matching rendered type parameter in `tvs`, or `nil`.
pub fn xar_ty_match_bound_tv(aty: Val, tpset: Val, tvs: XarStrlist) -> Val {
    if (symbolp(aty) && (!tpset.is_none())) {
        let (_isb, nm) = xar_strip_bang(string_downcase(aty.to_string()));
        let tv = tpset.get(nm);
        if (stringp(tv) && al_truthy(&(xar_str_in_list_p(tv, tvs)))) {
            tv
        } else {
            None
        }
    } else {
        None
    }
}

/// Pick the qualifying Rust type parameter by checking the trait method's dispatch argument indices.
pub fn xar_rust_pick_tv_from_idxs(idxs: Val, args: Val, nargs: i64, tpset: Val, tvs: XarStrlist, stbl: Val) -> Val {
    if idxs.is_none() {
        None
    } else {
        let idx = head(idxs);
        if ((idx >= 0) && (idx < nargs)) {
            let hit = xar_ty_match_bound_tv(xar_infer_arg_ty(nth(idx, args), stbl), tpset, tvs);
            if (!hit.is_none()) {
                hit
            } else {
                xar_rust_pick_tv_from_idxs(tail(idxs), args, nargs, tpset, tvs, stbl)
            }
        } else {
            xar_rust_pick_tv_from_idxs(tail(idxs), args, nargs, tpset, tvs, stbl)
        }
    }
}

/// Fallback scan across all call arguments when no trait dispatch index matched.
pub fn xar_rust_pick_tv_from_args(args: Val, tpset: Val, tvs: XarStrlist, stbl: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let hit = xar_ty_match_bound_tv(xar_infer_arg_ty(head(args), stbl), tpset, tvs);
        if (!hit.is_none()) {
            hit
        } else {
            xar_rust_pick_tv_from_args(tail(args), tpset, tvs, stbl)
        }
    }
}

/// True when a call argument is a concrete literal or carries a known non-type-parameter type.
pub fn xar_rust_arg_is_concrete_p(arg: Val, tpset: Val, stbl: Val) -> bool {
    if (numberp(arg) || f64p(arg) || stringp(arg) || arg.is_none() || al_eq(arg, true)) {
        true
    } else {
        let aty = xar_infer_arg_ty(arg, stbl);
        if aty.is_none() {
            None
        } else if symbolp(aty) {
            let (_isb, nm) = xar_strip_bang(string_downcase(aty.to_string()));
            (tpset.is_none() || (!tpset.contains_key(nm)))
        } else {
            true
        }
    }
}

/// True when any trait-dispatch argument at indices `idxs` is concrete rather than a type parameter.
pub fn xar_rust_any_idx_concrete_p(idxs: Val, args: Val, nargs: i64, tpset: Val, stbl: Val) -> bool {
    if idxs.is_none() {
        None
    } else {
        let idx = head(idxs);
        if ((idx >= 0) &&
            (idx < nargs) &&
            al_truthy(&(xar_rust_arg_is_concrete_p(nth(idx, args), tpset, stbl)))) {
            true
        } else {
            xar_rust_any_idx_concrete_p(tail(idxs), args, nargs, tpset, stbl)
        }
    }
}

/// Pick the Rust type parameter (`A`, `B`, ...) that qualifies a trait-method call site resolved in `env`
/// from its actual dispatch arguments, or `nil` when the call should stay unqualified.
pub fn xar_rust_call_bound_tv_in(raw: String, args: Val, env: Val, stbl: Val) -> Val {
    let tvs = xar_cur_bound_tvs_in(raw, env, stbl);
    if tvs.is_none() {
        None
    } else {
        let (tl, mlow) = xar_method_trait_in(raw, env, stbl);
        let tpset = xar_eff_tpset(None, stbl);
        let tf = (if tl.is_none() { None } else { xar_trait_form_of(tl, stbl) });
        let idxs = xar_trait_dispatch_idxs(mlow, tf);
        let nargs = xar_proper_list_len(args);
        let hit = xar_rust_pick_tv_from_idxs(idxs, args, nargs, tpset, tvs, stbl);
        if (!hit.is_none()) {
            hit
        } else if tail(tvs).is_none() {
            if al_truthy(&(xar_rust_any_idx_concrete_p(idxs, args, nargs, tpset, stbl))) {
                None
            } else {
                head(tvs)
            }
        } else {
            xar_rust_pick_tv_from_args(args, tpset, tvs, stbl)
        }
    }
}

/// Pick the Rust type parameter qualifying a bare trait-method call site without module context.
pub fn xar_rust_call_bound_tv(raw: String, args: Val, stbl: Val) -> Val {
    xar_rust_call_bound_tv_in(raw, args, None, stbl)
}

/// Prepare arguments for a Rust bound-qualified trait call: borrow `(fn ...)`-typed identifiers with
/// `&` (since `impl Fn` is not `Clone` and `&F` implements `Fn`), and `.clone()` other identifiers.
pub fn xar_rust_clone_bound_args_typed(raw_args: Val, vals: Val, stbl: Val, acc: XarStrlist) -> XarStrlist {
    if vals.is_none() {
        reverse(acc)
    } else {
        let v = head(vals);
        let has_raw = pairp(raw_args);
        let r = (if al_truthy(&(has_raw)) { head(raw_args) } else { None });
        let rrem = (if al_truthy(&(has_raw)) { tail(raw_args) } else { None });
        let out = if al_truthy(&(xar_ident_like_p(v))) {
            if (al_truthy(&(has_raw)) && al_truthy(&(xar_ty_is_fn_p(xar_infer_arg_ty(r, stbl))))) {
                concat("&", v)
            } else {
                concat(v, ".clone()")
            }
        } else {
            v
        };
        xar_rust_clone_bound_args_typed(rrem, tail(vals), stbl, cons(out, acc))
    }
}

/// Convert concrete `str` arguments to owned `String` (`.to_string()`) on unqualified Rust trait-method
/// forwarder calls, matching `impl Trait for String` when Alien string literals or locals render as `&str`.
pub fn xar_rust_coerce_trait_str_args(raw_args: Val, vals: Val, stbl: Val, acc: XarStrlist) -> XarStrlist {
    if vals.is_none() {
        reverse(acc)
    } else {
        let v = head(vals);
        let has_raw = pairp(raw_args);
        let r = (if al_truthy(&(has_raw)) { head(raw_args) } else { None });
        let rrem = (if al_truthy(&(has_raw)) { tail(raw_args) } else { None });
        let out = if (al_truthy(&(has_raw)) && al_eq(xar_infer_arg_ty(r, stbl), sym("str"))) {
            concat(xar_wrap_recv(v), ".to_string()")
        } else {
            v
        };
        xar_rust_coerce_trait_str_args(rrem, tail(vals), stbl, cons(out, acc))
    }
}

/// Attach the enclosing function's declared `!e` effect-variable set to an immutable symbol table copy, so a type
/// application on an imported or otherwise unresolved constructor (`(ExtRouter !e)`) still erases its effect
/// argument instead of leaking an undeclared target type parameter.
pub fn xar_stbl_with_evset(stbl: Val, evset: Val) -> Val {
    if evset.is_none() {
        stbl
    } else {
        map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__cur_evset", evset)
    }
}

/// Attach the enclosing declaration's value type-parameter set and `!e` effect-variable set to `stbl`.
pub fn xar_stbl_with_hdr_params(stbl: Val, tpset: Val, tparams: Val) -> Val {
    let (_vtps, evars) = xar_partition_tparams(tparams);
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)
}

/// Resolve the enclosing function's effect-variable set from the symbol table's scoped slot.
pub fn xar_cur_evset(stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        stbl.get("__cur_evset")
    }
}

/// Resolve the active generic type-parameter set from an explicit argument or the symbol table's scoped slot.
pub fn xar_eff_tpset(tpset: Val, stbl: Val) -> Val {
    if (!tpset.is_none()) {
        tpset
    } else if stbl.is_none() {
        None
    } else {
        stbl.get("__cur_tpset")
    }
}

/// Mark a symbol-table copy so Rust `(fn ...)` types inside aliases, structs, ADTs, containers, or nested fn types emit `Box<dyn Fn(...) -> R>`.
pub fn xar_stbl_rust_dyn(stbl: Val, lang: Val) -> Val {
    if (lang == "rust") {
        map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__rust_dyn_fn", true)
    } else {
        stbl
    }
}

/// Find the first unused numeric suffix (`Base2`, `Base3`, ...) for disambiguating colliding generic type parameters.
pub fn xar_tparam_fresh(base: String, k: i64, taken: XarStrset) -> String {
    let cand = concat(base, k.to_string());
    if taken.contains_key(cand) {
        xar_tparam_fresh(base, al_wrap((k + 1)), taken)
    } else {
        cand
    }
}

/// Disambiguate generic type parameters per declaration into distinct PascalCase identifiers and a `raw-low -> rendered` lookup map.
pub fn xar_disambig_tparams_loop(tps: Val, kw: Val, is_go: Val, taken: Val, acc_vs: Val, tpmap: Val) -> Val {
    if tps.is_none() {
        (reverse(acc_vs), tpmap)
    } else {
        let tp = head(tps);
        let base = (if al_truthy(&(is_go)) { xar_go_pascal_ident(tp, kw) } else { xar_pascal_ident(tp, kw) });
        let chosen = (if taken.contains_key(base) { xar_tparam_fresh(base, 2, taken) } else { base });
        let ntaken = map_put(taken, chosen, true);
        let ntpmap = (if tpmap.contains_key(tp) { tpmap } else { map_put(tpmap, tp, chosen) });
        xar_disambig_tparams_loop(tail(tps), kw, is_go, ntaken, cons(chosen, acc_vs), ntpmap)
    }
}

/// Return true if a lowercased generic header parameter is a `!`-prefixed effect variable (e.g. `!e`).
pub fn xar_eff_var_str_p(s: String) -> bool {
    ((s.len() > 1) && (al_at(s, 0) == 33))
}

/// Tail-recursively partition generic header parameters into value type parameters and `!`-prefixed effect variables.
pub fn xar_partition_tparams_loop(tps: Val, acc_t: Val, acc_e: Val) -> Val {
    if tps.is_none() {
        (reverse(acc_t), reverse(acc_e))
    } else {
        let tp = head(tps);
        if al_truthy(&(xar_eff_var_str_p(tp))) {
            xar_partition_tparams_loop(tail(tps), acc_t, cons(tp, acc_e))
        } else {
            xar_partition_tparams_loop(tail(tps), cons(tp, acc_t), acc_e)
        }
    }
}

/// Split a generic header parameter list into `(values value-tparams effect-vars)` preserving declaration order.
pub fn xar_partition_tparams(tps: Val) -> Val {
    xar_partition_tparams_loop(tps, None, None)
}

/// Value (non-effect) parameters of a declared type header, the arity a target type application carries.
pub fn xar_value_tparams(tps: Val) -> Val {
    let (vtps, _evs) = xar_partition_tparams(tps);
    vtps
}

/// Recognize a `(trait (Ord a) (m (params) -> R) ...)` declaration, the Wave-T9C trait form whose
/// header names the trait and its single implementing type variable.
pub fn xar_trait_form_p(f: Val) -> bool {
    if pairp(f) {
        if symbolp(head(f)) {
            if (head(f).to_string() == "trait") {
                if (xar_proper_list_len(f) >= 2) {
                    if symbolp(head(tail(f))) {
                        true
                    } else {
                        if pairp(head(tail(f))) {
                            if al_truthy(&(xar_proper_list_p(head(tail(f))))) {
                                symbolp(head(head(tail(f))))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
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
    } else {
        None
    }
}

/// Split a trait header into `(values raw-name tyvar-low)`, where the type variable is `""` for the
/// bare `(trait Name ...)` spelling.
pub fn xar_trait_hdr(f: Val) -> Val {
    let h = head(tail(f));
    if symbolp(h) {
        (h.to_string(), "")
    } else {
        (head(h).to_string(), (if pairp(tail(h)) { string_downcase(head(tail(h)).to_string()) } else { "" }))
    }
}

/// Recognize a Wave-T11 default method `(def m (params) [-> R] body...)` inside a trait body (also
/// spelled `def-`, `defun` or `defun-local`), the shape whose body every impl omitting `m` reaches;
/// a header with no body after its `-> R` marker is a declaration, not a default.
pub fn xar_trait_default_def_p(d: Val) -> bool {
    if pairp(d) {
        if symbolp(head(d)) {
            if al_truthy(&(al_or(
                    xar_str_eq2(head(d).to_string(), "def", "def-"),
                    || xar_str_eq2(head(d).to_string(), "defun", "defun-local")
                ))) {
                if al_truthy(&(xar_proper_list_p(d))) {
                    if (xar_proper_list_len(d) >= 4) {
                        if symbolp(head(tail(d))) {
                            if al_truthy(&(xar_proper_list_p(head(tail(tail(d)))))) {
                                {
                                    let rest = tail(tail(tail(d)));
                                    if (symbolp(head(rest)) && al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|")))) {
                                        (xar_proper_list_len(rest) >= 3)
                                    } else {
                                        true
                                    }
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

/// Recognize a bodyless `(def m (params) -> R)` inside a trait: a required method declaration spelled
/// with a definition head, never a default.
pub fn xar_trait_bodyless_def_p(d: Val) -> bool {
    if pairp(d) {
        if symbolp(head(d)) {
            if al_truthy(&(al_or(
                    xar_str_eq2(head(d).to_string(), "def", "def-"),
                    || xar_str_eq2(head(d).to_string(), "defun", "defun-local")
                ))) {
                if al_truthy(&(xar_proper_list_p(d))) {
                    if (xar_proper_list_len(d) >= 3) {
                        if symbolp(head(tail(d))) {
                            if al_truthy(&(xar_proper_list_p(head(tail(tail(d)))))) {
                                (!al_truthy(&(xar_trait_default_def_p(d))))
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

/// Recognize the `:super` keyword that introduces a trait's supertrait header or header list.
// local
fn xar_super_kw_p(x: Val) -> bool {
    (symbolp(x) && (string_downcase(x.to_string()) == ":super"))
}

/// Recognize a renderer-internal `(:alien-... ...)` marker entry, which is never a trait method.
pub fn xar_t11_marker_p(d: Val) -> bool {
    if pairp(d) {
        if symbolp(head(d)) {
            {
                let s = head(d).to_string();
                (
                    (s.len() > 7) &&
                    ((&s[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ":alien-")
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Declaration-shaped view `(m (params) -> R)` of a default method, so signature consumers treat
/// defaulted and required methods alike.
pub fn xar_default_as_decl(d: Val) -> Val {
    let rest = tail(tail(tail(d)));
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|"))) &&
        pairp(tail(rest))) {
        vec![head(tail(d)), head(tail(tail(d))), head(rest), head(tail(rest))]
    } else {
        vec![head(tail(d)), head(tail(tail(d)))]
    }
}

/// Walk a trait body collecting method headers: skip `:super` and its operand and internal markers,
/// turn default definitions into declaration headers, and drop malformed entries.
// local
fn xar_trait_items_loop(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if al_truthy(&(xar_super_kw_p(head(xs)))) {
        xar_trait_items_loop((if pairp(tail(xs)) { tail(tail(xs)) } else { None }), acc)
    } else if al_truthy(&(xar_trait_default_def_p(head(xs)))) {
        xar_trait_items_loop(tail(xs), cons(xar_default_as_decl(head(xs)), acc))
    } else if (al_truthy(&(xar_t11_marker_p(head(xs)))) || al_truthy(&(xar_t15_assoc_p(head(xs))))) {
        xar_trait_items_loop(tail(xs), acc)
    } else if al_truthy(&(xar_trait_bodyless_def_p(head(xs)))) {
        xar_trait_items_loop(tail(xs), cons(xar_default_as_decl(head(xs)), acc))
    } else {
        let d = head(xs);
        xar_trait_items_loop(tail(xs), if (pairp(d) &&
                symbolp(head(d)) &&
                al_truthy(&(xar_proper_list_p(d))) &&
                (xar_proper_list_len(d) >= 2) &&
                (!(al_truthy(&(xar_str_eq2(head(d).to_string(), "def", "def-"))))) &&
                (!(al_truthy(&(xar_str_eq2(head(d).to_string(), "defun", "defun-local")))))) {
            cons(d, acc)
        } else {
            acc
        })
    }
}

/// Method declaration headers of a trait (required and defaulted alike), in source order.
pub fn xar_trait_methods(f: Val) -> Val {
    xar_trait_items_loop(tail(tail(f)), None)
}

/// Default method definitions of a trait (`(def m ...)` entries with real bodies), in source order.
pub fn xar_trait_defaults(f: Val) -> Val {
    xar_filter(
        tail(tail(f)),
        (|d| {
            xar_trait_default_def_p(d)
        })
    )
}

/// Lowercased names of a trait's default methods.
pub fn xar_trait_default_lows(f: Val) -> Val {
    xar_map_list(
        xar_trait_defaults(f),
        (|d| {
            string_downcase(head(tail(d)).to_string())
        })
    )
}

/// Find the operand following `:super` in a trait body, or `nil` when the trait has no supertraits.
// local
fn xar_trait_super_arg(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (al_truthy(&(xar_super_kw_p(head(xs)))) && pairp(tail(xs))) {
        head(tail(xs))
    } else {
        xar_trait_super_arg(tail(xs))
    }
}

/// Supertrait headers of a trait: `:super (Eq a)` yields one header and `:super ((Eq a) (Show a))`
/// a list of them; anything else yields none.
pub fn xar_trait_supers(f: Val) -> Val {
    let x = xar_trait_super_arg(tail(tail(f)));
    if (pairp(x) && symbolp(head(x))) {
        vec![x]
    } else if (pairp(x) &&
        al_truthy(&(xar_proper_list_p(x))) &&
        al_truthy(&(xar_all_p(
            x,
            (|h| {
                (pairp(h) && symbolp(head(h)))
            })
        )))) {
        x
    } else {
        None
    }
}

/// Raw supertrait names of a trait (`Eq`, `Show`), the spellings bounds and extends clauses use.
pub fn xar_trait_super_raws(f: Val) -> Val {
    xar_map_list(
        xar_trait_supers(f),
        (|h| {
            head(h).to_string()
        })
    )
}

/// Transitive supertrait closure of a trait, breadth first and deduplicated, resolving each
/// supertrait through `lookup` (a `tlow -> trait-form` function); a cycle cannot loop.
pub fn xar_trait_super_closure(f: Val, lookup: Val) -> Val {
    xar_super_closure_loop(xar_trait_super_raws(f), lookup, HashMap::new(), None)
}

/// Worklist step of `xar-trait-super-closure`.
// local
fn xar_super_closure_loop(todo: Val, lookup: Val, seen: Val, acc: Val) -> Val {
    if todo.is_none() {
        reverse(acc)
    } else if seen.contains_key(string_downcase(head(todo))) {
        xar_super_closure_loop(tail(todo), lookup, seen, acc)
    } else {
        let r = head(todo);
        let tf = lookup(string_downcase(r));
        let more = (if tf.is_none() { None } else { xar_trait_super_raws(tf) });
        xar_super_closure_loop(xar_append_fast(tail(todo), more), lookup, map_put(seen, string_downcase(r), true), cons(r, acc))
    }
}

/// Drop the `&rest` marker from a parameter list, keeping the typed tail parameter itself, so trait
/// signatures and generated forwarders never declare a phantom parameter for the marker.
pub fn xar_strip_rest_marker(params: Val, acc: Val) -> Val {
    if (!pairp(params)) {
        reverse(acc)
    } else if (symbolp(head(params)) && (string_downcase(head(params).to_string()) == "&rest")) {
        xar_strip_rest_marker(tail(params), acc)
    } else {
        xar_strip_rest_marker(tail(params), cons(head(params), acc))
    }
}

/// Split a trait method header into `(values raw-name params has-ret ret-expr)`, reading the `-> R`
/// marker the declaration shares with `def`.
pub fn xar_trait_method_parts(d: Val) -> Val {
    let raw = head(d).to_string();
    let params = xar_strip_rest_marker(head(tail(d)), None);
    let rest = tail(tail(d));
    let has_ret = if pairp(rest) {
        if symbolp(head(rest)) {
            if al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|"))) {
                pairp(tail(rest))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    (raw, params, has_ret, (if al_truthy(&(has_ret)) { head(tail(rest)) } else { None }))
}

/// Recognize an `(impl (Ord i64) (def m ...) ...)` declaration (Wave-T9C) or its parameterized
/// Wave-T11 form `(impl ((a Ord)) (Ord (list a)) ...)` binding one trait to a generic type.
pub fn xar_impl_form_p(f: Val) -> bool {
    if pairp(f) {
        if symbolp(head(f)) {
            if (head(f).to_string() == "impl") {
                if (xar_proper_list_len(f) >= 2) {
                    if pairp(head(tail(f))) {
                        if al_truthy(&(xar_proper_list_p(head(tail(f))))) {
                            if al_truthy(&(xar_t15_param_impl_p(f))) {
                                (if al_truthy(&(xar_impl_cons_shape_p(head(tail(f))))) { pairp(tail(nth(2, f))) } else { None })
                            } else {
                                (symbolp(head(head(tail(f)))) && pairp(tail(head(tail(f)))))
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

/// Recognize the Wave-T11 constraint list `((a Ord) (b))` or Wave-T18B `(s !e :where ...)` that opens a parameterized impl.
pub fn xar_impl_cons_shape_p(x: Val) -> bool {
    xar_t18b_impl_cons_shape_p(x)
}

/// True for a parameterized impl `(impl ((a Ord)) (Ord (list a)) ...)`.
pub fn xar_impl_param_p(f: Val) -> bool {
    xar_t15_param_impl_p(f)
}

/// Header `(Trait Type)` of an impl, skipping the constraint list of a parameterized impl.
// local
fn xar_impl_hdr_form(f: Val) -> Val {
    if al_truthy(&(xar_impl_param_p(f))) {
        head(tail(tail(f)))
    } else {
        head(tail(f))
    }
}

/// Constraint list `((a Ord) ...)` of a parameterized impl, or `nil` for a concrete one.
pub fn xar_impl_cons(f: Val) -> Val {
    xar_t18b_impl_params(f)
}

/// Split an impl header into `(values trait-raw type-expr)`.
pub fn xar_impl_hdr(f: Val) -> Val {
    let h = xar_impl_hdr_form(f);
    (head(h).to_string(), head(tail(h)))
}

/// Member `def` forms of an impl, ignoring anything that is not a well-formed definition.
pub fn xar_impl_members(f: Val) -> Val {
    xar_filter(
        (if al_truthy(&(xar_impl_param_p(f))) { tail(tail(tail(f))) } else { tail(tail(f)) }),
        (|d| {
            if pairp(d) {
                if symbolp(head(d)) {
                    if al_truthy(&(al_or(
                            xar_str_eq2(head(d).to_string(), "def", "def-"),
                            || xar_str_eq2(head(d).to_string(), "defun", "defun-local")
                        ))) {
                        (if (xar_proper_list_len(d) >= 3) { xar_fn_hdr_p(head(tail(d))) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        })
    )
}

/// Flatten a type expression into a lowercase dashed label resolved in `env`/`stbl`, qualifying
/// any inline-module type with its owning module (`Pt` inside `module m` -> `"m-pt"`, `geo/Color`
/// -> `"geo-color"`) so impl-record labels never collide across modules defining same-named types.
pub fn xar_ty_expr_label_in(ty: Val, env: Val, stbl: Val) -> String {
    if symbolp(ty) {
        let raw = ty.to_string();
        if (env.is_none() || stbl.is_none()) {
            string_downcase(raw)
        } else {
            let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
            if tmod.is_none() {
                string_downcase(raw)
            } else {
                concat(xar_slash_to_dash(tmod), "-", string_downcase(mem))
            }
        }
    } else if ty.is_none() {
        "nil"
    } else if pairp(ty) {
        string_join(
            xar_map_list(
                ty,
                (|x| {
                    xar_ty_expr_label_in(x, env, stbl)
                })
            ),
            "-"
        )
    } else {
        string_downcase(ty.to_string())
    }
}

/// Flatten a type expression into a lowercase dashed label (`i64`, `point`, `list-i64`) used to build
/// per-impl function and type names that stay injective across impls of one trait.
pub fn xar_ty_expr_label(ty: Val) -> String {
    if symbolp(ty) {
        string_downcase(ty.to_string())
    } else if ty.is_none() {
        "nil"
    } else if pairp(ty) {
        string_join(
            xar_map_list(
                ty,
                (|x| {
                    xar_ty_expr_label(x)
                })
            ),
            "-"
        )
    } else {
        string_downcase(ty.to_string())
    }
}

/// Map a label's bytes to identifier-safe characters, turning separators into `_` so impl labels are
/// legal names in every target.
pub fn xar_label_ident_loop(s: String, i: i64, n: i64, acc: XarStrlist) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let c = al_at(s, i);
        xar_label_ident_loop(s, al_wrap((i + 1)), n, cons(
            if (((c >= 48) && (c <= 57)) || ((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122))) {
                (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                "_"
            },
            acc
        ))
    }
}

/// Identifier-safe spelling of a label built from a type expression.
pub fn xar_label_ident(s: String) -> String {
    xar_label_ident_loop(s, 0, s.len(), None)
}

/// Module prefix of a canonical slash-qualified key (`"m/ord"` -> `"m"`), or `nil` for a bare key.
pub fn xar_key_mod(k: String) -> Val {
    let n = k.len();
    let sl = xar_last_slash_loop(k, 0, n, -1);
    if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
        (&k[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// Unqualified base segment of a canonical key (`"m/ord"` -> `"ord"`, `"ord"` -> `"ord"`).
pub fn xar_key_base(k: String) -> String {
    let n = k.len();
    let sl = xar_last_slash_loop(k, 0, n, -1);
    if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
        (&k[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        k
    }
}

/// Replace `/` bytes with `-` in a canonical trait key so cross-module impl helper names stay bare identifiers.
pub fn xar_slash_to_dash_loop(s: String, i: i64, n: i64, acc: XarStrlist) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        xar_slash_to_dash_loop(s, al_wrap((i + 1)), n, cons(
            if (al_at(s, i) == 47) {
                "-"
            } else {
                (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            },
            acc
        ))
    }
}

/// Dash-separated spelling of a canonical trait key (`"m/ord"` -> `"m-ord"`).
pub fn xar_slash_to_dash(s: String) -> String {
    xar_slash_to_dash_loop(s, 0, s.len(), None)
}

/// Dashed base name of one impl (`ord-i64` in its declaring module, `m-ord-box` for cross-module impls),
/// the stem every target derives its impl function names from.
pub fn xar_impl_base_raw_in(tkey: String, impl_mod: Val, ty: Val) -> String {
    let tmod = xar_key_mod(tkey);
    let tbase = xar_key_base(tkey);
    let tstem = (if (tmod.is_none() || (tmod == impl_mod)) { tbase } else { xar_slash_to_dash(tkey) });
    concat(tstem, "-", xar_ty_expr_label(ty))
}

/// Dashed base name of one impl without module context (`ord-i64`).
pub fn xar_impl_base_raw(trait_raw: Val, ty: Val) -> String {
    concat(string_downcase(trait_raw), "-", xar_ty_expr_label(ty))
}

/// Rewrite one impl member into a uniquely named top-level `def` (`cmp` -> `ord-i64-cmp`) so the
/// ordinary function renderers emit its body and targets without overloading keep distinct names.
/// A parameterized impl's constraints become the member's constrained generic header.
pub fn xar_impl_member_rename(base: Val, d: Val, cs: Val) -> Val {
    let hdr = head(tail(d));
    let mraw = (if symbolp(hdr) { hdr.to_string() } else { head(hdr).to_string() });
    let nsym = string_to_symbol(concat(base, "-", string_downcase(mraw)));
    let own = (if symbolp(hdr) { None } else { tail(hdr) });
    let tps = xar_append_fast(cs, own);
    let nhdr = (if tps.is_none() { nsym } else { cons(nsym, tps) });
    cons(head(d), cons(nhdr, tail(tail(d))))
}

/// Give an impl member the impl's constrained generic header while keeping its source name, the shape
/// overloading targets (C++20) and Rust impl items render a parameterized impl member from.
pub fn xar_impl_member_generic(d: Val, cs: Val) -> Val {
    if cs.is_none() {
        d
    } else {
        let hdr = head(tail(d));
        let own = (if symbolp(hdr) { None } else { tail(hdr) });
        let nm = (if symbolp(hdr) { hdr } else { head(hdr) });
        cons(head(d), cons(cons(nm, xar_append_fast(cs, own)), tail(tail(d))))
    }
}

/// Method name of an impl member as written in the source.
pub fn xar_impl_member_name(d: Val) -> String {
    let hdr = head(tail(d));
    if symbolp(hdr) {
        hdr.to_string()
    } else {
        head(hdr).to_string()
    }
}

/// All renamed member definitions of an impl using canonical trait key `tkey` and enclosing module `impl-mod`.
pub fn xar_impl_renamed_members_in(f: Val, tkey: String, impl_mod: Val) -> Val {
    let (_traw, ty) = xar_impl_hdr(f);
    let base = xar_impl_base_raw_in(tkey, impl_mod, ty);
    let cs = xar_impl_cons(f);
    xar_map_list(
        xar_impl_members(f),
        (|d| {
            xar_impl_member_rename(base, d, cs)
        })
    )
}

/// All renamed member definitions of an impl without module context.
pub fn xar_impl_renamed_members(f: Val) -> Val {
    let (traw, ty) = xar_impl_hdr(f);
    let base = xar_impl_base_raw(traw, ty);
    xar_map_list(
        xar_impl_members(f),
        (|d| {
            xar_impl_member_rename(base, d, xar_impl_cons(f))
        })
    )
}

/// Parameter symbols of a definition's parameter list, the argument names a synthesized forwarder
/// passes straight through.
pub fn xar_param_syms(params: Val, acc: Val) -> Val {
    if (!pairp(params)) {
        reverse(acc)
    } else {
        let (psym, _ht, _ty) = xar_split_typed_item(head(params));
        xar_param_syms(tail(params), cons(psym, acc))
    }
}

/// Build the synthesized `(def cmp (params) -> R (ord-i64-cmp x y))` forwarder for one trait method
/// with a single impl record, qualifying the callee with the impl's module when it differs from the trait's module.
pub fn xar_make_forwarder_def_in(mlow: String, tkey: String, rec: Val) -> Val {
    let impl_ = xar_impl_rec_form(rec);
    let imod = xar_impl_rec_mod(rec);
    let tmod = xar_key_mod(tkey);
    let (_traw, ty) = xar_impl_hdr(impl_);
    let d = head(xar_filter(
        xar_impl_members(impl_),
        (|m| {
            (string_downcase(xar_impl_member_name(m)) == mlow)
        })
    ));
    let fn_base = concat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow);
    let fn_ = string_to_symbol((if ((!imod.is_none()) && (!(imod == tmod))) { concat(imod, "/", fn_base) } else { fn_base }));
    let (params, has_ret, ret) = xar_def_sig_parts(d);
    let call = cons(fn_, xar_param_syms(params, None));
    if al_truthy(&(has_ret)) {
        vec![sym("def"), string_to_symbol(mlow), params, string_to_symbol("->"), ret, call]
    } else {
        vec![sym("def"), string_to_symbol(mlow), params, call]
    }
}

/// Build a synthesized forwarder definition for a bare impl form without module context.
pub fn xar_make_forwarder_def(mlow: String, impl_: Val) -> Val {
    xar_make_forwarder_def_in(mlow, {
        let (traw, _ty) = xar_impl_hdr(impl_);
        string_downcase(traw)
    }, vec![impl_, None, HashMap::new(), HashMap::new()])
}

/// Collect one synthesized forwarder per trait method that exactly one impl provides and that the
/// trait owns in its module.
pub fn xar_trait_fwd_defs_loop(mlows: Val, tkey: Val, recs: Val, stbl: Val, acc: Val) -> Val {
    if mlows.is_none() {
        reverse(acc)
    } else {
        let mlow = head(mlows);
        let defs = xar_filter(
            recs,
            (|r| {
                xar_impl_has_member_p(xar_impl_rec_form(r), mlow)
            })
        );
        xar_trait_fwd_defs_loop(tail(mlows), tkey, recs, stbl, if (defs.is_none() ||
                (!tail(defs).is_none()) ||
                (!(al_truthy(&(xar_trait_owns_method_p(tkey, mlow, stbl)))))) {
            acc
        } else {
            cons(xar_make_forwarder_def_in(mlow, tkey, head(defs)), acc)
        })
    }
}

/// Synthesized monomorphic forwarder definitions of a trait.
pub fn xar_trait_forwarder_defs(tkey: String, stbl: Val) -> Val {
    let tf = xar_trait_form_of(tkey, stbl);
    let recs = xar_trait_impl_recs(tkey, stbl);
    xar_trait_fwd_defs_loop(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tkey, recs, stbl, None)
}

/// Collect one synthesized definition per trait method that several impls provide, so the name and
/// arity of a dispatching forwarder are registered even where its clauses are emitted by hand.
pub fn xar_trait_disp_defs_loop(mlows: Val, tkey: Val, recs: Val, stbl: Val, acc: Val) -> Val {
    if mlows.is_none() {
        reverse(acc)
    } else {
        let mlow = head(mlows);
        let defs = xar_filter(
            recs,
            (|r| {
                xar_impl_has_member_p(xar_impl_rec_form(r), mlow)
            })
        );
        xar_trait_disp_defs_loop(tail(mlows), tkey, recs, stbl, if (defs.is_none() ||
                tail(defs).is_none() ||
                (!(al_truthy(&(xar_trait_owns_method_p(tkey, mlow, stbl)))))) {
            acc
        } else {
            cons(xar_make_forwarder_def_in(mlow, tkey, head(defs)), acc)
        })
    }
}

/// Synthesized definitions standing in for a trait's multi-impl dispatchers.
pub fn xar_trait_dispatch_defs(tkey: String, stbl: Val) -> Val {
    let tf = xar_trait_form_of(tkey, stbl);
    let recs = xar_trait_impl_recs(tkey, stbl);
    xar_trait_disp_defs_loop(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tkey, recs, stbl, None)
}

/// Return `(values impl-member-defs forwarder-defs)` for an impl resolved under canonical trait key `tkey`
/// and enclosing module `impl-mod`, so callers register impl helpers in `impl-mod` and forwarders in `tmod`.
pub fn xar_impl_expansion_parts_in(f: Val, tkey: String, impl_mod: Val, stbl: Val) -> Val {
    let mems = xar_impl_renamed_members_in(f, tkey, impl_mod);
    let recs = xar_trait_impl_recs(tkey, stbl);
    let fwds = if ((!(al_truthy(&(xar_t15_impl_p(f, None, stbl))))) &&
            al_truthy(&(xar_impl_is_last_rec_p(f, impl_mod, recs)))) {
        xar_append_fast(xar_trait_forwarder_defs(tkey, stbl), xar_trait_dispatch_defs(tkey, stbl))
    } else {
        None
    };
    (mems, fwds)
}

/// Definitions one impl contributes to a target without module context.
pub fn xar_impl_expansion_defs(f: Val, stbl: Val) -> Val {
    let (traw, _ty) = xar_impl_hdr(f);
    let (mems, fwds) = xar_impl_expansion_parts_in(f, string_downcase(traw), None, stbl);
    xar_append_fast(mems, fwds)
}

/// Replace every `impl` block by its canonical per-impl member definitions in `mod-ctx`/`stbl`,
/// tracking `(import ...)` forms in source order so aliased or unqualified trait impls resolve cleanly.
pub fn xar_expand_impl_forms_ctx(forms: Val, mod_ctx: Val, stbl: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (head(f).to_string() == "import") && (!stbl.is_none())) {
            xar_expand_impl_forms_ctx(tail(forms), xar_mod_ctx_apply_import(mod_ctx, f, stbl), stbl, cons(f, acc))
        } else if al_truthy(&(xar_impl_form_p(f))) {
            let (traw, _ty) = xar_impl_hdr(f);
            let cm = (if mod_ctx.is_none() { None } else { mod_ctx.get("__curmod") });
            let tkey = if stbl.is_none() {
                string_downcase(traw)
            } else {
                xar_resolve_trait_key_ctx(traw, mod_ctx, stbl)
            };
            xar_expand_impl_forms_ctx(tail(forms), mod_ctx, stbl, xar_rev_append(xar_impl_renamed_members_in(f, tkey, cm), acc))
        } else {
            xar_expand_impl_forms_ctx(tail(forms), mod_ctx, stbl, cons(f, acc))
        }
    }
}

/// Replace every `impl` block by its canonical per-impl member definitions in scope `env`/`stbl` for name collection.
pub fn xar_expand_impl_forms_in(forms: Val, env: Val, stbl: Val, acc: Val) -> Val {
    let mctx = (if env.is_none() { xar_mod_ctx_empty(None) } else { xar_env_to_mod_ctx(env) });
    xar_expand_impl_forms_ctx(forms, mctx, stbl, acc)
}

/// Replace every `impl` block by the per-impl definitions it expands to without module context.
pub fn xar_expand_impl_forms(forms: Val, acc: Val) -> Val {
    xar_expand_impl_forms_in(forms, None, None, acc)
}

/// Replace the trait's type variable by `ty` throughout a type expression, so a default method's
/// signature can be restated for one impl's concrete (or parameterized) type.
pub fn xar_subst_tyvar(x: Val, tv: String, ty: Val) -> Val {
    if (symbolp(x) && (string_downcase(x.to_string()) == tv)) {
        ty
    } else if pairp(x) {
        cons(xar_subst_tyvar(head(x), tv, ty), xar_subst_tyvar(tail(x), tv, ty))
    } else {
        x
    }
}

/// Restate a parameter list with the trait's type variable replaced by `ty` in every annotation.
// local
fn xar_subst_params(params: Val, tv: String, ty: Val, acc: Val) -> Val {
    if (!pairp(params)) {
        reverse(acc)
    } else {
        let p = head(params);
        xar_subst_params(tail(params), tv, ty, cons(
            if (pairp(p) && symbolp(head(p)) && pairp(tail(p))) {
                cons(head(p), xar_subst_tyvar(tail(p), tv, ty))
            } else {
                p
            },
            acc
        ))
    }
}

/// Normalized spelling of a name for cross-target collision checks: lowercase with `-` and `_`
/// removed, so `Ord_list_a`, `ord-list-a` and `OrdListA` all compare equal.
pub fn xar_name_norm(s: String) -> String {
    xar_name_norm_loop(string_downcase(s), 0, None)
}

/// Byte loop of `xar-name-norm`.
// local
fn xar_name_norm_loop(s: String, i: i64, acc: XarStrlist) -> String {
    if (i >= s.len()) {
        bytes_concat(reverse(acc))
    } else {
        let c = al_at(s, i);
        xar_name_norm_loop(s, al_wrap((i + 1)), if ((c == 45) || (c == 95)) {
            acc
        } else {
            cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        })
    }
}

/// Add the normalized names a declaration introduces (definition, struct, type, ADT and variant,
/// trait, module members) to `acc`, the set synthesized names must never collide with.
// local
fn xar_user_norms_loop(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        xar_user_norms_loop(tail(forms), if (!(pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
            acc
        } else {
            {
                let hn = head(f).to_string();
                let h = head(tail(f));
                if (hn == "module") {
                    xar_user_norms_loop(tail(tail(f)), acc)
                } else if (hn == "data") {
                    xar_user_norms_variants(tail(tail(f)), map_put(acc, xar_name_norm((if pairp(h) { head(h) } else { h }).to_string()), true))
                } else if (symbolp(h) || (pairp(h) && symbolp(head(h)))) {
                    map_put(acc, xar_name_norm((if pairp(h) { head(h) } else { h }).to_string()), true)
                } else if (symbolp(head(f)) && tail(f).is_none()) {
                    acc
                } else {
                    acc
                }
            }
        })
    }
}

/// Add the normalized name of every ADT variant (bare symbol or `(Variant fields...)`).
// local
fn xar_user_norms_variants(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else if symbolp(head(vs)) {
        xar_user_norms_variants(tail(vs), map_put(acc, xar_name_norm(head(vs).to_string()), true))
    } else if (pairp(head(vs)) && symbolp(head(head(vs)))) {
        xar_user_norms_variants(tail(vs), map_put(acc, xar_name_norm(head(head(vs)).to_string()), true))
    } else {
        xar_user_norms_variants(tail(vs), acc)
    }
}

/// Normalized names a program declares, including bare ADT variant symbols.
pub fn xar_user_norms(forms: Val) -> Val {
    xar_user_norms_loop(forms, HashMap::new())
}

/// First of `base`, `base2`, `base3`, ... whose normalized spelling is not in `taken`.
pub fn xar_fresh_name(base: String, taken: Val) -> String {
    if (taken.is_none() || (!taken.contains_key(xar_name_norm(base)))) {
        base
    } else {
        xar_fresh_name_loop(base, 2, taken)
    }
}

/// Suffix search of `xar-fresh-name`.
// local
fn xar_fresh_name_loop(base: String, k: i64, taken: Val) -> String {
    let cand = concat(base, k.to_string());
    if taken.contains_key(xar_name_norm(cand)) {
        xar_fresh_name_loop(base, al_wrap((k + 1)), taken)
    } else {
        cand
    }
}

/// Name of the shared function holding a trait default's real body: the `(:alien-default-fn m name)`
/// marker the desugaring left in the trait, else the canonical `ord-default-le` spelling.
pub fn xar_trait_default_fn_sym(tf: Val, mlow: String) -> Val {
    let hit = head(xar_filter(
        tail(tail(tf)),
        (|x| {
            if al_truthy(&(xar_t11_marker_p(x))) {
                (
                    (head(x).to_string() == ":alien-default-fn") &&
                    (pairp(tail(x)) && (string_downcase(head(tail(x)).to_string()) == mlow))
                )
            } else {
                None
            }
        })
    ));
    if (pairp(hit) && pairp(tail(tail(hit)))) {
        head(tail(tail(hit)))
    } else {
        let (traw, _tv) = xar_trait_hdr(tf);
        string_to_symbol(concat(string_downcase(traw), "-default-", mlow))
    }
}

/// Symbol the trait's own scope names a default's shared function by: the `(:alien-default-ref m sym)`
/// marker (module-qualified when the function lives beside impls in another module), else its name.
pub fn xar_trait_default_ref(tf: Val, mlow: String) -> Val {
    let hit = head(xar_filter(
        tail(tail(tf)),
        (|x| {
            if al_truthy(&(xar_t11_marker_p(x))) {
                (
                    (head(x).to_string() == ":alien-default-ref") &&
                    (pairp(tail(x)) && (string_downcase(head(tail(x)).to_string()) == mlow))
                )
            } else {
                None
            }
        })
    ));
    if (pairp(hit) && pairp(tail(tail(hit)))) {
        head(tail(tail(hit)))
    } else {
        xar_trait_default_fn_sym(tf, mlow)
    }
}

/// Reference to a shared default function homed in scope `home` from code in scope `from`: the bare
/// name within the same scope or towards the top level, else `module/name`.
// local
fn xar_t11_scoped_ref(nm: Val, home: String, from: String) -> Val {
    if ((home == from) || (home == "")) {
        nm
    } else {
        string_to_symbol(concat((&home[1..home.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "/", nm.to_string()))
    }
}

/// Pieces of a default method `(def m params [-> R] body...)` as `(values params has-ret ret body)`.
pub fn xar_default_parts(d: Val) -> Val {
    let params = head(tail(tail(d)));
    let rest = tail(tail(tail(d)));
    let has_ret = if pairp(rest) {
        if symbolp(head(rest)) {
            if al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|"))) {
                pairp(tail(rest))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    (params, has_ret, (if al_truthy(&(has_ret)) { head(tail(rest)) } else { None }), (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest }))
}

/// Constraint entry `(a Ord Eq Base ...)` naming the trait and its transitive supertraits, the bound a
/// Rust default body needs so every inherited method resolves through `Self::`.
pub fn xar_trait_self_bound(f: Val, tvsym: Val, lookup: Val) -> Val {
    cons(
        tvsym,
        cons(
            head(head(tail(f))),
            xar_map_list(
                xar_trait_super_closure(f, lookup),
                (|r| {
                    string_to_symbol(r)
                })
            )
        )
    )
}

/// True when a default method's signature mentions the trait's type variable (a parameter or the
/// return type), the case its shared function must be generic over.
// local
fn xar_default_mentions_tyvar_p(params: Val, has_ret: Val, ret: Val, tyvar: String) -> bool {
    if (!(tyvar == "")) {
        if (!(xar_subst_params(params, tyvar, sym("xar-no-tyvar"), None) == xar_strip_nonlist(params))) {
            true
        } else {
            if al_truthy(&(has_ret)) {
                (!(xar_subst_tyvar(ret, tyvar, sym("xar-no-tyvar")) == ret))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Normalize a parameter list to a proper list for comparisons (a dotted or atom tail is dropped).
// local
fn xar_strip_nonlist(xs: Val) -> Val {
    if pairp(xs) {
        cons(head(xs), xar_strip_nonlist(tail(xs)))
    } else {
        None
    }
}

/// Shared module-private function carrying one default's real body: `(def- (ord-default-le (a Ord)) ...)`
/// (the trait bound implies its supertraits). Go leaves the parameter unconstrained because its trait
/// dictionaries live on impl structs, never on the type itself; a default whose signature never
/// mentions the type variable stays a plain function, since no call could infer it.
pub fn xar_trait_default_fn_def(f: Val, d: Val, lang: String) -> Val {
    let (_traw, tyvar) = xar_trait_hdr(f);
    let (params, has_ret, ret, body) = xar_default_parts(d);
    let nm = xar_trait_default_fn_sym(f, string_downcase(head(tail(d)).to_string()));
    let generic = xar_default_mentions_tyvar_p(params, has_ret, ret, tyvar);
    let tp = if (lang == "go") {
        head(tail(head(tail(f))))
    } else {
        vec![head(tail(head(tail(f)))), head(head(tail(f)))]
    };
    let hdr = (if al_truthy(&(generic)) { vec![nm, tp] } else { nm });
    if al_truthy(&(has_ret)) {
        cons(sym("def-"), cons(hdr, cons(params, cons(string_to_symbol("->"), cons(ret, body)))))
    } else {
        cons(sym("def-"), cons(hdr, cons(params, body)))
    }
}

/// True for a default whose type variable appears in its return type but in no parameter: no call can
/// infer a shared generic function's type parameter, so each impl gets the body monomorphized instead.
pub fn xar_default_mono_p(f: Val, d: Val) -> bool {
    let (_traw, tyvar) = xar_trait_hdr(f);
    let (params, has_ret, ret, _body) = xar_default_parts(d);
    if (!(tyvar == "")) {
        if (xar_subst_params(params, tyvar, sym("xar-no-tyvar"), None) == xar_strip_nonlist(params)) {
            if al_truthy(&(has_ret)) {
                (!(xar_subst_tyvar(ret, tyvar, sym("xar-no-tyvar")) == ret))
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

/// Per-impl stub for an omitted default method: the default's signature restated for the impl type,
/// forwarding to the shared default function (or, for a return-only type variable, carrying the
/// monomorphized body itself), so every target's impl machinery sees a full method set.
pub fn xar_trait_default_stub(f: Val, d: Val, ty: Val, scope: String) -> Val {
    let (_traw, tyvar) = xar_trait_hdr(f);
    let (params, has_ret, ret, body) = xar_default_parts(d);
    let fn_ = xar_t11_scoped_ref(xar_trait_default_fn_sym(f, string_downcase(head(tail(d)).to_string())), xar_trait_default_home(f), scope);
    let ps = (if (tyvar == "") { params } else { xar_subst_params(params, tyvar, ty, None) });
    let tail_2 = if al_truthy(&(xar_default_mono_p(f, d))) {
        body
    } else {
        vec![cons(fn_, xar_param_syms(xar_strip_rest_marker(params, None), None))]
    };
    if al_truthy(&(has_ret)) {
        cons(
            sym("def"),
            cons(
                head(tail(d)),
                cons(
                    ps,
                    cons(
                        string_to_symbol("->"),
                        cons((if (tyvar == "") { ret } else { xar_subst_tyvar(ret, tyvar, ty) }), tail_2)
                    )
                )
            )
        )
    } else {
        cons(sym("def"), cons(head(tail(d)), cons(ps, tail_2)))
    }
}

/// Lowercased names of the monomorphized (return-only type variable) defaults an impl inherits.
pub fn xar_impl_mono_stub_lows(f: Val) -> Val {
    let hit = head(xar_filter(
        tail(tail(f)),
        (|x| {
            (pairp(x) && (symbolp(head(x)) && (head(x).to_string() == ":alien-default-mono")))
        })
    ));
    if hit.is_none() {
        None
    } else {
        tail(hit)
    }
}

/// Marker an impl carries naming the default methods it inherits, so targets with native defaults
/// (Rust trait defaults, Go embedding) skip the stub and reach the trait's own default instead.
pub fn xar_impl_default_stub_lows(f: Val) -> Val {
    let hit = head(xar_filter(
        tail(tail(f)),
        (|x| {
            (pairp(x) && (symbolp(head(x)) && (head(x).to_string() == ":alien-default-stubs")))
        })
    ));
    if hit.is_none() {
        None
    } else {
        tail(hit)
    }
}

/// True when an impl member is a synthesized default stub rather than a user override.
pub fn xar_impl_member_stub_p(f: Val, d: Val) -> bool {
    xar_str_in_list_p(string_downcase(xar_impl_member_name(d)), xar_impl_default_stub_lows(f))
}

/// True when a top-level form is a shared default function the desugaring synthesized (its name is
/// registered under `__synth_defs`), which annotations must never present as user source.
pub fn xar_synth_def_p(f: Val, stbl: Val) -> bool {
    if pairp(f) {
        if symbolp(head(f)) {
            if pairp(tail(f)) {
                if (!stbl.is_none()) {
                    if stbl.contains_key("__synth_defs") {
                        {
                            let h = head(tail(f));
                            stbl.get("__synth_defs").contains_key(string_downcase((if pairp(h) { head(h) } else { h }).to_string()))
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Lowercased shared default-function names a marked trait records.
pub fn xar_trait_synth_names(tf: Val) -> Val {
    xar_map_list(
        xar_filter(
            tail(tail(tf)),
            (|x| {
                if al_truthy(&(xar_t11_marker_p(x))) {
                    ((head(x).to_string() == ":alien-default-fn") && pairp(tail(tail(x))))
                } else {
                    None
                }
            })
        ),
        (|x| {
            string_downcase(head(tail(tail(x))).to_string())
        })
    )
}

/// Canonical Wave-T11 key of a trait declared in `scope`: the scope path and the lowercased trait
/// name (`Ord` at the top level is `"/ord"`, `Ord` inside `ma` is `"/ma/ord"`), so two modules
/// declaring same-name traits never share one table entry, home scope or default-function name.
// local
fn xar_t11_decl_key(raw: String, scope: String) -> String {
    concat(scope, "/", string_downcase(raw))
}

/// Enclosing scope of a Wave-T11 scope path (`"/ma/mb"` -> `"/ma"`, `"/ma"` and `""` -> `""`).
// local
fn xar_t11_scope_up(scope: String) -> String {
    let sl = xar_last_slash_loop(scope, 0, scope.len(), -1);
    if (sl > 0) {
        (&scope[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ""
    }
}

/// Nearest key of `keys` naming `low` as seen from `scope`: that scope first, then each enclosing
/// scope out to the top level, `nil` when no enclosing scope declares it.
// local
fn xar_t11_key_up(low: String, scope: String, keys: Val) -> Val {
    let k = concat(scope, "/", low);
    if keys.contains_key(k) {
        k
    } else if (scope == "") {
        None
    } else {
        xar_t11_key_up(low, xar_t11_scope_up(scope), keys)
    }
}

/// The one key of `ks` whose base segment is `base`, or `nil` when none or several match: the
/// last-resort fallback that keeps an aliased or re-exported trait spelling resolving while a
/// genuinely ambiguous same-name pair stays scope-resolved.
// local
fn xar_t11_key_by_base(ks: Val, base: String, hit: Val) -> Val {
    if ks.is_none() {
        hit
    } else if (!(xar_key_base(head(ks)) == base)) {
        xar_t11_key_by_base(tail(ks), base, hit)
    } else if hit.is_none() {
        xar_t11_key_by_base(tail(ks), base, head(ks))
    } else {
        None
    }
}

/// Canonical key the trait reference `traw` names from `scope`: a module-qualified spelling as an
/// absolute path first, then the nearest enclosing scope, then the sole trait of that base name.
// local
fn xar_t11_resolve_key(traw: String, scope: String, keys: Val) -> Val {
    let low = string_downcase(traw);
    let abs_2 = (if (bytes_find_byte(low, 0, 47) >= 0) { concat("/", low) } else { "" });
    let hit = if ((abs_2.len() > 0) && keys.contains_key(abs_2)) {
        abs_2
    } else {
        xar_t11_key_up(low, scope, keys)
    };
    if hit.is_none() {
        xar_t11_key_by_base(map_keys(keys), xar_key_base(low), None)
    } else {
        hit
    }
}

/// True when a shared default-function name is already claimed: by user source anywhere, or by
/// another defaulting trait whose shared functions are homed in the same scope.
// local
fn xar_t11_name_claimed_p(nm: String, home: String, taken: Val, claims: Val) -> bool {
    let norm = xar_name_norm(nm);
    (taken.contains_key(norm) || claims.contains_key(concat(home, "|", norm)))
}

/// Suffix search of `xar-t11-fresh-in-home`.
// local
fn xar_t11_fresh_in_home_loop(base: String, k: i64, home: String, taken: Val, claims: Val) -> String {
    let cand = concat(base, k.to_string());
    if al_truthy(&(xar_t11_name_claimed_p(cand, home, taken, claims))) {
        xar_t11_fresh_in_home_loop(base, al_wrap((k + 1)), home, taken, claims)
    } else {
        cand
    }
}

/// `base`, or the first numbered variant of it that no user definition and no trait homed in `home`
/// has claimed.
// local
fn xar_t11_fresh_in_home(base: String, home: String, taken: Val, claims: Val) -> String {
    if al_truthy(&(xar_t11_name_claimed_p(base, home, taken, claims))) {
        xar_t11_fresh_in_home_loop(base, 2, home, taken, claims)
    } else {
        base
    }
}

/// Fresh shared-function names for a trait's defaults, threading the per-home claim set so two
/// same-name traits whose functions land in one scope never claim the same name.
// local
fn xar_t11_fresh_names(base: String, home: String, ms: Val, taken: Val, claims: Val, acc: Val) -> Val {
    if ms.is_none() {
        (reverse(acc), claims)
    } else {
        let nm = xar_t11_fresh_in_home(concat(base, "-default-", head(ms)), home, taken, claims);
        xar_t11_fresh_names(base, home, tail(ms), taken, map_put(claims, concat(home, "|", xar_name_norm(nm)), true), cons(string_to_symbol(nm), acc))
    }
}

/// Give each default of a trait a collision-free shared function name, recorded as
/// `(:alien-default-fn m name)` markers appended to the trait form; returns the marked trait and the
/// per-home claim set extended with the names it minted.
// local
fn xar_t11_name_defaults(f: Val, taken: Val, claims: Val, scope: String, tkey: String, homes: Val) -> Val {
    let (traw, _tv) = xar_trait_hdr(f);
    let ms = xar_trait_default_lows(f);
    let home = al_map_get_or(homes, tkey, scope);
    let (names, claims2) = xar_t11_fresh_names(string_downcase(traw), home, ms, taken, claims, None);
    (xar_append_fast(
        f,
        xar_append_fast(
            xar_map_list(
                xar_zip_pairs(ms, names, None),
                (|p| {
                    vec![string_to_symbol(":alien-default-fn"), string_to_symbol(head(p)), tail(p)]
                })
            ),
            cons(
                vec![string_to_symbol(":alien-default-home"), home],
                xar_map_list(
                    xar_zip_pairs(ms, names, None),
                    (|p| {
                        vec![
                            string_to_symbol(":alien-default-ref"),
                            string_to_symbol(head(p)),
                            xar_t11_scoped_ref(tail(p), home, scope)
                        ]
                    })
                )
            )
        )
    ), claims2)
}

/// Pair two lists element-wise into `(a . b)` conses.
// local
fn xar_zip_pairs(xs: Val, ys: Val, acc: Val) -> Val {
    if ((!pairp(xs)) || (!pairp(ys))) {
        reverse(acc)
    } else {
        xar_zip_pairs(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), acc))
    }
}

/// Home scope a marked trait recorded for its shared default functions.
// local
fn xar_trait_default_home(tf: Val) -> String {
    let hit = head(xar_filter(
        tail(tail(tf)),
        (|x| {
            if al_truthy(&(xar_t11_marker_p(x))) {
                (head(x).to_string() == ":alien-default-home")
            } else {
                None
            }
        })
    ));
    if (pairp(hit) && pairp(tail(hit))) {
        head(tail(hit))
    } else {
        ""
    }
}

/// Rewrite every defaulting trait (top level and inside inline modules) with its default-name
/// markers, and collect the rewritten traits into a `canonical-key -> trait-form` table; the claimed
/// name set is threaded so names minted in one scope stay distinct from those minted in another.
// local
fn xar_t11_mark_traits(forms: Val, taken: Val, scope: String, homes: Val, tbl: Val, claims: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        (reverse(acc), tbl, claims)
    } else {
        let f = head(forms);
        if (al_truthy(&(xar_trait_form_p(f))) &&
            (!al_truthy(&(xar_t15_trait_p(f)))) &&
            (!xar_trait_defaults(f).is_none())) {
            let (traw, _tv) = xar_trait_hdr(f);
            let tkey = xar_t11_decl_key(traw, scope);
            let (nf, claims2) = xar_t11_name_defaults(f, taken, claims, scope, tkey, homes);
            xar_t11_mark_traits(tail(forms), taken, scope, homes, map_put(tbl, tkey, nf), claims2, cons(nf, acc))
        } else if (pairp(f) && symbolp(head(f)) && (head(f).to_string() == "module") && pairp(tail(f))) {
            let (body, tbl2, claims2) = xar_t11_mark_traits(tail(tail(f)), taken, concat(scope, "/", string_downcase(head(tail(f)).to_string())), homes, tbl, claims, None);
            xar_t11_mark_traits(tail(forms), taken, scope, homes, tbl2, claims2, cons(cons(head(f), cons(head(tail(f)), body)), acc))
        } else {
            xar_t11_mark_traits(tail(forms), taken, scope, homes, tbl, claims, cons(f, acc))
        }
    }
}

/// Set of the canonical keys of every defaulting trait (top level and in modules).
// local
fn xar_t11_dflt_keys(forms: Val, scope: String, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else if (al_truthy(&(xar_trait_form_p(head(forms)))) &&
        (!al_truthy(&(xar_t15_trait_p(head(forms))))) &&
        (!xar_trait_defaults(head(forms)).is_none())) {
        xar_t11_dflt_keys(tail(forms), scope, {
            let (traw, _tv) = xar_trait_hdr(head(forms));
            map_put(acc, xar_t11_decl_key(traw, scope), true)
        })
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (head(head(forms)).to_string() == "module") &&
        pairp(tail(head(forms)))) {
        xar_t11_dflt_keys(tail(forms), scope, xar_t11_dflt_keys(tail(tail(head(forms))), concat(scope, "/", string_downcase(head(tail(head(forms))).to_string())), acc))
    } else {
        xar_t11_dflt_keys(tail(forms), scope, acc)
    }
}

/// Complete one impl with stubs for the defaults it omits plus the marker naming them.
// local
fn xar_t11_fill_impl(f: Val, tbl: Val, scope: String) -> Val {
    let (traw, ty) = xar_impl_hdr(f);
    let tkey = xar_t11_resolve_key(traw, scope, tbl);
    let tf = (if tkey.is_none() { None } else { tbl.get(tkey) });
    if tf.is_none() {
        f
    } else {
        let have = xar_map_list(
            xar_impl_members(f),
            (|d| {
                string_downcase(xar_impl_member_name(d))
            })
        );
        let miss = xar_filter(
            xar_trait_defaults(tf),
            (|d| {
                (!(al_truthy(&(xar_str_in_list_p(string_downcase(head(tail(d)).to_string()), have)))))
            })
        );
        if miss.is_none() {
            f
        } else {
            xar_append_fast(
                f,
                cons(
                    cons(
                        string_to_symbol(":alien-default-stubs"),
                        xar_map_list(
                            miss,
                            (|d| {
                                string_downcase(head(tail(d)).to_string())
                            })
                        )
                    ),
                    cons(
                        cons(
                            string_to_symbol(":alien-default-mono"),
                            xar_map_list(
                                xar_filter(
                                    miss,
                                    (|d| {
                                        xar_default_mono_p(tf, d)
                                    })
                                ),
                                (|d| {
                                    string_downcase(head(tail(d)).to_string())
                                })
                            )
                        ),
                        xar_map_list(
                            miss,
                            (|d| {
                                xar_trait_default_stub(tf, d, ty, scope)
                            })
                        )
                    )
                )
            )
        }
    }
}

/// Shared default functions of the defaulting traits homed in one scope (a return-only type variable
/// default has no callable shared generic in C++20 or Go, whose impls carry its body instead).
// local
fn xar_t11_scope_default_fns(tlows: Val, tbl: Val, lang: String, acc: Val) -> Val {
    if tlows.is_none() {
        reverse(acc)
    } else {
        let tf = tbl.get(head(tlows));
        xar_t11_scope_default_fns(tail(tlows), tbl, lang, xar_rev_append(
            xar_map_list(
                xar_filter(
                    xar_trait_defaults(tf),
                    (|d| {
                        (!(al_truthy(&(xar_str_eq2(lang, "cpp", "go"))) && al_truthy(&(xar_default_mono_p(tf, d)))))
                    })
                ),
                (|d| {
                    xar_trait_default_fn_def(tf, d, lang)
                })
            ),
            acc
        ))
    }
}

/// Scope (`""` for the top level, else the module path) where each defaulting trait's shared functions
/// live: beside its last impl, where its forwarders are emitted, else beside the trait itself.
// local
fn xar_t11_home_scopes(forms: Val, scope: String, tbl: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        xar_t11_home_scopes(tail(forms), scope, tbl, (if (al_truthy(&(xar_trait_form_p(f))) && (!xar_trait_defaults(f).is_none())) { {
            let (traw, _tv) = xar_trait_hdr(f);
            let k = xar_t11_decl_key(traw, scope);
            if acc.contains_key(concat("i:", k)) {
                acc
            } else {
                map_put(acc, k, scope)
            }
        } } else { (if al_truthy(&(xar_impl_form_p(f))) { {
            let (traw, _ty) = xar_impl_hdr(f);
            let k = xar_t11_resolve_key(traw, scope, tbl);
            if k.is_none() {
                acc
            } else {
                map_put(map_put(acc, k, scope), concat("i:", k), true)
            }
        } } else { (if (pairp(f) && symbolp(head(f)) && (head(f).to_string() == "module") && pairp(tail(f))) { xar_t11_home_scopes(tail(tail(f)), concat(scope, "/", string_downcase(head(tail(f)).to_string())), tbl, acc) } else { acc }) }) }))
    }
}

/// Traits whose shared default functions are homed in `scope`.
// local
fn xar_t11_scope_traits(homes: Val, scope: String, tbl: Val) -> Val {
    xar_filter(
        map_keys(tbl),
        (|k| {
            (al_map_get_or(homes, k, "") == scope)
        })
    )
}

/// Fill impls and append each scope's shared default functions at the end of that scope (the top
/// level or an inline module body), keeping positional docblock indices aligned. Rust renders
/// defaults inside the trait and gets stubs only.
// local
fn xar_t11_fill_scope(forms: Val, tbl: Val, lang: String, scope: String, homes: Val) -> Val {
    let filled = xar_map_list(
        forms,
        (|f| {
            if al_truthy(&(xar_impl_form_p(f))) {
                xar_t11_fill_impl(f, tbl, scope)
            } else if (pairp(f) && symbolp(head(f)) && (head(f).to_string() == "module") && pairp(tail(f))) {
                cons(
                    head(f),
                    cons(
                        head(tail(f)),
                        xar_t11_fill_scope(tail(tail(f)), tbl, lang, concat(scope, "/", string_downcase(head(tail(f)).to_string())), homes)
                    )
                )
            } else {
                f
            }
        })
    );
    if (lang == "rust") {
        filled
    } else {
        xar_append_fast(
            filled,
            xar_t11_scope_default_fns(xar_t11_scope_traits(homes, scope, tbl), tbl, lang, None)
        )
    }
}

/// Wave-T11 pre-pass: name each default's shared function collision-free, stub omitted default
/// methods into every impl (descending into inline modules) and home the shared functions.
pub fn xar_t11_desugar(forms: Val, lang: String) -> Val {
    let taken = xar_user_norms(forms);
    let homes = xar_t11_home_scopes(forms, "", xar_t11_dflt_keys(forms, "", HashMap::new()), HashMap::new());
    let (marked, tbl, _claims) = xar_t11_mark_traits(forms, taken, "", homes, HashMap::new(), HashMap::new(), None);
    if (map_keys(tbl).len() == 0) {
        forms
    } else {
        xar_t11_fill_scope(marked, tbl, lang, "", homes)
    }
}

/// Numeric kind of a type annotation: `int` for the exact integer, `num` for any number (`number` is
/// its alias), else `nil`.
pub fn xar_num_kind_of_type(ty: Val) -> Val {
    if symbolp(ty) {
        let s = string_downcase(ty.to_string());
        if (s == "int") {
            sym("int")
        } else if al_truthy(&(xar_str_eq2(s, "num", "number"))) {
            sym("num")
        } else {
            None
        }
    } else {
        None
    }
}

