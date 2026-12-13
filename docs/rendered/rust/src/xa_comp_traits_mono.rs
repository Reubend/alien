// [Alien pure view (rust) | 229 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }

/// Returns the recorded gradual type of a local binding, or nil when it is unknown.
pub fn xa_tr_env_ty(nm: Val, env: Val) -> Val {
    let hit = xa_avl_get(nm, env);
    if hit.is_none() {
        None
    } else {
        tail(hit)
    }
}

/// Tests whether a name is bound by an enclosing parameter, `let` or `lambda` binder, which shadows
/// both trait methods and constrained generics in head position.
pub fn xa_tr_env_has_p(nm: Val, env: Val) -> Val {
    (!((xa_avl_get(nm, env)).is_none()))
}

/// Rejects a local binder taking a reserved `__xat_` name: locals shadow globals in head position, so such a
/// binder would capture the impl helper or specialization calls Pass B writes inside its scope.
pub fn xa_tr_chk_local(nm: Val) -> Val {
    if al_truthy(&(xa_tr_reserved_name_p(nm))) {
        panic!("{}", concat("Trait error: forbidden internal compiler name ", concat(nm, ": the __xat_ prefix is reserved for trait lowering")));
    } else {
        nm
    }
}

/// Binds every parameter of a definition or lambda to its declared type for call-site inference.
pub fn xa_tr_params_env(ps: Val, env: Val) -> Val {
    if pairp(ps).is_none() {
        env
    } else {
        let p = head(ps);
        let nm = (if symbolp(p) { xa_tr_chk_local(string_downcase(p.to_string())) } else { (if (pairp(p) && symbolp(head(p))) { xa_tr_chk_local(string_downcase(head(p).to_string())) } else { None }) });
        let ty = (if (pairp(p) && pairp(tail(p))) { nth(1, p) } else { None });
        xa_tr_params_env(tail(ps), (if nm.is_none() { env } else { xa_avl_put(nm, ty, env) }))
    }
}

/// Binds every symbol of a `match` pattern as an unknown local so pattern binders shadow trait methods.
pub fn xa_tr_pat_env(stk: Val, env: Val) -> Val {
    if stk.is_none() {
        env
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_tr_pat_env(rem, env)
        } else if symbolp(x) {
            xa_tr_pat_env(rem, xa_avl_put(xa_tr_chk_local(string_downcase(x.to_string())), None, env))
        } else if pairp(x) {
            xa_tr_pat_env(cons(head(x), cons(tail(x), rem)), env)
        } else {
            xa_tr_pat_env(rem, env)
        }
    }
}

/// Type arguments a scrutinee type supplies to its own declared type parameters: `(Box i64)` at owner `box`
/// yields `(i64)`, a bare `Box` or an unrelated type yields nil, leaving every parameter unbound.
pub fn xa_tr_ty_args(ty: Val, owner: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xa_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (string_downcase(head(ty).to_string()) == owner)) {
        tail(ty)
    } else {
        None
    }
}

/// Binds a user type's declared parameters to the scrutinee's type arguments, stopping at the shorter list.
pub fn xa_tr_bind_ty_args(tps: Val, tys: Val, acc: Val) -> Val {
    if (pairp(tps).is_none() || pairp(tys).is_none()) {
        acc
    } else {
        xa_tr_bind_ty_args(tail(tps), tail(tys), xa_avl_put(head(tps), head(tys), acc))
    }
}

/// Tests whether a call head reads a vector slot, the shape the ADT `match` expansion emits for a field.
pub fn xa_tr_vecref_head_p(hn: Val) -> Val {
    xa_str_in(hn, "vec-ref", "__xa_b_vec-ref")
}

/// Lowercase name of the variable a constant-index vector read targets, or nil for any other expression.
pub fn xa_tr_vecref_var(e: Val) -> Val {
    if (pairp(e) &&
        symbolp(head(e)) &&
        al_truthy(&(xa_proper_list_p(e))) &&
        al_truthy(&(xa_tr_vecref_head_p(string_downcase(head(e).to_string())))) &&
        pairp(tail(e)) &&
        symbolp(nth(1, e)) &&
        (!((nth(1, e)).is_none())) &&
        pairp(tail(tail(e))) &&
        numberp(nth(2, e)) &&
        (f64p(nth(2, e))).is_none()) {
        string_downcase((nth(1, e)).to_string())
    } else {
        None
    }
}

/// Scrutinee variable of the tag-extraction expression the ADT `match` expansion puts in `case` key position
/// (`(if (and (vecp v) ...) (vec-ref v 0) -1)`), or nil for an ordinary `case`.
pub fn xa_tr_case_tag_var(e: Val) -> Val {
    if (pairp(e) &&
        symbolp(head(e)) &&
        (string_downcase(head(e).to_string()) == "if") &&
        pairp(tail(e)) &&
        pairp(tail(tail(e)))) {
        let v = xa_tr_vecref_var(nth(2, e));
        if (al_truthy(&(v)) && (nth(2, nth(2, e)) == 0)) {
            v
        } else {
            None
        }
    } else {
        None
    }
}

/// Extends a `case` arm's environment with the single ADT tag it selects, under a key no source name can take.
pub fn xa_tr_case_arm_env(sv: Val, keys: Val, env: Val) -> Val {
    if (al_truthy(&(sv)) &&
        pairp(keys) &&
        al_truthy(&(xa_proper_list_p(keys))) &&
        numberp(head(keys)) &&
        f64p(head(keys)).is_none() &&
        tail(keys).is_none()) {
        xa_avl_put(concat(" ?tag:", sv), head(keys), env)
    } else {
        env
    }
}

/// Lowercase name of a metadata entry's variant, which arrives as a string or a symbol.
pub fn xa_tr_name_low(x: Val) -> Val {
    if x.is_none() {
        None
    } else if stringp(x) {
        string_downcase(x)
    } else if symbolp(x) {
        string_downcase(x.to_string())
    } else {
        None
    }
}

/// Declared field types of one variant of an expanded `__xa_data_meta`, by variant name.
pub fn xa_tr_rawvar_tys(vname: Val, rvs: Val) -> Val {
    if pairp(rvs).is_none() {
        None
    } else if (pairp(head(rvs)) && (xa_tr_name_low(head(head(rvs))) == vname)) {
        tail(head(rvs))
    } else {
        xa_tr_rawvar_tys(vname, tail(rvs))
    }
}

/// Normalizes a metadata type-parameter list into lowercase names.
pub fn xa_tr_meta_tps(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_tr_meta_tps(tail(xs), cons(xa_tr_name_low(head(xs)), acc))
    }
}

/// Records `(owner tparams field-types)` under each variant's runtime tag.
pub fn xa_tr_add_vtags(vm: Val, rvs: Val, owner: Val, tps: Val, ctx: Val) -> Val {
    if pairp(vm).is_none() {
        ctx
    } else {
        let ve = head(vm);
        let vname = (if pairp(ve) { xa_tr_name_low(nth(0, ve)) } else { None });
        let tag = if (pairp(ve) && pairp(tail(ve)) && numberp(nth(1, ve)) && (f64p(nth(1, ve))).is_none()) {
            nth(1, ve)
        } else {
            None
        };
        xa_tr_add_vtags(tail(vm), rvs, owner, tps, if (vname.is_none() || tag.is_none()) {
            ctx
        } else {
            xa_avl_put(concat("vtag:", tag.to_string()), vec![owner, tps, xa_tr_rawvar_tys(vname, rvs)], ctx)
        })
    }
}

/// Indexes one expanded `__xa_data_meta` by variant tag, the only handle Pass B has on a lowered ADT pattern,
/// and by owning type so a field read the arm's tag does not cover can still resolve when every variant
/// declares the same type there (always so for the single-variant ADTs a nested pattern leaves untagged).
pub fn xa_tr_collect_dmeta(f: Val, ctx: Val) -> Val {
    let owner = xa_tr_name_low(nth(1, f));
    let tps = xa_tr_meta_tps((if pairp(tail(tail(tail(tail(tail(f)))))) { nth(5, f) } else { None }), None);
    let rvs = (if pairp(tail(tail(tail(tail(tail(tail(f))))))) { nth(6, f) } else { None });
    if owner.is_none() {
        ctx
    } else {
        xa_tr_add_vtags(nth(3, f), rvs, owner, tps, xa_avl_put(concat("dv:", owner), vec![tps, xa_tr_rawvar_list(rvs, None)], ctx))
    }
}

/// Field-type lists of every variant of an expanded `__xa_data_meta`, in declaration order.
pub fn xa_tr_rawvar_list(rvs: Val, acc: Val) -> Val {
    if pairp(rvs).is_none() {
        reverse(acc)
    } else {
        xa_tr_rawvar_list(tail(rvs), cons((if pairp(head(rvs)) { tail(head(rvs)) } else { None }), acc))
    }
}

/// Collects every expanded ADT's variant tags before Pass B rewrites the program.
pub fn xa_tr_collect_dmetas(forms: Val, ctx: Val) -> Val {
    if forms.is_none() {
        ctx
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            pairp(tail(f)) &&
            stringp(nth(1, f)) &&
            (string_downcase(head(f).to_string()) == "__xa_data_meta") &&
            pairp(tail(tail(tail(f))))) {
            xa_tr_collect_dmetas(tail(forms), xa_tr_collect_dmeta(f, ctx))
        } else {
            xa_tr_collect_dmetas(tail(forms), ctx)
        }
    }
}

/// Lowercase head name of a type expression: `box` for both `Box` and `(Box i64)`.
pub fn xa_tr_ty_head(ty: Val) -> Val {
    if ty.is_none() {
        None
    } else if symbolp(ty) {
        string_downcase(ty.to_string())
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        string_downcase(head(ty).to_string())
    } else {
        None
    }
}

/// Field type every variant declares at index `i`, or nil when one lacks that field or they disagree.
pub fn xa_tr_common_field_ty(vs: Val, i: Val, cur: Val, first: Val) -> Val {
    if pairp(vs).is_none() {
        if al_truthy(&(first)) {
            None
        } else {
            cur
        }
    } else {
        let fty = xa_nth_safe(i, head(vs));
        if fty.is_none() {
            None
        } else if (first.is_none() && (xa_tr_ty_key(fty) == xa_tr_ty_key(cur)).is_none()) {
            None
        } else {
            xa_tr_common_field_ty(tail(vs), i, fty, None)
        }
    }
}

/// `(owner tparams field-type)` of the field at index `i` of the variant the arm's tag selected.
pub fn xa_tr_vtag_field(vt: Val, i: Val) -> Val {
    let fty = xa_nth_safe(i, nth(2, vt));
    if fty.is_none() {
        None
    } else {
        vec![nth(0, vt), nth(1, vt), fty]
    }
}

/// The same, resolved from the scrutinee's own ADT type when every variant agrees at index `i`.
pub fn xa_tr_dv_field(owner: Val, i: Val, ctx: Val) -> Val {
    let h = (if owner.is_none() { None } else { xa_avl_get(concat("dv:", owner), ctx) });
    if h.is_none() {
        None
    } else {
        let fty = xa_tr_common_field_ty(nth(1, tail(h)), i, None, true);
        if fty.is_none() {
            None
        } else {
            vec![owner, nth(0, tail(h)), fty]
        }
    }
}

/// Type of the ADT field a lowered `match` arm reads with `(vec-ref <scrutinee> <k>)`: the arm's tag names the
/// variant and the scrutinee's own type supplies its type arguments. nil whenever the shape, the variant or
/// the instantiation is unknown, which leaves the binding untyped exactly as before. A typed field-read marker
/// (`xa-mac-adt-fld-proj`) is seen through to the read it wraps.
pub fn xa_tr_adt_field_ty(e0: Val, env: Val, ctx: Val) -> Val {
    let e = if (pairp(e0) && (head(e0) == sym("__xa_uniq")) && al_truthy(&(xa_gtyp_mfld_spec(tail(e0))))) {
        nth(2, e0)
    } else {
        e0
    };
    let v = xa_tr_vecref_var(e);
    let i = (if v.is_none() { -1 } else { (nth(2, e) - 1) });
    if (i < 0) {
        None
    } else {
        let vty = xa_tr_env_ty(v, env);
        let th = xa_avl_get(concat(" ?tag:", v), env);
        let vt = (if th.is_none() { None } else { xa_avl_get(concat("vtag:", tail(th).to_string()), ctx) });
        let fr = if vt.is_none() {
            xa_tr_dv_field(xa_tr_ty_head(vty), i, ctx)
        } else {
            xa_tr_vtag_field(tail(vt), i)
        };
        if fr.is_none() {
            None
        } else {
            let tps = nth(1, fr);
            xa_tr_inst_ty(nth(2, fr), xa_tr_bind_ty_args(tps, xa_tr_ty_args(vty, nth(0, fr)), None), xa_str_list_to_avl(tps, None))
        }
    }
}

/// Keeps the type parameters of `tpset` that `tyenv` leaves unbound.
pub fn xa_tr_unbound_loop(ks: Val, tyenv: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if (xa_avl_get(head(ks), tyenv)).is_none() {
        xa_tr_unbound_loop(tail(ks), tyenv, xa_avl_put(head(ks), true, acc))
    } else {
        xa_tr_unbound_loop(tail(ks), tyenv, acc)
    }
}

/// Instantiates a declared type over its own type parameters `tpset` bound by `tyenv`, or nil when it mentions a
/// parameter that stays unbound. Openness is decided before substitution, so an argument type that is one of
/// the caller's own type variables (a constrained generic's template check, where `a` may meet an ADT's `a`) is
/// never mistaken for an unbound parameter of the callee.
pub fn xa_tr_inst_ty(raw: Val, tyenv: Val, tpset: Val) -> Val {
    if al_truthy(&(xa_tr_ty_open_p(raw, xa_tr_unbound_loop(xa_avl_keys_stk(vec![tpset], None), tyenv, None)))) {
        None
    } else {
        xa_tr_subst_env(raw, tyenv)
    }
}

/// Joins the result types of two branches: identical types survive, anything else widens to unknown.
pub fn xa_tr_join_ty(a: Val, b: Val) -> Val {
    if a.is_none() {
        None
    } else if b.is_none() {
        None
    } else if (xa_tr_ty_key(a) == xa_tr_ty_key(b)) {
        a
    } else {
        None
    }
}

/// Type of a quoted datum, so dispatch resolves on quoted literal arguments too. `'t` is the boolean `t` and types
/// as `bool`, exactly as the typechecker (`xa-gtyp-quote-eval`) and the evaluator see it, never as `sym`.
pub fn xa_tr_quote_ty(args: Val) -> Val {
    if pairp(args).is_none() {
        None
    } else {
        let q = head(args);
        if q.is_none() {
            None
        } else if al_eq(q, true) {
            sym("bool")
        } else if stringp(q) {
            sym("str")
        } else if f64p(q) {
            sym("f64")
        } else if numberp(q) {
            if al_truthy(&(xa_fixnum_fits(q))) {
                sym("i64")
            } else {
                None
            }
        } else if symbolp(q) {
            sym("sym")
        } else {
            None
        }
    }
}

/// Element type of a `(list T)`, `(vec T)`, `(vec T N)` or `(pvec T)` container, used to see through `car` and
/// every constant-index element read. A fixed-size `(vec T N)` carries the same element type as `(vec T)`.
pub fn xa_tr_elem_ty(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xa_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        al_truthy(&(xa_str_in(string_downcase(head(ty).to_string()), "list", "vec", "pvec"))) &&
        ((xa_list_len(ty) == 2) ||
            ((xa_list_len(ty) == 3) && (string_downcase(head(ty).to_string()) == "vec")))) {
        nth(1, ty)
    } else {
        None
    }
}

/// Component types of a positionally typed container: the two sides of a `(pair A B)` or the slots of a
/// `(tuple T0 T1 ...)`. nil for every other type expression, element containers included.
pub fn xa_tr_slot_tys(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xa_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        al_truthy(&(xa_str_in(string_downcase(head(ty).to_string()), "pair", "tuple"))) &&
        pairp(tail(ty))) {
        tail(ty)
    } else {
        None
    }
}

/// The two component types of a `(pair A B)`, nil for anything else: the shape `car` and `cdr` take apart.
pub fn xa_tr_pair_tys(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xa_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        (string_downcase(head(ty).to_string()) == "pair") &&
        (xa_list_len(ty) == 3)) {
        tail(ty)
    } else {
        None
    }
}

/// Literal index of a constant-index element read `(at v 0)`, or -1 when the second argument is not a
/// non-negative fixnum literal; only a literal index can name a slot of a `pair` or `tuple`.
pub fn xa_tr_lit_idx(args: Val) -> Val {
    let i = xa_nth_safe(1, args);
    if (numberp(i) && f64p(i).is_none() && (i >= 0)) {
        i
    } else {
        -1
    }
}

/// Call heads that read one element of a typed container: the slot readers `alien-verify` sees through, so a
/// receiver inferred here matches the one the verifier infers for the same call. `pvec-ref` is the persistent
/// vector's own reader, which `at` is statically rejected on.
pub fn xa_tr_elem_read_head_p(hn: Val) -> Val {
    xa_str_in(hn, "vec-ref", "at", "vec-get-or", "pvec-ref", "pvec-get", "pvec-get-or", "list-head-or")
}

/// Type one element read yields: the element type of a `(list T)` / `(vec T)` / `(vec T N)` / `(pvec T)`, or the
/// component a literal index selects inside a `(pair A B)` or `(tuple T0 ...)`. nil when the container type, or
/// the index into a positional one, is unknown, which leaves the call untyped exactly as before.
pub fn xa_tr_elem_read_ty(cty: Val, args: Val) -> Val {
    let e = xa_tr_elem_ty(cty);
    if (!e.is_none()) {
        e
    } else {
        let slots = xa_tr_slot_tys(cty);
        let i = xa_tr_lit_idx(args);
        if (slots.is_none() || (i < 0)) {
            None
        } else {
            xa_nth_safe(i, slots)
        }
    }
}

/// Type `car` reads: the element type of a container, or the left side of a `(pair A B)`.
pub fn xa_tr_car_ty(cty: Val) -> Val {
    let e = xa_tr_elem_ty(cty);
    if (!e.is_none()) {
        e
    } else {
        let p = xa_tr_pair_tys(cty);
        if p.is_none() {
            None
        } else {
            nth(0, p)
        }
    }
}

/// Type `cdr` reads: a `(list T)` spine keeps its own type and a `(pair A B)` yields `B`. A vector or tuple tail
/// has no type expression of its own, so it stays unknown.
pub fn xa_tr_cdr_ty(cty: Val) -> Val {
    if al_truthy(&(xa_tr_list_ty_p(cty))) {
        cty
    } else {
        let p = xa_tr_pair_tys(cty);
        if p.is_none() {
            None
        } else {
            nth(1, p)
        }
    }
}

/// Tests whether a type expression is a `(list T)` spine that `cdr` preserves.
pub fn xa_tr_list_ty_p(ty: Val) -> Val {
    (pairp(ty) && (symbolp(head(ty)) && (string_downcase(head(ty).to_string()) == "list")))
}

/// Tests whether every type of a list equals `want`, used by the numeric builtin rules.
pub fn xa_tr_all_ty_p(tys: Val, want: Val) -> Val {
    if tys.is_none() {
        true
    } else if (al_truthy(&(head(tys))) && (xa_tr_ty_key(head(tys)) == want)) {
        xa_tr_all_ty_p(tail(tys), want)
    } else {
        None
    }
}

/// The one type every element of an argument list shares, or nil when any is unknown or two disagree.
pub fn xa_tr_uniform_ty(tys: Val, first: Val) -> Val {
    if tys.is_none() {
        first
    } else if head(tys).is_none() {
        None
    } else if first.is_none() {
        xa_tr_uniform_ty(tail(tys), head(tys))
    } else if (xa_tr_ty_key(head(tys)) == xa_tr_ty_key(first)) {
        xa_tr_uniform_ty(tail(tys), first)
    } else {
        None
    }
}

/// Conservative result types of the builtins monomorphization must see through to resolve dispatch.
pub fn xa_tr_builtin_ty(hn: Val, tys: Val) -> Val {
    if al_truthy(&(xa_str_in(hn, "len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"))) {
        sym("i64")
    } else if al_truthy(&(xa_str_in(hn, "cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"))) {
        sym("str")
    } else if (hn == "sym") {
        sym("sym")
    } else if al_truthy(&(xa_str_in(
        hn,
        "null",
        "pairp",
        "vecp",
        "mapp",
        "numberp",
        "stringp",
        "symbolp",
        "f64p",
        "not",
        "equal",
        "eq",
        "<",
        ">",
        "<=",
        ">=",
        "=",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "fx=",
        "f64<",
        "f64>",
        "f64="
    ))) {
        sym("bool")
    } else if al_truthy(&(xa_str_in(hn, "f64+", "f64-", "f64*", "f64/", "float"))) {
        sym("f64")
    } else if (hn == "list") {
        let u = xa_tr_uniform_ty(tys, None);
        if u.is_none() {
            None
        } else {
            vec![sym("list"), u]
        }
    } else if (hn == "vec") {
        let u = xa_tr_uniform_ty(tys, None);
        if u.is_none() {
            None
        } else {
            vec![sym("vec"), u]
        }
    } else if al_truthy(&(xa_str_in(hn, "+", "-", "*"))) {
        if al_truthy(&(xa_tr_all_ty_p(tys, "i64"))) {
            sym("i64")
        } else if al_truthy(&(xa_tr_all_ty_p(tys, "f64"))) {
            sym("f64")
        } else {
            None
        }
    } else {
        None
    }
}

/// Resolves `ty` to a `(record ...)` / `(!record ...)` form, expanding top-level type aliases not shadowed by `tps`.
pub fn xa_tr_rec_ty(ty: Val, tps: Val, ctx: Val) -> Val {
    if ty.is_none() {
        None
    } else if al_truthy(&(xa_rec_type_p(ty))) {
        ty
    } else if (xa_avl_get(" ?ta", ctx)).is_none() {
        None
    } else {
        let tvs = (if tps.is_none() { None } else { xa_avl_keys_stk(vec![tps], None) });
        let et = xa_tr_exp_ty(ty, tvs, ctx);
        if al_truthy(&(xa_rec_type_p(et))) {
            et
        } else {
            None
        }
    }
}

/// Keyword name `":k"` pinned by a record lookup's literal key argument or its singleton type, else nil.
pub fn xa_tr_rec_key(arg: Val, kt: Val) -> Val {
    if (pairp(arg) &&
        symbolp(head(arg)) &&
        (string_downcase(head(arg).to_string()) == "quote") &&
        pairp(tail(arg))) {
        xa_rec_kw_name(nth(1, arg))
    } else if (pairp(kt) &&
        symbolp(head(kt)) &&
        (string_downcase(head(kt).to_string()) == "quote") &&
        pairp(tail(kt))) {
        xa_rec_kw_name(nth(1, kt))
    } else {
        None
    }
}

