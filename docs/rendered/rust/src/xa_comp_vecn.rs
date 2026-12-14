// [Alien pure view (rust) | 77 fns, 0 structs | 0 effectful]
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

/// Recognizes the five packed length-indexed vector constructors, whose element type is fixed by the kind
/// itself so `(f64-vec N)` takes only the compile-time length.
pub fn xa_vecn_packed_kind_p(s: Val) -> Val {
    (
        (s == "f64-vec") ||
        ((s == "i64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
    )
}

/// Upper bound on a compile-time vector length index; it keeps `(vec T N)` lengths inside the fixnum range
/// every static length computation (index bounds, descriptor strings) assumes.
pub fn xa_vecn_max_len() -> Val {
    1048576
}

/// Tests whether `n` is a usable compile-time vector length literal (a non-negative fixnum within the budget).
pub fn xa_vecn_len_ok_p(n: Val) -> Val {
    (numberp(n) && (f64p(n).is_none() && ((n >= 0) && (n <= xa_vecn_max_len()))))
}

/// Element type term of a packed length-indexed vector kind (`f64`-valued vs `i64`-valued lanes).
pub fn xa_vecn_packed_elem(kind: Val) -> Val {
    if ((kind == "f64-vec") || (kind == "f32-vec")) {
        "f64"
    } else {
        "i64"
    }
}

/// Runtime descriptor prefix of a length-indexed vector kind, the locked `xa-norm-type` contract shared with
/// the AIR lowering and evaluator guards (`(f64-vec 16)` -> `"f64vn:16"`).
pub fn xa_vecn_desc_pfx(kind: Val) -> Val {
    if (kind == "vec") {
        "vecn:"
    } else if (kind == "f64-vec") {
        "f64vn:"
    } else if (kind == "i64-vec") {
        "i64vn:"
    } else if (kind == "f32-vec") {
        "f32vn:"
    } else if (kind == "i32-vec") {
        "i32vn:"
    } else {
        "u8vn:"
    }
}

/// Builds the runtime descriptor string of a length-indexed vector type. A literal length prints as its
/// decimal count and a Wave-T12 symbolic length as the `"#name"` suffix `xa-vecn-sym-suffix` produced.
pub fn xa_vecn_desc(kind: Val, n: Val) -> Val {
    concat(xa_vecn_desc_pfx(kind), n.to_string())
}

/// Recovers the vector kind of a length-indexed runtime descriptor string, or `nil` for any other type code.
pub fn xa_typ_vecn_kind(tp: Val) -> Val {
    if (stringp(tp).is_none() || (tp.len() < 6)) {
        None
    } else if ((&tp[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "vecn:") {
        "vec"
    } else if ((&tp[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "f64vn:") {
        "f64-vec"
    } else if ((&tp[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "i64vn:") {
        "i64-vec"
    } else if ((&tp[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "f32vn:") {
        "f32-vec"
    } else if ((&tp[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "i32vn:") {
        "i32-vec"
    } else if ((&tp[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "u8vn:") {
        "u8-vec"
    } else {
        None
    }
}

/// Tests whether a runtime descriptor string is length-indexed.
pub fn xa_typ_is_vecn_p(tp: Val) -> Val {
    (!xa_typ_vecn_kind(tp).is_none())
}

/// Length suffix of a length-indexed runtime descriptor string (the text after the kind prefix), or `nil`.
pub fn xa_vecn_desc_suffix(tp: Val) -> Val {
    let k = xa_typ_vecn_kind(tp);
    if k.is_none() {
        None
    } else {
        (&tp[xa_vecn_desc_pfx(k).len()..tp.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Parses the LITERAL declared length out of a length-indexed runtime descriptor string. A Wave-T12
/// symbolic length has no statically known count, so it reads as `nil` rather than a bogus zero.
pub fn xa_typ_vecn_len(tp: Val) -> Val {
    let suf = xa_vecn_desc_suffix(tp);
    if suf.is_none() {
        None
    } else if al_truthy(&(xa_vecn_sym_suffix_p(suf))) {
        None
    } else {
        xa_parse_uint_str(suf, 0, 0)
    }
}

/// Byte code of the marker that opens a symbolic length suffix, chosen because `#` can never begin the
/// decimal count a Wave-T9B literal descriptor carries.
pub fn xa_vecn_sym_mark() -> Val {
    35
}

/// Encodes a declared length parameter name as the descriptor suffix `"#name"`.
pub fn xa_vecn_sym_suffix(nm: Val) -> Val {
    concat("#", nm)
}

/// Tests whether a descriptor length suffix names a generic parameter rather than a literal count.
pub fn xa_vecn_sym_suffix_p(suf: Val) -> Val {
    (stringp(suf) && ((suf.len() > 1) && (al_at(suf, 0) == xa_vecn_sym_mark())))
}

/// Name of the symbolic length carried by a runtime descriptor string, or `nil` when its length is literal
/// or the string is not a length-indexed descriptor at all.
pub fn xa_vecn_desc_sym_name(tp: Val) -> Val {
    let suf = xa_vecn_desc_suffix(tp);
    if (al_truthy(&(xa_vecn_sym_suffix_p(suf))) && (!al_truthy(&(xa_vlin_desc_suffix_p(suf))))) {
        (&suf[1..suf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// Lowercased name of a symbolic length type argument, or `nil` when the argument cannot name one: an
/// effect token, a reserved built-in type name and a numeric type name all stay out of the length slot.
pub fn xa_vecn_len_sym_name(x: Val) -> Val {
    if symbolp(x).is_none() {
        None
    } else {
        let s = string_downcase(x.to_string());
        if (s.len() == 0) {
            None
        } else if (al_at(s, 0) == 33) {
            None
        } else if al_truthy(&(xa_builtin_type_name_p(s))) {
            None
        } else if al_truthy(&(xa_numeric_type_name_p(s))) {
            None
        } else {
            s
        }
    }
}

/// Tests whether a parsed length argument is a symbolic parameter rather than an integer literal.
pub fn xa_vecn_len_sym_p(x: Val) -> Val {
    (!xa_vecn_len_sym_name(x).is_none())
}

/// Tests whether a type argument may sit in a vector length slot at all, the shape test `xa-vecn-parse`
/// applies before any declaration lookup: an integer literal, or a plausible parameter name.
pub fn xa_vecn_len_arg_p(x: Val) -> Val {
    (if pairp(x) { true } else { al_or(xa_vecn_int_lit_p(x), || xa_vecn_len_sym_p(x)) })
}

/// Reports whether a symbolic length name is declared, by the enclosing header's own type parameters or
/// (where the caller admits them) by any generic declaration in scope.
pub fn xa_vecn_len_declared_p(nm: Val, stbl: Val, isstypes: Val, tpset: Val, allow_alltp: Val) -> Val {
    (
        ((!tpset.is_none()) && (!((xa_sb_has_p(nm, tpset)).is_none()))) ||
        ((!allow_alltp.is_none()) && (!((xa_all_tparams_has_p(nm, stbl, isstypes)).is_none())))
    )
}

/// Acceptance test for a length argument in the syntactic type-expression validator: a literal inside the
/// budget, or a symbolic name the enclosing signature declared.
pub fn xa_vecn_len_arg_ok_p(raw: Val, stbl: Val, isstypes: Val, tpset: Val, allow_alltp: Val) -> Val {
    let nm = xa_vecn_len_sym_name(raw);
    if pairp(raw) {
        (!((xa_vlin_norm_len(raw, vec![sym("vec"), raw], stbl, isstypes, tpset, allow_alltp)).is_none()))
    } else if nm.is_none() {
        xa_vecn_len_ok_p(raw)
    } else {
        xa_vecn_len_declared_p(nm, stbl, isstypes, tpset, allow_alltp)
    }
}

/// Validated length of a parsed length-indexed vector type: a literal stays its own count and a declared
/// parameter becomes its `"#name"` suffix. An undeclared name is the Wave-T12 compile-time rejection, named
/// so the fix (adding it to the generic header) is obvious.
pub fn xa_vecn_norm_len(pr: Val, typ: Val, stbl: Val, isstypes: Val, tpset: Val, allow_alltp: Val) -> Val {
    let nm = xa_vecn_len_sym_name(nth(2, pr));
    if pairp(nth(2, pr)) {
        xa_vlin_norm_len(nth(2, pr), typ, stbl, isstypes, tpset, allow_alltp)
    } else if nm.is_none() {
        xa_vecn_check_len(pr, typ)
    } else if al_truthy(&(xa_vecn_len_declared_p(nm, stbl, isstypes, tpset, allow_alltp))) {
        xa_vecn_sym_suffix(nm)
    } else {
        panic!("{}", concat("Type error: undeclared length parameter ", concat((nth(2, pr)).to_string(), concat(" in ", concat(format_sexp(typ), "; declare it in the generic header, as (def (f N) ((v (f64-vec N))) ...)")))));
    }
}

/// Tests whether a type argument is an integer literal, the only shape that turns `(vec T x)` into a
/// length-indexed vector instead of the historical wrong-arity diagnostic.
pub fn xa_vecn_int_lit_p(n: Val) -> Val {
    (numberp(n) && f64p(n).is_none())
}

/// Recognizes a length-indexed vector type expression (`(vec T N)`, `(!vec T N)`, `(f64-vec N)`, `(!u8-vec N)`),
/// returning `(kind elem-raw raw-N)` with the length argument still unvalidated, else `nil`. `raw-N` is an
/// integer literal or, since Wave-T12, a symbolic length parameter name.
pub fn xa_vecn_parse(typ: Val) -> Val {
    if (pairp(typ).is_none() || symbolp(head(typ)).is_none() || xa_asm_proper_list_p(typ).is_none()) {
        None
    } else {
        let raw = string_downcase(head(typ).to_string());
        let kind = if ((raw.len() > 1) && ((al_at(raw, 0) == 33) || al_truthy(&(xa_bor_head_p(raw))))) {
            (&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            raw
        };
        let args = tail(typ);
        let argc = xa_list_len(args);
        if ((kind == "vec") && (argc == 2) && al_truthy(&(xa_vecn_len_arg_p(nth(1, args))))) {
            vec![kind, nth(0, args), nth(1, args)]
        } else if (al_truthy(&(xa_vecn_packed_kind_p(kind))) &&
            (argc == 1) &&
            al_truthy(&(xa_vecn_len_arg_p(nth(0, args))))) {
            vec![kind, None, nth(0, args)]
        } else {
            None
        }
    }
}

/// Validates the length argument of a parsed length-indexed vector type, raising a compile-time error for a
/// negative or over-budget `N`.
pub fn xa_vecn_check_len(pr: Val, typ: Val) -> Val {
    let n = nth(2, pr);
    if al_truthy(&(xa_vecn_len_ok_p(n))) {
        n
    } else {
        panic!("{}", concat("Type error: ", concat(nth(0, pr), concat(" length must be a non-negative integer literal <= 1048576, got ", (nth(2, pr)).to_string()))));
    }
}

/// Pushes the type arguments of one type expression onto the role-scan worklist, tagging the length slot of
/// a length-indexed vector so one walk separates length names from value-type names. A `(fn ...)` type's
/// first argument is a LIST OF TYPES rather than a constructor application, so its elements are pushed one
/// by one; any other headless list is pushed element-wise for the same reason.
pub fn xa_vecn_roles_push(typ: Val, rem: Val) -> Val {
    let pr = xa_vecn_parse(typ);
    if (!pr.is_none()) {
        let l = nth(2, pr);
        let rem1 = if pairp(l) {
            xa_vlin_role_items(nth(1, xa_vlin_parse_data(l, None)), rem)
        } else {
            cons(cons(l, true), rem)
        };
        if (nth(1, pr)).is_none() {
            rem1
        } else {
            cons(cons(nth(1, pr), None), rem1)
        }
    } else if (if pairp(typ) { xa_asm_proper_list_p(typ) } else { None }).is_none() {
        rem
    } else if al_truthy(&(xa_rec_type_p(typ))) {
        xa_rec_roles_push(tail(typ), rem)
    } else if (symbolp(head(typ)) && (string_downcase(head(typ).to_string()) == "fn") && pairp(tail(typ))) {
        xa_vecn_roles_push_args(xa_nth_safe(1, typ), xa_vecn_roles_push_args(tail(tail(typ)), rem))
    } else if symbolp(head(typ)) {
        xa_vecn_roles_push_args(tail(typ), rem)
    } else {
        xa_vecn_roles_push_args(typ, rem)
    }
}

/// Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
pub fn xa_vecn_roles_push_args(xs: Val, rem: Val) -> Val {
    if pairp(xs).is_none() {
        rem
    } else {
        xa_vecn_roles_push_args(tail(xs), cons(cons(head(xs), None), rem))
    }
}

/// Explicit-stack walk over a signature's type expressions collecting, into two sets, the declared parameter
/// names used as vector lengths and those used as ordinary value types. Returns `(lens . vals)`.
pub fn xa_vecn_roles_loop(stk: Val, tpset: Val, lens: Val, vals: Val) -> Val {
    if stk.is_none() {
        cons(lens, vals)
    } else {
        let it = head(stk);
        let typ = head(it);
        let islen = tail(it);
        let rem = tail(stk);
        if (al_eq(islen, sym("row")) && symbolp(typ)) {
            let s = string_downcase(typ.to_string());
            xa_vecn_roles_loop(rem, tpset, if al_truthy(&(xa_sb_has_p(s, tpset))) {
                xa_avl_put(concat(" row:", s), true, lens)
            } else {
                lens
            }, vals)
        } else if (al_truthy(&(islen)) && symbolp(typ)) {
            let nm = xa_vecn_len_sym_name(typ);
            if ((!nm.is_none()) && (!((xa_sb_has_p(nm, tpset)).is_none()))) {
                xa_vecn_roles_loop(rem, tpset, xa_avl_put(nm, true, lens), vals)
            } else {
                xa_vecn_roles_loop(rem, tpset, lens, vals)
            }
        } else if symbolp(typ) {
            let s = string_downcase(typ.to_string());
            if (!((xa_sb_has_p(s, tpset)).is_none())) {
                xa_vecn_roles_loop(rem, tpset, lens, xa_avl_put(s, true, vals))
            } else {
                xa_vecn_roles_loop(rem, tpset, lens, vals)
            }
        } else if (pairp(typ) && al_truthy(&(xa_asm_proper_list_p(typ)))) {
            xa_vecn_roles_loop(xa_vecn_roles_push(typ, rem), tpset, lens, vals)
        } else {
            xa_vecn_roles_loop(rem, tpset, lens, vals)
        }
    }
}

/// Names the first parameter that plays both roles in one signature, or `nil` when none does.
pub fn xa_vecn_roles_clash(names: Val, vals: Val) -> Val {
    if names.is_none() {
        None
    } else if (!((xa_sb_has_p(head(names), vals)).is_none())) {
        head(names)
    } else {
        xa_vecn_roles_clash(tail(names), vals)
    }
}

/// Collects the declared type annotations of a `def` parameter list, skipping untyped parameters.
pub fn xa_vecn_sig_param_types(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if (pairp(head(ps)) &&
        al_truthy(&(xa_asm_proper_list_p(head(ps)))) &&
        (xa_list_len(head(ps)) >= 2)) {
        xa_vecn_sig_param_types(tail(ps), cons(cons(nth(1, head(ps)), None), acc))
    } else {
        xa_vecn_sig_param_types(tail(ps), acc)
    }
}

/// Collects the `-> RetType` annotations written in a `def` body so the return type joins the role scan.
pub fn xa_vecn_sig_ret_types(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (symbolp(head(xs)) && (head(xs).to_string() == "->") && pairp(tail(xs))) {
        xa_vecn_sig_ret_types(tail(tail(xs)), cons(cons(nth(1, xs), None), acc))
    } else {
        xa_vecn_sig_ret_types(tail(xs), acc)
    }
}

/// Rejects a generic signature that uses one declared parameter as BOTH a value type variable and a vector
/// length variable: no instantiation could satisfy both roles, so the header is a mistake rather than a
/// polymorphic signature. `hi` is the `xa-parse-fn-hdr` record and `args` the whole `def` tail.
pub fn xa_vecn_chk_sig_roles(hi: Val, args: Val) -> Val {
    let tps = nth(2, hi);
    if tps.is_none() {
        true
    } else {
        let tpset = xa_str_list_to_avl(tps, None);
        let stk = xa_vecn_sig_ret_types(tail(tail(args)), xa_vecn_sig_param_types(nth(1, args), None));
        let rr = xa_vecn_roles_loop(stk, tpset, None, None);
        let bad = xa_vecn_roles_clash(xa_avl_keys_stk(vec![head(rr)], None), tail(rr));
        let _rw = xa_rec_chk_row_roles(xa_avl_keys_stk(vec![head(rr)], None), head(rr), tail(rr), nth(0, hi));
        if bad.is_none() {
            true
        } else {
            panic!("{}", concat("Type error in ", concat(nth(0, hi), concat(": parameter ", concat(bad, " is used both as a vector length and as a value type; use two separate parameters")))));
        }
    }
}

/// Recognizes the generic-unifier term of a length-indexed vector, `("vn" kind elem N)`.
pub fn xa_gtyp_vn_p(tp: Val) -> Val {
    (pairp(tp) && (head(tp) == "vn"))
}

/// Constructs the generic-unifier term of a length-indexed vector type.
pub fn xa_gtyp_mk_vn(kind: Val, elem: Val, n: Val) -> Val {
    vec!["vn", kind, elem, n]
}

/// Constructs a length-indexed vector term keeping the `'inf` marker of an INFERRED length (a `*-make`
/// call), which constant-index bounds rejection must not treat as a programmer-declared length.
pub fn xa_gtyp_mk_vn_k(kind: Val, elem: Val, n: Val, inf: Val) -> Val {
    if inf.is_none() {
        vec!["vn", kind, elem, n]
    } else {
        vec!["vn", kind, elem, n, inf]
    }
}

/// Tests whether a length-indexed vector term's length was inferred from a constructor rather than declared.
pub fn xa_gtyp_vn_inferred_p(tp: Val) -> Val {
    (!((xa_nth_safe(4, tp)).is_none()))
}

/// Recognizes the FLEXIBLE length term a call site instantiates a generic length parameter to; it is an
/// ordinary unification variable, so one substitution carries both value-type and length bindings.
pub fn xa_vecn_len_var_p(l: Val) -> Val {
    (pairp(l) && (head(l) == "uv"))
}

/// Recognizes the RIGID length term a generic body checks its own length slots against (a skolemized `N`).
pub fn xa_vecn_len_rigid_p(l: Val) -> Val {
    (pairp(l) && (head(l) == "tp"))
}

/// Follows flexible variables inside any length slot (atomic or compound `"lin"`), collapsing
/// resolved sums to their canonical form or `nil` on budget overflow.
pub fn xa_vecn_deref_len(l: Val, subst: Val) -> Val {
    xa_vlu_deref_len(l, subst)
}

/// Human-readable spelling of a length slot for a diagnostic: counts print as themselves,
/// parameters by name, and compound linear lengths in user-facing grammar form.
pub fn xa_vecn_fmt_len(l: Val, subst: Val) -> Val {
    xa_vlu_fmt_len(l, subst)
}

/// Resolves a length slot for a reported or stored type: bound variables collapse to their count,
/// rigid parameter, or canonical linear slot; budget overflow or unknown `any` returns `nil` to widen.
pub fn xa_vecn_resolve_len(l: Val, subst: Val) -> Val {
    xa_vecn_deref_len(l, subst)
}

/// Binds a flexible length variable to `val` in the substitution, the one write length unification makes.
pub fn xa_vecn_bind_len(l: Val, val: Val, subst: Val) -> Val {
    xa_avl_put(xa_gtyp_uv_key(nth(1, l)), val, subst)
}

/// Unifies two length slots: equal canonical slots pass, any compound `"lin"` slot records an equation
/// in the active call length transaction instead of solving greedily, and atomic flexible variables
/// bind as in Wave-T12. Returns `(ok . subst)`.
pub fn xa_vecn_unify_len(l1: Val, l2: Val, subst: Val) -> Val {
    let d1 = xa_vecn_deref_len(l1, subst);
    let d2 = xa_vecn_deref_len(l2, subst);
    if (d1.is_none() || d2.is_none()) {
        cons(None, subst)
    } else if (d1 == d2) {
        cons(true, subst)
    } else if (al_truthy(&(xa_vlin_p(l1))) ||
        al_truthy(&(xa_vlin_p(l2))) ||
        al_truthy(&(xa_vlin_p(d1))) ||
        al_truthy(&(xa_vlin_p(d2))) ||
        (al_truthy(&(subst)) &&
            (!((subst.get(" ?vlrec")).is_none())) &&
            (al_truthy(&(xa_vecn_len_var_p(d1))) || al_truthy(&(xa_vecn_len_var_p(d2)))))) {
        if (al_truthy(&(subst)) && (!((subst.get(" ?vltx")).is_none()))) {
            cons(true, xa_vlu_tx_add(d1, d2, subst))
        } else {
            cons(None, subst)
        }
    } else if al_truthy(&(xa_vecn_len_var_p(d1))) {
        cons(true, xa_vecn_bind_len(d1, d2, subst))
    } else if al_truthy(&(xa_vecn_len_var_p(d2))) {
        cons(true, xa_vecn_bind_len(d2, d1, subst))
    } else {
        cons(None, subst)
    }
}

/// Diagnostic for a rejected length pairing, naming the parameter or compound expression when one
/// side is symbolic/linear and the two concrete counts otherwise.
pub fn xa_vecn_len_mismatch_msg(l1: Val, l2: Val, subst: Val) -> Val {
    let d1 = xa_vecn_deref_len(l1, subst);
    let d2 = xa_vecn_deref_len(l2, subst);
    if (al_truthy(&(xa_vecn_len_rigid_p(d1))) ||
        al_truthy(&(xa_vecn_len_rigid_p(d2))) ||
        al_truthy(&(xa_vlin_p(d1))) ||
        al_truthy(&(xa_vlin_p(d2)))) {
        concat("length mismatch: ", concat(xa_vecn_fmt_len(d2, subst), concat(" vs ", xa_vecn_fmt_len(d1, subst))))
    } else {
        concat("vector length mismatch: expected ", concat(xa_vecn_fmt_len(d2, subst), concat(", got ", xa_vecn_fmt_len(d1, subst))))
    }
}

/// Extra clause appended to an argument type error when both sides are the same vector kind and only their
/// lengths disagree, naming the two lengths (declared parameters by name) so the cause reads as the length
/// rather than the element type. Empty for every other pairing.
pub fn xa_vecn_arg_len_note(da: Val, dk: Val, subst: Val) -> Val {
    if (al_truthy(&(xa_gtyp_vn_p(da))) &&
        al_truthy(&(xa_gtyp_vn_p(dk))) &&
        (nth(1, da) == nth(1, dk)) &&
        (head(xa_vecn_unify_len(nth(3, da), nth(3, dk), subst))).is_none()) {
        concat("; ", xa_vecn_len_mismatch_msg(nth(3, da), nth(3, dk), subst))
    } else {
        ""
    }
}

/// Unifies a length-indexed vector term against its partner, enforcing the one-way widening of the feature:
/// `(vec T N)` flows into `(vec T)` / `vec` / an N-element tuple (and a packed `(f64-vec N)` into `f64-vec`),
/// an exactly N-element vector literal flows into `(vec T N)`, and every other pairing (reverse widening or a
/// mismatched length) is rejected so a length index is never invented or silently dropped. Wave-T12 routes
/// the length slots through `xa-vecn-unify-len`, so a symbolic `N` unifies instead of comparing literally.
pub fn xa_gtyp_unify_vn(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (al_truthy(&(xa_gtyp_vn_p(t1))) && al_truthy(&(xa_gtyp_vn_p(t2)))) {
        if (nth(1, t1) == nth(1, t2)).is_none() {
            cons(None, subst)
        } else {
            let lr = xa_vecn_unify_len(nth(3, t1), nth(3, t2), subst);
            if head(lr).is_none() {
                cons(None, subst)
            } else if al_truthy(&(xa_gtyp_cov_arg_ok_p(nth(2, t1), nth(2, t2), tail(lr)))) {
                xa_gtyp_unify_loop_n(cons(cons(nth(2, t1), nth(2, t2)), rem), tail(lr), n)
            } else {
                cons(None, tail(lr))
            }
        }
    } else if al_truthy(&(xa_gtyp_vn_p(t1))) {
        if (t2 == nth(1, t1)) {
            if (xa_gtyp_eff_claim_neg_p(nth(2, t1), subst)).is_none() {
                xa_gtyp_unify_loop_n(rem, subst, n)
            } else {
                cons(None, subst)
            }
        } else if ((nth(1, t1) == "vec") &&
            pairp(t2) &&
            (head(t2) == "g") &&
            (nth(1, t2) == "vec") &&
            (xa_list_len(nth(2, t2)) == 1)) {
            if al_truthy(&(xa_gtyp_cov_arg_ok_p(nth(2, t1), head(nth(2, t2)), subst))) {
                xa_gtyp_unify_loop_n(cons(cons(nth(2, t1), head(nth(2, t2))), rem), subst, n)
            } else {
                cons(None, subst)
            }
        } else if ((nth(1, t1) == "vec") &&
            pairp(t2) &&
            (head(t2) == "g") &&
            (nth(1, t2) == "tuple") &&
            (xa_list_len(nth(2, t2)) == xa_vecn_deref_len(nth(3, t1), subst))) {
            xa_gtyp_unify_loop_n(xa_trdyn_push_ms(nth(2, t1), nth(2, t2), rem), subst, n)
        } else {
            cons(None, subst)
        }
    } else if (nth(1, t2) == "vec").is_none() {
        cons(None, subst)
    } else if (pairp(t1) && (head(t1) == "h") && (nth(1, t1) == "vec") && pairp(xa_nth_safe(2, t1))) {
        let lr = xa_vecn_unify_len(xa_list_len(xa_nth_safe(2, t1)), nth(3, t2), subst);
        if al_truthy(&(head(lr))) {
            xa_gtyp_unify_loop_n(
                xa_air_opt_kd_add_ref_aliases(xa_nth_safe(2, t1), nth(2, t2), rem),
                tail(lr),
                n
            )
        } else {
            cons(None, subst)
        }
    } else if (pairp(t1) && (head(t1) == "g") && (nth(1, t1) == "tuple")) {
        let lr = xa_vecn_unify_len(xa_list_len(nth(2, t1)), nth(3, t2), subst);
        if al_truthy(&(head(lr))) {
            xa_gtyp_unify_loop_n(xa_air_opt_kd_add_ref_aliases(nth(2, t1), nth(2, t2), rem), tail(lr), n)
        } else {
            cons(None, subst)
        }
    } else if (pairp(t1) &&
        (head(t1) == "g") &&
        (nth(1, t1) == "vec") &&
        (xa_list_len(nth(2, t1)) == 1) &&
        (!xa_gtyp_vec_lit_len(t1).is_none())) {
        let lr = xa_vecn_unify_len(xa_gtyp_vec_lit_len(t1), nth(3, t2), subst);
        if head(lr).is_none() {
            cons(None, subst)
        } else if al_truthy(&(xa_gtyp_cov_arg_ok_p(head(nth(2, t1)), nth(2, t2), tail(lr)))) {
            xa_gtyp_unify_loop_n(cons(cons(head(nth(2, t1)), nth(2, t2)), rem), tail(lr), n)
        } else {
            cons(None, tail(lr))
        }
    } else {
        cons(None, subst)
    }
}

/// Statically known element count of an inferred `(vec ...)` literal term (`'empty` marks the zero-element
/// literal), or `nil` when the term carries no literal element list.
pub fn xa_gtyp_vec_lit_len(t0: Val) -> Val {
    let lits = xa_nth_safe(3, t0);
    if pairp(lits) {
        xa_list_len(lits)
    } else if al_eq(lits, sym("empty")) {
        0
    } else {
        None
    }
}

/// Constant index of an indexing call on a DECLARED length-indexed vector; a length merely inferred from a
/// `*-make` call yields `nil` so such a call keeps the runtime trap its `xa-try` callers expect.
pub fn xa_gtyp_vecn_decl_idx(t0: Val, args_orig: Val) -> Val {
    if al_truthy(&(xa_gtyp_vn_inferred_p(t0))) {
        None
    } else {
        nth(1, args_orig)
    }
}

/// Rejects a compile-time constant index that provably traps on a length-indexed vector, accepting the
/// negative-from-the-end form `-N .. -1` exactly as the runtime does. A Wave-T12 symbolic length proves
/// nothing statically, so an indexing call on one is left to the runtime bounds check.
pub fn xa_gtyp_chk_vecn_idx(hn: Val, idx: Val, n: Val, state: Val) -> Val {
    if (numberp(n) &&
        f64p(n).is_none() &&
        numberp(idx) &&
        f64p(idx).is_none() &&
        ((idx < (0 - n)) || (idx >= n))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": index ", concat(idx.to_string(), concat(" out of bounds for ", concat(hn, concat(" on a length-", n.to_string(), " vector"))))))));
    } else {
        true
    }
}

/// Names the length-indexed vector kind a packed builtin operates on (`"f64-vec-ref"` -> `"f64-vec"`), or
/// `nil` when `hn` is not one of the packed `*-ref` / `*-set` / `*-make` operations at that arity.
pub fn xa_gtyp_packed_bi_kind(hn: Val, argc: Val) -> Val {
    let n = hn.len();
    if ((argc == 2) &&
        (n > 4) &&
        ((&hn[(n - 4)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-ref")) {
        xa_gtyp_packed_kind_or_nil((&hn[0..(n - 4)] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if ((argc == 3) &&
        (n > 4) &&
        ((&hn[(n - 4)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-set")) {
        xa_gtyp_packed_kind_or_nil((&hn[0..(n - 4)] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if ((argc == 2) &&
        (n > 5) &&
        ((&hn[(n - 5)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-make")) {
        xa_gtyp_packed_kind_or_nil((&hn[0..(n - 5)] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        None
    }
}

/// Returns `k` when it names a packed flat vector kind, else `nil`.
pub fn xa_gtyp_packed_kind_or_nil(k: Val) -> Val {
    if al_truthy(&(xa_vecn_packed_kind_p(k))) {
        k
    } else {
        None
    }
}

/// Names the packed vector kind CONSTRUCTED by a 1-argument `*-from-list` builtin, which is the only way
/// `f64-vec` values are built, so `(f64-vec N)` stays an inhabitable type rather than a dead annotation.
pub fn xa_gtyp_packed_fromlist_kind(hn: Val, argc: Val) -> Val {
    let n = hn.len();
    if ((argc == 1) &&
        (n > 10) &&
        ((&hn[(n - 10)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-from-list")) {
        xa_gtyp_packed_kind_or_nil((&hn[0..(n - 10)] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        None
    }
}

/// Names the packed vector kind of a LENGTH-PRESERVING elementwise builtin (`f64-vec-add`, `f64-vec-mul`,
/// `f64-vec-scale`, `f32-vec-add`, `f32-vec-scale`, `i32-vec-add`), whose result has exactly the length of
/// its first argument; `*-set` keeps its length through `xa-gtyp-eval-packed-vecn`'s 3-argument path.
pub fn xa_gtyp_packed_keeplen_kind(hn: Val, argc: Val) -> Val {
    if (!(argc == 2)) {
        None
    } else if al_truthy(&(xa_str_in(hn, "f64-vec-add", "f64-vec-mul", "f64-vec-scale"))) {
        "f64-vec"
    } else if al_truthy(&(xa_str_in(hn, "f32-vec-add", "f32-vec-scale"))) {
        "f32-vec"
    } else if (hn == "i32-vec-add") {
        "i32-vec"
    } else {
        None
    }
}

/// Reports whether `hn` at arity `argc` is a packed vector operation whose length-indexed behavior
/// `xa-gtyp-eval-packed-vecn` refines (`*-ref` / `*-set` / `*-make`, `*-from-list`, length-preserving ops).
pub fn xa_gtyp_packed_bi_p(hn: Val, argc: Val) -> Val {
    (
        (!((xa_gtyp_packed_bi_kind(hn, argc)).is_none())) ||
        (
            (!((xa_gtyp_packed_fromlist_kind(hn, argc)).is_none())) ||
            (!((xa_gtyp_packed_keeplen_kind(hn, argc)).is_none()))
        )
    )
}

/// Refines a packed vector builtin on a length-indexed receiver: `*-make` and `*-from-list` with a literal
/// length infer `(f64-vec N)`, an elementwise op keeps its first argument's length, `*-ref` / `*-set` reject
/// a provably out-of-range constant index, and `*-set` keeps the length in its result. Returns `nil` when no
/// length index is involved so the generic path applies.
pub fn xa_gtyp_eval_packed_vecn(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let vk = xa_gtyp_packed_bi_kind(hn, argc);
    if vk.is_none() {
        xa_gtyp_eval_packed_vecn_ext(hn, argc, args_orig, arg_vals, env, state, dyn_)
    } else if (argc == 2) {
        if ((&hn[(hn.len() - 5)..hn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-make") {
            let dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn_);
            let nlen = xa_vlu_len_expr(head(args_orig), env, state, head(dyn1));
            if ((!nlen.is_none()) && al_truthy(&(xa_vlin_nonneg_p(nlen, xa_vlu_facts(head(dyn1)))))) {
                cons(xa_gtyp_mk_vn_k(vk, xa_vecn_packed_elem(vk), nlen, sym("inf")), dyn1)
            } else {
                cons(vk, dyn1)
            }
        } else {
            let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
            if xa_gtyp_vn_p(t0).is_none() {
                None
            } else {
                let dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn_);
                let _b = xa_gtyp_chk_vecn_idx(hn, xa_gtyp_vecn_decl_idx(t0, args_orig), nth(3, t0), state);
                cons(xa_vecn_packed_elem(vk), dyn1)
            }
        }
    } else {
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if xa_gtyp_vn_p(t0).is_none() {
            None
        } else {
            let dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn_);
            let _b = xa_gtyp_chk_vecn_idx(hn, xa_gtyp_vecn_decl_idx(t0, args_orig), nth(3, t0), state);
            cons(t0, dyn1)
        }
    }
}

/// Types `(vec-make n init)` like a vector literal of its fill: `(vec T)` for a fill of type `T`, or `(vec T L)`
/// (length marked inferred, like the packed `*-make` builtins) when `n` is a length expression whose
/// non-negativity is entailed. A `nil` fill or a zero length leaves the element type unknown.
pub fn xa_gtyp_eval_vec_make(args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let dyn1 = xa_gtyp_chk_bi_args("vec-make", 2, arg_vals, 0, state, dyn_);
    let er = xa_gtyp_eval_vec_elems(tail(arg_vals), dyn1, state[10]);
    let vt = head(er);
    let et0 = (if (pairp(vt) && (head(vt) == "g")) { head(nth(2, vt)) } else { None });
    let nlen = xa_vlu_len_expr(head(args_orig), env, state, head(tail(er)));
    let et = (if ((et0 == "nil") || (nlen == 0)) { None } else { et0 });
    if ((!nlen.is_none()) && al_truthy(&(xa_vlin_nonneg_p(nlen, xa_vlu_facts(head(tail(er))))))) {
        cons(xa_gtyp_mk_vn_k("vec", et, nlen, sym("inf")), tail(er))
    } else {
        cons(vec!["g", "vec", vec![et]], tail(er))
    }
}

/// Length-index refinement of the packed builtins outside the `*-ref` / `*-set` / `*-make` trio: a
/// `*-from-list` of a literal list of length `N` infers `(kind N)`, and an elementwise op inherits the
/// length index of its first argument. Lengths inferred here stay marked `'inf`, so they type-check as
/// `(f64-vec N)` without ever turning a runtime bounds trap into a compile-time rejection.
pub fn xa_gtyp_eval_packed_vecn_ext(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let fk = xa_gtyp_packed_fromlist_kind(hn, argc);
    if (!fk.is_none()) {
        let nlit = xa_gtyp_lit_list_len(head(args_orig), env, state);
        let dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn_);
        if ((!nlit.is_none()) && al_truthy(&(xa_vecn_len_ok_p(nlit)))) {
            cons(xa_gtyp_mk_vn_k(fk, xa_vecn_packed_elem(fk), nlit, sym("inf")), dyn1)
        } else {
            cons(fk, dyn1)
        }
    } else {
        let kk = xa_gtyp_packed_keeplen_kind(hn, argc);
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if (kk.is_none() || xa_gtyp_vn_p(t0).is_none() || (nth(1, t0) == kk).is_none()) {
            None
        } else {
            let dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn_);
            cons(xa_gtyp_mk_vn_k(kk, xa_vecn_packed_elem(kk), nth(3, t0), sym("inf")), dyn1)
        }
    }
}

/// Refreshes a length slot at a call site exactly as the element type is refreshed: a rigid parameter maps
/// through the skolem map, a variable through the call's variable map (allocating a fresh variable when new),
/// and a compound `"lin"` refreshes every term inside it. Returns `(len uvmap gid)`.
pub fn xa_vecn_fresh_len(l: Val, tmap: Val, uvmap: Val, gid: Val) -> Val {
    if al_truthy(&(xa_vlin_p(l))) {
        xa_vlu_fresh_len(l, tmap, uvmap, gid)
    } else if (al_truthy(&(xa_vecn_len_rigid_p(l))) && (!tmap.is_none())) {
        let th = xa_gtyp_lr_get(nth(1, l), tmap);
        vec![(if th.is_none() { l } else { tail(th) }), uvmap, gid]
    } else if al_truthy(&(xa_vecn_len_var_p(l))) {
        let uk = (nth(1, l)).to_string();
        let uh = xa_avl_get(uk, uvmap);
        if (!uh.is_none()) {
            vec![tail(uh), uvmap, gid]
        } else {
            let nv = vec!["uv", gid];
            vec![nv, xa_avl_put(uk, nv, uvmap), (gid + 1)]
        }
    } else {
        vec![l, uvmap, gid]
    }
}

/// Length term of a RAW surface type for the generic checker: a literal stays its count and a declared
/// parameter becomes the term its enclosing signature bound it to, rigid while checking a generic body and
/// a fresh variable at each call site, so one substitution carries value-type and length bindings alike.
pub fn xa_vecn_raw_len(pr: Val, rawt: Val, tmap: Val, st0: Val) -> Val {
    let nm = xa_vecn_len_sym_name(nth(2, pr));
    if pairp(nth(2, pr)) {
        xa_vlin_raw_len(nth(2, pr), rawt, tmap, st0)
    } else if nm.is_none() {
        xa_vecn_check_len(pr, rawt)
    } else {
        xa_vlin_raw_name(nm, rawt, tmap, st0)
    }
}

/// Runtime guard for a length-indexed vector value: its kind predicate, plus an exact-length check only
/// when the length is a literal count. A symbolic length has no count until the call, so it is covered by
/// the shared-length entry guard of Section 6 instead.
pub fn xa_vecn_guard_and_len(kindg: Val, lenexpr: Val, n: Val) -> Val {
    if n.is_none() {
        kindg
    } else {
        vec![sym("and"), kindg, vec![sym("__xa_b_fx="), lenexpr, n]]
    }
}

/// Symbolic length name of a normalized parameter type, or `nil` when the parameter is not a vector whose
/// length is a generic parameter. This is the key the shared-length entry guard groups on. A nullable
/// `(? (f64-vec N))` normalizes to an `"opt:"`-prefixed descriptor and shares the same length, so the
/// prefix is looked through rather than hiding the parameter from the guard.
pub fn xa_vecn_ptype_sym(pt: Val) -> Val {
    if stringp(pt).is_none() {
        None
    } else if ((pt.len() > 4) &&
        ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
        xa_vecn_desc_sym_name((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        xa_vecn_desc_sym_name(pt)
    }
}

/// Source-level entry guard asserting that two values sharing one symbolic length are equally long. It is
/// emitted with the other parameter guards, so it holds across `-O1`, `-O2`, GC64K, `--no-typecheck` and
/// every backend.
pub fn xa_vecn_len_eq_guard(psym: Val, anchor: Val) -> Val {
    vec![sym("__xa_b_fx="), vec![sym("__xa_b_len"), psym], vec![sym("__xa_b_len"), anchor]]
}

/// True when a normalized parameter or return type is the nullable `(? ...)` form, whose value may be `nil`
/// at run time and therefore has no length to compare.
pub fn xa_vecn_ptype_opt_p(pt: Val) -> Val {
    (
        stringp(pt) &&
        (
            (pt.len() > 4) &&
            ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")
        )
    )
}

/// True when `popt` or any peer of the group is nullable, the case that needs the pairwise form.
pub fn xa_vecn_peers_any_opt_p(popt: Val, peers: Val) -> Val {
    if (!popt.is_none()) {
        true
    } else if peers.is_none() {
        None
    } else if (!tail(head(peers)).is_none()) {
        true
    } else {
        xa_vecn_peers_any_opt_p(None, tail(peers))
    }
}

/// One pairwise length check between two values sharing a symbolic length, skipped at run time for
/// whichever side is a nullable `(? ...)` holding `nil`, so `(f v nil)` passes while two present vectors of
/// different lengths still trap.
pub fn xa_vecn_len_pair_guard(psym: Val, popt: Val, qsym: Val, qopt: Val) -> Val {
    let eqg = xa_vecn_len_eq_guard(psym, qsym);
    if (popt.is_none() && qopt.is_none()) {
        eqg
    } else if qopt.is_none() {
        vec![sym("or"), vec![sym("__xa_b_null"), psym], eqg]
    } else if popt.is_none() {
        vec![sym("or"), vec![sym("__xa_b_null"), qsym], eqg]
    } else {
        vec![sym("or"), vec![sym("__xa_b_null"), psym], vec![sym("__xa_b_null"), qsym], eqg]
    }
}

/// Folds a guard list into one expression, keeping a single-element list as the bare guard.
pub fn xa_vecn_conj_list(gs: Val) -> Val {
    if gs.is_none() {
        None
    } else if tail(gs).is_none() {
        head(gs)
    } else {
        cons(sym("and"), gs)
    }
}

/// Conjunction of the pairwise checks of `psym` against every peer, which is exactly "all present values of
/// the group have the same length" once every parameter of the group carries its own conjunction.
pub fn xa_vecn_len_conj(psym: Val, popt: Val, peers: Val, acc: Val) -> Val {
    if peers.is_none() {
        xa_vecn_conj_list(reverse(acc))
    } else {
        xa_vecn_len_conj(psym, popt, tail(peers), cons(xa_vecn_len_pair_guard(psym, popt, head(head(peers)), tail(head(peers))), acc))
    }
}

/// Length guard of one value against the parameters sharing its symbolic length: the plain equality against
/// the leftmost peer when no nullable parameter takes part (the shape every non-nullable signature already
/// emitted), and the nil-tolerant pairwise conjunction otherwise.
pub fn xa_vecn_len_guard_of(psym: Val, pt: Val, peers: Val) -> Val {
    xa_vecn_len_guard_opt(psym, xa_vecn_ptype_opt_p(pt), peers)
}

/// `xa-vecn-len-guard-of` for a value (a parameter symbol or a pure record field read) whose nullability `popt`
/// the caller already knows.
pub fn xa_vecn_len_guard_opt(psym: Val, popt: Val, peers: Val) -> Val {
    if peers.is_none() {
        None
    } else if al_truthy(&(xa_vecn_peers_any_opt_p(popt, peers))) {
        xa_vecn_len_conj(psym, popt, peers, None)
    } else {
        xa_vecn_len_eq_guard(psym, head(head(peers)))
    }
}

/// Symbolic-length occurrences `(expr name nullable)` of one parameter or result: the value itself when its type
/// has a symbolic length, then every record field (Wave-T15) with one, read through `__xa_b_map-get`.
pub fn xa_vecn_occs_of(psym: Val, pt: Val) -> Val {
    let nm = xa_vecn_ptype_sym(pt);
    let rs = xa_rec_len_occs(psym, pt);
    let lin = xa_vlin_ptype_lin(pt);
    if al_truthy(&(lin)) {
        cons(vec![psym, lin, xa_vecn_ptype_opt_p(pt)], rs)
    } else if al_truthy(&(nm)) {
        cons(vec![psym, nm, xa_vecn_ptype_opt_p(pt)], rs)
    } else if al_truthy(&(xa_vlin_ptype_union_p(pt))) {
        xa_vlin_union_occs(xa_vlin_ptype_slots(pt), psym, rs)
    } else {
        rs
    }
}

/// Every occurrence of the parameters of a reversed prefix, in source order.
pub fn xa_vecn_prefix_occs(rparams: Val, rptypes: Val, acc: Val) -> Val {
    if (rparams.is_none() || rptypes.is_none()) {
        acc
    } else {
        xa_vecn_prefix_occs(tail(rparams), tail(rptypes), xa_append_fast(xa_vecn_occs_of(head(rparams), head(rptypes)), acc))
    }
}

/// Peer cells `(expr . nullable)` of the earlier occurrences sharing name `nm`, in source order, without `self`.
pub fn xa_vecn_occ_peers(occs: Val, nm: Val, self_: Val, acc: Val) -> Val {
    if occs.is_none() {
        reverse(acc)
    } else if ((nth(1, head(occs)) == nm) && (!(nth(0, head(occs)) == self_))) {
        xa_vecn_occ_peers(tail(occs), nm, self_, cons(cons(nth(0, head(occs)), nth(2, head(occs))), acc))
    } else {
        xa_vecn_occ_peers(tail(occs), nm, self_, acc)
    }
}

/// Conjoined length guards of the occurrences `own` against all earlier occurrences (`prior`, then the earlier
/// ones of `own` itself).
pub fn xa_vecn_occs_guards(own: Val, prior: Val, acc: Val) -> Val {
    if own.is_none() {
        xa_vecn_conj_list(reverse(acc))
    } else {
        let o = head(own);
        let g = if al_truthy(&(xa_vlin_p(nth(1, o)))) {
            None
        } else {
            xa_vecn_len_guard_opt(nth(0, o), nth(2, o), xa_vecn_occ_peers(prior, nth(1, o), nth(0, o), None))
        };
        xa_vecn_occs_guards(tail(own), xa_append_fast(prior, vec![o]), (if g.is_none() { acc } else { cons(g, acc) }))
    }
}

/// Entry length-equality guard for one parameter of a `def`, given the reversed prefix of the parameters
/// walked before it, or `nil` when no length of it is symbolic and shared. Record parameters contribute their
/// fields' lengths (Wave-T15), nil-tolerant below an optional key.
pub fn xa_vecn_param_len_guard(psym: Val, pt: Val, rparams: Val, rptypes: Val) -> Val {
    let own = xa_vecn_occs_of(psym, pt);
    if own.is_none() {
        None
    } else {
        xa_vecn_occs_guards(own, xa_vecn_prefix_occs(rparams, rptypes, None), None)
    }
}

/// Conjoins a parameter's own type guard with its shared-length equality guard, keeping a single `and` so
/// the emitted entry block stays one check chain whichever of the two is present.
pub fn xa_vecn_join_guard(g: Val, ge: Val) -> Val {
    if ge.is_none() {
        g
    } else if g.is_none() {
        ge
    } else {
        vec![sym("and"), g, ge]
    }
}

/// Parameter types for a closed-world rewrap, with each dropped struct parameter's type replaced by untyped
/// `0`. A type carrying a shared symbolic length is never zeroed, whatever the closed-world proof says: the
/// proof covers a value's KIND and never its length (`(S tup nil)` and `(O . "f64-vec")` carry no count at
/// all), so zeroing it would silently erase that parameter's entry length guard and the anchor every later
/// parameter of the same length group compares itself against.
pub fn xa_vecn_cw_drop_types(pts: Val, drops: Val, acc: Val) -> Val {
    if pts.is_none() {
        reverse(acc)
    } else {
        xa_vecn_cw_drop_types(tail(pts), (if pairp(drops) { tail(drops) } else { None }), cons(
            if (pairp(drops) && al_truthy(&(head(drops))) && (xa_vecn_occs_of(sym("x"), head(pts))).is_none()) {
                0
            } else {
                head(pts)
            },
            acc
        ))
    }
}

/// Runtime guard asserting that a symbolic-length return is exactly as long as the parameters anchoring the
/// same length name. The declared length of a return such as `-> (f64-vec n)` is a promise every caller
/// reads as `n`, and without this check a body may return a vector of any length, which later indexes and
/// `-O2` bounds-check elimination then trust. Nil for a literal, unshared or unparameterized length.
pub fn xa_vecn_ret_len_guard(rsym: Val, rtype: Val, params: Val, ptypes: Val) -> Val {
    let own = xa_vecn_occs_of(rsym, rtype);
    if own.is_none() {
        None
    } else {
        let rp = xa_air_l_cmod_rev_param_types(params, ptypes, None, None);
        xa_vecn_occs_guards(own, xa_vecn_prefix_occs(head(rp), tail(rp), None), None)
    }
}

/// Wraps a definition body in its symbolic-length return check, binding the result once so the body is
/// evaluated exactly as before and a failure traps with the same `Runtime type error` every other
/// synthesized guard raises.
pub fn xa_vecn_wrap_ret_len(body: Val, rtype: Val, params: Val, ptypes: Val) -> Val {
    let expected = xa_vlin_ret_expected(rtype, params, ptypes);
    let g = if al_truthy(&(expected)) {
        None
    } else {
        xa_vecn_ret_len_guard(sym("__air_ret"), rtype, params, ptypes)
    };
    if al_truthy(&(expected)) {
        xa_vlin_wrap_ret_expected(body, rtype, expected)
    } else if g.is_none() {
        body
    } else {
        vec![
            vec![
                sym("let"),
                vec![vec![sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                vec![sym("if"), g, sym("__air_ret"), vec![sym("__xa_b_error"), "Runtime type error\n"]]
            ]
        ]
    }
}

/// Both return guards of a compiler-module definition in one call site: the struct/ADT/union kind guard the
/// AIR lowering synthesizes (`symret`), then the symbolic-length check around it. Keeping them together lets
/// the lowering store one wrapped body for the closed-world pass to rebuild from, so no guard is lost when
/// closed-world elision rewraps a definition.
pub fn xa_vecn_wrap_ret_guards(body: Val, rtype: Val, symret: Val, params: Val, ptypes: Val, cmod: Val) -> Val {
    xa_vlin_wrap_ret_union(
        xa_vecn_wrap_ret_len((if symret.is_none() { body } else { xa_air_l_cmod_wrap_ret_guard(body, rtype, cmod) }), rtype, params, ptypes),
        rtype,
        params,
        ptypes,
        cmod
    )
}

