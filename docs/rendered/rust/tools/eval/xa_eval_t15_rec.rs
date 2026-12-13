// [Alien pure view (rust) | 63 fns, 0 structs | 0 effectful]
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

/// Lowercase type parameter names of a struct header `(Name a !e ...)`, or nil for a plain `Name` header.
// local
fn xae_t15r_hdr_tps(hdr: Val, acc: Val) -> Val {
    if (!pairp(hdr)) {
        reverse(acc)
    } else if (symbolp(head(hdr)) && (!head(hdr).is_none())) {
        xae_t15r_hdr_tps(tail(hdr), cons(string_downcase(head(hdr).to_string()), acc))
    } else {
        xae_t15r_hdr_tps(tail(hdr), acc)
    }
}

/// Builds a lowercase name set from a list of strings.
// local
fn xae_t15r_str_set(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        xae_t15r_str_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// Registers `__t15_acc:<struct>-<field>` -> `#(struct tparams field-type)` in `smap` for every typed field of a raw
/// `(struct ...)` / `(defstruct ...)` form, so the static record audit can type accessor results.
pub fn xae_t15r_reg_struct(f: Val, smap: Val) -> Val {
    let hdr = head(tail(f));
    let nsym = (if pairp(hdr) { head(hdr) } else { hdr });
    if (!(symbolp(nsym) && (!nsym.is_none()))) {
        smap
    } else {
        let nstr = string_downcase(nsym.to_string());
        let tps = (if pairp(hdr) { xae_t15r_hdr_tps(tail(hdr), None) } else { None });
        let tpset = xae_t15r_str_set(tps, HashMap::new());
        let fields = xae_defstruct_raw_fields(tail(tail(f)), tpset, smap);
        xae_t15r_reg_fields(fields, nstr, tps, smap)
    }
}

/// Walks raw struct field specs, recording each `(field T)` accessor's declared type.
// local
fn xae_t15r_reg_fields(fields: Val, nstr: String, tps: Val, smap: Val) -> Val {
    if (!pairp(fields)) {
        smap
    } else {
        let fs = head(fields);
        xae_t15r_reg_fields(tail(fields), nstr, tps, if (pairp(fs) && symbolp(head(fs)) && (!head(fs).is_none()) && pairp(tail(fs))) {
            map_put(smap, string_to_symbol(concat("__t15_acc:", nstr, "-", string_downcase(head(fs).to_string()))), vec![nstr, tps, head(tail(fs))])
        } else {
            smap
        })
    }
}

/// True for builtin heads whose result type is a projection of a typed container argument.
pub fn xae_t15r_proj_head_p(h: String) -> bool {
    (
        (h == "car") ||
        (
            (h == "cdr") ||
            (
                (h == "cadr") ||
                (
                    (h == "cddr") ||
                    (
                        (h == "nth") ||
                        (
                            (h == "at") ||
                            (
                                (h == "elt") ||
                                (
                                    (h == "vec-ref") ||
                                    (
                                        (h == "pvec-ref") ||
                                        ((h == "reverse") || ((h == "list-head-or") || ((h == "vec-get-or") || (h == "pvec-get-or"))))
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

/// Expands a named type alias and strips any refinement wrapper from `ty`.
// local
fn xae_t15r_unalias(ty: Val, smap: Val) -> Val {
    let et = (if (symbolp(ty) &&
        (!ty.is_none()) &&
        (!((smap.get(string_to_symbol(concat("__typ_decl:", string_downcase(ty.to_string()))))).is_none()))) { xae_expand_type(ty, smap, HashMap::new(), HashMap::new(), HashMap::new()) } else { ty });
    if (pairp(et) && al_truthy(&(xae_t12_refine_p(et, smap, HashMap::new())))) {
        xae_t15r_unalias(head(et), smap)
    } else {
        et
    }
}

/// Normalizes a raw container type to `(kind . elem)` (`kind` one of "list", "vec", "pvec"), expanding a named alias
/// and stripping a refinement wrapper; returns nil for anything else (unknown, optional, map, or scalar types).
// local
fn xae_t15r_cont_of(ty: Val, smap: Val) -> Val {
    let et = xae_t15r_unalias(ty, smap);
    if (!(pairp(et) && symbolp(head(et)) && (!head(et).is_none()) && pairp(tail(et)))) {
        None
    } else {
        let hs = xae_unbang_type_str(head(et));
        if ((hs == "list") || (hs == "vec") || (hs == "pvec")) {
            cons(hs, head(tail(et)))
        } else {
            None
        }
    }
}

/// Projection of a `(pair A B)` type for `car`/`cdr`/`cadr`/`cddr`, or nil when `cty` is not a pair.
// local
fn xae_t15r_pair_proj(h: String, cty: Val, smap: Val) -> Val {
    let et = xae_t15r_unalias(cty, smap);
    if (pairp(et) &&
        al_truthy(&(xae_proper_list_p(et))) &&
        symbolp(head(et)) &&
        (!head(et).is_none()) &&
        (xae_unbang_type_str(head(et)) == "pair") &&
        (xae_proper_list_len_loop(tail(et), 0) == 2)) {
        if (h == "car") {
            head(tail(et))
        } else if (h == "cdr") {
            nth(2, et)
        } else if (h == "cadr") {
            xae_t15r_proj_res("car", nth(2, et), smap, None)
        } else if (h == "cddr") {
            xae_t15r_proj_res("cdr", nth(2, et), smap, None)
        } else {
            None
        }
    } else {
        None
    }
}

/// Element type of a `(tuple T0 T1 ...)` at literal integer index `idx` (negative indices count from end), or nil.
// local
fn xae_t15r_tuple_proj(h: String, cty: Val, idx: Val, smap: Val) -> Val {
    if (!(((h == "vec-ref") || (h == "at") || (h == "elt")) && numberp(idx) && (!f64p(idx)))) {
        None
    } else {
        let et = xae_t15r_unalias(cty, smap);
        if (pairp(et) &&
            al_truthy(&(xae_proper_list_p(et))) &&
            symbolp(head(et)) &&
            (!head(et).is_none()) &&
            (xae_unbang_type_str(head(et)) == "tuple")) {
            let ts = tail(et);
            let n = xae_proper_list_len_loop(ts, 0);
            let i = (if (idx < 0) { al_wrap((idx + n)) } else { idx });
            if ((i >= 0) && (i < n)) {
                nth(i, ts)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Keyword string `":k"` of a literal quoted keyword expression `':k`, or nil.
// local
fn xae_t15r_lit_kw(arg: Val) -> Val {
    if (pairp(arg) &&
        symbolp(head(arg)) &&
        (!head(arg).is_none()) &&
        (string_downcase(head(arg).to_string()) == "quote") &&
        pairp(tail(arg)) &&
        symbolp(head(tail(arg))) &&
        (!head(tail(arg)).is_none())) {
        let s = string_downcase(head(tail(arg)).to_string());
        if ((s.len() > 1) && (al_at(s, 0) == 58)) {
            s
        } else {
            None
        }
    } else {
        None
    }
}

/// Finds field descriptor `#(key opt-p ty)` matching keyword `k` in parsed record fields, or nil.
// local
fn xae_t15r_rec_find(flds: Val, k: String) -> Val {
    if (!pairp(flds)) {
        None
    } else if (al_at(head(flds), 0) == k) {
        head(flds)
    } else {
        xae_t15r_rec_find(tail(flds), k)
    }
}

/// Wraps `ty` in `(? ty)` unless it is already an option type.
// local
fn xae_t15r_wrap_opt(ty: Val, smap: Val) -> Val {
    if (!((xae_t15_unwrap_opt_ty(ty, smap, 0)).is_none())) {
        ty
    } else {
        vec![sym("?"), ty]
    }
}

/// Raw surface type for `(get|map-get|get-or|map-get-or m k [d])` on a `(record ...)` or typed `(map K V)`.
pub fn xae_t15r_map_rec_read(h: String, args: Val, env: Val, ctx: Val) -> Val {
    let is_or = ((h == "get-or") || (h == "map-get-or"));
    let n = xae_proper_list_len_loop(args, 0);
    if (!(n == (if al_truthy(&(is_or)) { 3 } else { 2 }))) {
        None
    } else {
        let smap = al_at(ctx, 0);
        let cty = xae_t15r_unalias(xae_t15_infer_raw_ty(head(args), env, ctx), smap);
        if al_truthy(&(xae_t15_record_form_p(cty))) {
            let kw = xae_t15r_lit_kw(head(tail(args)));
            let fld = (if kw.is_none() { None } else { xae_t15r_rec_find(al_at(xae_t15_parse_record(cty), 1), kw) });
            if fld.is_none() {
                None
            } else {
                let ft = al_at(fld, 2);
                let opt_p = al_at(fld, 1);
                if (!al_truthy(&(opt_p))) {
                    ft
                } else if ((!al_truthy(&(is_or))) || (nth(2, args)).is_none()) {
                    xae_t15r_wrap_opt(ft, smap)
                } else {
                    let dt = xae_t15_infer_raw_ty(nth(2, args), env, ctx);
                    if (dt.is_none() || (xae_t15_ty_norm_str(dt) == xae_t15_ty_norm_str(ft))) {
                        ft
                    } else {
                        None
                    }
                }
            }
        } else if (pairp(cty) &&
            al_truthy(&(xae_proper_list_p(cty))) &&
            symbolp(head(cty)) &&
            (!head(cty).is_none()) &&
            (xae_unbang_type_str(head(cty)) == "map") &&
            (xae_proper_list_len_loop(tail(cty), 0) == 2)) {
            let vt = nth(2, cty);
            if ((!al_truthy(&(is_or))) || (nth(2, args)).is_none()) {
                xae_t15r_wrap_opt(vt, smap)
            } else {
                let dt = xae_t15_infer_raw_ty(nth(2, args), env, ctx);
                if (dt.is_none() || (xae_t15_ty_norm_str(dt) == xae_t15_ty_norm_str(vt))) {
                    vt
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Container kind each projection head accepts: "seq" (list or vec) or exactly one of "list", "vec", "pvec".
// local
fn xae_t15r_proj_kind(h: String) -> String {
    if ((h == "car") ||
        (h == "cadr") ||
        (h == "nth") ||
        (h == "cdr") ||
        (h == "cddr") ||
        (h == "reverse") ||
        (h == "list-head-or")) {
        "list"
    } else if ((h == "elt") || (h == "at")) {
        "seq"
    } else if ((h == "vec-ref") || (h == "vec-get-or")) {
        "vec"
    } else {
        "pvec"
    }
}

/// True when projection `h` accepts a container of kind `k`.
// local
fn xae_t15r_kind_ok_p(h: String, k: String) -> bool {
    let pk = xae_t15r_proj_kind(h);
    ((pk == k) || ((pk == "seq") && (!(k == "pvec"))))
}

/// True for heads returning the container type itself rather than an element.
// local
fn xae_t15r_keep_cont_p(h: String) -> bool {
    ((h == "cdr") || ((h == "cddr") || (h == "reverse")))
}

/// True for `*-get-or` heads whose literal `nil` default makes the result optional.
// local
fn xae_t15r_getor_p(h: String) -> bool {
    ((h == "list-head-or") || ((h == "vec-get-or") || (h == "pvec-get-or")))
}

/// Result raw type of a container projection `h` given the container's raw type `cty`: the element type for element
/// projections (`(? T)` for a `*-get-or` whose default `dflt-nil` is a literal nil), the list type itself for
/// `cdr`/`cddr`/`reverse`, or pair component projections; nil when the container type is unknown or of the wrong kind.
// local
fn xae_t15r_proj_res(h: String, cty: Val, smap: Val, dflt_nil: Val) -> Val {
    let c = xae_t15r_cont_of(cty, smap);
    if c.is_none() {
        xae_t15r_pair_proj(h, cty, smap)
    } else if (!(al_truthy(&(xae_t15r_kind_ok_p(h, head(c)))))) {
        None
    } else if al_truthy(&(xae_t15r_keep_cont_p(h))) {
        vec![sym("list"), tail(c)]
    } else if (al_truthy(&(dflt_nil)) && al_truthy(&(xae_t15r_getor_p(h)))) {
        vec![sym("?"), tail(c)]
    } else {
        tail(c)
    }
}

/// Container argument of projection `h` (`nth` takes the index first), or nil when the arity does not fit.
// local
fn xae_t15r_proj_arg(h: Val, args: Val) -> Val {
    let n = xae_proper_list_len_loop(args, 0);
    if ((n == 1) &&
        ((h == "car") || (h == "cdr") || (h == "cadr") || (h == "cddr") || (h == "reverse"))) {
        head(args)
    } else if ((n == 2) && (h == "nth")) {
        head(tail(args))
    } else if ((n == 2) &&
        ((h == "at") || (h == "elt") || (h == "vec-ref") || (h == "pvec-ref") || (h == "list-head-or"))) {
        head(args)
    } else if ((n == 3) && ((h == "vec-get-or") || (h == "pvec-get-or"))) {
        head(args)
    } else {
        None
    }
}

/// True when the `*-get-or` default (the last argument) is a literal nil.
// local
fn xae_t15r_dflt_nil_p(args: Val) -> bool {
    if (!pairp(args)) {
        None
    } else if tail(args).is_none() {
        head(args).is_none()
    } else {
        xae_t15r_dflt_nil_p(tail(args))
    }
}

/// Instantiates an accessor's declared field type for a generic struct from the argument's raw type `(S T ...)`;
/// a monomorphic struct returns the field type unchanged and an uninstantiable generic one returns nil.
// local
fn xae_t15r_acc_inst(ent: Val, aty: Val, ctx: Val) -> Val {
    let tps = al_at(ent, 1);
    if tps.is_none() {
        al_at(ent, 2)
    } else if (pairp(aty) &&
        symbolp(head(aty)) &&
        (!head(aty).is_none()) &&
        (string_downcase(head(aty).to_string()) == al_at(ent, 0)) &&
        (xae_proper_list_len_loop(tail(aty), 0) == xae_proper_list_len_loop(tps, 0))) {
        xae_t15_subst_and_proj(al_at(ent, 2), xae_t15r_zip_map(tps, tail(aty), HashMap::new()), ctx, 0)
    } else {
        None
    }
}

/// Zips parallel name and type lists into a substitution map.
// local
fn xae_t15r_zip_map(ks: Val, vs: Val, acc: Val) -> Val {
    if ((!pairp(ks)) || (!pairp(vs))) {
        acc
    } else {
        xae_t15r_zip_map(tail(ks), tail(vs), map_put(acc, head(ks), head(vs)))
    }
}

/// True when raw inference has a projection rule for call head `h`: a container projection builtin or a registered
/// struct accessor (callers have already ruled out local bindings and user definitions of `h`).
pub fn xae_t15r_raw_hook_p(h: String, smap: Val) -> bool {
    al_or(
        xae_t15r_proj_head_p(h),
        || (!((smap.get(string_to_symbol(concat("__t15_acc:", h)))).is_none()))
    )
}

/// Raw surface type of a container projection or struct accessor call, or nil when the argument type is unknown.
pub fn xae_t15r_raw_hook(h: String, args: Val, env: Val, ctx: Val) -> Val {
    let smap = al_at(ctx, 0);
    if al_truthy(&(xae_t15r_proj_head_p(h))) {
        let ca = xae_t15r_proj_arg(h, args);
        if ca.is_none() {
            None
        } else {
            let cty = xae_t15_infer_raw_ty(ca, env, ctx);
            let tt = (if pairp(tail(args)) { xae_t15r_tuple_proj(h, cty, head(tail(args)), smap) } else { None });
            if (!tt.is_none()) {
                tt
            } else {
                xae_t15r_getor_agree(h, xae_t15r_proj_res(h, cty, smap, xae_t15r_dflt_nil_p(args)), args, env, ctx)
            }
        }
    } else if (xae_proper_list_len_loop(args, 0) == 1) {
        xae_t15r_acc_inst(smap.get(string_to_symbol(concat("__t15_acc:", h))), xae_t15_infer_raw_ty(head(args), env, ctx), ctx)
    } else {
        None
    }
}

/// Keeps a `*-get-or` result type only when its non-nil default agrees with it (or has no inferred type); a default
/// of another type is the compiler's type error, so the result stays unknown rather than steering resolution.
// local
fn xae_t15r_getor_agree(h: String, rt: Val, args: Val, env: Val, ctx: Val) -> Val {
    if (rt.is_none() ||
        (!al_truthy(&(xae_t15r_getor_p(h)))) ||
        al_truthy(&(xae_t15r_dflt_nil_p(args)))) {
        rt
    } else {
        let dt = xae_t15_infer_raw_ty(xae_t15r_last(args), env, ctx);
        if (dt.is_none() || (xae_t15_ty_norm_str(dt) == xae_t15_ty_norm_str(rt))) {
            rt
        } else {
            None
        }
    }
}

/// True when the static audit types call head `h` by projection: it names the builtin or accessor itself.
pub fn xae_t15r_static_hook_p(h: String, env: Val, ctx: Val) -> bool {
    if (!env.contains_key(h)) {
        if (!((al_at(ctx, 4)).contains_key(h))) {
            xae_t15r_raw_hook_p(h, al_at(ctx, 0))
        } else {
            None
        }
    } else {
        None
    }
}

/// Static audit type of a projection call: the element (or list) of a typed container argument's static type, or the
/// static form of an accessor's declared field type; arguments are audited first and unknown results stay `'any`.
pub fn xae_t15r_static_hook(h: String, args: Val, env: Val, ctx: Val) -> Val {
    let ca = (if al_truthy(&(xae_t15r_proj_head_p(h))) { xae_t15r_proj_arg(h, args) } else { None });
    if (al_truthy(&(xae_t15r_proj_head_p(h))) && (!ca.is_none())) {
        xae_t15r_walk_others(args, ca, env, ctx);
        xae_t15r_static_proj(h, xae_t15_rec_expr_ty(ca, env, None, ctx), xae_t15r_dflt_nil_p(args))
    } else {
        xae_t15r_walk_others(args, None, env, ctx);
        let rt = xae_t15_infer_raw_ty(
            cons(string_to_symbol(h), args),
            al_map_get_or(env, sym("__raw_env"), HashMap::new()),
            ctx
        );
        if rt.is_none() {
            sym("any")
        } else {
            xae_t15_static_ty(rt, al_at(ctx, 0), HashMap::new())
        }
    }
}

/// Audits every argument except the container argument `skip` (already audited by the caller).
// local
fn xae_t15r_walk_others(args: Val, skip: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(args)) {
        true
    } else if ((!skip.is_none()) && al_eq(head(args), skip)) {
        xae_t15r_walk_others(tail(args), None, env, ctx)
    } else {
        xae_t15_rec_expr_ty(head(args), env, None, ctx);
        xae_t15r_walk_others(tail(args), skip, env, ctx)
    }
}

/// Static projection of a container descriptor `#(cont kind elem)` mirroring `xae-t15r-proj-res`.
// local
fn xae_t15r_static_proj(h: String, st: Val, dflt_nil: Val) -> Val {
    if (!(vecp(st) && (st.len() >= 3) && al_eq(al_at(st, 0), sym("cont")))) {
        sym("any")
    } else if (!(al_truthy(&(xae_t15r_kind_ok_p(h, al_at(st, 1)))))) {
        sym("any")
    } else if al_truthy(&(xae_t15r_keep_cont_p(h))) {
        if (al_at(st, 1) == "list") {
            st
        } else {
            sym("any")
        }
    } else if (al_truthy(&(dflt_nil)) && al_truthy(&(xae_t15r_getor_p(h)))) {
        vec![sym("opt"), al_at(st, 2)]
    } else {
        al_at(st, 2)
    }
}

/// Lowercase names of a parameterized impl's variables from `(a (b Trait ...) ...)`, as a set; malformed entries are
/// skipped here and reported by the impl's own validation.
// local
fn xae_t15r_ivars(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        xae_t15r_ivars(tail(xs), map_put(acc, string_downcase(head(xs).to_string()), true))
    } else if (pairp(head(xs)) && symbolp(head(head(xs))) && (!head(head(xs)).is_none())) {
        xae_t15r_ivars(tail(xs), map_put(acc, string_downcase(head(head(xs)).to_string()), true))
    } else {
        xae_t15r_ivars(tail(xs), acc)
    }
}

/// Expands type aliases at the head of `ty` without validating it (unknown names stay as written), letting the impl
/// variables in `ivs` shadow aliases of the same name; depth-bounded so a cyclic alias cannot loop.
// local
fn xae_t15r_alias_head(ty: Val, ivs: Val, smap: Val, d: i64) -> Val {
    let hd = (if (symbolp(ty) && (!ty.is_none())) { ty } else { (if (pairp(ty) && al_truthy(&(xae_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) { head(ty) } else { None }) });
    let low = (if hd.is_none() { "" } else { string_downcase(hd.to_string()) });
    let al = if (hd.is_none() || ivs.contains_key(low) || (d > 32)) {
        None
    } else {
        smap.get(string_to_symbol(concat("__typ_alias:", low)))
    };
    let args = (if pairp(ty) { tail(ty) } else { None });
    if al.is_none() {
        ty
    } else if (!(xae_proper_list_len_loop(al_at(al, 0), 0) == xae_proper_list_len_loop(args, 0))) {
        ty
    } else {
        xae_t15r_alias_head(xae_t15_subst_many(al_at(al, 1), xae_t15r_zip_map(al_at(al, 0), args, HashMap::new())), ivs, smap, al_wrap((d + 1)))
    }
}

/// Rejects an impl whose target position is a structural record type, written directly or through an alias, with the
/// native compiler's exact diagnostic (`xa-trmp-chk-rec-targets`) before any other impl validation; returns `args`.
pub fn xae_t15r_chk_rec_targets(args: Val, smap: Val) -> Val {
    let isp = if al_truthy(&(xae_t15_impl_par_form_p(args))) {
        (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), smap)))))
    } else {
        None
    };
    let hdr = (if al_truthy(&(isp)) { head(tail(args)) } else { (if pairp(args) { head(args) } else { None }) });
    let ivs = (if al_truthy(&(isp)) { xae_t15r_ivars(head(args), HashMap::new()) } else { HashMap::new() });
    if (pairp(hdr) && al_truthy(&(xae_proper_list_p(hdr)))) {
        xae_t15r_chk_rec_loop(tail(hdr), ivs, smap);
        args
    } else {
        args
    }
}

/// Walks the target positions for `xae-t15r-chk-rec-targets`.
// local
fn xae_t15r_chk_rec_loop(tys: Val, ivs: Val, smap: Val) -> bool {
    if (!pairp(tys)) {
        true
    } else if al_truthy(&(xae_t15_record_form_p(xae_t15r_alias_head(head(tys), ivs, smap, 0)))) {
        xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
    } else {
        xae_t15r_chk_rec_loop(tail(tys), ivs, smap)
    }
}

/// Returns the audit context extended with slot 5, the variable set of the parameterized impl whose `(a (b Trait) ...)`
/// list is `tpdecls`, so its method signatures read those variables as type variables, shadowing same-named aliases.
pub fn xae_t15r_ctx_ivs(ctx: Val, tpdecls: Val) -> Val {
    if tpdecls.is_none() {
        ctx
    } else {
        vec![
            al_at(ctx, 0),
            al_at(ctx, 1),
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            xae_t15r_ivars(tpdecls, HashMap::new())
        ]
    }
}

/// A method's own type-parameter set merged with the enclosing impl's variables (audit context slot 5).
pub fn xae_t15r_def_tpset(tpset: Val, ctx: Val) -> Val {
    let ivs = al_vec_get_or(ctx, 5, HashMap::new());
    xae_t15r_add_keys(map_keys(ivs), tpset)
}

/// Adds every key of `ks` to set `m`.
// local
fn xae_t15r_add_keys(ks: Val, m: Val) -> Val {
    if (!pairp(ks)) {
        m
    } else {
        xae_t15r_add_keys(tail(ks), map_put(m, head(ks), true))
    }
}

/// Rejects a definition whose declared scalar return type `want` receives a value whose type is one of its own rigid
/// type variables (as the compiler's generic body check does): some tail of the body infers to a variable of `tpset`.
pub fn xae_t15r_chk_rigid_ret(want: Val, body: Val, env: Val, tpset: Val, ctx: Val) -> bool {
    if (!(stringp(want) && pairp(body))) {
        true
    } else {
        let tv = xae_t15r_rigid_tail(cons(sym("progn"), body), al_map_get_or(env, sym("__raw_env"), HashMap::new()), tpset, ctx, 0, env.contains_key("else"));
        if tv.is_none() {
            true
        } else {
            xae_raise(concat("Type error: return expected ", want, ", got ", tv))
        }
    }
}

/// Lowercase name of the first rigid type variable of `tpset` that a tail position of `e` (through `progn`, `let`,
/// `let*`, both `if` branches and every `cond` clause) has as its raw inferred type, or nil. `eb` is true while a
/// local binding named `else` is in scope, which makes an `(else ...)` clause an ordinary test.
// local
fn xae_t15r_rigid_tail(e: Val, renv: Val, tpset: Val, ctx: Val, d: i64, eb: Val) -> Val {
    let h = if (pairp(e) && al_truthy(&(xae_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
        string_downcase(head(e).to_string())
    } else {
        ""
    };
    if (d > 64) {
        None
    } else if ((h == "progn") && pairp(tail(e))) {
        xae_t15r_rigid_tail(xae_t15r_last(tail(e)), renv, tpset, ctx, al_wrap((d + 1)), eb)
    } else if (((h == "let") || (h == "let*")) && pairp(tail(e)) && pairp(tail(tail(e)))) {
        xae_t15r_rigid_tail(xae_t15r_last(tail(tail(e))), xae_t15_infer_let_env(head(tail(e)), renv, renv, (h == "let*"), ctx), tpset, ctx, al_wrap((d + 1)), (if al_truthy(&(eb)) { eb } else { xae_t15r_binds_else_p(head(tail(e))) }))
    } else if ((h == "if") && (xae_proper_list_len_loop(tail(e), 0) == 3)) {
        let a = xae_t15r_rigid_tail(nth(2, e), renv, tpset, ctx, al_wrap((d + 1)), eb);
        if a.is_none() {
            xae_t15r_rigid_tail(nth(3, e), renv, tpset, ctx, al_wrap((d + 1)), eb)
        } else {
            a
        }
    } else if (h == "cond") {
        xae_t15r_rigid_cls(tail(e), renv, tpset, ctx, al_wrap((d + 1)), eb)
    } else if (!(h == "")) {
        xae_t15r_tv_of(xae_t15_infer_raw_ty(e, renv, ctx), tpset)
    } else if symbolp(e) {
        xae_t15r_tv_of(xae_t15_infer_raw_ty(e, renv, ctx), tpset)
    } else {
        None
    }
}

/// Checks the tail expression of each `cond` clause for `xae-t15r-rigid-tail`, stopping after an unconditional
/// `(t ...)` / `(else ...)` clause: the clauses after it are dead and the compiler does not type them. An `else`
/// test is unconditional only while no local binding named `else` is in scope (`eb`).
// local
fn xae_t15r_rigid_cls(cls: Val, renv: Val, tpset: Val, ctx: Val, d: i64, eb: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else {
        let a = if (pairp(head(cls)) && pairp(tail(head(cls)))) {
            xae_t15r_rigid_tail(xae_t15r_last(tail(head(cls))), renv, tpset, ctx, d, eb)
        } else {
            None
        };
        if (!a.is_none()) {
            a
        } else if (pairp(head(cls)) && al_truthy(&(xae_t15r_uncond_test_p(head(head(cls)), eb)))) {
            None
        } else {
            xae_t15r_rigid_cls(tail(cls), renv, tpset, ctx, d, eb)
        }
    }
}

/// True for a `cond` test that always holds: `t`, or `else` when no local binding named `else` shadows it.
// local
fn xae_t15r_uncond_test_p(c: Val, eb: Val) -> bool {
    (
        al_eq(c, true) ||
        (
            (!al_truthy(&(eb))) &&
            (symbolp(c) && ((!c.is_none()) && (string_downcase(c.to_string()) == "else")))
        )
    )
}

/// True when a `let` / `let*` binding list (or a named `let`'s name) binds the name `else`.
// local
fn xae_t15r_binds_else_p(bnds: Val) -> bool {
    if (symbolp(bnds) && (!bnds.is_none())) {
        (string_downcase(bnds.to_string()) == "else")
    } else if (!pairp(bnds)) {
        None
    } else if al_truthy(&(xae_t15r_else_binder_p(head(bnds)))) {
        true
    } else {
        xae_t15r_binds_else_p(tail(bnds))
    }
}

/// True when one binding `(else v)`, `((else T) v)` or a bare `else` names `else`.
// local
fn xae_t15r_else_binder_p(b: Val) -> bool {
    let lhs = (if pairp(b) { head(b) } else { b });
    if (pairp(lhs) && symbolp(head(lhs)) && (!head(lhs).is_none())) {
        (string_downcase(head(lhs).to_string()) == "else")
    } else if (symbolp(lhs) && (!lhs.is_none())) {
        (string_downcase(lhs.to_string()) == "else")
    } else {
        None
    }
}

/// Lowercase name of raw type `rt` when it is a variable of `tpset`, else nil.
// local
fn xae_t15r_tv_of(rt: Val, tpset: Val) -> Val {
    if (symbolp(rt) && (!rt.is_none()) && tpset.contains_key(string_downcase(rt.to_string()))) {
        string_downcase(rt.to_string())
    } else {
        None
    }
}

/// Last element of a proper list.
// local
fn xae_t15r_last(xs: Val) -> Val {
    if pairp(tail(xs)) {
        xae_t15r_last(tail(xs))
    } else {
        head(xs)
    }
}

/// Checks a new associated type name against the Section 3.2 namespace in the compiler's order and wording
/// (`xa-trat-chk-name`): builtin type, trait type parameter, declared type or alias, another trait's method or
/// associated type, then a duplicate in the same trait. Returns t when the name is free and raises otherwise.
pub fn xae_t15r_assoc_clash(anm: String, tname: String, tpset: Val, smap: Val, seen: Val) -> bool {
    let base = xae_base_name(anm);
    let mt = xae_trait_of_method(anm, smap);
    let oat = smap.get(string_to_symbol(concat("__trait_at:", anm)));
    let what = (if (al_truthy(&(xae_known_type_sym_p(string_to_symbol(base)))) || (base == "record")) { concat("builtin type ", base) } else { (if tpset.contains_key(anm) { concat("type parameter ", anm) } else { (if ((!((smap.get(string_to_symbol(concat("__stype:", anm)))).is_none())) ||
        (!((smap.get(string_to_symbol(concat("__dtype:", anm)))).is_none())) ||
        (!((xae_lookup_alias(anm, smap)).is_none()))) { concat("type ", anm) } else { (if (!mt.is_none()) { concat("trait ", string_downcase(mt.to_string())) } else { (if (!oat.is_none()) { concat("trait ", string_downcase((al_at(oat, 0)).to_string())) } else { (if seen.contains_key(anm) { xae_raise(concat("Trait error: duplicate associated type ", anm, " in trait ", tname)) } else { "" }) }) }) }) }) });
    if (what == "") {
        true
    } else {
        xae_raise(concat("Trait error: associated type ", anm, " of trait ", tname, " collides with ", what))
    }
}

/// Binder wording of the compiler's unguarded record cast diagnostic (`xa-gtrec-chk-binder-cast`) for an audit flow
/// context: `let binder`, `bind binder`, or `setq`.
pub fn xae_t15r_binder_word(k: Symbol) -> String {
    if al_eq(k, sym("bind")) {
        "bind binder"
    } else if al_eq(k, sym("setq")) {
        "setq"
    } else {
        "let binder"
    }
}

/// Compiler-style display of an impl's target tuple for diagnostics: the lone target as written, or the whole tuple.
pub fn xae_t15r_tgt_disp(targets: Val) -> String {
    string_downcase(xae_format_sexp((if (pairp(targets) && tail(targets).is_none()) { head(targets) } else { targets })))
}

/// Rejects the first expected required key that the actual record only has as optional.
pub fn xae_t15r_chk_optreq(ks: Val, a_fm: Val, e_fm: Val) -> bool {
    if (!pairp(ks)) {
        true
    } else if (a_fm.contains_key(head(ks)) &&
        (!(al_truthy(&(al_at(e_fm.get(head(ks)), 0))))) &&
        al_truthy(&(al_at(a_fm.get(head(ks)), 0)))) {
        xae_raise(concat("Type error: optional record key ", head(ks), " cannot satisfy required key ", head(ks)))
    } else {
        xae_t15r_chk_optreq(tail(ks), a_fm, e_fm)
    }
}

/// Rejects the first expected key absent from the actual record: a required one always, an optional one when the
/// open actual might hold it at another type.
pub fn xae_t15r_chk_missing(ks: Val, a_cl: Val, a_fm: Val, e_fm: Val) -> bool {
    if (!pairp(ks)) {
        true
    } else if a_fm.contains_key(head(ks)) {
        xae_t15r_chk_missing(tail(ks), a_cl, a_fm, e_fm)
    } else if (!(al_truthy(&(al_at(e_fm.get(head(ks)), 0))))) {
        xae_raise(concat("Type error: record is missing required key ", head(ks)))
    } else if (!al_truthy(&(a_cl))) {
        xae_raise(concat("Type error: open record may hold key ", head(ks), " at another type"))
    } else {
        xae_t15r_chk_missing(tail(ks), a_cl, a_fm, e_fm)
    }
}

/// Rejects an associated type binding that names a variable the impl cannot declare, with the compiler's wording and
/// walk order (`xa-trat-chk-bind-loop`): an effect variable such as `!e`, a row variable after `&open`, a symbolic
/// `vec` length, or a constructor head that is neither builtin nor declared (`(i64 str)`, `(Foo i64)`). A `fn`
/// parameter list is a list of types. Uniqueness annotations and plain symbols are left to the regular validation.
pub fn xae_t15r_chk_binding(x: Val, whole: Val, smap: Val) -> bool {
    let h = if (pairp(x) && al_truthy(&(xae_proper_list_p(x))) && symbolp(head(x)) && (!head(x).is_none())) {
        string_downcase(head(x).to_string())
    } else {
        ""
    };
    if (symbolp(x) && al_truthy(&(xae_eff_sym_shape_p(x)))) {
        let base = xae_unbang_type_str(x);
        if ((base == "pure") || al_truthy(&(xae_cap_name_valid_p(base)))) {
            true
        } else {
            xae_t15r_undeclared(whole, x)
        }
    } else if ((h == "") || (h == "quote") || (al_at(h, 0) == 33)) {
        true
    } else if ((h == "fn") || (h == "function")) {
        if pairp(head(tail(x))) {
            xae_t15r_chk_binding_list(head(tail(x)), whole, smap);
        } else {
            xae_t15r_chk_binding(head(tail(x)), whole, smap);
        }
        xae_t15r_chk_binding_list(tail(tail(x)), whole, smap)
    } else if al_truthy(&(xae_t15_record_head_p(h))) {
        xae_t15r_chk_binding_rec(tail(x), whole, smap)
    } else if ((h == "dyn") && (xae_proper_list_len_loop(x, 0) == 2)) {
        xae_t15r_chk_binding_dyn(head(tail(x)), whole, smap)
    } else if (!((xae_t15r_vecn_len(x, h)).is_none())) {
        let n = head(xae_t15r_vecn_len(x, h));
        if (!(numberp(n) && (!f64p(n)) && (n >= 0) && (n <= 1048576))) {
            xae_t15r_undeclared(whole, n)
        } else if (h == "vec") {
            xae_t15r_chk_binding(head(tail(x)), whole, smap)
        } else {
            true
        }
    } else if al_truthy(&(xae_t15r_bind_head_ok_p(h, smap))) {
        xae_t15r_chk_binding_list(tail(x), whole, smap)
    } else {
        xae_t15r_undeclared(whole, head(x))
    }
}

/// Length slot of a length-indexed vector type, as the compiler's `xa-vecn-parse` reads one: `(list N)` for
/// `(vec T N)` or a packed `(f64-vec N)` / `(i64-vec N)` / `(f32-vec N)` / `(i32-vec N)` / `(u8-vec N)` whose `N` is an
/// integer literal or a plausible length name, else nil.
// local
fn xae_t15r_vecn_len(x: Val, h: String) -> Val {
    let n = xae_proper_list_len_loop(x, 0);
    if ((h == "vec") && (n == 3) && al_truthy(&(xae_t15r_len_arg_p(nth(2, x))))) {
        vec![nth(2, x)]
    } else if (((h == "f64-vec") ||
            (h == "i64-vec") ||
            (h == "f32-vec") ||
            (h == "i32-vec") ||
            (h == "u8-vec")) &&
        (n == 2) &&
        al_truthy(&(xae_t15r_len_arg_p(head(tail(x)))))) {
        vec![head(tail(x))]
    } else {
        None
    }
}

/// True for a value that may sit in a vector length slot (`xa-vecn-len-arg-p`): an integer literal, or a symbol that
/// is not an effect token, a reserved builtin type name or a numeric type name.
// local
fn xae_t15r_len_arg_p(x: Val) -> bool {
    if numberp(x) {
        (!f64p(x))
    } else if (!(symbolp(x) && (!x.is_none()))) {
        None
    } else {
        let s = string_downcase(x.to_string());
        (!((s.len() == 0) || (al_at(s, 0) == 33) || al_truthy(&(xae_t15r_reserved_type_name_p(s)))))
    }
}

/// The compiler's reserved builtin type names (`xa-builtin-type-name-p`) plus the numeric names `num` / `number`.
// local
fn xae_t15r_reserved_type_name_p(s: String) -> bool {
    (xae_t15r_str_set(vec![
        "any",
        "t",
        "nil",
        "_",
        "i64",
        "int",
        "fixnum",
        "f64",
        "float",
        "bool",
        "boolean",
        "str",
        "string",
        "sym",
        "symbol",
        "slice",
        "strbuf",
        "f64-vec",
        "i64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "vec",
        "vector",
        "pvec",
        "map",
        "pid",
        "pair",
        "list",
        "fn",
        "function",
        "values",
        "struct",
        "data",
        "type",
        "module",
        "import",
        "?",
        "tuple",
        "future",
        "or",
        "record",
        "num",
        "number"
    ], HashMap::new())).contains_key(s)
}

/// Raises the compiler's undeclared-variable diagnostic for associated type binding `whole`.
// local
fn xae_t15r_undeclared(whole: Val, x: Val) -> Val {
    xae_raise(concat("Type error: associated type binding ", xae_format_sexp(whole), " names undeclared variable ", string_downcase((if stringp(x) { x } else { xae_format_sexp(x) }))))
}

/// Walks the elements of a compound binding type for `xae-t15r-chk-binding`.
// local
fn xae_t15r_chk_binding_list(xs: Val, whole: Val, smap: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else {
        xae_t15r_chk_binding(head(xs), whole, smap);
        xae_t15r_chk_binding_list(tail(xs), whole, smap)
    }
}

/// Walks a `(dyn spec)` associated type binding: verifies the trait exists and checks effect and `(= (A) Ty)` args.
// local
fn xae_t15r_chk_binding_dyn(spec: Val, whole: Val, smap: Val) -> bool {
    if (symbolp(spec) && (!spec.is_none())) {
        let tn = string_downcase(spec.to_string());
        if (smap.get(string_to_symbol(concat("__trait:", tn)))).is_none() {
            xae_raise(concat("Type error: unknown trait ", tn, " in a dyn type"))
        } else {
            true
        }
    } else if (pairp(spec) &&
        al_truthy(&(xae_proper_list_p(spec))) &&
        symbolp(head(spec)) &&
        (!head(spec).is_none())) {
        let tn = string_downcase(head(spec).to_string());
        if (smap.get(string_to_symbol(concat("__trait:", tn)))).is_none() {
            xae_raise(concat("Type error: unknown trait ", tn, " in a dyn type"))
        } else {
            xae_t15r_chk_binding_dyn_args(tail(spec), whole, smap)
        }
    } else {
        xae_raise(concat("Type error: malformed dyn type ", xae_format_sexp(spec)))
    }
}

/// Checks effect arguments and `(= (A) Ty)` bindings inside a `(dyn (Trait ...))` associated type binding.
// local
fn xae_t15r_chk_binding_dyn_args(xs: Val, whole: Val, smap: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else {
        let a = head(xs);
        if (pairp(a) &&
            al_truthy(&(xae_proper_list_p(a))) &&
            (xae_proper_list_len_loop(a, 0) == 3) &&
            symbolp(head(a)) &&
            (!head(a).is_none()) &&
            (head(a).to_string() == "=")) {
            xae_t15r_chk_binding(nth(2, a), whole, smap);
        } else if pairp(a) {
            xae_t15r_chk_binding_list(a, whole, smap);
        } else {
            xae_t15r_chk_binding(a, whole, smap);
        }
        xae_t15r_chk_binding_dyn_args(tail(xs), whole, smap)
    }
}

/// Walks the arguments of a `record` binding type: a row variable after `&open` is undeclared, field types are walked.
// local
fn xae_t15r_chk_binding_rec(xs: Val, whole: Val, smap: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if (symbolp(head(xs)) && (string_downcase(head(xs).to_string()) == "&open")) {
        if (pairp(tail(xs)) && symbolp(head(tail(xs))) && (!head(tail(xs)).is_none())) {
            xae_t15r_undeclared(whole, head(tail(xs)))
        } else {
            true
        }
    } else if pairp(head(xs)) {
        xae_t15r_chk_binding_list(tail(head(xs)), whole, smap);
        xae_t15r_chk_binding_rec(tail(xs), whole, smap)
    } else {
        xae_t15r_chk_binding_rec(tail(xs), whole, smap)
    }
}

/// True for a constructor head a binding may apply: a builtin constructor (the compiler's `xa-builtin-type-ctor-p`)
/// or a declared struct, data type, alias or associated type.
// local
fn xae_t15r_bind_head_ok_p(h: String, smap: Val) -> bool {
    (
        (h == "vec") ||
        (
            (h == "list") ||
            (
                (h == "pvec") ||
                (
                    (h == "map") ||
                    (
                        (h == "pair") ||
                        (
                            (h == "values") ||
                            (
                                (h == "struct") ||
                                (
                                    (h == "?") ||
                                    (
                                        (h == "tuple") ||
                                        (
                                            (h == "future") ||
                                            (
                                                (h == "pid") ||
                                                (
                                                    (h == "or") ||
                                                    (
                                                        (!((smap.get(string_to_symbol(concat("__typ_decl:", h)))).is_none())) ||
                                                        (
                                                            (!((smap.get(string_to_symbol(concat("__trait_at:", h)))).is_none())) ||
                                                            (!((xae_lookup_alias(h, smap)).is_none()))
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

/// Checks each method of a Wave-T15 impl against the trait signature instantiated at the impl's targets, as the
/// compiler's `xa-tr-chk-params` and return check do: the trait type is alias-expanded with the trait parameters
/// shadowing aliases, then instantiated through `submap`, and the impl type is expanded with the impl variables `btp`
/// shadowing aliases. Positions whose trait type mentions an associated projection are left to resolution.
pub fn xae_t15r_chk_mp_sigs(dfs: Val, trec: Val, tname: String, disp: String, submap: Val, btp: Val, smap: Val) -> bool {
    if (!pairp(dfs)) {
        true
    } else {
        let d = head(dfs);
        let rec = if (pairp(d) &&
                al_truthy(&(xae_proper_list_p(d))) &&
                pairp(tail(d)) &&
                symbolp(head(tail(d))) &&
                (!head(tail(d)).is_none())) {
            xae_trait_method_rec(al_at(trec, 2), string_downcase(head(tail(d)).to_string()))
        } else {
            None
        };
        if (rec.is_none() || (!pairp(tail(tail(d))))) {
            xae_t15r_chk_mp_sigs(tail(dfs), trec, tname, disp, submap, btp, smap)
        } else {
            let mlow = al_at(rec, 0);
            let ttps = xae_t15r_str_set(xae_t15_trec_tps(trec), HashMap::new());
            let after = tail(tail(tail(d)));
            xae_t15r_chk_mp_params(nth(2, d), al_at(rec, 1), mlow, tname, disp, ttps, submap, btp, smap);
            if (al_truthy(&(xae_return_arrow_p(after))) && pairp(tail(after))) {
                xae_t15r_chk_mp_one(head(xae_split_ret_refinement(head(tail(after)), smap, btp)), head(xae_split_ret_refinement(al_at(rec, 2), smap, ttps)), concat("method ", mlow), "must return", tname, disp, ttps, submap, btp, smap, true);
            } else {
                true;
            }
            xae_t15r_chk_mp_sigs(tail(dfs), trec, tname, disp, submap, btp, smap)
        }
    }
}

/// Checks impl parameters `ps` against trait parameter signatures `sigs` position by position.
// local
fn xae_t15r_chk_mp_params(ps: Val, sigs: Val, mlow: String, tname: String, disp: String, ttps: Val, submap: Val, btp: Val, smap: Val) -> bool {
    if ((!pairp(ps)) || (!pairp(sigs))) {
        true
    } else if (!(pairp(head(ps)) &&
        symbolp(head(head(ps))) &&
        pairp(tail(head(ps))) &&
        pairp(head(sigs)) &&
        pairp(tail(head(sigs))))) {
        xae_t15r_chk_mp_params(tail(ps), tail(sigs), mlow, tname, disp, ttps, submap, btp, smap)
    } else {
        xae_t15r_chk_mp_one(head(tail(head(ps))), head(tail(head(sigs))), concat("parameter ", string_downcase(head(head(ps)).to_string()), " of method ", mlow), "must have type", tname, disp, ttps, submap, btp, smap, None);
        xae_t15r_chk_mp_params(tail(ps), tail(sigs), mlow, tname, disp, ttps, submap, btp, smap)
    }
}

/// Compares one impl signature type with the instantiated trait type (effect arguments covariant, as for N = 1).
// local
fn xae_t15r_chk_mp_one(actual: Val, expected: Val, pre: String, verb: String, tname: String, disp: String, ttps: Val, submap: Val, btp: Val, smap: Val, is_ret: bool) -> bool {
    if (al_truthy(&(xae_t15_has_open_ty_p(expected, HashMap::new(), smap))) ||
        (!al_truthy(&(xae_type_tree_proper_p(vec![actual])))) ||
        (!al_truthy(&(xae_type_tree_proper_p(vec![expected]))))) {
        true
    } else {
        let want = xae_impl_sig_type(
            xae_t15_subst_many(
                xae_expand_type(
                    xae_t15r_strip_refine(expected, smap, ttps),
                    smap,
                    ttps,
                    HashMap::new(),
                    HashMap::new()
                ),
                submap
            ),
            smap,
            btp
        );
        let got = xae_impl_sig_type(xae_t15r_strip_refine(actual, smap, btp), smap, btp);
        if al_truthy(&(if al_truthy(&(is_ret)) {
            xae_ty_flows_p(got, want, smap)
        } else {
            xae_ty_flows_p(want, got, smap)
        })) {
            true
        } else {
            xae_raise(concat("Impl error: ", pre, " of trait ", tname, " for ", disp, " ", verb, " ", xae_format_sexp(want)))
        }
    }
}

/// Base type of an inline refinement type `(T v pred)` (the refinement is a contract, not part of the signature the
/// impl checks compare, as the compiler's refinement desugaring leaves it); any other type is returned unchanged.
pub fn xae_t15r_strip_refine(ty: Val, smap: Val, tpset: Val) -> Val {
    if al_truthy(&(xae_t12_refine_p(ty, smap, tpset))) {
        head(ty)
    } else {
        ty
    }
}