/// Value type `V` of a typed `(map K V)` / `(!map K V)` / `(&map K V)` (expanding type aliases), or nil.
pub fn xa_tr_map_val_ty(ty: Val, tps: Val, ctx: Val) -> Val {
    let et = (if ty.is_none() { None } else { (if (pairp(ty) &&
        al_truthy(&(xa_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (xa_list_len(ty) == 3) &&
        al_truthy(&(xa_str_in(string_downcase(head(ty).to_string()), "map", "!map", "&map")))) { ty } else { (if (xa_avl_get(" ?ta", ctx)).is_none() { None } else { {
        let tvs = (if tps.is_none() { None } else { xa_avl_keys_stk(vec![tps], None) });
        xa_tr_exp_ty(ty, tvs, ctx)
    } }) }) });
    if (pairp(et) &&
        al_truthy(&(xa_proper_list_p(et))) &&
        symbolp(head(et)) &&
        (xa_list_len(et) == 3) &&
        al_truthy(&(xa_str_in(string_downcase(head(et).to_string()), "map", "!map", "&map")))) {
        xa_trat_fix_ty(nth(2, et), tps, ctx)
    } else {
        None
    }
}

/// Value type inferred for `(get|map-get|get-or|map-get-or m k [d])` when `m` is a typed `(map K V)`:
/// `(? V)` for `get`/`map-get` or a literal-`nil` default, `V` for `get-or`/`map-get-or` when the default agrees.
pub fn xa_tr_map_read_ty(is_or: Val, tys: Val, args: Val, tps: Val, ctx: Val) -> Val {
    let vt = (if pairp(tys) { xa_tr_map_val_ty(head(tys), tps, ctx) } else { None });
    if vt.is_none() {
        None
    } else {
        let is_opt = (pairp(vt) && (symbolp(head(vt)) && (string_downcase(head(vt).to_string()) == "?")));
        let darg = xa_nth_safe(2, args);
        let dty = xa_nth_safe(2, tys);
        if (is_or.is_none() || darg.is_none()) {
            if al_truthy(&(is_opt)) {
                vt
            } else {
                vec![sym("?"), vt]
            }
        } else if (dty.is_none() || (xa_tr_ty_key(dty) == xa_tr_ty_key(vt))) {
            vt
        } else {
            None
        }
    }
}

/// Field or value type inferred for `(get r k)` / `(map-get r k)` (`is-or` nil) or `(get-or r k d)` /
/// `(map-get-or r k d)` (`is-or` t) on a record type (including aliases) or a typed `(map K V)`.
pub fn xa_tr_rec_read_ty(is_or: Val, tys: Val, args: Val, tps: Val, ctx: Val) -> Val {
    let rty = (if pairp(tys) { xa_tr_rec_ty(head(tys), tps, ctx) } else { None });
    let k = (if rty.is_none() { None } else { xa_tr_rec_key(xa_nth_safe(1, args), xa_nth_safe(1, tys)) });
    let f = (if k.is_none() { None } else { xa_rec_field_of(xa_rec_p_fields(xa_rec_parse(rty)), k) });
    if f.is_none() {
        if rty.is_none() {
            xa_tr_map_read_ty(is_or, tys, args, tps, ctx)
        } else {
            None
        }
    } else {
        let ft = xa_trat_fix_ty(nth(2, f), tps, ctx);
        let req = nth(1, f);
        let opt = (req.is_none() && (is_or.is_none() || (xa_nth_safe(2, args)).is_none()));
        if (al_truthy(&(opt)) &&
            (pairp(ft) && (symbolp(head(ft)) && (string_downcase(head(ft).to_string()) == "?"))).is_none()) {
            vec![sym("?"), ft]
        } else {
            ft
        }
    }
}

/// Result type of an ordinary call: a declared return type, a constructor, an accessor, a container element read,
/// a structural record field read or a builtin. A plain generic's open return type (an ADT accessor's `a`) is
/// instantiated from the argument types at this call site, so reading a field of a `(Box i64)` yields `i64` and a
/// trait method can dispatch on it. `args` carries the call's own arguments, the only place a literal slot index
/// or record key can be read from.
pub fn xa_tr_call_ty(hn0: Val, tys: Val, args: Val, tps: Val, ctx: Val) -> Val {
    let hn = xa_bi_name(hn0);
    let fh = xa_avl_get(concat("f:", hn0), ctx);
    let mk = xa_avl_get(concat("mk:", hn0), ctx);
    let vr = xa_avl_get(concat("var:", hn0), ctx);
    let ac = xa_avl_get(concat("acc:", hn0), ctx);
    if (!fh.is_none()) {
        let rec = tail(fh);
        if (nth(2, rec)).is_none() {
            nth(1, rec)
        } else {
            xa_tr_inst_ret(nth(3, rec), nth(0, rec), tys, nth(2, rec))
        }
    } else if (!mk.is_none()) {
        string_to_symbol(tail(mk))
    } else if (!vr.is_none()) {
        string_to_symbol(tail(vr))
    } else if (!ac.is_none()) {
        tail(ac)
    } else if ((hn == "car") && pairp(tys)) {
        xa_tr_car_ty(head(tys))
    } else if ((hn == "cdr") && pairp(tys)) {
        xa_tr_cdr_ty(head(tys))
    } else if (al_truthy(&(xa_tr_elem_read_head_p(hn))) && pairp(tys)) {
        xa_tr_elem_read_ty(head(tys), args)
    } else if (al_truthy(&(xa_str_in(hn, "get", "map-get"))) && (xa_list_len(args) == 2)) {
        xa_tr_rec_read_ty(None, tys, args, tps, ctx)
    } else if (al_truthy(&(xa_str_in(hn, "get-or", "map-get-or"))) && (xa_list_len(args) == 3)) {
        xa_tr_rec_read_ty(true, tys, args, tps, ctx)
    } else {
        xa_trxu_xf_ty(hn0, hn, tys, ctx)
    }
}

/// Instantiates a generic function's declared return type from one call site's argument types; nil when the
/// result still mentions an unbound type parameter, exactly as an unannotated return does.
pub fn xa_tr_inst_ret(rawret: Val, ps: Val, tys: Val, tpset: Val) -> Val {
    if rawret.is_none() {
        None
    } else {
        xa_tr_inst_ty(rawret, xa_tr_unify_params(ps, tys, tpset, None), tpset)
    }
}

/// Binds a type parameter to the first concrete argument type that reaches its declared position.
pub fn xa_tr_unify(pat: Val, ty: Val, tpset: Val, tyenv: Val) -> Val {
    if pat.is_none() {
        tyenv
    } else if ty.is_none() {
        tyenv
    } else if symbolp(pat) {
        let s = string_downcase(pat.to_string());
        if (al_truthy(&(xa_sb_has_p(s, tpset))) && (xa_avl_get(s, tyenv)).is_none()) {
            xa_avl_put(s, ty, tyenv)
        } else {
            tyenv
        }
    } else if (al_truthy(&(xa_rec_type_p(pat))) && al_truthy(&(xa_rec_type_p(ty)))) {
        xa_tr_unify_pairs(xa_trmp_rec_pairs(pat, ty, None), tpset, tyenv)
    } else if (pairp(pat) && pairp(ty)) {
        xa_tr_unify_l(tail(pat), tail(ty), tpset, xa_tr_unify1(head(pat), head(ty), tpset, tyenv))
    } else {
        tyenv
    }
}

/// Unifies label-aligned `(pattern . type)` field pairs of two record types (records are order-insensitive).
pub fn xa_tr_unify_pairs(prs: Val, tpset: Val, tyenv: Val) -> Val {
    if prs.is_none() {
        tyenv
    } else {
        xa_tr_unify_pairs(tail(prs), tpset, xa_tr_unify1(head(head(prs)), tail(head(prs)), tpset, tyenv))
    }
}

/// Indirection keeping `xa-tr-unify` free of non-tail direct self-recursion.
pub fn xa_tr_unify1(pat: Val, ty: Val, tpset: Val, tyenv: Val) -> Val {
    xa_tr_unify(pat, ty, tpset, tyenv)
}

/// Unifies the tails of two type expressions position by position.
pub fn xa_tr_unify_l(ps: Val, ts: Val, tpset: Val, tyenv: Val) -> Val {
    if (pairp(ps) && pairp(ts)) {
        xa_tr_unify_l(tail(ps), tail(ts), tpset, xa_tr_unify1(head(ps), head(ts), tpset, tyenv))
    } else {
        tyenv
    }
}

/// Unifies every declared parameter type of a constrained generic with its inferred argument type.
pub fn xa_tr_unify_params(ps: Val, tys: Val, tpset: Val, tyenv: Val) -> Val {
    if pairp(ps).is_none() {
        tyenv
    } else {
        let pty = (if (pairp(head(ps)) && pairp(tail(head(ps)))) { nth(1, head(ps)) } else { None });
        let aty = (if pairp(tys) { head(tys) } else { None });
        xa_tr_unify_params(tail(ps), (if pairp(tys) { tail(tys) } else { None }), tpset, xa_tr_unify(pty, aty, tpset, tyenv))
    }
}

/// Resolves each constrained type parameter to the concrete type the call site inferred.
pub fn xa_tr_cp_types(cps: Val, tyenv: Val, fname: Val, acc: Val) -> Val {
    if cps.is_none() {
        reverse(acc)
    } else {
        let nm = head(head(cps));
        let hit = xa_avl_get(nm, tyenv);
        if hit.is_none() {
            panic!("{}", concat("Type error: cannot infer type argument ", concat(nm, concat(" of constrained generic ", fname))));
        } else {
            xa_tr_cp_types(tail(cps), tyenv, fname, cons(tail(hit), acc))
        }
    }
}

/// Rejects a type argument that cannot key one generated specialization, and returns the canonical identity of
/// each: a named type's own name, or the structural key of a constructor application such as `(list i64)`.
pub fn xa_tr_cp_idents(tys: Val, cps: Val, fname: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        let nm = xa_tr_ty_ident(head(tys));
        if nm.is_none() {
            panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(head(tys)), concat(" cannot instantiate type parameter ", concat(head(head(cps)), concat(" of ", fname))))));
        } else {
            xa_tr_cp_idents(tail(tys), tail(cps), fname, cons(nm, acc))
        }
    }
}

/// The mangled name component of each type argument of one instantiation, in declaration order.
pub fn xa_tr_cp_comps(tys: Val, cps: Val, fname: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        let c = xa_tr_ty_comp(head(tys));
        if c.is_none() {
            panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(head(tys)), concat(" cannot instantiate type parameter ", concat(head(head(cps)), concat(" of ", fname))))));
        } else {
            xa_tr_cp_comps(tail(tys), tail(cps), fname, cons(c, acc))
        }
    }
}

/// Binds the type parameters of a parameterized impl to the type arguments of one concrete target.
pub fn xa_tr_zip_env(ns: Val, tys: Val, acc: Val) -> Val {
    if (ns.is_none() || pairp(tys).is_none()) {
        acc
    } else {
        xa_tr_zip_env(tail(ns), tail(tys), xa_avl_put(head(ns), head(tys), acc))
    }
}

/// The concrete type bound to each type parameter of a parameterized impl, in declaration order.
pub fn xa_tr_env_tys(tps: Val, tyenv: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        let h = xa_avl_get(head(head(tps)), tyenv);
        xa_tr_env_tys(tail(tps), tyenv, cons((if h.is_none() { None } else { tail(h) }), acc))
    }
}

/// Tests whether `ty` implements trait `tlow`: directly, through a registered impl of its own shape, or through
/// the parameterized impl of its constructor once every element constraint that impl declares holds in turn.
/// The recursion is bounded by the monomorphization depth cap, so a constraint chain that never bottoms out
/// fails closed here exactly as the instantiation it would have driven does.
pub fn xa_tr_has_impl_p(tlow: Val, ty: Val, ctx: Val, d: Val) -> Val {
    let ident = xa_tr_ty_ident(ty);
    if (d > xa_tr_depth_cap()) {
        None
    } else if (al_truthy(&(ident)) && al_truthy(&(xa_sb_has_p(concat("i:", xa_tr_k2(tlow, ident)), ctx)))) {
        true
    } else {
        xa_tr_has_pimpl_p(tlow, ty, ctx, d)
    }
}

/// Resolution of one trait obligation through the parameterized impl of the type's own constructor.
pub fn xa_tr_has_pimpl_p(tlow: Val, ty: Val, ctx: Val, d: Val) -> Val {
    let head_2 = (if (pairp(ty) && al_truthy(&(xa_proper_list_p(ty)))) { xa_tr_ty_head(ty) } else { None });
    let pr = (if head_2.is_none() { None } else { xa_avl_get(concat("p:", xa_tr_k2(tlow, head_2)), ctx) });
    if pr.is_none() {
        None
    } else {
        let rec = tail(pr);
        let args = tail(ty);
        if (xa_list_len(nth(1, rec)) == xa_list_len(args)).is_none() {
            None
        } else {
            xa_tr_has_cps_p(nth(0, rec), xa_tr_env_tys(nth(0, rec), xa_tr_zip_env(nth(1, rec), args, None), None), ctx, (d + 1))
        }
    }
}

/// Tests every element constraint of a parameterized impl against the types one target binds to it.
pub fn xa_tr_has_cps_p(tps: Val, tys: Val, ctx: Val, d: Val) -> Val {
    if tps.is_none() {
        true
    } else if al_truthy(&(xa_tr_has_traits_p(tail(head(tps)), head(tys), ctx, d))) {
        xa_tr_has_cps_p(tail(tps), tail(tys), ctx, d)
    } else {
        None
    }
}

/// Tests every trait of one bound against a concrete element type; an element whose type stayed unknown
/// satisfies nothing.
pub fn xa_tr_has_traits_p(traits: Val, ty: Val, ctx: Val, d: Val) -> Val {
    if traits.is_none() {
        true
    } else if ty.is_none() {
        None
    } else if al_truthy(&(xa_tr_has_impl_p(string_downcase(head(traits)), ty, ctx, d))) {
        xa_tr_has_traits_p(tail(traits), ty, ctx, d)
    } else {
        None
    }
}

/// Display name of a type in a diagnostic: a declared type's own spelling, or the type expression itself.
pub fn xa_tr_ty_disp_of(ty: Val, ctx: Val) -> Val {
    let nm = xa_tr_tyname(ty);
    if nm.is_none() {
        xa_tr_ty_show(ty)
    } else {
        xa_tr_type_disp(nm, ctx)
    }
}

/// Enforces every trait constraint of one type parameter against the registered impls, resolving a structured
/// type argument through the parameterized impl of its constructor.
pub fn xa_tr_chk_one_impl(traits: Val, ty: Val, ctx: Val) -> Val {
    if traits.is_none() {
        true
    } else if al_truthy(&(xa_tr_has_impl_p(string_downcase(head(traits)), ty, ctx, 0))) {
        xa_tr_chk_one_impl(tail(traits), ty, ctx)
    } else {
        panic!("{}", concat("Type error: type ", concat(xa_tr_ty_disp_of(ty, ctx), concat(" does not implement trait ", head(traits)))));
    }
}

/// Enforces the trait constraints of every type parameter of one instantiation.
pub fn xa_tr_chk_impls(cps: Val, tys: Val, ctx: Val) -> Val {
    if cps.is_none() {
        true
    } else {
        let _c = xa_tr_chk_one_impl(tail(head(cps)), head(tys), ctx);
        xa_tr_chk_impls(tail(cps), tail(tys), ctx)
    }
}

/// Binds the constrained type parameters of a specialization to their concrete type arguments.
pub fn xa_tr_bind_cps(cps: Val, tys: Val, tyenv: Val) -> Val {
    if cps.is_none() {
        tyenv
    } else {
        xa_tr_bind_cps(tail(cps), tail(tys), xa_avl_put(head(head(cps)), head(tys), tyenv))
    }
}

/// Tests whether one type parameter carries a trait constraint on this generic.
pub fn xa_tr_cp_member_p(nm: Val, cps: Val) -> Val {
    if cps.is_none() {
        None
    } else if (nm == head(head(cps))) {
        true
    } else {
        xa_tr_cp_member_p(nm, tail(cps))
    }
}

/// Keeps the unconstrained type parameters of a generic, which survive into the specialized header.
pub fn xa_tr_free_tps(alltp: Val, cps: Val, acc: Val) -> Val {
    if alltp.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_tr_cp_member_p(head(alltp), cps))) {
        xa_tr_free_tps(tail(alltp), cps, acc)
    } else {
        xa_tr_free_tps(tail(alltp), cps, cons(head(alltp), acc))
    }
}

/// Converts a list of type-parameter names back into header symbols.
pub fn xa_tr_syms(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_tr_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))
    }
}

/// Converts effect-parameter names back into `!e` header symbols, so a specialization re-declares every effect
/// parameter its inherited capability spec still mentions.
pub fn xa_tr_eff_syms(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_tr_eff_syms(tail(xs), cons(string_to_symbol(concat("!", head(xs))), acc))
    }
}

/// Substitutes the concrete type arguments into the declared parameter list of a specialization.
pub fn xa_tr_subst_params(ps: Val, tyenv: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_tr_subst_params(tail(ps), tyenv, cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xa_trat_subst_sub(nth(1, p), tyenv), tail(tail(p))))
            } else {
                p
            },
            acc
        ))
    }
}

/// Builds the canonical owner key `<fn>|<t1>|<t2>...` (each part `xa-tr-klen`, so injective) of a monomorphized instance
/// so two distinct concrete type-argument tuples whose z-encoded `<fn>__xat_...` symbols ever collide are detected.
pub fn xa_tr_spec_owner_loop(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_tr_spec_owner_loop(tail(names), concat(acc, concat("|", xa_tr_klen(head(names)))))
    }
}

/// Queues one monomorphized instance, rejecting z-encoded specialization name collisions and depth cap
/// overflow. `benv` carries the complete type substitution of a parameterized impl's instance, which binds
/// every type parameter of its template rather than only the constrained ones; `owner` names the module that
/// wrote such an impl, so the generated helper keeps that module's privacy.
pub fn xa_tr_enqueue(fnlow: Val, spec: Val, names: Val, tyargs: Val, benv: Val, owner: Val, st: Val) -> Val {
    let okey = xa_tr_spec_owner_loop(names, xa_tr_klen(fnlow));
    let prev = xa_avl_get(concat("s:", spec), nth(0, st));
    if ((!prev.is_none()) && (tail(prev) == okey)) {
        st
    } else if (!prev.is_none()) {
        panic!("{}", concat("Impl error: trait specializations ", concat(tail(prev), concat(" and ", concat(okey, concat(" both generate ", concat(spec, "; rename one so the generated names stay distinct")))))));
    } else {
        let d = (nth(2, st) + 1);
        if (d > xa_tr_depth_cap()) {
            panic!("{}", concat("Type error: trait specialization depth exceeded while instantiating ", fnlow));
        } else {
            vec![
                xa_avl_put(
                    concat("s:", spec),
                    okey,
                    (if owner.is_none() { nth(0, st) } else { xa_avl_put(concat("so:", spec), owner, nth(0, st)) })
                ),
                cons(vec![fnlow, spec, tyargs, d, benv], nth(1, st)),
                nth(2, st)
            ]
        }
    }
}

/// Concrete type-parameter substitution of the specialization being rewritten, or nil outside one.
pub fn xa_tr_sub_of(tps: Val) -> Val {
    let h = xa_avl_get(" ?sub", tps);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Tests whether the rewriter is walking a template's abstract check copy.
pub fn xa_tr_abs_p(tps: Val) -> Val {
    xa_sb_has_p(" ?abs", tps)
}

/// Tests whether a template type variable carries a given trait among its declared bounds (abstract mode only).
pub fn xa_tr_tv_bound_p(nm: Val, tlow: Val, tps: Val) -> Val {
    let h = xa_avl_get(nm, tps);
    if (!h.is_none()) {
        (if pairp(tail(h)) { xa_tr_eff_member_p(tlow, tail(h)) } else { None })
    } else {
        None
    }
}

/// Rewrites the declared type of one `(name T)` / `(name . T)` binder under a specialization's substitution.
pub fn xa_tr_subst_binder(v: Val, sub: Val) -> Val {
    if (sub.is_none() || pairp(v).is_none()) {
        v
    } else if pairp(tail(v)) {
        cons(head(v), cons(xa_trat_subst_sub(nth(1, v), sub), tail(tail(v))))
    } else if tail(v).is_none() {
        v
    } else {
        cons(head(v), xa_trat_subst_sub(tail(v), sub))
    }
}

/// Rewrites the declared types of a proper binder list (lambda parameters, `bind` binders) under a substitution.
pub fn xa_tr_subst_plist(ps: Val, sub: Val) -> Val {
    if (al_truthy(&(sub)) && pairp(ps) && al_truthy(&(xa_proper_list_p(ps)))) {
        xa_tr_subst_params(ps, sub, None)
    } else {
        ps
    }
}

/// Rewrites a list of argument expressions, returning `(arguments types state)`.
pub fn xa_tr_rw_args(xs: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val, tacc: Val) -> Val {
    if pairp(xs).is_none() {
        vec![reverse(acc), reverse(tacc), st]
    } else {
        let r = xa_tr_rw_expr(head(xs), env, xa_trmp_want_clear(tps), ctx, st);
        xa_tr_rw_args(tail(xs), env, tps, ctx, nth(2, r), cons(nth(0, r), acc), cons(nth(1, r), tacc))
    }
}

/// Rewrites a body form list, returning `(forms type-of-last state)`.
pub fn xa_tr_rw_body(xs: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        vec![reverse(acc), None, st]
    } else {
        let r = xa_tr_rw_expr(head(xs), env, (if pairp(tail(xs)) { xa_trmp_want_clear(tps) } else { tps }), ctx, st);
        if pairp(tail(xs)) {
            xa_tr_rw_body(tail(xs), env, tps, ctx, nth(2, r), cons(nth(0, r), acc))
        } else {
            vec![reverse(cons(nth(0, r), acc)), nth(1, r), nth(2, r)]
        }
    }
}

/// Rewrites `let` / `let*` / `par-let` bindings, extending the inference environment as it goes. Inside a
/// specialization each binder's declared type is instantiated, so `((tmp a) x)` binds `tmp` at the concrete type.
pub fn xa_tr_rw_bnds(bnds: Val, ienv: Val, benv: Val, seq: Val, tps: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        vec![reverse(acc), benv, st]
    } else {
        let b = head(bnds);
        let v = xa_tr_subst_binder((if pairp(b) { head(b) } else { b }), xa_tr_sub_of(tps));
        let init = (if (pairp(b) && pairp(tail(b))) { nth(1, b) } else { None });
        let nm = (if symbolp(v) { xa_tr_chk_local(string_downcase(v.to_string())) } else { (if (pairp(v) && symbolp(head(v))) { xa_tr_chk_local(string_downcase(head(v).to_string())) } else { None }) });
        let dty = (if pairp(v).is_none() { None } else { (if pairp(tail(v)) { nth(1, v) } else { (if tail(v).is_none() { None } else { tail(v) }) }) });
        let r = xa_tr_rw_expr(init, ienv, xa_trmp_want_put(tps, dty), ctx, st);
        let ity = (if (nth(1, r)).is_none() { xa_tr_adt_field_ty(init, ienv, ctx) } else { nth(1, r) });
        let ty = (if dty.is_none() { ity } else { dty });
        let benv2 = (if nm.is_none() { benv } else { xa_avl_put(nm, ty, benv) });
        let nb = (if pairp(b) { cons(v, cons(nth(0, r), tail(tail(b)))) } else { b });
        xa_tr_rw_bnds(tail(bnds), (if al_truthy(&(seq)) { benv2 } else { ienv }), benv2, seq, tps, ctx, nth(2, r), cons(nb, acc))
    }
}

/// Rewrites `cond` clauses, joining the result types of every arm.
pub fn xa_tr_rw_cls(cls: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val, ty: Val, first: Val) -> Val {
    if pairp(cls).is_none() {
        vec![reverse(acc), ty, st]
    } else {
        let c = head(cls);
        let r = xa_tr_rw_body((if pairp(c) { c } else { None }), env, tps, ctx, st, None);
        xa_tr_rw_cls(tail(cls), env, tps, ctx, nth(2, r), cons((if pairp(c) { nth(0, r) } else { c }), acc), (if al_truthy(&(first)) { nth(1, r) } else { xa_tr_join_ty(ty, nth(1, r)) }), None)
    }
}

/// Rewrites `case` clause bodies while leaving the key datums of each clause intact; `sv` names the scrutinee
/// variable when this `case` is a lowered ADT `match`, so each arm knows the variant its tag selects.
pub fn xa_tr_rw_case_cls(cls: Val, sv: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        vec![reverse(acc), st]
    } else {
        let c = head(cls);
        let benv = (if pairp(c) { xa_tr_case_arm_env(sv, head(c), env) } else { env });
        let r = xa_tr_rw_body((if pairp(c) { tail(c) } else { None }), benv, tps, ctx, st, None);
        xa_tr_rw_case_cls(tail(cls), sv, env, tps, ctx, nth(2, r), cons((if pairp(c) { cons(head(c), nth(0, r)) } else { c }), acc))
    }
}

/// Rewrites `match` clause bodies with every pattern binder bound as an unknown local.
pub fn xa_tr_rw_match_cls(cls: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        vec![reverse(acc), st]
    } else {
        let c = head(cls);
        let benv = (if pairp(c) { xa_tr_pat_env(vec![head(c)], env) } else { env });
        let r = xa_tr_rw_body((if pairp(c) { tail(c) } else { None }), benv, tps, ctx, st, None);
        xa_tr_rw_match_cls(tail(cls), env, tps, ctx, nth(2, r), cons((if pairp(c) { cons(head(c), nth(0, r)) } else { c }), acc))
    }
}

/// Checks every argument of a resolved trait method call against the instantiated signature.
pub fn xa_tr_chk_args(ps: Val, tys: Val, tp: Val, dty: Val, mdisp: Val, i: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        let want = xa_tr_subst_tp(tail(head(ps)), tp, dty);
        let got = (if pairp(tys) { head(tys) } else { None });
        if (got.is_none() || (xa_tr_ty_key(want) == "any") || (xa_tr_ty_key(got) == xa_tr_ty_key(want))) {
            xa_tr_chk_args(tail(ps), (if pairp(tys) { tail(tys) } else { None }), tp, dty, mdisp, (i + 1))
        } else {
            panic!("{}", concat("Type error: argument ", concat((i + 1).to_string(), concat(" of trait method ", concat(mdisp, concat(" expects ", concat(xa_tr_ty_show(want), concat(" but got ", xa_tr_ty_show(got)))))))));
        }
    }
}

/// Declared parameter types of a trait method instantiated at the receiver type.
pub fn xa_tr_stub_ptys(ps: Val, tp: Val, dty: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_tr_stub_ptys(tail(ps), tp, dty, cons(xa_tr_subst_tp(tail(head(ps)), tp, dty), acc))
    }
}

/// Typed stub parameters `((p0 T0) (p1 T1) ...)` over a list of parameter types.
pub fn xa_tr_stub_params(ptys: Val, i: Val, acc: Val) -> Val {
    if pairp(ptys).is_none() {
        reverse(acc)
    } else {
        xa_tr_stub_params(tail(ptys), (i + 1), cons(vec![string_to_symbol(concat("p", i.to_string())), head(ptys)], acc))
    }
}

/// Binds each argument of a stubbed call to a fresh `__xat_a<i>` temporary, returning the `let` binding list.
pub fn xa_tr_stub_tmps(args: Val, i: Val, acc: Val) -> Val {
    if pairp(args).is_none() {
        reverse(acc)
    } else {
        xa_tr_stub_tmps(tail(args), (i + 1), cons(vec![string_to_symbol(concat("__xat_a", i.to_string())), head(args)], acc))
    }
}

/// Capability clause re-declaring a trait method's normalized effects (lowercase `!cap` names) on its stub type, or
/// `!pure` when it is pure (omitting the 3rd `fn` slot would leave the stub unannotated and require `!dyn` in any
/// module that also has escaping effectful closures).
pub fn xa_tr_stub_caps(effs: Val) -> Val {
    if effs.is_none() {
        sym("!pure")
    } else if tail(effs).is_none() {
        string_to_symbol(head(effs))
    } else {
        xa_tr_syms(effs, None)
    }
}

/// Stands in for a trait method call on a template type variable inside the template's abstract check copy:
///   (let ((__xat_a0 arg0) ...)
///     (let ((__xat_stub (__xa_uniq nil (lambda ((p0 T0) ...) -> R (error ...)) '(fn (T0 ...) R !eff))))
///       (funcall __xat_stub __xat_a0 ...)))
/// (the typed binder in the shape macro expansion gives every annotated `let`). The arguments are evaluated first,
/// outside every generated binder, and the declared function type carries the method's exact signature and
/// effects (`!pure` when pure) at that type variable, so the typechecker and capability checker see the call the
/// trait declares while no impl is chosen. The copy is never called, so the stub body never runs.
pub fn xa_tr_stub_call(mrec: Val, tp: Val, dty: Val, args: Val) -> Val {
    let ptys = xa_tr_stub_ptys(nth(2, mrec), tp, dty, None);
    let rty = xa_tr_subst_tp(nth(3, mrec), tp, dty);
    let fty = vec![sym("fn"), ptys, rty, xa_tr_stub_caps(nth(4, mrec))];
    let lam = vec![
        sym("lambda"),
        xa_tr_stub_params(ptys, 0, None),
        sym("->"),
        rty,
        vec![sym("error"), concat("unreachable trait method stub ", nth(1, mrec))]
    ];
    let tmps = xa_tr_stub_tmps(args, 0, None);
    vec![
        sym("let"),
        tmps,
        vec![
            sym("let"),
            vec![vec![sym("__xat_stub"), vec![sym("__xa_uniq"), None, lam, vec![sym("quote"), fty]]]],
            cons(sym("funcall"), cons(sym("__xat_stub"), xa_tr_binder_syms(tmps, None)))
        ]
    ]
}

/// The binder symbols of a `let` binding list, in order.
pub fn xa_tr_binder_syms(bnds: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        reverse(acc)
    } else {
        xa_tr_binder_syms(tail(bnds), cons(head(head(bnds)), acc))
    }
}

/// Looks up the generated helper of one trait method at a concrete receiver type, named or structured.
pub fn xa_tr_impl_hit(tlow: Val, dty: Val, hn: Val, ctx: Val) -> Val {
    let ident = xa_tr_ty_ident(dty);
    if ident.is_none() {
        None
    } else {
        xa_avl_get(concat("im:", xa_tr_k3(tlow, ident, hn)), ctx)
    }
}

/// Resolves a concrete trait-method call directly to its impl helper, with zero runtime dispatch. A receiver
/// typed by a type parameter is only legal inside a template's abstract check copy, and only when the trait is
/// among that variable's declared bounds; it becomes a typed stub there (`xa-tr-stub-call`). A structured
/// receiver with no impl of its own shape goes to the parameterized impl of its constructor.
pub fn xa_tr_rw_method(hn: Val, args: Val, tys: Val, tps: Val, ctx: Val, st: Val) -> Val {
    if al_truthy(&(xa_trdyn_recv_p(tys))) {
        xa_trdyn_rw_call(hn, args, tys, ctx, st)
    } else if al_truthy(&(xa_trmp_mp_trec_p(xa_trmp_trec(tail(xa_avl_get(concat("m:", hn), ctx)), ctx)))) {
        xa_trmp_rw_method(hn, args, tys, tps, ctx, st)
    } else {
        xa_tr_rw_method_1(hn, args, tys, tps, ctx, st)
    }
}

/// The Wave-T11 receiver-dispatch path of `xa-tr-rw-method`.
pub fn xa_tr_rw_method_1(hn: Val, args: Val, tys: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let tlow = tail(xa_avl_get(concat("m:", hn), ctx));
    let trec = tail(xa_avl_get(concat("t:", tlow), ctx));
    let tdisp = nth(0, trec);
    let tp = nth(1, trec);
    let mrec = xa_tr_find_method(nth(2, trec), hn);
    let ps = nth(2, mrec);
    let mdisp = nth(1, mrec);
    let _ar = if (xa_list_len(args) == xa_list_len(ps)) {
        true
    } else {
        panic!("{}", concat("Type error: trait method ", concat(mdisp, concat(" expects ", concat(xa_list_len(ps).to_string(), " arguments")))))
    };
    let dty = nth(nth(5, mrec), tys);
    let dname = xa_tr_tyname(dty);
    let _u = if dty.is_none() {
        panic!("{}", concat("Type error: cannot infer the receiver type of trait method ", mdisp))
    } else {
        true
    };
    let tvar = (if al_truthy(&(dname)) { xa_sb_has_p(dname, tps) } else { None });
    let _tv = if (al_truthy(&(tvar)) && (xa_tr_tv_bound_p(dname, tlow, tps)).is_none()) {
        panic!("{}", concat("Type error: type parameter ", concat(dname, concat(" lacks required trait constraint ", tdisp))))
    } else {
        true
    };
    let rty = xa_tr_subst_tp(nth(3, mrec), tp, dty);
    let _ck = xa_tr_chk_args(ps, tys, tp, dty, mdisp, 0);
    let impl_ = (if al_truthy(&(tvar)) { None } else { xa_tr_impl_hit(tlow, dty, hn, ctx) });
    if al_truthy(&(tvar)) {
        vec![xa_tr_stub_call(mrec, tp, dty, args), rty, st]
    } else if (!impl_.is_none()) {
        vec![cons(string_to_symbol(tail(impl_)), args), rty, st]
    } else {
        xa_tr_rw_bmethod(hn, args, tps, ctx, st, tlow, tdisp, tp, mrec, xa_trdyn_disp_ty(dty, tlow, tps, ctx), rty)
    }
}

/// Resolves a trait-method call whose receiver is a structured type through the parameterized impl of its
/// constructor: the impl's type parameters are bound from the receiver, every element constraint is enforced,
/// and the method template is monomorphized once per receiver type under the impl helper name of the shared
/// naming contract (`(Ord (list i64))` reaches `__xat_impl_ord_list_i64_cmp`). A recursive call on the same
/// receiver type finds that instance already queued, so the specialized body keeps its own tail recursion.
/// Inside a template's abstract check copy the call becomes a typed stub instead, once the bounds of the
/// template's own type variables are shown to cover the impl's element constraints.
pub fn xa_tr_rw_bmethod(hn: Val, args: Val, tps: Val, ctx: Val, st: Val, tlow: Val, tdisp: Val, tp: Val, mrec: Val, dty: Val, rty: Val) -> Val {
    let head_2 = (if (pairp(dty) && al_truthy(&(xa_proper_list_p(dty)))) { xa_tr_ty_head(dty) } else { None });
    let pr = (if head_2.is_none() { None } else { xa_avl_get(concat("p:", xa_tr_k2(tlow, head_2)), ctx) });
    let _im = (if al_truthy(&(pr)) { true } else { (if (al_truthy(&(head_2)) && al_truthy(&(xa_trxu_pimpl_refusal(tlow, xa_tr_zenc(head_2), ctx)))) { xa_trxu_refused(tdisp, xa_tr_ty_show(dty), xa_trxu_pimpl_refusal(tlow, xa_tr_zenc(head_2), ctx)) } else { panic!("{}", concat("Type error: type ", concat(xa_tr_ty_disp_of(dty, ctx), concat(" does not implement trait ", tdisp)))) }) });
    let rec = tail(pr);
    let targs = nth(1, rec);
    let tas = tail(dty);
    let _ar = if (xa_list_len(targs) == xa_list_len(tas)) {
        true
    } else {
        panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(dty), concat(" does not implement trait ", tdisp))))
    };
    let tyenv = xa_tr_zip_env(targs, tas, None);
    let itps = nth(0, rec);
    let itys = xa_tr_env_tys(itps, tyenv, None);
    if al_truthy(&(xa_tr_abs_p(tps))) {
        let _en = xa_tr_chk_entail(itps, itys, tps, ctx, tdisp);
        vec![xa_tr_stub_call(mrec, tp, dty, args), rty, st]
    } else {
        let _el = xa_tr_chk_impls(itps, itys, ctx);
        let _sp = xa_tr_chk_conc_supers(xa_tr_all_supers(tlow, ctx), dty, tdisp, ctx);
        let comp = xa_tr_ty_comp(dty);
        let _c = if comp.is_none() {
            panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(dty), concat(" cannot instantiate trait ", tdisp))))
        } else {
            true
        };
        let tmpl = xa_tr_bimpl_name(tlow, xa_tr_zenc(head_2), hn);
        let own = xa_avl_get(concat("io:", tmpl), ctx);
        let spec = xa_tr_impl_name_c(tlow, comp, hn);
        let st1 = xa_tr_enqueue(tmpl, spec, vec![xa_tr_ty_ident(dty)], itys, tyenv, (if own.is_none() { None } else { tail(own) }), st);
        vec![cons(string_to_symbol(spec), args), rty, st1]
    }
}

/// Re-checks every supertrait obligation at the concrete type one parameterized impl is instantiated for. Pass
/// A proves the obligation structurally over the whole constructor; this proves it again for the exact element
/// types the call supplies, so `(cmp (list (make-NoEq 1)) ...)` is rejected when `NoEq` has no `Eq` impl even
/// though `(list a)` does have one for every `a` that is `Eq`.
pub fn xa_tr_chk_conc_supers(ss: Val, dty: Val, tdisp: Val, ctx: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&(xa_tr_has_impl_p(head(ss), dty, ctx, 0))) {
        xa_tr_chk_conc_supers(tail(ss), dty, tdisp, ctx)
    } else {
        panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(dty), concat(" must implement supertrait ", concat(xa_tr_trait_disp(head(ss), ctx), concat(" required by ", tdisp))))));
    }
}

/// Requires every trait of a callee constraint among the bounds of the template type variable bound to it.
pub fn xa_tr_chk_tv_traits(traits: Val, nm: Val, tps: Val) -> Val {
    if traits.is_none() {
        true
    } else if al_truthy(&(xa_tr_tv_bound_p(nm, string_downcase(head(traits)), tps))) {
        xa_tr_chk_tv_traits(tail(traits), nm, tps)
    } else {
        panic!("{}", concat("Type error: type parameter ", concat(nm, concat(" lacks required trait constraint ", head(traits)))));
    }
}

/// Entailment of one constraint by an open type argument inside a template's abstract check copy: the type's
/// constructor must carry a parameterized impl of the trait. The impl's own element constraints are enforced
/// when an instance is built, at the concrete types the caller supplies there.
pub fn xa_tr_chk_abs_traits(traits: Val, ty: Val, ctx: Val) -> Val {
    let h = (if (pairp(ty) && al_truthy(&(xa_proper_list_p(ty)))) { xa_tr_ty_head(ty) } else { None });
    if h.is_none() {
        panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(ty), " cannot instantiate a trait-constrained type parameter")));
    } else {
        xa_tr_chk_abs_loop(traits, ty, h, ctx)
    }
}

/// Checks one open type argument against each trait of a bound, by the parameterized impls of its constructor.
pub fn xa_tr_chk_abs_loop(traits: Val, ty: Val, h: Val, ctx: Val) -> Val {
    if traits.is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(concat("p:", xa_tr_k2(string_downcase(head(traits)), h)), ctx))) {
        xa_tr_chk_abs_loop(tail(traits), ty, h, ctx)
    } else {
        panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(ty), concat(" does not implement trait ", head(traits)))));
    }
}

/// Checks the trait constraints of one constrained generic call made inside a template's abstract check copy: a
/// type argument that is one of the template's own type variables must carry every trait the callee requires
/// (bounded polymorphism), a concrete one must be a named type implementing each of them, and a structured one
/// must have a parameterized impl of each.
pub fn xa_tr_chk_entail(cps: Val, tys: Val, tps: Val, ctx: Val, fname: Val) -> Val {
    if cps.is_none() {
        true
    } else {
        let ty = head(tys);
        let nm = xa_tr_tyname(ty);
        let _c = (if (al_truthy(&(nm)) && al_truthy(&(xa_sb_has_p(nm, tps)))) { xa_tr_chk_tv_traits(tail(head(cps)), nm, tps) } else { (if (!nm.is_none()) { xa_tr_chk_one_impl(tail(head(cps)), ty, ctx) } else { (if pairp(ty) { xa_tr_chk_abs_traits(tail(head(cps)), ty, ctx) } else { panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(ty), concat(" cannot instantiate type parameter ", concat(head(head(cps)), concat(" of ", fname)))))) }) }) });
        xa_tr_chk_entail(tail(cps), tail(tys), tps, ctx, fname)
    }
}

/// Rewrites a call of a constrained generic to its monomorphized instance, queueing the instance. Inside a
/// template's abstract check copy the call goes to the callee's own check copy instead, once the bounds of the
/// template's type variables are shown to cover the callee's constraints; no instance is queued from there.
pub fn xa_tr_rw_generic(hn: Val, args: Val, tys: Val, tps: Val, ctx: Val, st: Val) -> Val {
    xa_trmp_rw_generic(hn, args, tys, tps, ctx, st)
}

/// Tests whether a substituted type still mentions an unbound type parameter, making it unusable.
pub fn xa_tr_ty_open_p(ty: Val, tpset: Val) -> Val {
    xa_tr_ty_open_loop(vec![ty], tpset)
}

/// Explicit-stack scan for leftover type parameters inside a substituted type expression.
pub fn xa_tr_ty_open_loop(stk: Val, tpset: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_tr_ty_open_loop(rem, tpset)
        } else if symbolp(x) {
            if al_truthy(&(xa_sb_has_p(string_downcase(x.to_string()), tpset))) {
                true
            } else {
                xa_tr_ty_open_loop(rem, tpset)
            }
        } else if pairp(x) {
            xa_tr_ty_open_loop(cons(head(x), cons(tail(x), rem)), tpset)
        } else {
            xa_tr_ty_open_loop(rem, tpset)
        }
    }
}

/// Rewrites one call form, resolving trait methods and constrained generics by their argument types.
pub fn xa_tr_rw_call(hn: Val, e: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let r = xa_trmp_rw_call_args(hn, tail(e), env, tps, ctx, st);
    if al_truthy(&(xa_tr_env_has_p(hn, env))) {
        vec![cons(head(e), nth(0, r)), None, nth(2, r)]
    } else if al_truthy(&(xa_sb_has_p(concat("f:", hn), ctx))) {
        xa_trdyn_null_wrap(hn, r, e, env, tps, ctx)
    } else if al_truthy(&(xa_sb_has_p(concat("m:", hn), ctx))) {
        xa_tr_rw_method(hn, nth(0, r), nth(1, r), tps, ctx, nth(2, r))
    } else if al_truthy(&(xa_sb_has_p(concat("g:", hn), ctx))) {
        xa_tr_rw_generic(hn, nth(0, r), nth(1, r), tps, ctx, nth(2, r))
    } else if (string_find(hn, "__xat__chk", 0) >= 0) {
        panic!("{}", concat("Trait error: forbidden internal compiler name ", concat(hn, ": a template check copy is never callable")));
    } else {
        xa_trdyn_null_wrap(hn, r, e, env, tps, ctx)
    }
}

/// Rewrites a `lambda`, binding its parameters before walking the body. Inside a specialization the parameter and
/// return annotations are instantiated at the concrete types.
pub fn xa_tr_rw_lambda(hd: Val, args: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let lh = xa_parse_lambda_hdr(args);
    let sub = xa_tr_sub_of(tps);
    let lps = xa_tr_subst_plist(nth(0, lh), sub);
    let lret = (if sub.is_none() { nth(3, lh) } else { xa_trat_subst_sub(nth(3, lh), sub) });
    let benv = xa_tr_params_env(lps, env);
    let r = xa_tr_rw_body(nth(4, lh), benv, xa_trmp_want_put(tps, (if al_truthy(&(nth(2, lh))) { lret } else { None })), ctx, st, None);
    let pfx = (if al_truthy(&(nth(2, lh))) { vec![hd, lps, sym("->"), lret] } else { vec![hd, lps] });
    vec![xa_append_fast(pfx, nth(0, r)), None, nth(2, r)]
}

/// Positional value types produced by a `bind`/`mv-let` producer type (`(values T1 T2 ...)` -> `(T1 T2 ...)`,
/// any other concrete type -> `(T)`, nil -> nil), expanding top-level aliases when needed.
pub fn xa_tr_values_tys(pty: Val, tps: Val, ctx: Val) -> Val {
    if pty.is_none() {
        None
    } else {
        let et = (if (pairp(pty) && symbolp(head(pty)) && (string_downcase(head(pty).to_string()) == "values")) { pty } else { (if (xa_avl_get(" ?ta", ctx)).is_none() { pty } else { xa_tr_exp_ty(pty, (if tps.is_none() { None } else { xa_avl_keys_stk(vec![tps], None) }), ctx) }) });
        if (pairp(et) &&
            al_truthy(&(xa_proper_list_p(et))) &&
            symbolp(head(et)) &&
            (string_downcase(head(et).to_string()) == "values")) {
            tail(et)
        } else {
            vec![et]
        }
    }
}

/// Binds `bind`/`mv-let` parameters into `env`, keeping explicit `(x T)` annotations and filling bare binders
/// from the producer's positional `(values T1 T2 ...)` types `ptys`.
pub fn xa_tr_bind_params_env(ps: Val, ptys: Val, env: Val) -> Val {
    if pairp(ps).is_none() {
        env
    } else {
        let p = head(ps);
        let nm = (if symbolp(p) { xa_tr_chk_local(string_downcase(p.to_string())) } else { (if (pairp(p) && symbolp(head(p))) { xa_tr_chk_local(string_downcase(head(p).to_string())) } else { None }) });
        let pty = (if pairp(ptys) { head(ptys) } else { None });
        let ty = (if (pairp(p) && pairp(tail(p))) { nth(1, p) } else { pty });
        xa_tr_bind_params_env(tail(ps), (if pairp(ptys) { tail(ptys) } else { None }), (if nm.is_none() { env } else { xa_avl_put(nm, ty, env) }))
    }
}

/// Rewrites `bind` / `mv-let`: the producer under the enclosing scope, the body with every bare or typed `(x T)`
/// binder in scope (declared type or positional type from `(values ...)`), taking the body's type.
pub fn xa_tr_rw_bind(hd: Val, args: Val, e: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    if (pairp(args) && pairp(tail(args))).is_none() {
        vec![e, None, st]
    } else {
        let bnds = xa_tr_subst_plist(head(args), xa_tr_sub_of(tps));
        let rp = xa_tr_rw_expr(nth(1, args), env, xa_trmp_want_put(tps, xa_trmp_values_want(bnds)), ctx, st);
        let ptys = xa_tr_values_tys(nth(1, rp), tps, ctx);
        let benv = if al_truthy(&(xa_proper_list_p(bnds))) {
            xa_tr_bind_params_env(bnds, ptys, env)
        } else {
            xa_tr_pat_env(vec![bnds], env)
        };
        let r = xa_tr_rw_body(tail(tail(args)), benv, tps, ctx, nth(2, rp), None);
        vec![cons(hd, cons(bnds, cons(nth(0, rp), nth(0, r)))), nth(1, r), nth(2, r)]
    }
}

/// Rewrites `__xa_uniq`, instantiating its quoted type annotation inside a specialization or normalizing any
/// associated-type projection it carries, and failing closed if an unresolved projection remains.
pub fn xa_tr_rw_uniq(hd: Val, args: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    if al_truthy(&(xa_mty_marker_spec(args))) {
        xa_tr_rw_mty_marker(hd, args, env, tps, ctx, st)
    } else {
        xa_tr_rw_uniq_ann(hd, args, env, tps, ctx, st)
    }
}

/// Rewrites a Wave-T18 pattern marker: the quoted spec gets the specialization's substitution (types inside type
/// patterns), the wrapped code is rewritten, and the local inferencer learns the binder's type from the spec.
pub fn xa_tr_rw_mty_marker(hd: Val, args: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let spec = xa_mty_marker_spec(args);
    let sub = xa_tr_sub_of(tps);
    let nspec = (if al_truthy(&(sub)) { xa_trat_subst_sub(spec, sub) } else { spec });
    let r = xa_tr_rw_expr(nth(1, args), env, xa_trmp_want_clear(tps), ctx, st);
    vec![
        vec![hd, None, nth(0, r), None, vec![sym("quote"), nspec]],
        xa_tr_mty_ty(nspec, nth(1, r), env),
        nth(2, r)
    ]
}

/// Raw type the local inferencer gives a marker: a type pattern's type (the wrapped type for `any`), the
/// non-`nil` part for `__xa_nn`, a single static descriptor's type for `__xa_msrc`, else the wrapped type.
pub fn xa_tr_mty_ty(spec: Val, ity: Val, env: Val) -> Val {
    let hd = head(spec).to_string();
    if (hd == "__xa_mty") {
        xa_tr_mty_clip(spec, ity)
    } else if (hd == "__xa_nn") {
        if (xa_mpat_hn(ity) == "?") {
            nth(1, ity)
        } else {
            ity
        }
    } else if (hd == "__xa_msrc") {
        if (pairp(tail(spec)) && tail(tail(spec)).is_none()) {
            xa_tr_sdx_ty(nth(1, spec), env)
        } else {
            None
        }
    } else if (hd == "__xa_many") {
        None
    } else {
        ity
    }
}

/// Raw type of a static descriptor (a variable, a type-pattern marker or a record field marker), else nil: the
/// marker path down to the root variable is collected, then applied innermost first.
pub fn xa_tr_sdx_ty(sdx: Val, env: Val) -> Val {
    xa_tr_sdx_path(sdx, None, env)
}

/// Collects the marker path of a descriptor (innermost step first) and types its root.
pub fn xa_tr_sdx_path(sdx: Val, ops: Val, env: Val) -> Val {
    let spec = if (pairp(sdx) && (head(sdx) == sym("__xa_uniq"))) {
        xa_mty_marker_spec(tail(sdx))
    } else {
        None
    };
    if (symbolp(sdx) && (!sdx.is_none())) {
        xa_tr_sdx_apply(ops, xa_tr_env_ty(sdx.to_string(), env))
    } else if spec.is_none() {
        None
    } else if (head(spec).to_string() == "__xa_mty") {
        xa_tr_sdx_path(nth(2, sdx), cons(spec, ops), env)
    } else if (head(spec).to_string() == "__xa_mfld") {
        xa_tr_sdx_path(nth(1, spec), cons(spec, ops), env)
    } else {
        None
    }
}

/// Applies collected descriptor steps to a root type.
pub fn xa_tr_sdx_apply(ops: Val, ty: Val) -> Val {
    if ops.is_none() {
        ty
    } else if (head(head(ops)).to_string() == "__xa_mty") {
        xa_tr_sdx_apply(tail(ops), xa_tr_mty_clip(head(ops), ty))
    } else {
        xa_tr_sdx_apply(tail(ops), xa_tr_field_ty(ty, (nth(2, head(ops))).to_string(), (nth(3, head(ops))).to_string()))
    }
}

/// Raw type of a type-pattern marker over a value of raw type `ity`: the pattern's type, or for `any` (a binder arm)
/// `ity` without its `?` once an earlier unguarded arm matched `nil`.
pub fn xa_tr_mty_clip(spec: Val, ity: Val) -> Val {
    if (symbolp(nth(1, spec)) && (string_downcase((nth(1, spec)).to_string()) == "any")).is_none() {
        nth(1, spec)
    } else if ((xa_mpat_hn(ity) == "?") && al_truthy(&(xa_mpat_member_equal_p(vec!["nil"], nth(2, spec))))) {
        nth(1, ity)
    } else {
        ity
    }
}

/// Raw type of field `k` (mode "req" / "opt" / "dflt") of a raw record or map type, else nil.
pub fn xa_tr_field_ty(ty: Val, k: Val, mode: Val) -> Val {
    if al_truthy(&(xa_rec_type_p(ty))) {
        let f = assoc(k, xa_rec_p_fields(xa_rec_parse(ty)));
        if f.is_none() {
            None
        } else if ((mode == "opt") && (nth(1, f)).is_none()) {
            vec![sym("?"), nth(2, f)]
        } else {
            nth(2, f)
        }
    } else if ((xa_mpat_hn(ty) == "map") && (xa_list_len(ty) == 3)) {
        if (mode == "opt") {
            vec![sym("?"), nth(2, ty)]
        } else {
            nth(2, ty)
        }
    } else {
        None
    }
}

/// Rewrites `__xa_uniq` with a quoted type annotation (see `xa-tr-rw-uniq`).
pub fn xa_tr_rw_uniq_ann(hd: Val, args: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let q0 = xa_nth_safe(2, args);
    let qq = (pairp(q0) && (symbolp(head(q0)) && ((head(q0).to_string() == "quote") && pairp(tail(q0)))));
    let sub = xa_tr_sub_of(tps);
    let qt = if al_truthy(&(qq)) {
        if al_truthy(&(sub)) {
            xa_trat_subst_sub(nth(1, q0), sub)
        } else {
            xa_trat_fix_ty(nth(1, q0), tps, ctx)
        }
    } else {
        None
    };
    let _up = if (al_truthy(&(qq)) && al_truthy(&(xa_trat_has_proj_p(qt, ctx)))) {
        panic!("{}", concat("Type error: cannot resolve associated type projection ", format_sexp(qt)))
    } else {
        true
    };
    let r = xa_trmp_rw_args_w(
        args,
        vec![None, (if al_truthy(&(qq)) { xa_trat_fix_ty(qt, tps, ctx) } else { None })],
        None,
        None,
        env,
        xa_trmp_want_clear(tps),
        ctx,
        st,
        None,
        None
    );
    let chg = if al_truthy(&(qq)) {
        (if al_truthy(&(sub)) { sub } else { xa_trat_has_proj_p(nth(1, q0), ctx) })
    } else {
        None
    };
    let q = (if al_truthy(&(chg)) { vec![sym("quote"), qt] } else { q0 });
    let ra = nth(0, r);
    let na = if al_truthy(&(chg)) {
        cons(head(ra), cons(nth(1, ra), cons(q, tail(tail(tail(ra))))))
    } else {
        ra
    };
    vec![
        cons(hd, na),
        (if al_truthy(&(qq)) { nth(1, q) } else { xa_nth_safe(1, nth(1, r)) }),
        nth(2, r)
    ]
}

/// Rewrites one compound form, dispatching the binding forms before ordinary calls.
pub fn xa_tr_rw_form(hd: Val, hn: Val, args: Val, e: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    if al_truthy(&(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
        vec![e, (if (hn == "quote") { xa_tr_quote_ty(args) } else { sym("vec") }), st]
    } else if al_truthy(&(xa_str_in(hn, "let", "let*", "par-let"))) {
        let seq = (hn == "let*");
        let rb = xa_tr_rw_bnds(head(args), env, env, seq, xa_trmp_want_clear(tps), ctx, st, None);
        let r = xa_tr_rw_body(tail(args), nth(1, rb), tps, ctx, nth(2, rb), None);
        vec![cons(hd, cons(nth(0, rb), nth(0, r))), nth(1, r), nth(2, r)]
    } else if (hn == "lambda") {
        xa_tr_rw_lambda(hd, args, env, tps, ctx, st)
    } else if al_truthy(&(xa_str_in(hn, "mv-let", "bind"))) {
        xa_tr_rw_bind(hd, args, e, env, tps, ctx, st)
    } else if (hn == "if") {
        let r = xa_trmp_rw_if_args(args, env, tps, ctx, st);
        vec![
            cons(hd, nth(0, r)),
            if (xa_list_len(args) == 3) {
                xa_tr_join_ty(nth(1, nth(1, r)), nth(2, nth(1, r)))
            } else {
                None
            },
            nth(2, r)
        ]
    } else if (hn == "cond") {
        let r = xa_tr_rw_cls(args, env, tps, ctx, st, None, None, true);
        vec![cons(hd, nth(0, r)), nth(1, r), nth(2, r)]
    } else if (hn == "case") {
        let rk = xa_tr_rw_expr(head(args), env, xa_trmp_want_clear(tps), ctx, st);
        let r = xa_tr_rw_case_cls(tail(args), xa_tr_case_tag_var(head(args)), env, tps, ctx, nth(2, rk), None);
        vec![cons(hd, cons(nth(0, rk), nth(0, r))), None, nth(1, r)]
    } else if (hn == "match") {
        let rk = xa_tr_rw_expr(head(args), env, xa_trmp_want_clear(tps), ctx, st);
        let r = xa_tr_rw_match_cls(tail(args), env, tps, ctx, nth(2, rk), None);
        vec![cons(hd, cons(nth(0, rk), nth(0, r))), None, nth(1, r)]
    } else if (hn == "recv-match") {
        let r = xa_tr_rw_match_cls(args, env, tps, ctx, st, None);
        vec![cons(hd, nth(0, r)), None, nth(1, r)]
    } else if al_truthy(&(xa_str_in(hn, "progn", "with-arena", "catch-return"))) {
        let r = xa_tr_rw_body(args, env, tps, ctx, st, None);
        vec![cons(hd, nth(0, r)), nth(1, r), nth(2, r)]
    } else if ((hn == "__xa_uniq") && al_truthy(&(xa_trdyn_mspec(args)))) {
        xa_trdyn_rw_marker(hd, args, st)
    } else if (hn == "__xa_uniq") {
        xa_tr_rw_uniq(hd, args, env, tps, ctx, st)
    } else if ((hn == "pack-dyn") && al_truthy(&(xa_trdyn_pack_form_p(cons(hd, args))))) {
        xa_trdyn_rw_pack(args, env, tps, ctx, st)
    } else {
        xa_tr_rw_call(hn, e, env, tps, ctx, st)
    }
}

/// Receiver type of an integer literal during trait dispatch, matching `xa-typ-int-lit-type` exactly: a 61-bit
/// fixnum is `i64`; a BigInt literal still inside the signed 64-bit window stays unknown, because the
/// `allowbig` codegen path legitimately takes one where an `i64` is declared; anything wider is the exact
/// `int`, so `(sq 1000000000000000000000000)` dispatches to `(impl (Dbl int) ...)` instead of failing to infer
/// a receiver at all.
pub fn xa_tr_lit_ty(e: Val) -> Val {
    if al_truthy(&(xa_fixnum_fits(e))) {
        sym("i64")
    } else if ((e >= -9223372036854775808) && (e <= 9223372036854775807)) {
        None
    } else {
        sym("int")
    }
}

/// Rewrites one expression, returning `(rewritten-form inferred-type state)`.
pub fn xa_tr_rw_expr(e: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    if e.is_none() {
        vec![e, None, st]
    } else if stringp(e) {
        vec![e, sym("str"), st]
    } else if f64p(e) {
        vec![e, sym("f64"), st]
    } else if numberp(e) {
        vec![e, xa_tr_lit_ty(e), st]
    } else if symbolp(e) {
        let s = string_downcase(e.to_string());
        if (al_truthy(&(xa_sb_has_p(concat("m:", s), ctx))) && (xa_tr_env_has_p(s, env)).is_none()) {
            panic!("{}", concat("Unbound variable: ", s));
        } else {
            vec![e, (if (s == "t") { sym("bool") } else { xa_tr_env_ty(s, env) }), st]
        }
    } else if pairp(e).is_none() {
        vec![e, None, st]
    } else if symbolp(head(e)).is_none() {
        let r = xa_tr_rw_args(e, env, tps, ctx, st, None, None);
        vec![nth(0, r), None, nth(2, r)]
    } else {
        xa_tr_rw_form(head(e), string_downcase(head(e).to_string()), tail(e), e, env, tps, ctx, st)
    }
}

/// Validates a `(a Trait ...)` constraint list and returns its trait names.
pub fn xa_tr_cnames(xs: Val, fname: Val, nm: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(xs) && symbolp(head(xs)) && head(xs).is_none().is_none()) {
        xa_tr_cnames(tail(xs), fname, nm, cons(head(xs).to_string(), acc))
    } else {
        panic!("{}", concat("Type error: invalid trait constraint on type parameter ", concat(nm, concat(" of ", fname))));
    }
}

/// Collects the trait-constrained type parameters of one `def` header in declaration order.
pub fn xa_tr_hdr_cparams(ps: Val, fname: Val, acc: Val) -> Val {
    if (pairp(ps).is_none() || al_truthy(&(xa_trmp_kw_p(head(ps))))) {
        reverse(acc)
    } else if pairp(head(ps)) {
        xa_tr_hdr_cparams(tail(ps), fname, cons(
            cons(
                string_downcase(head(head(ps)).to_string()),
                xa_tr_cnames(tail(head(ps)), fname, head(head(ps)).to_string(), None)
            ),
            acc
        ))
    } else {
        xa_tr_hdr_cparams(tail(ps), fname, acc)
    }
}

/// Fails closed when a constraint names a trait the program never declared.
pub fn xa_tr_chk_traits(traits: Val, nm: Val, fname: Val, ctx: Val) -> Val {
    if traits.is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(concat("t:", string_downcase(head(traits))), ctx))) {
        xa_tr_chk_traits(tail(traits), nm, fname, ctx)
    } else {
        panic!("{}", concat("Type error: unknown trait ", concat(head(traits), concat(" in constraint on type parameter ", concat(nm, concat(" of ", fname))))));
    }
}

/// Validates every constraint of one constrained generic header.
pub fn xa_tr_chk_cparams(cps: Val, fname: Val, ctx: Val) -> Val {
    if cps.is_none() {
        true
    } else {
        let _c = xa_tr_chk_traits(tail(head(cps)), head(head(cps)), fname, ctx);
        xa_tr_chk_cparams(tail(cps), fname, ctx)
    }
}

/// Bounds of one constrained type parameter with the transitive supertraits of each declared bound appended, so
/// a `(a Ord)` parameter of a generic whose trait declares `:super (Eq a)` also carries `Eq`: its body may call
/// a supertrait method on `a` directly and pass `a` on to a generic constrained by the supertrait alone.
pub fn xa_tr_close_bounds(traits: Val, ctx: Val) -> Val {
    xa_tr_close_bounds_loop(traits, ctx, reverse(traits))
}

/// Appends the supertrait closure of each declared bound onto the reversed bound list.
pub fn xa_tr_close_bounds_loop(todo: Val, ctx: Val, acc: Val) -> Val {
    if todo.is_none() {
        reverse(acc)
    } else {
        xa_tr_close_bounds_loop(tail(todo), ctx, xa_tr_push_supers(xa_tr_all_supers(string_downcase(head(todo)), ctx), ctx, acc))
    }
}

/// Pushes one supertrait closure onto a reversed bound list, skipping the traits it already names.
pub fn xa_tr_push_supers(ss: Val, ctx: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        xa_tr_push_supers(tail(ss), ctx, if al_truthy(&(xa_tr_eff_member_p(head(ss), xa_tr_low_list(acc, None)))) {
            acc
        } else {
            cons(xa_tr_trait_disp(head(ss), ctx), acc)
        })
    }
}

/// Closes the bounds of every constrained type parameter of one generic header under supertraits.
pub fn xa_tr_cps_with_supers(cps: Val, ctx: Val, acc: Val) -> Val {
    if cps.is_none() {
        reverse(acc)
    } else {
        xa_tr_cps_with_supers(tail(cps), ctx, cons(cons(head(head(cps)), xa_tr_close_bounds(tail(head(cps)), ctx)), acc))
    }
}

/// Records one definition as either a constrained generic template or a plain callable signature. Slot 11 keeps
/// the header's effect parameters, which `xa-parse-fn-hdr` reports apart from the type parameters of slot 10 and
/// which every specialization must re-declare for its own `!e` capability spec to parse. A method template of a
/// parameterized impl is always recorded as a template, even when the impl constrains none of its type
/// parameters, so one worklist monomorphizes constrained and unconstrained blanket impls alike.
pub fn xa_tr_add_sig(f: Val, ctx: Val) -> Val {
    let hdr = nth(1, f);
    let hi = xa_parse_fn_hdr(hdr, "Function error");
    let fname = nth(0, hi);
    let alltp = nth(2, hi);
    let eps = nth(3, hi);
    let tpset = xa_str_list_to_avl(alltp, None);
    let cps0 = (if pairp(hdr) { xa_tr_hdr_cparams(tail(hdr), fname, None) } else { None });
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let ret = (if al_truthy(&(nth(0, sig))) { nth(1, sig) } else { None });
    let _c = xa_tr_chk_cparams(cps0, fname, ctx);
    let _sh = xa_tref_chk_shorthand(cps0, fname, ctx);
    let gc = if (al_truthy(&(xa_tr_bimpl_name_p(fname))) &&
            (if pairp(hdr) { xa_trmp_split_where(tail(hdr)) } else { None }).is_none()) {
        vec![cps0, None, None]
    } else {
        xa_trmp_generic_cons(hdr, fname, alltp, cps0, nth(2, f), ret, ctx)
    };
    let cps1 = head(gc);
    if (cps1.is_none() && xa_tr_bimpl_name_p(fname).is_none()) {
        xa_avl_put(
            concat("f:", fname),
            vec![nth(2, f), (if al_truthy(&(xa_tr_ty_open_p(ret, tpset))) { None } else { ret }), tpset, ret],
            ctx
        )
    } else {
        xa_avl_put(
            concat("g:", fname),
            vec![
                head(f),
                hdr,
                nth(2, f),
                nth(0, sig),
                nth(1, sig),
                nth(2, sig),
                nth(3, sig),
                nth(4, sig),
                xa_tr_cps_with_supers(cps1, ctx, None),
                tpset,
                alltp,
                eps,
                nth(1, gc),
                nth(2, gc),
                xa_tref_hdr_econs(hdr, eps, fname, ctx)
            ],
            ctx
        )
    }
}

/// Collects every definition signature of the expanded program before monomorphization runs, reading a definition
/// left wrapped by module flattening through its `__xa_mod_top` wrapper, and records macro and FFI import names
/// (`x:`) so no trait method can take one.
pub fn xa_tr_collect_sigs(forms: Val, ctx: Val) -> Val {
    if forms.is_none() {
        ctx
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(f0)) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        let hn = (if (pairp(f) && symbolp(head(f))) { string_downcase(head(f).to_string()) } else { "" });
        if (al_truthy(&(xa_str_in(hn, "defun", "defun-local", "def", "def-"))) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            xa_tr_collect_sigs(tail(forms), xa_tr_add_sig(f, ctx))
        } else if (al_truthy(&(xa_str_in(hn, "defmacro", "extern-c"))) &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            (!((nth(1, f)).is_none()))) {
            xa_tr_collect_sigs(tail(forms), xa_avl_put(concat("x:", string_downcase((nth(1, f)).to_string())), true, ctx))
        } else {
            xa_tr_collect_sigs(tail(forms), ctx)
        }
    }
}

/// Lowercase names of the top-level `defmacro` forms of a program.
pub fn xa_tr_macro_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        pairp(tail(head(forms))) &&
        (string_downcase(head(head(forms)).to_string()) == "defmacro") &&
        symbolp(nth(1, head(forms))) &&
        (!((nth(1, head(forms))).is_none()))) {
        xa_tr_macro_names(tail(forms), xa_avl_put(string_downcase((nth(1, head(forms))).to_string()), true, acc))
    } else {
        xa_tr_macro_names(tail(forms), acc)
    }
}

/// First `(method . trait)` of the top-level `trait` forms (and of the `__xa_trait_meta` records seeded from sibling
/// interfaces) whose method name is a user macro, or nil.
pub fn xa_tr_macro_hit(forms: Val, mset: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) && symbolp(head(head(forms))) && pairp(tail(head(forms)))) {
        let f = head(forms);
        let hn = string_downcase(head(f).to_string());
        let hit = (if ((hn == "trait") && pairp(nth(1, f)) && symbolp(head(nth(1, f)))) { xa_tr_macro_hit_ms(tail(tail(f)), string_downcase((head(nth(1, f))).to_string()), mset, None) } else { (if (al_truthy(&(xa_str_in(hn, "__xa_trait_meta", "__xa_trait_meta2"))) &&
            pairp(tail(tail(tail(tail(f))))) &&
            stringp(nth(1, f))) { xa_tr_macro_hit_ms(xa_append_fast(nth(4, f), xa_nth_safe(6, f)), nth(1, f), mset, true) } else { None }) });
        if hit.is_none() {
            xa_tr_macro_hit(tail(forms), mset)
        } else {
            hit
        }
    } else {
        xa_tr_macro_hit(tail(forms), mset)
    }
}

/// First method of one trait's method list (source signatures, or metadata tuples when `meta`) named like a macro.
pub fn xa_tr_macro_hit_ms(ms: Val, tlow: Val, mset: Val, meta: Val) -> Val {
    if pairp(ms).is_none() {
        None
    } else {
        let m = head(ms);
        let nm = (if (al_truthy(&(meta)) && pairp(m) && stringp(head(m))) { string_downcase(head(m)) } else { (if (meta.is_none() &&
            al_truthy(&(xa_trmp_assoc_entry_p(m))) &&
            pairp(tail(m)) &&
            symbolp(nth(1, m))) { string_downcase((nth(1, m)).to_string()) } else { (if (meta.is_none() && pairp(m) && symbolp(head(m)) && (!head(m).is_none())) { string_downcase(head(m).to_string()) } else { None }) }) });
        if (al_truthy(&(nm)) && al_truthy(&(xa_sb_has_p(nm, mset)))) {
            cons(nm, tlow)
        } else {
            xa_tr_macro_hit_ms(tail(ms), tlow, mset, meta)
        }
    }
}

/// Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is in `mset`.
pub fn xa_tr_chk_macro_set(forms: Val, ifm: Val, mset: Val) -> Val {
    if mset.is_none() {
        true
    } else {
        let hit = xa_tr_macro_hit((if ifm.is_none() { forms } else { xa_append_fast(forms, ifm) }), mset);
        if hit.is_none() {
            true
        } else {
            panic!("{}", concat("Trait error: method ", concat(head(hit), concat(" of trait ", concat(tail(hit), concat(" collides with the definition of ", concat(head(hit), " in this unit")))))));
        }
    }
}

/// Rejects a trait method named like a user macro before user macros are expanded and stripped: the macro would
/// silently rewrite every call of the method (and, through a seeded trait, a sibling unit's method) into its
/// expansion. Runs on the forms `xa-expand-user-macros-if` receives, with the sibling interface's metadata.
pub fn xa_tr_chk_macro_collide(forms: Val, ifm: Val) -> Val {
    xa_tr_chk_macro_set(forms, ifm, xa_tr_macro_names(forms, None))
}

/// Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is bound by an
/// unqualified top-level `(import ...)` in `unqual` (`name -> (mod . "mod/name")`).
pub fn xa_tr_chk_unqual_imports(forms: Val, ifm: Val, unqual: Val) -> Val {
    if unqual.is_none() {
        true
    } else {
        let hit = xa_tr_macro_hit((if ifm.is_none() { forms } else { xa_append_fast(forms, ifm) }), unqual);
        if hit.is_none() {
            true
        } else {
            let uhit = xa_avl_get(head(hit), unqual);
            let qn = (if uhit.is_none() { head(hit) } else { tail(tail(uhit)) });
            panic!("{}", concat("Trait error: method ", concat(head(hit), concat(" of trait ", concat(tail(hit), concat(" collides with imported ", concat(qn, " in this unit")))))));
        }
    }
}

/// Fails closed when a trait method takes the name of a definition, macro or FFI import of this unit (generated
/// struct and ADT helpers included), or a builtin, module-qualified or reserved name. A trait seeded from a
/// sibling unit's interface is checked as well: calls resolve by head name, so such a method would silently
/// capture every call of the existing function in this unit, a private `def-` helper or a builtin alike.
pub fn xa_tr_chk_collisions(ks: Val, ctx: Val) -> Val {
    if ks.is_none() {
        true
    } else if ((head(ks).len() > 2) &&
        ((&head(ks)[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "m:")) {
        let nm = (&head(ks)[2..head(ks).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let tlow = tail(xa_avl_get(head(ks), ctx));
        if (xa_tr_qual_name_ok_p(nm).is_none() ||
            al_truthy(&(xa_tr_reserved_name_p(nm))) ||
            al_truthy(&(xa_tr_builtin_name_p(xa_tr_base_name(nm))))) {
            panic!("{}", concat("Trait error: invalid method name ", concat(nm, concat(" in trait ", tlow))));
        } else if (al_truthy(&(xa_sb_has_p(concat("f:", nm), ctx))) ||
            al_truthy(&(xa_sb_has_p(concat("g:", nm), ctx))) ||
            al_truthy(&(xa_sb_has_p(concat("x:", nm), ctx)))) {
            panic!("{}", concat("Trait error: method ", concat(nm, concat(" of trait ", concat(tlow, concat(" collides with the definition of ", concat(nm, " in this unit")))))));
        } else {
            xa_tr_chk_collisions(tail(ks), ctx)
        }
    } else {
        xa_tr_chk_collisions(tail(ks), ctx)
    }
}

/// Splits a declared return spec into `(type . refinement-predicate)`: a two-element `(T pred)` whose predicate
/// mentions `result` or starts with a comparison or type predicate (the shapes `xa-split-ret-refinement-tp` reads as
/// refinements) yields its predicate; any other spec yields `(spec . nil)`.
pub fn xa_tr_split_ret(rawret: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_proper_list_p(rawret))) &&
        pairp(tail(rawret)) &&
        tail(tail(rawret)).is_none() &&
        pairp(nth(1, rawret)) &&
        symbolp(head(rawret)) &&
        (!head(rawret).is_none()) &&
        (xa_str_in(string_downcase(head(rawret).to_string()), "values", "fn", "struct", "?", "tuple")).is_none() &&
        (al_truthy(&(xa_ret_mentions_result_p(nth(1, rawret)))) ||
            al_truthy(&(xa_ret_pred_head_p(nth(1, rawret)))))) {
        cons(head(rawret), nth(1, rawret))
    } else {
        cons(rawret, None)
    }
}

/// Rewrites the refinement predicate of every `(x T pred)` parameter under the parameter environment, so a trait
/// call inside an inline refinement resolves like one in the body.
pub fn xa_tr_rw_prefs(ps: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        vec![reverse(acc), st]
    } else {
        let p = head(ps);
        if (pairp(p) && al_truthy(&(xa_proper_list_p(p))) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            let r = xa_tr_rw_expr(nth(2, p), env, tps, ctx, st);
            xa_tr_rw_prefs(tail(ps), env, tps, ctx, nth(2, r), cons(cons(head(p), cons(nth(1, p), cons(nth(0, r), tail(tail(tail(p)))))), acc))
        } else {
            xa_tr_rw_prefs(tail(ps), env, tps, ctx, st, cons(p, acc))
        }
    }
}

/// Rewrites the leading `requires` / `ensures` / `decreases` clauses of a definition body, an `ensures` clause seeing
/// `result` at the declared return type through `renv`; returns `(clauses remaining-body state)`.
pub fn xa_tr_rw_ctrs(body: Val, env: Val, renv: Val, tps: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if (pairp(body) &&
        pairp(head(body)) &&
        symbolp(head(head(body))) &&
        (!head(head(body)).is_none()) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(body)).to_string()), "requires", "ensures", "decreases")))) {
        let c = head(body);
        let r = xa_tr_rw_args(tail(c), (if (string_downcase(head(c).to_string()) == "ensures") { renv } else { env }), tps, ctx, st, None, None);
        xa_tr_rw_ctrs(tail(body), env, renv, tps, ctx, nth(2, r), cons(cons(head(c), nth(0, r)), acc))
    } else {
        vec![reverse(acc), body, st]
    }
}

/// Rewrites a definition's signature and body: parameter refinements, the return refinement `rpred` and the leading
/// contract clauses (both seeing `result` at the declared return type `rty`), then the body. Returns
/// `(params return-predicate body state)`.
pub fn xa_tr_rw_sig_body(ps: Val, body: Val, env: Val, rty: Val, rpred: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let pr = xa_tr_rw_prefs(ps, env, tps, ctx, st, None);
    let renv = xa_avl_put("result", rty, env);
    let rr = if rpred.is_none() {
        vec![None, None, nth(1, pr)]
    } else {
        xa_tr_rw_expr(rpred, renv, tps, ctx, nth(1, pr))
    };
    let cr = xa_tr_rw_ctrs(body, env, renv, tps, ctx, nth(2, rr), None);
    let br = xa_tr_rw_body(nth(1, cr), env, xa_trmp_want_put(tps, xa_trat_fix_ty(rty, tps, ctx)), ctx, nth(2, cr), None);
    vec![nth(0, pr), nth(0, rr), xa_append_fast(nth(0, cr), nth(0, br)), nth(2, br)]
}

/// Rewrites one ordinary definition under its parameter environment: inline refinements, contracts and body.
pub fn xa_tr_rw_def(f: Val, hi: Val, ctx: Val, st: Val) -> Val {
    let ps = nth(2, f);
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let spl = (if al_truthy(&(nth(0, sig))) { xa_tr_split_ret(nth(1, sig)) } else { cons(None, None) });
    let r = xa_tr_rw_sig_body(ps, nth(4, sig), xa_tr_params_env(ps, None), head(spl), tail(spl), xa_trmp_def_tps(nth(0, hi), xa_str_list_to_avl(nth(2, hi), None), ctx), ctx, st);
    let ret = (if tail(spl).is_none() { nth(1, sig) } else { vec![head(spl), nth(1, r)] });
    let tail_2 = (if al_truthy(&(nth(2, sig))) { cons(nth(3, sig), nth(2, r)) } else { nth(2, r) });
    let full = (if al_truthy(&(nth(0, sig))) { cons(sym("->"), cons(ret, tail_2)) } else { tail_2 });
    vec![cons(head(f), cons(nth(1, f), cons(nth(0, r), full))), nth(3, r)]
}

/// Builds one monomorphized instance of a constrained generic, rewriting its body at the bound types. The
/// specialized header keeps the unconstrained type parameters and every effect parameter of the template, so a
/// `!e` capability spec carried over from the template still names a declared effect variable. The body is
/// walked with the concrete substitution in `tps`, so its local `let`, `lambda`, `bind` and `__xa_uniq`
/// annotations are instantiated as well as its header. An instance of a parameterized impl's method template
/// carries its own complete substitution, which binds every type parameter of the template and leaves none
/// abstract in the generated helper.
pub fn xa_tr_make_spec(it: Val, ctx: Val, st: Val) -> Val {
    let fnlow = nth(0, it);
    let g = tail(xa_avl_get(concat("g:", fnlow), ctx));
    let cps = nth(8, g);
    let benv = xa_nth_safe(4, it);
    let tyenv = xa_trmp_spec_env(
        if benv.is_none() {
            xa_tr_bind_cps(cps, nth(2, it), None)
        } else {
            xa_trdyn_unmark_env(nth(10, g), benv)
        },
        ctx
    );
    let rest = if benv.is_none() {
        xa_tr_free_tps(nth(10, g), cps, None)
    } else {
        xa_trdyn_marked_vars(nth(10, g), benv, None)
    };
    let effenv = xa_tref_spec_effenv(xa_nth_safe(14, g), xa_tref_bang_names(nth(11, g), None), tyenv, fnlow, ctx);
    let gp = xa_tref_spec_parts(g, effenv);
    let hps = xa_append_fast(
        xa_tr_syms(rest, None),
        xa_tr_eff_syms(xa_tref_undet(nth(11, g), effenv, None), None)
    );
    let nps = xa_tr_subst_params(nth(0, gp), tyenv, None);
    let nhdr = if hps.is_none() {
        string_to_symbol(nth(1, it))
    } else {
        cons(string_to_symbol(nth(1, it)), hps)
    };
    let spl = (if al_truthy(&(nth(3, g))) { xa_tr_split_ret(nth(1, gp)) } else { cons(None, None) });
    let rty = xa_trat_subst_sub(head(spl), tyenv);
    let r = xa_tr_rw_sig_body(nps, nth(3, gp), xa_tr_params_env(nps, None), rty, tail(spl), xa_trmp_spec_tps(fnlow, g, tyenv, xa_str_list_to_avl(rest, None), ctx), ctx, vec![nth(0, st), nth(1, st), nth(3, it)]);
    let ret = (if tail(spl).is_none() { rty } else { vec![rty, nth(1, r)] });
    let tail_2 = if (al_truthy(&(nth(5, g))) && (xa_tref_pure_sym_p(nth(2, gp))).is_none()) {
        cons(nth(2, gp), nth(2, r))
    } else {
        nth(2, r)
    };
    let full = (if al_truthy(&(nth(3, g))) { cons(sym("->"), cons(ret, tail_2)) } else { tail_2 });
    let st2 = nth(3, r);
    cons(cons(nth(0, g), cons(nhdr, cons(nth(0, r), full))), vec![nth(0, st2), nth(1, st2), nth(2, st)])
}

/// Lowercase trait bounds of one type parameter of a template, or `t` when the template leaves it unconstrained.
pub fn xa_tr_bounds_of(nm: Val, cps: Val) -> Val {
    if cps.is_none() {
        true
    } else if (nm == head(head(cps))) {
        xa_tr_low_list(tail(head(cps)), None)
    } else {
        xa_tr_bounds_of(nm, tail(cps))
    }
}

/// Lowercases every name of a list.
pub fn xa_tr_low_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_tr_low_list(tail(xs), cons(string_downcase(head(xs)), acc))
    }
}

/// Maps every type parameter of a template to its bounds for the abstract-mode rewriter.
pub fn xa_tr_abs_tps(alltp: Val, cps: Val, acc: Val) -> Val {
    if alltp.is_none() {
        acc
    } else {
        xa_tr_abs_tps(tail(alltp), cps, xa_avl_put(head(alltp), xa_tr_bounds_of(head(alltp), cps), acc))
    }
}

/// Builds the abstract check copy `<fn>__xat__chk` of a constrained generic template: the template with its type
/// variables kept abstract (constraints dropped) and its body rewritten in abstract mode, where a trait call on a
/// type variable must be covered by that variable's bounds and becomes a typed stub, and a constrained generic
/// call checks its constraints and calls the callee's own check copy. Emitted as a private definition, the copy
/// is typechecked and capability-checked like any dead code, so a template is checked even when nothing calls
/// it, while the tree shaker drops the copy from the binary; nothing ever calls it.
pub fn xa_tr_make_chk(fnlow: Val, ctx: Val, st: Val) -> Val {
    let g = tail(xa_avl_get(concat("g:", fnlow), ctx));
    let alltp = nth(10, g);
    let ab = xa_trmp_chk_tps(fnlow, g, xa_avl_put(" ?abs", true, xa_tr_abs_tps(alltp, nth(8, g), None)), ctx);
    let tps = head(ab);
    let hps = xa_append_fast(xa_tr_syms(alltp, None), xa_append_fast(tail(ab), xa_tr_eff_syms(nth(11, g), None)));
    let nhdr = cons(string_to_symbol(xa_tr_chk_name(fnlow)), hps);
    let ps = xa_trmp_fix_params(nth(2, g), tps, ctx, None);
    let ret0 = xa_trat_fix_ty(nth(4, g), tps, ctx);
    let spl = (if al_truthy(&(nth(3, g))) { xa_tr_split_ret(ret0) } else { cons(None, None) });
    let r = xa_tr_rw_sig_body(ps, nth(7, g), xa_tr_params_env(ps, None), head(spl), tail(spl), tps, ctx, st);
    let ret = (if tail(spl).is_none() { ret0 } else { vec![head(spl), nth(1, r)] });
    let tail_2 = (if al_truthy(&(nth(5, g))) { cons(nth(6, g), nth(2, r)) } else { nth(2, r) });
    let full = (if al_truthy(&(nth(3, g))) { cons(sym("->"), cons(ret, tail_2)) } else { tail_2 });
    vec![cons(sym("defun-local"), cons(nhdr, cons(nth(0, r), full))), nth(3, r)]
}

/// Drains the specialization worklist, emitting each instance and queueing the ones it reaches.
pub fn xa_tr_drain(st: Val, ctx: Val, acc: Val) -> Val {
    if (nth(1, st)).is_none() {
        cons(reverse(acc), st)
    } else {
        let it = head(nth(1, st));
        let r = xa_tr_make_spec(it, ctx, vec![nth(0, st), tail(nth(1, st)), nth(2, st)]);
        xa_tr_drain(tail(r), ctx, cons(head(r), acc))
    }
}

/// Walks the top level, replacing each constrained generic template by its abstract check copy and rewriting
/// every other definition and expression; a form left wrapped by module flattening is rewritten inside its
/// `__xa_mod_top` wrapper the same way.
pub fn xa_tr_rw_top(forms: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if forms.is_none() {
        vec![reverse(acc), st]
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (al_truthy(&(xa_str_in(hn, "defun", "defun-local", "def", "def-"))) && pairp(tail(tail(f)))) {
                let hi = xa_parse_fn_hdr(nth(1, f), "Function error");
                let r = if al_truthy(&(xa_sb_has_p(concat("g:", nth(0, hi)), ctx))) {
                    xa_tr_make_chk(nth(0, hi), ctx, st)
                } else {
                    xa_tr_rw_def(f, hi, ctx, st)
                };
                xa_tr_rw_top(tail(forms), ctx, nth(1, r), cons(nth(0, r), acc))
            } else if al_truthy(&(xa_str_in(
                hn,
                "export",
                "extern-c",
                "export-c",
                "defmacro",
                "__xa_mod_priv_meta",
                "__xa_type_meta",
                "__xa_struct_meta",
                "__xa_data_meta"
            ))) {
                xa_tr_rw_top(tail(forms), ctx, st, cons(f, acc))
            } else if ((hn == "__xa_mod_top") && pairp(tail(tail(f)))) {
                let r = xa_tr_rw_top1(vec![nth(2, f)], ctx, st);
                xa_tr_rw_top(tail(forms), ctx, nth(1, r), cons(vec![sym("__xa_mod_top"), nth(1, f), head(nth(0, r))], acc))
            } else {
                let r = xa_tr_rw_expr(f, None, None, ctx, st);
                xa_tr_rw_top(tail(forms), ctx, nth(2, r), cons(nth(0, r), acc))
            }
        } else {
            xa_tr_rw_top(tail(forms), ctx, st, cons(f, acc))
        }
    }
}

/// Indirection keeping `xa-tr-rw-top` free of non-tail direct self-recursion.
pub fn xa_tr_rw_top1(forms: Val, ctx: Val, st: Val) -> Val {
    xa_tr_rw_top(forms, ctx, st, None)
}

/// Start index of the last `__xat_` marker of a generated name: the split point between `<fn>` and its suffix.
pub fn xa_tr_last_xat(s: Val, i: Val, best: Val) -> Val {
    let j = string_find(s, "__xat_", i);
    if (j < 0) {
        best
    } else {
        xa_tr_last_xat(s, (j + 1), j)
    }
}

/// Lowercase names of the module-qualified definitions the trait passes generated (the specializations and check
/// copy of a module's constrained generic): exactly the `__xat_` names containing `/`, since user code can bind
/// no `__xat_` name and an impl helper name never contains `/`.
pub fn xa_tr_gen_qual_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let nm = if (pairp(f) &&
                symbolp(head(f)) &&
                pairp(tail(f)) &&
                al_truthy(&(xa_str_in(string_downcase(head(f).to_string()), "defun", "defun-local", "def", "def-")))) {
            xa_tr_def_name(f)
        } else {
            None
        };
        xa_tr_gen_qual_names(tail(forms), if (al_truthy(&(nm)) && al_truthy(&(xa_tr_reserved_name_p(nm))) && (string_find(nm, "/", 0) >= 0)) {
            cons(nm, acc)
        } else {
            acc
        })
    }
}

/// Grants one module authorization slot per generated module-qualified name.
pub fn xa_tr_auth_counts(names: Val, ac: Val) -> Val {
    if names.is_none() {
        ac
    } else {
        xa_tr_auth_counts(tail(names), xa_mod_ac_inc(concat("fn:", head(names)), ac))
    }
}

/// Gives each generated module-qualified name the privacy of its template: a specialization or check copy of a
/// module-private generic stays private to that module.
pub fn xa_tr_auth_priv(names: Val, pm: Val) -> Val {
    if names.is_none() {
        pm
    } else {
        let nm = head(names);
        let tm = xa_avl_get(
            (&nm[0..xa_tr_last_xat(nm, 0, 0)] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            pm
        );
        xa_tr_auth_priv(tail(names), (if tm.is_none() { pm } else { xa_avl_put(nm, tail(tm), pm) }))
    }
}

/// Carries the owning module of every impl helper Pass A lowered into the module privacy map, under the
/// `__xat_own:<helper>` keys the enforcement pass reads. A key of that shape names no symbol a program can
/// reference, so it extends the map without changing what it says about any name.
pub fn xa_tr_own_privs(owners: Val, pm: Val) -> Val {
    if owners.is_none() {
        pm
    } else {
        xa_tr_own_privs(tail(owners), xa_avl_put(concat("__xat_own:", head(head(owners))), tail(head(owners)), pm))
    }
}

/// Rewrites the first module privacy record with the generated names authorized and every module impl helper's
/// owning module recorded.
pub fn xa_tr_auth_mod_loop(forms: Val, names: Val, owners: Val, done: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (done.is_none() && pairp(f) && (head(f) == sym("__xa_mod_priv_meta")) && pairp(tail(f))) {
            xa_tr_auth_mod_loop(tail(forms), names, owners, true, cons(
                vec![
                    sym("__xa_mod_priv_meta"),
                    xa_tr_auth_priv(names, xa_tr_own_privs(owners, nth(1, f))),
                    xa_tr_auth_counts(names, xa_nth_safe(2, f))
                ],
                acc
            ))
        } else {
            xa_tr_auth_mod_loop(tail(forms), names, owners, done, cons(f, acc))
        }
    }
}

/// Module flattening authorizes every `mod/name` definition it emits, and the enforcement pass rejects any other
/// one as forged. A constrained generic declared inside a `(module ...)` is specialized under its qualified
/// name, so the generated names are authorized here, keeping each owned by its module for privacy; the impl
/// helpers of a module's `(impl ...)` keep that module's privacy through their recorded owner, and `extra`
/// carries the same record for the helpers a module's parameterized impl was monomorphized into.
pub fn xa_tr_auth_mod(forms: Val, ctx: Val, extra: Val) -> Val {
    let names = xa_tr_gen_qual_names(forms, None);
    let owners = xa_append_fast(xa_tr_own_ks(xa_avl_keys_stk(vec![ctx], None), ctx, None), extra);
    if (names.is_none() && owners.is_none()) {
        forms
    } else {
        xa_tr_auth_mod_loop(forms, names, owners, None, None)
    }
}

/// The owning module of every specialization Pass B built from a module's parameterized impl, read back from
/// the `so:` keys of the worklist state. Such a helper is named only when its instance is queued, so its owner
/// is carried through the worklist rather than through the trait table.
pub fn xa_tr_spec_owner_ks(ks: Val, seen: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xa_tr_spec_owner_ks(tail(ks), seen, if ((k.len() > 3) &&
                ((&k[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "so:")) {
            cons(
                cons(
                    (&k[3..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    tail(xa_avl_get(k, seen))
                ),
                acc
            )
        } else {
            acc
        })
    }
}

/// Prepends `(nm . own)` to the impl-owner list, plus `((xa-tr-chk-name nm) . own)` for parameterized-impl
/// templates (`__xat_bimpl_*`) so their Pass B abstract check copies keep the impl or trait module's privacy.
pub fn xa_tr_own_ks_cons(nm: Val, own: Val, acc: Val) -> Val {
    let acc1 = cons(cons(nm, own), acc);
    if al_truthy(&(xa_tr_bimpl_name_p(nm))) {
        cons(cons(xa_tr_chk_name(nm), own), acc1)
    } else {
        acc1
    }
}

/// The impl helpers a module's impl lowered to, each paired with the module that wrote it, read back from the
/// `io:` keys of the trait table.
pub fn xa_tr_own_ks(ks: Val, ctx: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xa_tr_own_ks(tail(ks), ctx, if ((k.len() > 3) &&
                ((&k[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "io:")) {
            xa_tr_own_ks_cons((&k[3..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), tail(xa_avl_get(k, ctx)), acc)
        } else {
            acc
        })
    }
}

/// Pass B entry point: rejects trait methods that would capture an existing name, then direct dispatch, one
/// abstract check copy per template, and every reachable monomorphized instance, appended in order.
pub fn xa_tr_pass_b(forms: Val, ctx0: Val) -> Val {
    xa_tr_pass_b_x(forms, None, ctx0)
}

/// Pass B over `forms` with Wave-T14 templates imported from sibling units (`extra`): their signatures join the
/// table, so calls in `forms` instantiate them, but they are neither rewritten nor given a check copy here (the
/// defining unit checked them), and only the instances reached from this unit's code are emitted.
pub fn xa_tr_pass_b_x(forms00: Val, extra: Val, ctx0: Val) -> Val {
    let forms = xa_trxu_strip_tdefs(forms00);
    let ctx = xa_tr_collect_sigs((if extra.is_none() { forms } else { xa_append_fast(forms, extra) }), xa_tr_collect_dmetas(forms, ctx0));
    let _col = xa_tr_chk_collisions(xa_avl_keys_stk(vec![ctx], None), ctx);
    let _atc = xa_trat_chk_def_collisions(xa_avl_keys_stk(vec![ctx], None), ctx);
    let r = xa_tr_rw_top(forms, ctx, vec![None, None, 0], None);
    let d = xa_tr_drain(nth(1, r), ctx, None);
    let seen = nth(0, tail(d));
    let out = xa_append_fast(nth(0, r), xa_append_fast(head(d), xa_trdyn_thunk_forms(seen)));
    xa_tr_auth_mod((if extra.is_none() { out } else { xa_append_fast(out, xa_tgx_chk_stubs(out, extra, ctx)) }), ctx, xa_tr_spec_owner_ks(xa_avl_keys_stk(vec![seen], None), seen, None))
}

/// Seeds the macro table with a sibling module's `__xa_struct_meta` declaration for separate `.xao` compilation.
pub fn xa_mac_seed_struct_meta(f: Val, stbl: Val) -> Val {
    let nstr = nth(1, f);
    let nf = nth(2, f);
    let ftypes = (if pairp(tail(tail(tail(f)))) { nth(3, f) } else { None });
    let ntparams = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
    let tparams = (if pairp(tail(tail(tail(tail(tail(tail(f))))))) { nth(6, f) } else { None });
    let isf64raw = (if (ntparams == 0) { xa_typ_all_f64_fields_p(ftypes) } else { None });
    let isi64raw = if al_truthy(&(isf64raw)) {
        None
    } else {
        (if (ntparams == 0) { xa_typ_all_i64_fields_p(ftypes) } else { None })
    };
    let rk = (if al_truthy(&(isf64raw)) { sym("f64") } else { (if al_truthy(&(isi64raw)) { sym("i64") } else { None }) });
    let st1 = xa_avl_put(concat("__typ_decl:", nstr), vec![None, ntparams, tparams], stbl);
    let st2 = (if rk.is_none() { st1 } else { xa_avl_put(concat("__struct_raw:", nstr), rk, st1) });
    xa_avl_put(nstr, cons(string_to_symbol(concat("__struct_", nstr)), nf), st2)
}

/// Seeds the macro table with a sibling module's `__xa_data_meta` ADT tags and variants for separate `.xao` compilation,
/// failing closed when a different type already owns the same tag base (two units must never share a discriminant range).
pub fn xa_mac_seed_data_meta(f: Val, stbl: Val) -> Val {
    let tname = nth(1, f);
    let base = nth(2, f);
    let owner = xa_avl_get(concat("__data_base:", base.to_string()), stbl);
    let _bchk = if (owner.is_none() || (tail(owner) == tname)) {
        true
    } else {
        panic!("{}", concat("Data error: ADT tag base ", concat(base.to_string(), concat(" is shared by ", concat(tail(owner), concat(" and ", tname))))))
    };
    let vmeta = nth(3, f);
    let ntparams = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
    let tparams = (if pairp(tail(tail(tail(tail(tail(f)))))) { nth(5, f) } else { None });
    let rawvars = (if pairp(tail(tail(tail(tail(tail(tail(f))))))) { nth(6, f) } else { None });
    let __th_1 = stbl;
    let __th_2 = xa_avl_put(concat("__data_base:", base.to_string()), tname, __th_1);
    let __th_3 = xa_avl_put(
        concat("__data_type:", tname),
        vec![tname, base, vmeta, ntparams, tparams, rawvars],
        __th_2
    );
    let __th_4 = xa_avl_put(concat("__typ_decl:", tname), vec![true, ntparams, tparams], __th_3);
    xa_mac_data_put_vars(vmeta, tname, base, vmeta, __th_4)
}

/// Extracts the generic type-parameter list from either `__xa_struct_meta` or `__xa_data_meta`.
pub fn xa_mac_meta_tparams(f: Val) -> Val {
    if (head(f) == sym("__xa_struct_meta")) {
        if pairp(tail(tail(tail(tail(tail(tail(f))))))) {
            nth(6, f)
        } else {
            None
        }
    } else if pairp(tail(tail(tail(tail(tail(f)))))) {
        nth(5, f)
    } else {
        None
    }
}

/// Checks whether a qualified name `mod/base` belongs to a sibling module in `seed-mods` that does NOT export `base`.
pub fn xa_mac_seed_is_priv_p(nm: Val, seed_mods: Val) -> Val {
    if seed_mods.is_none() {
        None
    } else {
        let sl = xa_mod_last_slash(nm, 0, -1);
        if (sl <= 0) {
            None
        } else {
            let mhit = xa_avl_get((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), seed_mods);
            if mhit.is_none() {
                None
            } else {
                (xa_sb_has_p(
                    (&nm[(sl + 1)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    nth(0, tail(mhit))
                )).is_none()
            }
        }
    }
}

/// Filters a sibling `__xa_data_meta` variant list to exclude module-private variants before registering `__data_var:` pattern heads.
pub fn xa_mac_seed_pub_vmeta(vmeta: Val, seed_mods: Val, acc: Val) -> Val {
    if vmeta.is_none() {
        reverse(acc)
    } else {
        let ent = head(vmeta);
        let vname = string_downcase(head(ent));
        xa_mac_seed_pub_vmeta(tail(vmeta), seed_mods, (if al_truthy(&(xa_mac_seed_is_priv_p(vname, seed_mods))) { acc } else { cons(ent, acc) }))
    }
}

/// Registers a sibling `__xa_data_meta` into `stbl` while omitting module-private variants from pattern matching,
/// failing closed when a different type already owns the same tag base.
pub fn xa_mac_seed_data_meta_vis(f: Val, seed_mods: Val, stbl: Val) -> Val {
    let tname = string_downcase(nth(1, f));
    let base = nth(2, f);
    let owner = xa_avl_get(concat("__data_base:", base.to_string()), stbl);
    let _bchk = if (owner.is_none() || (tail(owner) == tname)) {
        true
    } else {
        panic!("{}", concat("Data error: ADT tag base ", concat(base.to_string(), concat(" is shared by ", concat(tail(owner), concat(" and ", tname))))))
    };
    let vmeta = nth(3, f);
    let ntparams = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
    let tparams = (if pairp(tail(tail(tail(tail(tail(f)))))) { nth(5, f) } else { None });
    let rawvars = (if pairp(tail(tail(tail(tail(tail(tail(f))))))) { nth(6, f) } else { None });
    let pub_vmeta = (if seed_mods.is_none() { vmeta } else { xa_mac_seed_pub_vmeta(vmeta, seed_mods, None) });
    let s0 = xa_avl_put(
        concat("__data_base:", base.to_string()),
        tname,
        xa_avl_put(
            concat("__data_type:", tname),
            vec![tname, base, vmeta, ntparams, tparams, rawvars],
            xa_avl_put(concat("__typ_decl:", tname), vec![true, ntparams, tparams], stbl)
        )
    );
    xa_mac_data_put_vars(pub_vmeta, tname, base, vmeta, s0)
}

/// Tail-recursive worker for `xa-mac-seed-metas` respecting sibling module export privacy from `seed-mods`.
pub fn xa_mac_seed_metas_loop(ms: Val, seed_mods: Val, stbl: Val, alltp: Val) -> Val {
    if ms.is_none() {
        xa_avl_put("__all_tparams", alltp, stbl)
    } else {
        let f = head(ms);
        if (pairp(f) && (head(f) == sym("__xa_struct_meta"))) {
            let nm = string_downcase(nth(1, f));
            let s1 = if al_truthy(&(xa_mac_seed_is_priv_p(nm, seed_mods))) {
                xa_avl_put(
                    concat("__typ_decl:", nm),
                    vec![
                        true,
                        (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 }),
                        xa_mac_meta_tparams(f)
                    ],
                    stbl
                )
            } else {
                xa_mac_seed_struct_meta(f, stbl)
            };
            xa_mac_seed_metas_loop(tail(ms), seed_mods, s1, xa_str_list_to_avl(xa_mac_meta_tparams(f), alltp))
        } else if (pairp(f) && (head(f) == sym("__xa_data_meta"))) {
            xa_mac_seed_metas_loop(tail(ms), seed_mods, xa_mac_seed_data_meta_vis(f, seed_mods, stbl), xa_str_list_to_avl(xa_mac_meta_tparams(f), alltp))
        } else if (pairp(f) && (head(f) == sym("__xa_data_base"))) {
            xa_mac_seed_metas_loop(tail(ms), seed_mods, xa_avl_put(concat("__data_base_pin:", string_downcase(nth(1, f))), nth(2, f), stbl), alltp)
        } else if al_truthy(&(xa_nt_meta_form_p(f))) {
            xa_mac_seed_metas_loop(tail(ms), seed_mods, xa_avl_put(concat("__typ_decl:", nth(1, f)), vec![None, nth(2, f), nth(3, f)], stbl), xa_str_list_to_avl(xa_nt_plain_tps(nth(3, f), None), alltp))
        } else {
            xa_mac_seed_metas_loop(tail(ms), seed_mods, stbl, alltp)
        }
    }
}

/// Populates an initial macro table and `__all_tparams` set from cross-module interface metadata forms. A linker
/// `(__xa_data_base "name" base)` pin records the whole-program tag base the unit's own `data name` must take.
pub fn xa_mac_seed_metas(ms: Val, stbl: Val, alltp: Val) -> Val {
    xa_nt_collect_bases(ms, xa_mac_seed_metas_loop(ms, xa_mod_ifm_mods(ms, None), stbl, alltp))
}

/// Runs macro expansion seeded with sibling-module `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` interfaces for
/// incremental `.xao` builds.
pub fn xa_expand_macros_seeded(forms0: Val, ifm: Val) -> Val {
    head(xa_expand_macros_seeded_x(forms0, ifm, None, None, None, None))
}

/// Seeded expansion returning `(forms . linked)`. With `plan-p` it also plans the unit's Wave-T14 templates
/// (`xa-tgx-plan`) and returns the private functions they call, which the unit must compile as linkable symbols;
/// the sibling templates `tgen` (`__xa_tgen_meta` records, never part of `ifm`) join Pass B (`xa-tgx-inject`), and the
/// `xif-sig` items of `sigs` give Pass B the result types of sibling functions (`xa-trxu-seed-sigs`).
pub fn xa_expand_macros_seeded_x(forms0: Val, ifm: Val, tgen: Val, privmap: Val, plan_p: Val, sigs: Val) -> Val {
    if (ifm.is_none() && tgen.is_none()) {
        xa_tgx_expand_plain(forms0, privmap, plan_p)
    } else if (xa_mac_top_needs_p(forms0).is_none() &&
        (xa_ta_has_alias_p(forms0, ifm)).is_none() &&
        xa_tr_needs_p(forms0).is_none() &&
        xa_tr_ifm_needs_p(ifm).is_none() &&
        tgen.is_none()) {
        cons(xa_nt_rw_forms(forms0, xa_mac_seed_metas(ifm, None, None)), None)
    } else {
        let pre = xa_expand_seeded_pre_b(forms0, ifm, (!tgen.is_none()));
        let res0 = head(pre);
        let pa = tail(pre);
        let lk = if (al_truthy(&(plan_p)) && al_truthy(&(pa))) {
            tail(xa_tgx_plan(res0, privmap, tail(pa)))
        } else {
            None
        };
        let imp = (if pa.is_none() { None } else { xa_tgx_inject(res0, ifm, tgen) });
        cons(
            xa_mod_enforce_privs_opts(
                if pa.is_none() {
                    res0
                } else {
                    xa_tr_pass_b_x(res0, imp, xa_trxu_seed_sigs(sigs, ifm, xa_trxu_seed_b(tgen, tail(pa))))
                },
                None
            ),
            lk
        )
    }
}

/// Seeded expansion up to (not including) trait Pass B: `(res0 . pa)`, with `pa` the Pass A result or nil;
/// `force` runs the trait passes even for a unit whose own forms and interface metas need none.
pub fn xa_expand_seeded_pre_b(forms0: Val, ifm: Val, force_2: Val) -> Val {
    let _pre = xa_mod_chk_privs_pre(forms0);
    let need = if al_truthy(&(force_2)) {
        force_2
    } else {
        al_or(xa_tr_needs_p(forms0), || xa_tr_ifm_needs_p(ifm))
    };
    let pa = if al_truthy(&(need)) {
        xa_tr_pass_a(forms0, xa_trat_refined_seed_into(forms0, xa_tr_seed_ctx(ifm, None)))
    } else {
        None
    };
    let forms = xa_trdyn_post_alias(
        xa_expand_type_aliases_if((if al_truthy(&(need)) { head(pa) } else { forms0 }), ifm),
        (if al_truthy(&(need)) { tail(pa) } else { None })
    );
    let seed = xa_mac_seed_metas(ifm, None, None);
    let alltp = {
        let h = xa_avl_get("__all_tparams", seed);
        if h.is_none() {
            None
        } else {
            tail(h)
        }
    };
    let st1 = xa_mac_collect_hdrs(forms, seed, alltp);
    let stbl = xa_trat_mac_assoc_map(pa, xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, st1)));
    cons(
        xa_mac_expand_top_loop(
            xa_nt_rw_forms(forms, stbl),
            stbl,
            cons(1, xa_mac_used_names(forms, None)),
            None
        ),
        pa
    )
}

/// Reserved stdlib names: a program may define xa-std-* only when it carries the
/// complete genuine stdlib itself (the compiler compiling its own sources).
/// Predicate testing whether a symbol name starts with the reserved `xa-std-` embedded-stdlib prefix.
pub fn xa_prep_std_name_p(s: Val) -> Val {
    let low = string_downcase(s);
    (
        (low.len() >= 7) &&
        ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
    )
}

/// Private embedded-stdlib entry points that library code (`lib/result.aln`) calls directly so a user override of the
/// public name (`pvec-len`, `pvec-ref`, `try-parse-lisp`) cannot hijack it; any reference embeds the stdlib.
pub fn xa_std_twin_name_p(nm: Val) -> Val {
    (
        (nm == "xa-pvec-ok-p") ||
        ((nm == "xa-pvec-len") || ((nm == "xa-pvec-ref") || (nm == "xa-std-parse-lisp-try")))
    )
}

/// Collects (as an AVL set) the lowercase names the embedded stdlib defines that are neither public API (users may
/// override `pvec-len`, `get-or`, ...) nor `xa-std-*` (guarded by the complete-stdlib rule): every private `xa-pvec-*`.
pub fn xa_prep_std_private_names(std: Val, acc: Val) -> Val {
    if std.is_none() {
        acc
    } else {
        let f = head(std);
        if (pairp(f) &&
            symbolp(head(f)) &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            al_truthy(&(xa_prep_def_head_p(string_downcase(head(f).to_string()))))) {
            let nm = string_downcase((nth(1, f)).to_string());
            xa_prep_std_private_names(tail(std), if (al_truthy(&(xa_pub_std_name_p(nm))) || al_truthy(&(xa_prep_std_name_p(nm)))) {
                acc
            } else {
                xa_avl_put(nm, true, acc)
            })
        } else {
            xa_prep_std_private_names(tail(std), acc)
        }
    }
}

/// Returns the first user top-level definition whose name is a private embedded-stdlib helper (which would replace
/// it for every stdlib caller, e.g. `xa-pvec-empty-node` hijacking `pvec-empty`), or nil.
pub fn xa_prep_first_private_def(forms: Val, priv_: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        let nm = if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        if ((!nm.is_none()) &&
            al_truthy(&(xa_prep_def_head_p(string_downcase(head(f).to_string())))) &&
            (!((xa_sb_has_p(string_downcase(nm.to_string()), priv_)).is_none()))) {
            nm.to_string()
        } else {
            xa_prep_first_private_def(tail(forms), priv_)
        }
    }
}

/// Recognizes top-level value/function definition heads (`defun`, `defun-local`, `def`, `def-`, `defvar`).
pub fn xa_prep_def_head_p(hn: Val) -> Val {
    (
        (hn == "defun") ||
        ((hn == "defun-local") || ((hn == "def") || ((hn == "def-") || (hn == "defvar"))))
    )
}

/// Collects all `xa-std-*` definitions written by user code into an AVL set for complete-stdlib verification.
pub fn xa_prep_user_std_defs(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        if (pairp(f) && symbolp(head(f))) {
            if (al_truthy(&(xa_prep_def_head_p(string_downcase(head(f).to_string())))) &&
                pairp(tail(f)) &&
                (!((xa_def_hdr_name(nth(1, f))).is_none())) &&
                al_truthy(&(xa_prep_std_name_p((xa_def_hdr_name(nth(1, f))).to_string())))) {
                xa_prep_user_std_defs(tail(forms), xa_avl_put(string_downcase((xa_def_hdr_name(nth(1, f))).to_string()), true, acc))
            } else {
                xa_prep_user_std_defs(tail(forms), acc)
            }
        } else {
            xa_prep_user_std_defs(tail(forms), acc)
        }
    }
}

/// Returns the first embedded-stdlib `xa-std-*` function missing from user code, or nil if the full stdlib is present.
pub fn xa_prep_std_missing(std: Val, defs: Val) -> Val {
    if std.is_none() {
        None
    } else {
        let f = head(std);
        if (pairp(f) && symbolp(nth(1, f)) && al_truthy(&(xa_prep_std_name_p((nth(1, f)).to_string())))) {
            if (xa_sb_has_p(string_downcase((nth(1, f)).to_string()), defs)).is_none() {
                (nth(1, f)).to_string()
            } else {
                xa_prep_std_missing(tail(std), defs)
            }
        } else {
            xa_prep_std_missing(tail(std), defs)
        }
    }
}

/// Finds the first user-defined `xa-std-*` symbol name to report in reserved-name diagnostics.
pub fn xa_prep_first_std_def(forms: Val) -> Val {
    if forms.is_none() {
        "xa-std-"
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        let nm = if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        if ((!nm.is_none()) &&
            al_truthy(&(xa_prep_def_head_p(string_downcase(head(f).to_string())))) &&
            al_truthy(&(xa_prep_std_name_p(nm.to_string())))) {
            nm.to_string()
        } else {
            xa_prep_first_std_def(tail(forms))
        }
    }
}

/// User programs may redefine builtin names (reverse, get, str, ...), including via generic headers
/// `(def (name tv...) ...)`. The embedded stdlib is compiled in the same namespace, so its calls to such
/// builtins are respelled __xa_b_<name> (always the real builtin) before it is parsed.
/// Collects builtin names redefined by user code so embedded-stdlib calls to them can be respelled `__xa_b_<name>`.
pub fn xa_prep_shadow_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        let nm = if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        if ((!nm.is_none()) &&
            al_truthy(&(xa_prep_def_head_p(string_downcase(head(f).to_string())))) &&
            xa_builtin_info(string_downcase(nm.to_string())).is_none().is_none()) {
            xa_prep_shadow_names(tail(forms), cons(string_downcase(nm.to_string()), acc))
        } else {
            xa_prep_shadow_names(tail(forms), acc)
        }
    }
}

/// Tests whether the byte following a candidate builtin name in stdlib source text is a Lisp token delimiter.
pub fn xa_prep_delim_p(txt: Val, e: Val) -> Val {
    if (e >= txt.len()) {
        true
    } else {
        let c = al_at(txt, e);
        ((c == 32) || ((c == 10) || ((c == 41) || (c == 9))))
    }
}

/// Rewrites all call-position occurrences of `(<builtin>` in embedded-stdlib source text to `(__xa_b_<builtin>`.
pub fn xa_prep_rename_loop(txt: Val, pat: Val, pos: Val, acc: Val) -> Val {
    let p = string_find(txt, pat, pos);
    if (p < 0) {
        xa_join_rev(cons((&txt[pos..txt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        let e = (p + pat.len());
        if al_truthy(&(xa_prep_delim_p(txt, e))) {
            xa_prep_rename_loop(txt, pat, e, cons(
                concat("(__xa_b_", (&pat[1..pat.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                cons((&txt[pos..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            ))
        } else {
            xa_prep_rename_loop(txt, pat, e, cons((&txt[pos..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        }
    }
}

/// Applies `__xa_b_` call-site renaming across embedded-stdlib source text for every user-shadowed builtin.
pub fn xa_prep_rename_all(txt: Val, names: Val) -> Val {
    if names.is_none() {
        txt
    } else {
        xa_prep_rename_all(xa_prep_rename_loop(txt, concat("(", head(names)), 0, None), tail(names))
    }
}

/// Embedded-stdlib call sites (and value refs like (apply vec ...)) that a user definition would otherwise
/// hijack are spelled __xa_b_<builtin>; they always resolve to the real builtin, never a user def.
pub fn xa_bi_alias_p(hname: Val) -> Val {
    (
        (hname.len() > 7) &&
        (
            (al_at(hname, 0) == 95) &&
            (
                (al_at(hname, 1) == 95) &&
                ((&hname[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")
            )
        )
    )
}

/// Strips the internal `__xa_b_` builtin-alias prefix when present to recover the canonical builtin name.
pub fn xa_bi_name(hname: Val) -> Val {
    if al_truthy(&(xa_bi_alias_p(hname))) {
        (&hname[7..hname.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        hname
    }
}

/// True when `nm` is bound by a top-level `(extern-c ...)` of this module (` ?extern_c:<name>` in the struct table
/// `st`). Lowering resolves such a name before any builtin of the same name (xa-air-l-plan-call-opts), as a call and
/// as a value, so every effect, capability and purity check must read it as a foreign function (`!ffi`), never as the
/// builtin it shadows. A `__xa_b_` alias is never an `extern-c` name, so it keeps the builtin, exactly as in lowering.
pub fn xa_extern_c_p(nm: Val, st: Val) -> Val {
    if (!st.is_none()) {
        if al_truthy(&(xa_sb_has_p(" ?has_extern_c", st))) {
            xa_sb_has_p(concat(" ?extern_c:", nm), st)
        } else {
            None
        }
    } else {
        None
    }
}

/// Literal substring replacement loop used to rewrite `(apply vec ` to `(apply __xa_b_vec ` in embedded stdlib text.
pub fn xa_prep_rename_sub_loop(txt: Val, pat: Val, rep: Val, pos: Val, acc: Val) -> Val {
    let p = string_find(txt, pat, pos);
    if (p < 0) {
        xa_join_rev(cons((&txt[pos..txt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        let e = (p + pat.len());
        xa_prep_rename_sub_loop(txt, pat, rep, e, cons(rep, cons((&txt[pos..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    }
}

/// Returns parsed embedded-stdlib forms, reparsing with `__xa_b_` aliases only when user code shadows a builtin.
pub fn xa_prep_std_forms(expanded: Val) -> Val {
    xa_prep_std_forms_sn(xa_prep_shadow_names(expanded, None))
}

/// Embedded-stdlib forms (xa-prep-std-forms) for the builtin names `names` user code shadows (xa-prep-shadow-names).
pub fn xa_prep_std_forms_sn(names: Val) -> Val {
    let std0 = if names.is_none() {
        xa_std_embedded_forms()
    } else {
        {
            let txt0 = xa_std_embedded_text();
            let txt1 = if al_truthy(&(xa_str_in_list_p("vec", names))) {
                xa_prep_rename_sub_loop(txt0, "(apply vec ", "(apply __xa_b_vec ", 0, None)
            } else {
                txt0
            };
            xa_std_parse_lisp(xa_prep_rename_all(txt1, names))
        }
    };
    cons(vec![sym("__xa_std_begin")], xa_append_fast(std0, vec![vec![sym("__xa_std_end")]]))
}

/// Cheap pre-filter for `xa-prep-check-reserved-std`: does any expanded top-level def name start with `xa-`?
pub fn xa_prep_has_xa_def_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        let nm = if (pairp(f) &&
                symbolp(head(f)) &&
                pairp(tail(f)) &&
                al_truthy(&(xa_prep_def_head_p(string_downcase(head(f).to_string()))))) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        let ns = (if nm.is_none() { "" } else { string_downcase(nm.to_string()) });
        if ((ns.len() >= 3) &&
            ((&ns[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-") &&
            (!(ns == "xa-cli-main"))) {
            true
        } else {
            xa_prep_has_xa_def_p(tail(forms))
        }
    }
}

/// Enforces the same private-stdlib and partial-`xa-std-*` reservation as `xa-prep-embed-std` even when
/// `embed` is nil (e.g. `air-m4b` / JIT fast paths that skip stdlib prepending).
pub fn xa_prep_check_reserved_std(expanded: Val) -> Val {
    if xa_prep_has_xa_def_p(expanded).is_none() {
        expanded
    } else {
        let defs = xa_prep_user_std_defs(expanded, None);
        let std = xa_std_embedded_forms();
        if defs.is_none() {
            let pdef = xa_prep_first_private_def(expanded, xa_prep_std_private_names(std, None));
            if pdef.is_none() {
                expanded
            } else {
                panic!("{}", concat("Reserved internal name: ", concat(pdef, " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")));
            }
        } else {
            let miss = xa_prep_std_missing(std, defs);
            if miss.is_none() {
                expanded
            } else {
                panic!("{}", concat("Reserved internal name: ", concat(xa_prep_first_std_def(expanded), concat(" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing ", concat(miss, ")")))));
            }
        }
    }
}

/// Prepends the embedded stdlib to expanded user forms (rejecting user redefinitions of its private helpers), or
/// validates a complete self-hosted stdlib when user defines `xa-std-*`.
pub fn xa_prep_embed_std(expanded: Val) -> Val {
    let defs = xa_prep_user_std_defs(expanded, None);
    let std = xa_prep_std_forms(expanded);
    if defs.is_none() {
        let pdef = xa_prep_first_private_def(expanded, xa_prep_std_private_names(std, None));
        if pdef.is_none() {
            xa_append_fast(std, expanded)
        } else {
            panic!("{}", concat("Reserved internal name: ", concat(pdef, " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")));
        }
    } else {
        let miss = xa_prep_std_missing(std, defs);
        if miss.is_none() {
            expanded
        } else {
            panic!("{}", concat("Reserved internal name: ", concat(xa_prep_first_std_def(expanded), concat(" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing ", concat(miss, ")")))));
        }
    }
}

/// Code handed to the compiler as DATA (xa-jit-sandbox / --eval-fast / daemon compile / --jit-aln forms parsed with the
/// stdlib parse-lisp) carries `#(...)` literals as real vector objects, whereas the file reader produces
/// (__xa_vec_lit ...) forms. Normalise them so a vector literal means the same thing on every path (quoted or not).
/// The same pass gives f64 literals (the readers return boxed f64 atoms for 1.5, -0.0, 1e5, ...) their meaning:
/// an f64 atom in code position becomes (quote <f64>) -- a boxed constant built once at init and typed "f64" -- an
/// f64 atom inside quoted data stays as is, and an f64 case key is a compile error (case keys compare with eq/equal
/// semantics that do not exist for floats; use if with f64= instead).
/// Visit kinds: 1 = code, 4 = quoted data, 5 = case clause, 6 = case key; frame kinds 2 / 3 rebuild a list / vec literal.
pub fn xa_nvl_has_vec_list(xs: Val, rem: Val) -> Val {
    if pairp(xs) {
        let hd = head(xs);
        let tl = tail(xs);
        if (vecp(hd) || f64p(hd)) {
            true
        } else if pairp(hd) {
            xa_nvl_has_vec_list(tl, cons(hd, rem))
        } else {
            xa_nvl_has_vec_list(tl, rem)
        }
    } else if (vecp(xs) || f64p(xs)) {
        true
    } else {
        xa_nvl_has_vec(rem)
    }
}

/// Fast-path scan detecting whether an AST contains any raw vector or f64 literal atoms needing normalization.
pub fn xa_nvl_has_vec(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if (!pairp(stk)) {
        (vecp(stk) || f64p(stk))
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            xa_nvl_has_vec_list(x, rem)
        } else if (vecp(x) || f64p(x)) {
            true
        } else {
            xa_nvl_has_vec(rem)
        }
    }
}

/// Pushes raw vector literal elements onto the normalization worklist in index order.
pub fn xa_nvl_push_vec_elems(v: Val, i: Val, mode: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_nvl_push_vec_elems(v, (i - 1), mode, cons(cons(mode, al_vec_ref(v, i)), acc))
    }
}

/// Collects proper list spine elements in reverse order for `xa-nvl-pk3` worklist pushing.
pub fn xa_nvl_rev_kids(x: Val, acc: Val) -> Val {
    if pairp(x) {
        xa_nvl_rev_kids(tail(x), cons(head(x), acc))
    } else {
        acc
    }
}

/// push the kids of list x (first kid ends on top); kid 0 gets visit kind ma, kid 1 mb, the rest mc
pub fn xa_nvl_pk3(rev: Val, i: Val, ma: Val, mb: Val, mc: Val, stk: Val) -> Val {
    if rev.is_none() {
        stk
    } else {
        let m = (if (i == 0) { ma } else { (if (i == 1) { mb } else { mc }) });
        xa_nvl_pk3(tail(rev), (i - 1), ma, mb, mc, cons(cons(m, head(rev)), stk))
    }
}

/// Counts the proper prefix length of a possibly dotted list during literal normalization.
pub fn xa_nvl_list_len(x: Val, n: Val) -> Val {
    if pairp(x) {
        xa_nvl_list_len(tail(x), (n + 1))
    } else {
        n
    }
}

/// Returns the terminal cdr (nil or dotted atom) of a list during literal normalization.
pub fn xa_nvl_list_tail(x: Val) -> Val {
    if pairp(x) {
        xa_nvl_list_tail(tail(x))
    } else {
        x
    }
}

/// Pops `n` normalized values off the value stack and conses them onto `acc` to rebuild a list or vector literal.
pub fn xa_nvl_pop_n(n: Val, vals: Val, acc: Val) -> Val {
    if (n == 0) {
        cons(acc, vals)
    } else {
        xa_nvl_pop_n((n - 1), tail(vals), cons(head(vals), acc))
    }
}

/// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
pub fn xa_nvl_same_p(a: Val, b: Val) -> Val {
    if al_eq(a, b) {
        true
    } else if (pairp(a) && pairp(b) && al_eq(head(a), head(b))) {
        xa_nvl_same_p(tail(a), tail(b))
    } else {
        None
    }
}

/// Normalizes an f64 atom: stays bare inside quotes and quasiquote templates, errors as a `case` key,
/// and wraps in `(quote <f64>)` in code.
pub fn xa_nvl_f64_atom(kind: Val, x: Val) -> Val {
    if ((kind == 4) || (kind >= 10)) {
        x
    } else if (kind == 6) {
        panic!("{}", "Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
    } else {
        vec![sym("quote"), x]
    }
}

/// Chooses element visit mode for a raw vector literal (`6` inside `case` keys, same depth inside quasiquote, `4` otherwise).
pub fn xa_nvl_vec_mode(kind: Val) -> Val {
    if (kind == 6) {
        kind
    } else if (kind >= 10) {
        kind
    } else {
        4
    }
}

/// visit modes of (kid0 kid1 kid2+) for a list visited with `kind` whose head symbol is hn
pub fn xa_nvl_modes(kind: Val, hn: Val) -> Val {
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

/// Schedules child normalization for a cons pair inside a quasiquote template (kind >= 10), keeping
/// `__xa_vec_lit` elements at `kind`, stepping depth on 1-arg `unquote`/`unquote-splicing`/`quasiquote`,
/// and walking ordinary pairs cons-by-cons so dotted tails and tail unquotes normalize accurately.
pub fn xa_nvl_visit_qq_pair(kind: Val, x: Val, stk: Val, vals: Val) -> Val {
    let hd = head(x);
    let tl = tail(x);
    let hn = (if symbolp(hd) { string_downcase(hd.to_string()) } else { "" });
    if (hn == "__xa_vec_lit") {
        let n = xa_nvl_list_len(x, 0);
        let dtl = xa_nvl_list_tail(x);
        let stk1 = if (!dtl.is_none()) {
            cons(cons(kind, dtl), cons(cons(7, cons(n, x)), stk))
        } else {
            cons(cons(2, vec![n, None, x]), stk)
        };
        xa_nvl_loop(xa_nvl_pk3(xa_nvl_rev_kids(x, None), (n - 1), kind, kind, kind, stk1), vals)
    } else if (((hn == "unquote") || (hn == "unquote-splicing")) && pairp(tl) && tail(tl).is_none()) {
        let nk = (if (kind == 10) { 1 } else { (kind - 1) });
        xa_nvl_loop(cons(cons(1, hd), cons(cons(nk, head(tl)), cons(cons(2, vec![2, None, x]), stk))), vals)
    } else if ((hn == "quasiquote") && pairp(tl) && tail(tl).is_none()) {
        xa_nvl_loop(cons(cons(1, hd), cons(cons((kind + 1), head(tl)), cons(cons(2, vec![2, None, x]), stk))), vals)
    } else {
        xa_nvl_loop(cons(cons(kind, hd), cons(cons(kind, tl), cons(cons(8, x), stk))), vals)
    }
}

/// Schedules child normalization for a cons list according to `xa-nvl-modes` and handles improper dotted tails.
pub fn xa_nvl_visit_pair(kind: Val, x: Val, stk: Val, vals: Val) -> Val {
    if (kind >= 10) {
        xa_nvl_visit_qq_pair(kind, x, stk, vals)
    } else {
        let n = xa_nvl_list_len(x, 0);
        let tl = xa_nvl_list_tail(x);
        let hn = (if symbolp(head(x)) { string_downcase(head(x).to_string()) } else { "" });
        let md = xa_nvl_modes(kind, hn);
        let stk1 = if ((!tl.is_none()) && ((kind == 4) || ((kind == 6) && f64p(tl)))) {
            cons(cons(nth(2, md), tl), cons(cons(7, cons(n, x)), stk))
        } else {
            cons(cons(2, vec![n, tl, x]), stk)
        };
        xa_nvl_loop(xa_nvl_pk3(xa_nvl_rev_kids(x, None), (n - 1), head(md), nth(1, md), nth(2, md), stk1), vals)
    }
}

/// Dispatches literal normalization on pairs, raw vectors (to `__xa_vec_lit`), f64 atoms, and pass-through atoms.
pub fn xa_nvl_visit(kind: Val, x: Val, stk: Val, vals: Val) -> Val {
    if pairp(x) {
        xa_nvl_visit_pair(kind, x, stk, vals)
    } else if vecp(x) {
        let n = x.len();
        xa_nvl_loop(xa_nvl_push_vec_elems(x, (n - 1), xa_nvl_vec_mode(kind), cons(cons(3, n), stk)), vals)
    } else if f64p(x) {
        xa_nvl_loop(stk, cons(xa_nvl_f64_atom(kind, x), vals))
    } else {
        xa_nvl_loop(stk, cons(x, vals))
    }
}

/// Explicit-stack driver normalizing raw `#(...)` vectors and f64 literals identically across file and
/// data-reader paths, reusing unchanged pairs by identity (`eq`) so shared datums never split.
pub fn xa_nvl_loop(stk: Val, vals: Val) -> Val {
    if stk.is_none() {
        head(vals)
    } else {
        let fr = head(stk);
        let kind = head(fr);
        let x = tail(fr);
        if (kind == 2) {
            let pr = xa_nvl_pop_n(head(x), vals, nth(1, x));
            xa_nvl_loop(tail(stk), cons(
                (if al_truthy(&(xa_nvl_same_p(head(pr), nth(2, x)))) { nth(2, x) } else { head(pr) }),
                tail(pr)
            ))
        } else if (kind == 3) {
            let pr = xa_nvl_pop_n(x, vals, None);
            xa_nvl_loop(tail(stk), cons(cons(sym("__xa_vec_lit"), head(pr)), tail(pr)))
        } else if (kind == 7) {
            let pr = xa_nvl_pop_n(head(x), tail(vals), head(vals));
            xa_nvl_loop(tail(stk), cons((if al_truthy(&(xa_nvl_same_p(head(pr), tail(x)))) { tail(x) } else { head(pr) }), tail(pr)))
        } else if (kind == 8) {
            let a = head(tail(vals));
            let d = head(vals);
            xa_nvl_loop(tail(stk), cons((if (al_eq(a, head(x)) && al_eq(d, tail(x))) { x } else { cons(a, d) }), tail(tail(vals))))
        } else {
            xa_nvl_visit(kind, x, tail(stk), vals)
        }
    }
}

/// Entry point normalizing raw vector and f64 literals per top-level form only when `xa-nvl-has-vec` detects them.
pub fn xa_norm_vec_lits(forms: Val) -> Val {
    if al_truthy(&(xa_nvl_has_vec(vec![forms]))) {
        xa_nvl_forms(forms)
    } else {
        forms
    }
}

/// Public embedded-stdlib functions (the only stdlib names user code may call; everything else in the stdlib is
/// xa-std-* internals). --jit-aln / xa-jit-call compile only embeds the stdlib when the program mentions one of them,
/// so an in-process JIT call stays a sub-millisecond operation.
pub fn xa_pub_std_name_p(nm: Val) -> Val {
    (
        (nm == "pvec-empty") ||
        (
            (nm == "pvecp") ||
            (
                (nm == "pvec-len") ||
                (
                    (nm == "pvec-ref") ||
                    (
                        (nm == "pvec-set") ||
                        (
                            (nm == "pvec-push") ||
                            (
                                (nm == "map-get-or") ||
                                (
                                    (nm == "get-or") ||
                                    (
                                        (nm == "vec-get-or") ||
                                        ((nm == "pvec-get-or") || ((nm == "list-head-or") || (nm == "try-parse-lisp")))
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

/// Fast scan testing whether JIT user forms reference public stdlib (`pvec-*`), its private library entry points
/// (`xa-std-twin-name-p`), or `unquote-splicing`, avoiding unneeded stdlib embedding. Raw `#(...)` vectors in
/// data-built forms (`xa-jit-call` input, not yet normalized) are searched too, since a quasiquoted vector
/// template evaluates its `,`/`,@` elements.
pub fn xa_forms_use_std_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        if pairp(x) {
            xa_forms_use_std_p(cons(head(x), cons(tail(x), tail(stk))))
        } else if vecp(x) {
            xa_forms_use_std_p(cons(xa_qq_vec_to_list(x, (x.len() - 1), None), tail(stk)))
        } else if (symbolp(x) && al_truthy(&(xa_pub_std_name_p(string_downcase(x.to_string()))))) {
            true
        } else if (symbolp(x) && al_truthy(&(xa_std_twin_name_p(string_downcase(x.to_string()))))) {
            true
        } else if (symbolp(x) && (string_downcase(x.to_string()) == "unquote-splicing")) {
            true
        } else {
            xa_forms_use_std_p(tail(stk))
        }
    }
}

/// Fused single-pass frontend scan flags: 1=has_vec/f64, 2=has_mod, 4=needs_mac, 8=has_uniq.
/// Sets a feature bit in the fused frontend scan bitmask when `condp` holds.
pub fn xa_fe_flag_set(flags: Val, bit: Val, condp: Val) -> Val {
    if (al_truthy(&(condp)) && ((flags & bit) == 0)) {
        (flags | bit)
    } else {
        flags
    }
}

/// Checks `case` datum key lists for raw vector/f64 literals to set frontend bit 1.
pub fn xa_fe_case_keys_has_vec(cls: Val, flags: Val) -> Val {
    if (!((flags & 1) == 0)) {
        flags
    } else if pairp(cls).is_none() {
        flags
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xa_nvl_has_vec(vec![head(cl)])))) {
            (flags | 1)
        } else {
            xa_fe_case_keys_has_vec(tail(cls), flags)
        }
    }
}

/// Checks `match`/`recv-match` patterns for raw vector/f64 literals to set frontend bit 1.
pub fn xa_fe_match_pats_has_vec(cls: Val, flags: Val) -> Val {
    if (!((flags & 1) == 0)) {
        flags
    } else if pairp(cls).is_none() {
        flags
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xa_nvl_has_vec(vec![head(cl)])))) {
            (flags | 1)
        } else {
            xa_fe_match_pats_has_vec(tail(cls), flags)
        }
    }
}

/// Validates `let`/`let*` binding names and type annotations against forbidden internal ops while pushing
/// binding RHS expressions onto the frontend scan stack.
pub fn xa_chk_let_bnds_raw(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        acc
    } else if pairp(bnds).is_none() {
        cons(bnds, acc)
    } else {
        let b = head(bnds);
        if pairp(b) {
            let v = head(b);
            let _ok = (if symbolp(v) { if al_truthy(&(xa_chk_bad_bind_p(v.to_string(), true))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", v.to_string()))
            } else {
                true
            } } else { (if pairp(v) { {
                let vn = head(v);
                if symbolp(vn) {
                    let _vok = if al_truthy(&(xa_chk_bad_bind_p(vn.to_string(), true))) {
                        panic!("{}", concat("Forbidden internal compiler op in user code: ", vn.to_string()))
                    } else {
                        true
                    };
                    xa_chk_decl_loop(xa_chk_push_list(tail(v), None))
                } else {
                    xa_chk_decl_loop(vec![v])
                }
            } } else { true }) });
            xa_chk_let_bnds_raw(tail(bnds), xa_chk_push_list(tail(b), acc))
        } else {
            let _ok = if (symbolp(b) && al_truthy(&(xa_chk_bad_bind_p(b.to_string(), true)))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", b.to_string()))
            } else {
                true
            };
            xa_chk_let_bnds_raw(tail(bnds), acc)
        }
    }
}

/// Flattens `cond` clause test and body expressions onto the frontend scan stack so `xa-fe-scan-expr` validates every subform.
pub fn xa_chk_cond_cls_raw(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else if pairp(cls).is_none() {
        cons(cls, acc)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_chk_cond_cls_raw(tail(cls), xa_chk_push_list(cl, acc))
        } else {
            xa_chk_cond_cls_raw(tail(cls), cons(cl, acc))
        }
    }
}

/// Pushes `case` clause body expressions (skipping literal key datums) onto the frontend scan stack for `xa-fe-scan-expr`.
pub fn xa_chk_case_cls_raw(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else if pairp(cls).is_none() {
        cons(cls, acc)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_chk_case_cls_raw(tail(cls), xa_chk_push_list(tail(cl), acc))
        } else {
            xa_chk_case_cls_raw(tail(cls), cons(cl, acc))
        }
    }
}

/// Explicit-stack expression validator and feature-flag scanner for non-top-level forms; checks special-form
/// shapes/forbidden symbols and tracks literal-normalization (bit 1) and macro-expansion (bit 4) flags.
pub fn xa_fe_scan_expr(stk: Val, flags: Val) -> Val {
    if stk.is_none() {
        flags
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if symbolp(expr) {
            let sn = expr.to_string();
            if al_truthy(&(xa_chk_bad_val_sym_p(sn))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", sn));
            } else {
                xa_fe_scan_expr(rem, flags)
            }
        } else if pairp(expr).is_none() {
            xa_fe_scan_expr(rem, xa_fe_flag_set(flags, 1, (vecp(expr) || f64p(expr))))
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd) {
                let __xar_case_k = hd;
                if __xar_case_k == sym("if") {
                    let n = xa_chk_plen(args, 0);
                    if ((n < 2) || (n > 3)) {
                        if (n < 0) {
                            panic!("{}", "Malformed if: improper argument list");
                        } else {
                            panic!("{}", "Malformed if");
                        }
                    } else {
                        xa_fe_scan_expr(xa_chk_push_list(args, rem), flags)
                    }
                } else if __xar_case_k == sym("let") {
                    let n = xa_chk_plen(args, 0);
                    if (n < 0) {
                        panic!("{}", "Malformed let: improper argument list");
                    } else if (n < 2) {
                        panic!("{}", "Malformed let");
                    } else {
                        let bnds = head(args);
                        let _sh = xa_chk_shape_let_bnds(bnds, "let");
                        let _dp = xa_chk_dup_let_bnds(bnds, None, "let");
                        let f1 = xa_fe_flag_set(flags, 4, xa_mac_bnds_typed_p(bnds));
                        let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(bnds) } else { None }));
                        xa_fe_scan_expr(xa_chk_push_list(tail(args), xa_chk_let_bnds_raw(bnds, rem)), f2)
                    }
                } else if __xar_case_k == sym("let*") {
                    let n = xa_chk_plen(args, 0);
                    if (n < 0) {
                        panic!("{}", "Malformed let*: improper argument list");
                    } else if (n < 2) {
                        panic!("{}", "Malformed let*");
                    } else {
                        let bnds = head(args);
                        let _sh = xa_chk_shape_let_bnds(bnds, "let*");
                        let f1 = xa_fe_flag_set(flags, 4, xa_mac_bnds_typed_p(bnds));
                        let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(bnds) } else { None }));
                        xa_fe_scan_expr(xa_chk_push_list(tail(args), xa_chk_let_bnds_raw(bnds, rem)), f2)
                    }
                } else if __xar_case_k == sym("cond") {
                    if (xa_chk_plen(args, 0) < 0) {
                        panic!("{}", "Malformed cond: improper argument list");
                    } else {
                        let _sh = xa_chk_shape_cond_cls(args);
                        xa_fe_scan_expr(xa_chk_cond_cls_raw(args, rem), flags)
                    }
                } else if __xar_case_k == sym("case") {
                    let n = xa_chk_plen(args, 0);
                    if (n < 0) {
                        panic!("{}", "Malformed case: improper argument list");
                    } else if (n < 1) {
                        panic!("{}", "case requires a key expression");
                    } else {
                        let _sh = xa_chk_shape_case_cls(tail(args), None);
                        let _dp = xa_chk_case_dups(tail(args), None);
                        let f1 = xa_fe_case_keys_has_vec(tail(args), flags);
                        xa_fe_scan_expr(cons(head(args), xa_chk_case_cls_raw(tail(args), rem)), f1)
                    }
                } else if __xar_case_k == sym("quote") {
                    let n = xa_chk_plen(args, 0);
                    if (n < 0) {
                        panic!("{}", "Malformed quote: improper argument list");
                    } else if (!(n == 1)) {
                        panic!("{}", "quote expects 1 arg");
                    } else {
                        let f1 = xa_fe_flag_set(flags, 1, (if ((flags & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
                        xa_fe_scan_expr(rem, f1)
                    }
                } else if __xar_case_k == sym("and") || __xar_case_k == sym("or") || __xar_case_k == sym("progn") || __xar_case_k == sym("values") || __xar_case_k == sym("catch-return") {
                    if (xa_chk_plen(args, 0) < 0) {
                        panic!("{}", concat("Malformed ", concat(hd.to_string(), ": improper argument list")));
                    } else {
                        xa_fe_scan_expr(xa_chk_push_list(args, rem), flags)
                    }
                } else if __xar_case_k == sym("->>") {
                    let n = xa_chk_plen(args, 0);
                    if (n < 0) {
                        panic!("{}", "Malformed ->>: improper argument list");
                    } else if (n < 1) {
                        panic!("{}", "Syntax error: ->> requires at least 1 argument");
                    } else {
                        let _sh = xa_chk_shape_thread_steps(tail(args));
                        xa_fe_scan_expr(xa_chk_push_list(args, rem), xa_fe_flag_set(flags, 4, true))
                    }
                } else if __xar_case_k == sym("quasiquote") || __xar_case_k == sym("defmacro") || __xar_case_k == sym("defvar") || __xar_case_k == sym("setq") || __xar_case_k == sym("while") || __xar_case_k == sym("module") || __xar_case_k == sym("import") || __xar_case_k == sym("defstruct") || __xar_case_k == sym("struct") || __xar_case_k == sym("data") || __xar_case_k == sym("type") || __xar_case_k == sym("export") || __xar_case_k == sym("defun") || __xar_case_k == sym("defun-local") || __xar_case_k == sym("def") || __xar_case_k == sym("def-") || __xar_case_k == sym("par-let") || __xar_case_k == sym("match") || __xar_case_k == sym("recv-match") || __xar_case_k == sym("lambda") || __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") || __xar_case_k == sym("future") || __xar_case_k == sym("unquote") || __xar_case_k == sym("unquote-splicing") || __xar_case_k == sym("map") || __xar_case_k == sym("with-arena") || __xar_case_k == sym("return-val") {
                    xa_fe_scan_expr(rem, xa_fe_scan_form(hd, hd.to_string(), args, None, None, flags))
                } else {
                    let raw = hd.to_string();
                    let n = raw.len();
                    if (n == 0) {
                        xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags)
                    } else if (al_at(raw, 0) == 95) {
                        xa_fe_scan_expr(rem, xa_fe_scan_form(hd, string_downcase(raw), args, None, None, flags))
                    } else if ((n < 2) || (n > 16)) {
                        xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags)
                    } else {
                        match al_at(raw, 0) {
                            65 | 66 | 67 | 68 | 69 | 70 | 73 | 76 | 77 | 79 | 80 | 81 | 82 | 83 | 85 | 86 | 87 => {
                                xa_fe_scan_expr(rem, xa_fe_scan_form(hd, string_downcase(raw), args, None, None, flags))
                            }
                            97 | 98 | 99 | 100 | 101 | 102 | 105 | 108 | 109 | 111 | 112 | 113 | 114 | 115 | 117 | 118 | 119 => {
                                if al_truthy(&(xa_str_has_upper_p(raw, 1, n))) {
                                    xa_fe_scan_expr(rem, xa_fe_scan_form(hd, string_downcase(raw), args, None, None, flags))
                                } else {
                                    xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), xa_fe_flag_set(flags, 4, xa_mpat_bform_name_p(raw)))
                                }
                            }
                            _ => {
                                xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags)
                            }
                        }
                    }
                }
            } else {
                xa_fe_scan_expr(xa_chk_push_proper_list(expr, rem), flags)
            }
        }
    }
}

/// Fused frontend validator/scanner for top-level `def`/`defun` forms checking internal ops, types, and pass-need flags.
pub fn xa_fe_scan_defun(hn: Val, args: Val, rem: Val, flags: Val) -> Val {
    let isgen = (pairp(args) && pairp(head(args)));
    let fn_ = (if pairp(args) { xa_def_hdr_name(head(args)) } else { None });
    let f0 = xa_fe_flag_set(flags, 4, (if al_truthy(&(isgen)) { isgen } else { ((hn == "def") || (hn == "def-")) }));
    if ((!fn_.is_none()) && pairp(tail(args)) && al_truthy(&(xa_chk_param_list_p(nth(1, args))))) {
        let _fnok = if al_truthy(&(xa_chk_bad_bind_p(fn_.to_string(), None))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", fn_.to_string()))
        } else {
            true
        };
        let _hdok = (if al_truthy(&(isgen)) { xa_chk_decl_loop(vec![head(args)]) } else { true });
        let _pok = xa_chk_typed_params(nth(1, args));
        let rest = tail(tail(args));
        let _rok = if al_truthy(&(xa_defun_has_ret_p(rest))) {
            xa_chk_decl_loop(vec![nth(1, rest)])
        } else {
            true
        };
        let sig = xa_split_defun_sig(rest);
        let _cok = (if (nth(3, sig)).is_none() { true } else { xa_chk_decl_loop(vec![nth(3, sig)]) });
        let f1 = xa_fe_flag_set(f0, 4, al_or(
            nth(2, sig),
            || al_or(
                xa_mac_ret_needs_p(head(sig), nth(1, sig)),
                || xa_ref_needs_top_p(vec![cons(sym("defun"), args)])
            )
        ));
        let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(vec![nth(1, args), nth(1, sig)]) } else { None }));
        let fntps = if al_truthy(&(isgen)) {
            xa_str_list_to_avl(nth(2, xa_parse_fn_hdr(head(args), "Function error")), None)
        } else {
            None
        };
        let sp = if (al_truthy(&(head(sig))) && pairp(nth(1, sig))) {
            xa_split_ret_refinement_tp(nth(1, sig), None, None, fntps)
        } else {
            cons(None, None)
        };
        let s1 = xa_chk_push_list(nth(4, sig), None);
        let s2 = (if tail(sp).is_none() { s1 } else { cons(tail(sp), s1) });
        xa_fe_scan_loop(rem, xa_fe_scan_expr(s2, f2))
    } else {
        let f1 = if ((!fn_.is_none()) && pairp(tail(args)) && pairp(tail(tail(args)))) {
            {
                let sig = xa_split_defun_sig(tail(tail(args)));
                xa_fe_flag_set(f0, 4, al_or(
                    nth(2, sig),
                    || al_or(xa_mac_params_need_p(nth(1, args)), || xa_mac_ret_needs_p(head(sig), nth(1, sig)))
                ))
            }
        } else {
            f0
        };
        xa_fe_scan_loop(rem, xa_fe_scan_expr(xa_chk_push_list(args, None), f1))
    }
}

/// Fused single-pass dispatcher combining internal-op checks, `--pure` bans, module nesting checks, and pass-need flags.
pub fn xa_fe_scan_form_b(hd: Val, hn: Val, args: Val, istop: Val, rem: Val, flags: Val) -> Val {
    if ((hn == "quote") || (hn == "__xa_vec_lit")) {
        let f1 = xa_fe_flag_set(flags, 1, (if ((flags & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
        xa_fe_scan_loop(rem, f1)
    } else if (hn == "quasiquote") {
        let f1 = xa_fe_flag_set(flags, 4, true);
        let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
        if (pairp(args) && tail(args).is_none()) {
            xa_fe_scan_loop(xa_chk_push_qq_unq(vec![cons(head(args), 0)], rem), f2)
        } else {
            xa_fe_scan_loop(rem, f2)
        }
    } else if (al_truthy(&(istop)) && (hn == "defmacro")) {
        if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
            let _mok = if (symbolp(head(args)) && al_truthy(&(xa_chk_bad_bind_p(head(args).to_string(), None)))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", head(args).to_string()))
            } else {
                true
            };
            let _pok = xa_chk_defmacro_params_bad(nth(1, args));
            let f1 = xa_fe_flag_set(flags, 1, (if ((flags & 1) == 0) { xa_nvl_has_vec(vec![head(args), nth(1, args)]) } else { None }));
            xa_fe_scan_loop(xa_chk_push_exprs(tail(tail(args)), None, rem), f1)
        } else {
            xa_fe_scan_loop(rem, flags)
        }
    } else if al_truthy(&(xa_chk_bad_op_head_opts(hn, (!((flags & 16) == 0))))) {
        panic!("{}", concat("Forbidden internal compiler op in user code: ", hd.to_string()));
    } else if (hn == "defvar") {
        let _ok = if (pairp(args) &&
                symbolp(head(args)) &&
                al_truthy(&(xa_chk_bad_bind_p(head(args).to_string(), None)))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", head(args).to_string()))
        } else {
            true
        };
        panic!("{}", "Pure error: Alien is strictly pure; defvar is not supported");
    } else if (hn == "setq") {
        let _ok = if (pairp(args) &&
                symbolp(head(args)) &&
                al_truthy(&(xa_chk_bad_bind_p(head(args).to_string(), true)))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", head(args).to_string()))
        } else {
            true
        };
        panic!("{}", "Pure error: Alien is strictly pure; setq is not supported");
    } else if (hn == "while") {
        panic!("{}", "Pure error: Alien is strictly pure; while is not supported");
    } else if (hn == "module") {
        if istop.is_none() {
            panic!("{}", "Module error: module must be at top level");
        } else {
            let f1 = xa_fe_flag_set(flags, 2, true);
            if pairp(args) {
                xa_fe_scan_loop(cons(cons(head(args), None), xa_chk_push_exprs(tail(args), true, rem)), f1)
            } else {
                xa_fe_scan_loop(rem, f1)
            }
        }
    } else if (hn == "import") {
        if istop.is_none() {
            panic!("{}", "Module error: (import ...) is only allowed at top level or inside (module ...)");
        } else {
            let _ok = xa_chk_decl_loop(xa_chk_push_list(args, None));
            let f1 = xa_fe_flag_set(flags, 2, true);
            let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
            xa_fe_scan_loop(rem, f2)
        }
    } else if (al_truthy(&(istop)) &&
        ((hn == "defstruct") || (hn == "struct") || (hn == "data") || (hn == "type"))) {
        let _dok = xa_chk_decl_loop(xa_chk_push_list(xa_nt_decl_args(hn, args), None));
        let f1 = xa_fe_flag_set(flags, 4, true);
        let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
        xa_fe_scan_loop(rem, f2)
    } else if (al_truthy(&(istop)) && (hn == "trait")) {
        let f1 = xa_fe_flag_set(flags, 4, true);
        let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
        xa_fe_scan_loop(xa_chk_trait_args(args, rem), f2)
    } else if (al_truthy(&(istop)) && (hn == "impl")) {
        if pairp(args) {
            let _dok = xa_chk_decl_loop(vec![head(args)]);
            let f1 = xa_fe_flag_set(flags, 4, true);
            let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
            xa_fe_scan_loop(xa_chk_push_exprs(tail(args), true, rem), f2)
        } else {
            panic!("{}", "Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)");
        }
    } else if (al_truthy(&(istop)) && (hn == "export")) {
        let f1 = xa_fe_flag_set(flags, 1, (if ((flags & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
        xa_fe_scan_loop(xa_chk_syms_or_exprs(args, None, rem), f1)
    } else if (al_truthy(&(istop)) && ((hn == "extern-c") || (hn == "export-c"))) {
        let _dok = xa_chk_decl_loop(xa_chk_push_list(args, None));
        xa_fe_scan_loop(rem, flags)
    } else if (al_truthy(&(istop)) &&
        ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-"))) {
        xa_fe_scan_defun(hn, args, rem, flags)
    } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
        if pairp(args) {
            let f1 = xa_fe_flag_set(flags, 4, (if (hn == "par-let") { true } else { xa_mac_bnds_typed_p(head(args)) }));
            let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(head(args)) } else { None }));
            xa_fe_scan_loop(xa_chk_push_exprs(tail(args), None, xa_chk_let_bnds(head(args), rem)), f2)
        } else {
            xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), xa_fe_flag_set(flags, 4, (hn == "par-let")))
        }
    } else if (hn == "cond") {
        xa_fe_scan_loop(xa_chk_cond_cls(args, rem), flags)
    } else if (hn == "case") {
        if pairp(args) {
            let f1 = xa_fe_case_keys_has_vec(tail(args), flags);
            xa_fe_scan_loop(cons(cons(head(args), None), xa_chk_case_cls(tail(args), rem)), f1)
        } else {
            xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
        }
    } else if (hn == "match") {
        let f1 = xa_fe_flag_set(flags, 4, true);
        if pairp(args) {
            let f2 = xa_fe_match_pats_has_vec(tail(args), f1);
            xa_fe_scan_loop(cons(cons(head(args), None), xa_chk_match_cls(tail(args), rem)), f2)
        } else {
            xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), f1)
        }
    } else if (hn == "recv-match") {
        let __th_1 = true;
        let __th_2 = xa_fe_flag_set(flags, 4, __th_1);
        let __th_3 = xa_fe_match_pats_has_vec(args, __th_2);
        xa_fe_scan_loop(xa_chk_recv_cls(args, rem), __th_3)
    } else if (hn == "lambda") {
        if pairp(args) {
            let _idok = xa_pure_id_chk(xa_ref_lam_strip_preds(head(args)));
            let _pok = xa_chk_typed_params(head(args));
            let lh = xa_parse_lambda_hdr(args);
            let _rok = (if al_truthy(&(nth(2, lh))) { xa_chk_decl_loop(vec![nth(3, lh)]) } else { true });
            let f0 = xa_fe_flag_set(flags, 4, xa_ref_lam_binders_need_p(head(args)));
            let f1 = xa_fe_flag_set(f0, 1, (if ((f0 & 1) == 0) { xa_nvl_has_vec(vec![nth(0, lh), nth(3, lh)]) } else { None }));
            xa_fe_scan_loop(xa_chk_push_exprs(nth(4, lh), None, rem), f1)
        } else {
            xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
        }
    } else if ((hn == "mv-let") || (hn == "bind")) {
        let f1 = xa_fe_flag_set(flags, 4, (hn == "bind"));
        if pairp(args) {
            let _idok = xa_pure_id_chk(head(args));
            let _pok = xa_chk_typed_params(head(args));
            let f2 = xa_fe_flag_set(f1, 1, (if ((f1 & 1) == 0) { xa_nvl_has_vec(vec![head(args)]) } else { None }));
            xa_fe_scan_loop(xa_chk_push_exprs(tail(args), None, rem), f2)
        } else {
            xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), f1)
        }
    } else if ((hn == "future") ||
        (hn == "->>") ||
        (hn == "unquote") ||
        (hn == "unquote-splicing") ||
        ((hn == "map") && al_truthy(&(xa_mac_even_len_p(args))))) {
        xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), xa_fe_flag_set(flags, 4, true))
    } else if (hn == "with-arena") {
        xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), xa_fe_flag_set(flags, 8, true))
    } else {
        xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), flags)
    }
}

/// Runs shape, duplicate-binder, and fused frontend checks on one compound form.
pub fn xa_fe_scan_form(hd: Val, hn: Val, args: Val, istop: Val, rem: Val, flags: Val) -> Val {
    let _shape = xa_chk_shape_form(hn, args);
    if (hn == "quote") {
        let f1 = xa_fe_flag_set(flags, 1, (if ((flags & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
        xa_fe_scan_loop(rem, f1)
    } else if (hn == "__xa_vec_lit") {
        if (xa_chk_plen(args, 0) < 0) {
            panic!("{}", "Malformed vector literal: improper argument list");
        } else {
            let f1 = xa_fe_flag_set(flags, 1, (if ((flags & 1) == 0) { xa_nvl_has_vec(args) } else { None }));
            xa_fe_scan_loop(rem, f1)
        }
    } else {
        let _dup = xa_chk_dup_form(hn, args);
        xa_fe_scan_form_b(hd, hn, args, istop, rem, flags)
    }
}

/// Selectively normalizes vector/f64 literals per top-level form via `xa-nvl-loop`, skipping forms that
/// contain none and falling back on improper lists.
pub fn xa_nvl_forms_loop(xs: Val, orig: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        let f = head(xs);
        let nf = (if al_truthy(&(xa_nvl_has_vec(vec![f]))) { xa_nvl_loop(vec![cons(1, f)], None) } else { f });
        xa_nvl_forms_loop(tail(xs), orig, cons(nf, acc))
    } else {
        xa_nvl_loop(vec![cons(1, orig)], None)
    }
}

/// Entry point for vector/f64 literal normalization, dispatching single symbol-headed forms directly to
/// `xa-nvl-loop` and form lists through `xa-nvl-forms-loop`.
pub fn xa_nvl_forms(forms0: Val) -> Val {
    if (pairp(forms0) && symbolp(head(forms0))) {
        xa_nvl_loop(vec![cons(1, forms0)], None)
    } else {
        xa_nvl_forms_loop(forms0, forms0, None)
    }
}

/// Explicit-stack single-pass frontend scan validating user forms and computing `(vec|mod|mac|uniq)` feature flags.
pub fn xa_fe_scan_loop(stk: Val, flags: Val) -> Val {
    if stk.is_none() {
        flags
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let istop = tail(top);
        if symbolp(expr) {
            let sn = expr.to_string();
            if al_truthy(&(xa_chk_bad_val_sym_p(sn))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", sn));
            } else {
                xa_fe_scan_loop(rem, flags)
            }
        } else if pairp(expr).is_none() {
            let f1 = xa_fe_flag_set(flags, 1, (vecp(expr) || f64p(expr)));
            xa_fe_scan_loop(rem, f1)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd) {
                let __xar_case_k = hd;
                if __xar_case_k == sym("if") {
                    let n = xa_chk_plen(args, 0);
                    if ((n < 2) || (n > 3)) {
                        if (n < 0) {
                            panic!("{}", "Malformed if: improper argument list");
                        } else {
                            panic!("{}", "Malformed if");
                        }
                    } else {
                        xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
                    }
                } else if __xar_case_k == sym("and") || __xar_case_k == sym("or") || __xar_case_k == sym("progn") || __xar_case_k == sym("values") || __xar_case_k == sym("catch-return") {
                    if (xa_chk_plen(args, 0) < 0) {
                        panic!("{}", concat("Malformed ", concat(hd.to_string(), ": improper argument list")));
                    } else {
                        xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
                    }
                } else if __xar_case_k == sym("quote") || __xar_case_k == sym("quasiquote") || __xar_case_k == sym("defmacro") || __xar_case_k == sym("defvar") || __xar_case_k == sym("setq") || __xar_case_k == sym("while") || __xar_case_k == sym("module") || __xar_case_k == sym("import") || __xar_case_k == sym("defstruct") || __xar_case_k == sym("struct") || __xar_case_k == sym("data") || __xar_case_k == sym("type") || __xar_case_k == sym("export") || __xar_case_k == sym("defun") || __xar_case_k == sym("defun-local") || __xar_case_k == sym("def") || __xar_case_k == sym("def-") || __xar_case_k == sym("trait") || __xar_case_k == sym("impl") || __xar_case_k == sym("let") || __xar_case_k == sym("par-let") || __xar_case_k == sym("let*") || __xar_case_k == sym("cond") || __xar_case_k == sym("case") || __xar_case_k == sym("match") || __xar_case_k == sym("recv-match") || __xar_case_k == sym("lambda") || __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") || __xar_case_k == sym("future") || __xar_case_k == sym("->>") || __xar_case_k == sym("unquote") || __xar_case_k == sym("unquote-splicing") || __xar_case_k == sym("map") || __xar_case_k == sym("with-arena") || __xar_case_k == sym("return-val") {
                    xa_fe_scan_form(hd, hd.to_string(), args, istop, rem, flags)
                } else {
                    let raw = hd.to_string();
                    let n = raw.len();
                    if ((n > 0) && (!(al_at(raw, 0) == 95)) && (xa_str_has_upper_p(raw, 0, n)).is_none()) {
                        xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), xa_fe_flag_set(flags, 4, xa_mpat_bform_name_p(raw)))
                    } else {
                        xa_fe_scan_form(hd, string_downcase(raw), args, istop, rem, flags)
                    }
                }
            } else {
                xa_fe_scan_loop(xa_chk_push_proper_exprs(expr, None, rem), flags)
            }
        }
    }
}

/// Entry point executing the fused frontend validation and feature-flag scan (flag bit 16 allows host stash ops).
pub fn xa_fe_scan_forms_opts(forms: Val, allow_stash: Val) -> Val {
    xa_fe_scan_loop(xa_chk_push_exprs(forms, true, None), (if al_truthy(&(allow_stash)) { 16 } else { 0 }))
}

/// Scans reversed top-level forms one by one in the exact order `xa-chk-push-exprs` pops them, recording which
/// individual forms set flag bit 1 (vector/f64 literal) so `xa-nvl-loop` skips all remaining forms.
pub fn xa_fe_scan_rev_forms(rforms: Val, base_flags: Val, all_flags: Val, tagged: Val) -> Val {
    if rforms.is_none() {
        cons(all_flags, tagged)
    } else {
        let f = head(rforms);
        let ff = xa_fe_scan_loop(vec![cons(f, true)], base_flags);
        xa_fe_scan_rev_forms(tail(rforms), base_flags, (all_flags | ff), cons(cons(f, (!((ff & 1) == 0))), tagged))
    }
}

/// Rebuilds top-level forms from `(form . has-vec)` tags, normalizing only forms that flagged bit 1.
pub fn xa_nvl_apply_tagged(tagged: Val, acc: Val) -> Val {
    if tagged.is_none() {
        reverse(acc)
    } else {
        let it = head(tagged);
        let f = head(it);
        xa_nvl_apply_tagged(tail(tagged), cons((if al_truthy(&(tail(it))) { xa_nvl_loop(vec![cons(1, f)], None) } else { f }), acc))
    }
}

/// Frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding stdlib
/// and allowing host stash ops in trusted evaluator builds. A program the scan finds nothing to expand in still
/// runs the expansion when `xa-tr-needs-p` sees trait syntax or a binder taking the reserved `__xat_` namespace, so
/// Pass A's reserved-name check covers a program of plain `defun` / `defun-local` / `extern-c` forms too, and when
/// `xa-ref-needs-p` sees refinement syntax: a `defun`-only unit, or one whose modules a user-macro expansion already
/// flattened into `defun`s, skipped `xa-ref-desugar` and failed "Type i64 expects 0 type arguments" on valid specs.
pub fn xa_prep_forms_opts(forms0: Val, embed: Val, allow_stash: Val) -> Val {
    let proper_top = if pairp(forms0) {
        if pairp(tail(forms0)) {
            (if (!symbolp(head(forms0))) { xa_proper_list_p(forms0) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let sr = if al_truthy(&(proper_top)) {
        xa_fe_scan_rev_forms(reverse(forms0), (if al_truthy(&(allow_stash)) { 16 } else { 0 }), (if al_truthy(&(allow_stash)) { 16 } else { 0 }), None)
    } else {
        None
    };
    let flags = (if al_truthy(&(proper_top)) { head(sr) } else { xa_fe_scan_forms_opts(forms0, allow_stash) });
    let forms = (if ((flags & 1) == 0) { forms0 } else { (if al_truthy(&(proper_top)) { xa_nvl_apply_tagged(tail(sr), None) } else { xa_nvl_forms(forms0) }) });
    let hasmod = (!((flags & 2) == 0));
    let modded = (if al_truthy(&(hasmod)) { xa_expand_modules(forms) } else { forms });
    let expanded = (if al_truthy(&(hasmod)) { xa_expand_macros(modded) } else { (if (!((flags & 4) == 0)) { xa_expand_macros_body(modded, 0) } else { (if al_truthy(&(xa_tr_needs_p(modded))) { xa_expand_macros_body(modded, 0) } else { (if al_truthy(&(xa_ref_needs_p(modded))) { xa_expand_macros_body(modded, 0) } else { modded }) }) }) });
    if al_truthy(&(embed)) {
        xa_prep_embed_std(expanded)
    } else {
        xa_prep_check_reserved_std(expanded)
    }
}

/// Standard frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding the stdlib.
pub fn xa_prep_forms_with(forms0: Val, embed: Val) -> Val {
    xa_prep_forms_opts(forms0, embed, None)
}

