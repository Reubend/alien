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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Canonical lowercase spelling of a trait, type, method, or binder symbol, used as the key of every T9C table.
pub fn xan_t9c_lc(x: Val) -> Val {
    string_downcase(x.to_string())
}

/// Canonical key of a type an impl may be written for. A named type keys by its lowercase spelling; a
/// container type keys by the lowercase rendering of its whole expression, so `(list i64)` names exactly one
/// impl and can never collide with a declared name (a declared name holds no parenthesis).
pub fn xan_t9c_ty_key(ty: Val) -> Val {
    let c = xan_canon_prim_type_expr(ty);
    if symbolp(c) {
        xan_t9c_lc(c)
    } else {
        string_downcase(format_sexp(c))
    }
}

/// Membership of a type in a list of types, compared by canonical key so container types compare structurally.
pub fn xan_t9c_ty_mem_p(ty: Val, tys: Val) -> Val {
    if tys.is_none() {
        None
    } else if (xan_t9c_ty_key(ty) == xan_t9c_ty_key(head(tys))) {
        true
    } else {
        xan_t9c_ty_mem_p(ty, tail(tys))
    }
}

/// The scalars this verifier models exactly, the base case of every modelled type. Wave-T11 adds the exact
/// unbounded `int`; `num` and `f64` stay out, so an impl on either fails closed as unmodelled.
pub fn xan_t9c_scalar_type_p(s: Val) -> Val {
    ((s == "i64") || ((s == "int") || ((s == "bool") || (s == "str"))))
}

/// Only types this verifier models exactly may carry a trait impl, so no obligation is discharged vacuously:
/// the modelled scalars plus the declared pure struct and data types collected in `mts`.
pub fn xan_t9c_modeled_type_p(ty: Val, mts: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(ty))) {
        {
            let s = xan_t9c_ty_key(ty);
            al_or(xan_t9c_scalar_type_p(s), || mts.contains_key(s))
        }
    } else {
        None
    }
}

/// A readable type expression: a plain symbol, or a proper list of such shapes and numeric lengths. Anything
/// else (a sigil, a qualified name, a value) is refused so no junk can reach the receiver resolver.
pub fn xan_t9c_type_expr_p(ty: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(ty))) {
        ((!al_truthy(&(xan_sym_bang_p(ty)))) && (!al_truthy(&(xan_has_slash_p(ty.to_string())))))
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty)))) {
        xan_t9c_type_exprs_p(ty)
    } else {
        None
    }
}

/// Component check of `xan-t9c-type-expr-p`; a numeric component is the length of a `(vec T N)`.
pub fn xan_t9c_type_exprs_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if numberp(head(xs)) {
        xan_t9c_type_exprs_p(tail(xs))
    } else if (!al_truthy(&(xan_t9c_type_expr_p(head(xs))))) {
        None
    } else {
        xan_t9c_type_exprs_p(tail(xs))
    }
}

/// Canonical head of a container type expression, or the empty string for anything else.
pub fn xan_t9c_ty_head(ty: Val) -> Val {
    if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) {
        xan_t9c_lc(head(ty))
    } else {
        ""
    }
}

/// Type `car` reads: the element of a `(list T)` or `(pvec T)`, or the left component of a `(pair A B)`.
/// This mirrors the compiler's own `xa-tr-elem-ty`, so the verifier types the receiver it will lower.
pub fn xan_t9c_car_ty(ty: Val) -> Val {
    let h = xan_t9c_ty_head(ty);
    let n = xan_proper_list_len(ty);
    if ((n == 2) && ((h == "list") || (h == "pvec"))) {
        nth(1, ty)
    } else if ((n == 3) && (h == "pair")) {
        nth(1, ty)
    } else {
        None
    }
}

/// Type `cdr` returns: a list spine keeps its own type, a `(pair A B)` yields its right component.
pub fn xan_t9c_cdr_ty(ty: Val) -> Val {
    let h = xan_t9c_ty_head(ty);
    let n = xan_proper_list_len(ty);
    if ((n == 2) && (h == "list")) {
        ty
    } else if ((n == 3) && (h == "pair")) {
        nth(2, ty)
    } else {
        None
    }
}

/// Element type `at`/`vec-ref` reads from a `(vec T)`, a length-indexed `(vec T N)`, or a `(pvec T)`.
pub fn xan_t9c_vec_elem_ty(ty: Val) -> Val {
    let h = xan_t9c_ty_head(ty);
    let n = xan_proper_list_len(ty);
    if ((n == 2) && ((h == "vec") || (h == "pvec"))) {
        nth(1, ty)
    } else if ((n == 3) && (h == "vec") && numberp(nth(2, ty))) {
        nth(1, ty)
    } else {
        None
    }
}

/// A type the receiver environment may carry: a modelled type, or a container of modelled types whose
/// elements `car`, `cdr`, `at` and `vec-ref` can be read back at a known type.
pub fn xan_t9c_env_type_p(ty: Val, mts: Val) -> Val {
    if al_truthy(&(xan_t9c_modeled_type_p(ty, mts))) {
        true
    } else if (!pairp(ty)) {
        None
    } else {
        let h = xan_t9c_ty_head(ty);
        let n = xan_proper_list_len(ty);
        if ((n == 2) && ((h == "list") || (h == "vec") || (h == "pvec"))) {
            xan_t9c_env_type_p(nth(1, ty), mts)
        } else if ((n == 3) && (h == "vec") && numberp(nth(2, ty))) {
            xan_t9c_env_type_p(nth(1, ty), mts)
        } else if ((n == 3) && (h == "pair")) {
            if al_truthy(&(xan_t9c_env_type_p(nth(1, ty), mts))) {
                xan_t9c_env_type_p(nth(2, ty), mts)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Field types one struct declaration declares, paired with a readability flag: a field spec that is not a
/// `(name type ...)` pair leaves the whole declaration unmodelled rather than modelled with a guessed field.
pub fn xan_t9c_mts_sfields(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, reverse(acc))
    } else if (!(pairp(fs) &&
        pairp(head(fs)) &&
        al_truthy(&(xan_proper_list_p(head(fs)))) &&
        (xan_proper_list_len(head(fs)) >= 2) &&
        symbolp(head(head(fs))) &&
        (!head(head(fs)).is_none()))) {
        cons(None, None)
    } else {
        xan_t9c_mts_sfields(tail(fs), cons(nth(1, head(fs)), acc))
    }
}

/// Field types of every variant of one data declaration, with the same readability flag.
pub fn xan_t9c_mts_dfields(vars: Val, acc: Val) -> Val {
    if vars.is_none() {
        cons(true, acc)
    } else if al_truthy(&(xan_name_sym_p(head(vars)))) {
        xan_t9c_mts_dfields(tail(vars), acc)
    } else if (pairp(head(vars)) &&
        al_truthy(&(xan_proper_list_p(head(vars)))) &&
        symbolp(head(head(vars))) &&
        (!head(head(vars)).is_none())) {
        let r = xan_t9c_mts_sfields(tail(head(vars)), None);
        if head(r).is_none() {
            cons(None, None)
        } else {
            xan_t9c_mts_dfields(tail(vars), xan_append_fast(acc, tail(r)))
        }
    } else {
        cons(None, None)
    }
}

/// Candidate declared types with their field types. A parameterized header or an unreadable field shape is
/// left out of the candidate set, so such a type is never modelled and every impl on it fails closed.
pub fn xan_t9c_mts_cands(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        xan_t9c_mts_cands(tail(forms), if (!(pairp(f) &&
                al_truthy(&(xan_proper_list_p(f))) &&
                symbolp(head(f)) &&
                pairp(tail(f)) &&
                al_truthy(&(xan_name_sym_p(head(tail(f))))))) {
            acc
        } else {
            {
                let hd = head(f);
                let nm = head(tail(f));
                if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
                    let r = xan_t9c_mts_sfields(tail(tail(f)), None);
                    if al_truthy(&(head(r))) {
                        map_put(acc, xan_t9c_lc(nm), tail(r))
                    } else {
                        acc
                    }
                } else if al_eq(hd, sym("data")) {
                    let r = xan_t9c_mts_dfields(tail(tail(f)), None);
                    if al_truthy(&(head(r))) {
                        map_put(acc, xan_t9c_lc(nm), tail(r))
                    } else {
                        acc
                    }
                } else {
                    acc
                }
            }
        })
    }
}

/// Seed the fixpoint with every candidate, which the removal rounds then narrow.
pub fn xan_t9c_mts_seed(keys: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        xan_t9c_mts_seed(tail(keys), map_put(acc, head(keys), true))
    }
}

/// True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
pub fn xan_t9c_mts_fields_ok_p(tys: Val, cur: Val) -> Val {
    if tys.is_none() {
        true
    } else if (!(al_truthy(&(xan_name_sym_p(head(tys)))) &&
        al_truthy(&({
            let s = xan_t9c_lc(head(tys));
            al_or(xan_t9c_scalar_type_p(s), || cur.contains_key(s))
        })))) {
        None
    } else {
        xan_t9c_mts_fields_ok_p(tail(tys), cur)
    }
}

/// One removal round over the surviving set, dropping every type that declares an unmodelled field type.
pub fn xan_t9c_mts_round(keys: Val, cands: Val, cur: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        xan_t9c_mts_round(tail(keys), cands, cur, if al_truthy(&(xan_t9c_mts_fields_ok_p(al_map_get_or(cands, head(keys), None), cur))) {
            map_put(acc, head(keys), true)
        } else {
            acc
        })
    }
}

/// Greatest fixpoint of the removal round: a declared type survives only when every field type is modelled,
/// so one unmodelled field (f64, pid, future, a container, an unknown name) removes its owner and every
/// type that reaches it, while mutually recursive declarations of modelled fields stay modelled.
pub fn xan_t9c_mts_fix(cands: Val, cur: Val, fuel: Val) -> Val {
    let nxt = xan_t9c_mts_round(map_keys(cur), cands, cur, HashMap::new());
    if ((nxt.len() == cur.len()) || (fuel <= 0)) {
        nxt
    } else {
        xan_t9c_mts_fix(cands, nxt, al_wrap((fuel - 1)))
    }
}

/// Adds the Wave-T21 newtypes over a modelled scalar (`xan-t21a-nominal-scalars`) as field-free candidates, so
/// `(impl (Trait UserId) ...)`, a struct field of such a type and the `dyn` ADT a `(pack-dyn Trait (make-port p))`
/// generates all resolve on the newtype's own nominal key.
pub fn xan_t9c_mts_add_nominal(ks: Val, cands: Val) -> Val {
    if ks.is_none() {
        cands
    } else {
        xan_t9c_mts_add_nominal(tail(ks), map_put(cands, head(ks), None))
    }
}

/// Declared struct and data types (plus the nominal newtypes `nts`) this verifier models exactly, keyed by name.
pub fn xan_t9c_mts(forms: Val, nts: Val) -> Val {
    let cands = xan_t9c_mts_add_nominal(map_keys(nts), xan_t9c_mts_cands(forms, HashMap::new()));
    let ks = map_keys(cands);
    xan_t9c_mts_fix(cands, xan_t9c_mts_seed(ks, HashMap::new()), xan_proper_list_len(ks))
}

/// Result types of the accessors and functional updaters one struct declaration generates.
pub fn xan_t9c_sop_fields(nstr: Val, nm: Val, fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let fnm = xan_t9c_lc(head(head(fs)));
        let fty = nth(1, head(fs));
        xan_t9c_sop_fields(nstr, nm, tail(fs), map_put(if al_truthy(&(xan_t9c_type_expr_p(fty))) {
            map_put(acc, concat(nstr, "-", fnm), fty)
        } else {
            acc
        }, concat(nstr, "-with-", fnm), nm))
    }
}

/// Result types of every operation one struct declaration generates, so a trait call on a field read or on a
/// freshly constructed record resolves at the type the compiler gives it.
pub fn xan_t9c_sop_struct(nm: Val, fs: Val, acc: Val) -> Val {
    let nstr = xan_t9c_lc(nm);
    xan_t9c_sop_fields(nstr, nm, fs, xan_t9c_put_sym_keys(xan_struct_make_syms(nm), nm, map_put(acc, concat(nstr, "-p"), sym("bool"))))
}

/// Result types of the constructor, predicate and accessors of one data variant.
pub fn xan_t9c_sop_var(dnm: Val, v: Val, acc: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(v))) {
        map_put(map_put(acc, xan_t9c_lc(v), dnm), concat(xan_t9c_lc(v), "-p"), sym("bool"))
    } else {
        let vstr = xan_t9c_lc(head(v));
        xan_t9c_sop_vfields(vstr, tail(v), map_put(map_put(acc, vstr, dnm), concat(vstr, "-p"), sym("bool")))
    }
}

/// Accessor result types of one data variant's fields.
pub fn xan_t9c_sop_vfields(vstr: Val, fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let fnm = xan_t9c_lc(head(head(fs)));
        let fty = nth(1, head(fs));
        xan_t9c_sop_vfields(vstr, tail(fs), if al_truthy(&(xan_t9c_type_expr_p(fty))) {
            map_put(acc, concat(vstr, "-", fnm), fty)
        } else {
            acc
        })
    }
}

/// Result types of every operation one data declaration generates, variant by variant.
pub fn xan_t9c_sop_data(nm: Val, vars: Val, acc: Val) -> Val {
    if vars.is_none() {
        acc
    } else {
        xan_t9c_sop_data(nm, tail(vars), xan_t9c_sop_var(nm, head(vars), acc))
    }
}

/// Index the operations every readable struct and data declaration generates with their result types.
pub fn xan_t9c_sops(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        xan_t9c_sops(tail(forms), if (!(pairp(f) &&
                al_truthy(&(xan_proper_list_p(f))) &&
                symbolp(head(f)) &&
                pairp(tail(f)) &&
                al_truthy(&(xan_name_sym_p(head(tail(f))))))) {
            acc
        } else {
            {
                let hd = head(f);
                let nm = head(tail(f));
                if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
                    let r = xan_t9c_mts_sfields(tail(tail(f)), None);
                    if al_truthy(&(head(r))) {
                        xan_t9c_sop_struct(nm, tail(tail(f)), acc)
                    } else {
                        acc
                    }
                } else if al_eq(hd, sym("data")) {
                    let r = xan_t9c_mts_dfields(tail(tail(f)), None);
                    if al_truthy(&(head(r))) {
                        xan_t9c_sop_data(nm, tail(tail(f)), map_put(acc, concat(xan_t9c_lc(nm), "-p"), sym("bool")))
                    } else {
                        acc
                    }
                } else {
                    acc
                }
            }
        })
    }
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
pub fn xan_t9c_hex(v: Val) -> Val {
    (&"0123456789abcdef"[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Z-encodes one lowercased name component exactly as the compiler's `xa-tr-zenc` does: `[a-y0-9]` is kept, `z`
/// doubles and every other byte becomes `z<hh>`, so components never contain `_` and the names are injective.
pub fn xan_t9c_zenc_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        xan_t9c_zenc_loop(s, al_wrap((i + 1)), n, concat(acc, (if (c == 122) { "zz" } else { (if (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57))) { (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { concat("z", xan_t9c_hex(al_div(c, 16)), xan_t9c_hex(al_mod(c, 16))) }) })))
    }
}

/// Z-encoded component of a generated name.
pub fn xan_t9c_zenc(s: Val) -> Val {
    xan_t9c_zenc_loop(s, 0, s.len(), "")
}

/// Index just past the last `__` of a flattened name, or 0 when it carries none. Module flattening joins a
/// module name to a member name with exactly that separator.
pub fn xan_t9c_last_uu(s: Val, i: Val, last: Val) -> Val {
    if (al_wrap((i + 1)) >= s.len()) {
        last
    } else if ((al_at(s, i) == 95) && (al_at(s, al_wrap((i + 1))) == 95)) {
        xan_t9c_last_uu(s, al_wrap((i + 2)), al_wrap((i + 2)))
    } else {
        xan_t9c_last_uu(s, al_wrap((i + 1)), last)
    }
}

/// Method component of a lowered impl name: the method's own base name, with its trait's module prefix
/// stripped. The trait component already carries that prefix, so stripping it keeps the generated name both
/// injective and identical to the compiler's, which also names the method by its base name.
pub fn xan_t9c_meth_base(trlc: Val, mlc: Val) -> Val {
    let cut = xan_t9c_last_uu(trlc, 0, 0);
    if ((cut > 0) &&
        (mlc.len() > cut) &&
        al_truthy(&(string_eq_at(
            mlc,
            0,
            (&trlc[0..cut] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        )))) {
        (&mlc[cut..mlc.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        mlc
    }
}

/// Mangled name of a lowered impl method, the only entry point through which a trait call is ever verified. It is
/// the compiler's own `__xat_impl_<trait>_<type>_<method>` name, so a verified model names the binary's function.
pub fn xan_t9c_impl_name(trlc: Val, tylc: Val, mlc: Val) -> Val {
    string_to_symbol(concat("__xat_impl_", xan_t9c_zenc(trlc), "_", xan_t9c_zenc(tylc), "_", xan_t9c_zenc(xan_t9c_meth_base(trlc, mlc))))
}

/// Suffix accumulator naming one monomorphic instance, one `_<type>` per constrained type parameter.
pub fn xan_t9c_inst_sfx(tys: Val, acc: Val) -> Val {
    if tys.is_none() {
        acc
    } else {
        xan_t9c_inst_sfx(tail(tys), concat(acc, "_", xan_t9c_zenc(xan_t9c_ty_key(head(tys)))))
    }
}

/// Mangled name of one monomorphic instance of a constrained generic, for example max-of__xat_i64.
pub fn xan_t9c_inst_name(f: Val, tys: Val) -> Val {
    string_to_symbol(concat(f.to_string(), "__xat", xan_t9c_inst_sfx(tys, "")))
}

/// Impl table key pairing a trait with the concrete type it is implemented for.
pub fn xan_t9c_impl_key(trlc: Val, tylc: Val) -> Val {
    concat(trlc, "|", tylc)
}

/// Impl table key of one lowered method inside a (trait, type) impl block.
pub fn xan_t9c_meth_key(trlc: Val, tylc: Val, mlc: Val) -> Val {
    concat(trlc, "|", tylc, "|", mlc)
}

/// Declared traits, keyed by canonical trait name.
pub fn xan_t9c_gt_traits(gt: Val) -> Val {
    al_at(gt, 0)
}

/// Owning trait of every globally unique trait method name.
pub fn xan_t9c_gt_mmap(gt: Val) -> Val {
    al_at(gt, 1)
}

/// Set of (trait, type) pairs that have an impl block.
pub fn xan_t9c_gt_implset(gt: Val) -> Val {
    al_at(gt, 2)
}

/// Lowered record of every impl method, keyed by trait, type, and method.
pub fn xan_t9c_gt_implmeth(gt: Val) -> Val {
    al_at(gt, 3)
}

/// Constrained generic records, keyed by canonical function name.
pub fn xan_t9c_gt_gmap(gt: Val) -> Val {
    al_at(gt, 5)
}

/// Declared return types of every callable name, used to infer trait receivers through calls.
pub fn xan_t9c_gt_rmap(gt: Val) -> Val {
    al_at(gt, 6)
}

/// Concrete type tuples each constrained generic is monomorphized at.
pub fn xan_t9c_gt_imap(gt: Val) -> Val {
    al_at(gt, 7)
}

/// Declared struct and data types this verifier models exactly, the types an impl may be written for.
pub fn xan_t9c_gt_mts(gt: Val) -> Val {
    al_at(gt, 8)
}

/// Signatures of the program's plain parametric defs, so a call through one still types its result.
pub fn xan_t9c_gt_smap(gt: Val) -> Val {
    al_at(gt, 9)
}

/// Name of a plain or parameterized def header without validating it, for error context and collision checks.
pub fn xan_t9c_hdr_name(hdr: Val) -> Val {
    if symbolp(hdr) {
        hdr
    } else if (pairp(hdr) && symbolp(head(hdr))) {
        head(hdr)
    } else {
        None
    }
}

/// Scan a def header's parameter list for a `(tyvar Trait ...)` constraint list that marks the header as constrained.
pub fn xan_t9c_any_constraint_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (pairp(head(ps)) &&
        al_truthy(&(xan_proper_list_p(head(ps)))) &&
        (xan_proper_list_len(head(ps)) >= 2)) {
        true
    } else {
        xan_t9c_any_constraint_p(tail(ps))
    }
}

/// A def header is a constrained generic exactly when it binds at least one (tyvar Trait) constraint pair.
pub fn xan_t9c_constrained_hdr_p(hdr: Val) -> Val {
    if pairp(hdr) {
        if al_truthy(&(xan_proper_list_p(hdr))) {
            (if symbolp(head(hdr)) { xan_t9c_any_constraint_p(tail(hdr)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a program uses any Wave-T9C form, so programs without traits take the untouched fast path.
pub fn xan_t9c_present_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (!(pairp(head(forms)) &&
        al_truthy(&(xan_proper_list_p(head(forms)))) &&
        symbolp(head(head(forms))))) {
        xan_t9c_present_p(tail(forms))
    } else {
        let f = head(forms);
        if (al_eq(head(f), sym("trait")) || al_eq(head(f), sym("impl"))) {
            true
        } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
            pairp(tail(f)) &&
            al_truthy(&(xan_t9c_constrained_hdr_p(head(tail(f)))))) {
            true
        } else {
            xan_t9c_present_p(tail(forms))
        }
    }
}

/// Push a vector literal's elements onto a traversal stack so the reserved-name scan sees vector contents too.
pub fn xan_t9c_push_vec(v: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xan_t9c_push_vec(v, al_wrap((i - 1)), cons(al_at(v, i), acc))
    }
}

/// Find any source symbol inside the reserved __xat_ namespace, which would let a program forge a lowered name.
pub fn xan_t9c_scan_reserved(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if pairp(e) {
            xan_t9c_scan_reserved(cons(head(e), cons(tail(e), tail(stk))))
        } else if vecp(e) {
            xan_t9c_scan_reserved(xan_t9c_push_vec(e, al_wrap((e.len() - 1)), tail(stk)))
        } else if (symbolp(e) && (!e.is_none()) && al_truthy(&(xan_str_contains_p(xan_t9c_lc(e), "__xat_")))) {
            e.to_string()
        } else {
            xan_t9c_scan_reserved(tail(stk))
        }
    }
}

/// True when a lowercased name holds at least one ASCII letter, so a punctuation operator never passes.
pub fn xan_t9c_has_letter_p(s: Val, i: Val) -> Val {
    if (i >= s.len()) {
        None
    } else if ((al_at(s, i) >= 97) && (al_at(s, i) <= 122)) {
        true
    } else {
        xan_t9c_has_letter_p(s, al_wrap((i + 1)))
    }
}

/// Reader sugar, compiler special forms, declaration keywords, and standard macro heads: syntax the verifier
/// either models itself or refuses as unknown. Capturing one would turn a guard into an impl of the author's
/// choosing, so none of them may name a trait method or a constrained generic.
pub fn xan_t9c_syntax_name_p(s: Val) -> Val {
    (
        (s == "when") ||
        (
            (s == "unless") ||
            (
                (s == "assert") ||
                (
                    (s == "defmacro") ||
                    (
                        (s == "quasiquote") ||
                        (
                            (s == "unquote") ||
                            (
                                (s == "unquote-splicing") ||
                                (
                                    (s == "setq") ||
                                    (
                                        (s == "defvar") ||
                                        (
                                            (s == "while") ||
                                            (
                                                (s == "loop") ||
                                                (
                                                    (s == "dotimes") ||
                                                    (
                                                        (s == "catch-return") ||
                                                        (
                                                            (s == "return-val") ||
                                                            (
                                                                (s == "future") ||
                                                                (
                                                                    (s == "recv-match") ||
                                                                    (
                                                                        (s == "try") ||
                                                                        (
                                                                            (s == "xa-try") ||
                                                                            (
                                                                                (s == "throw") ||
                                                                                (
                                                                                    (s == "newtype") ||
                                                                                    (
                                                                                        (s == "uniq") ||
                                                                                        (
                                                                                            (s == "if-let") ||
                                                                                            (
                                                                                                (s == "when-let") ||
                                                                                                (
                                                                                                    (s == "and-let*") ||
                                                                                                    (
                                                                                                        (s == "cond-let") ||
                                                                                                        (
                                                                                                            (s == "let-ok") ||
                                                                                                            (
                                                                                                                (s == "let-result") ||
                                                                                                                (
                                                                                                                    (s == "let-some") ||
                                                                                                                    (
                                                                                                                        (s == "doto") ||
                                                                                                                        (
                                                                                                                            (s == "do-with") ||
                                                                                                                            (
                                                                                                                                (s == "as->") ||
                                                                                                                                (
                                                                                                                                    (s == "some->") ||
                                                                                                                                    (
                                                                                                                                        (s == "cond->") ||
                                                                                                                                        (
                                                                                                                                            (s == "->") ||
                                                                                                                                            (
                                                                                                                                                (s == "->>") ||
                                                                                                                                                (
                                                                                                                                                    (s == "extern-c") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "export-c") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "law") ||
                                                                                                                                                            ((s == "bidi-law") || ((s == "verify-theorem") || ((s == "with-arena") || (s == "par-let"))))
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

/// A trait method or constrained generic may never take the name of a builtin, special form, declaration
/// keyword, contract clause, or standard macro: the rewriter resolves calls by head name, so such a name
/// would silently redirect ordinary calls (contracts included) to an impl and model a program the compiler
/// never produces. Operator-shaped and reserved-prefix names are refused structurally, not by enumeration.
pub fn xan_t9c_reserved_name_p(nm: Val) -> Val {
    al_or(
        xan_reserved_op_p(nm),
        || {
            let s = xan_t9c_lc(nm);
            if (s == "type") {
                true
            } else {
                if (s == "trait") {
                    true
                } else {
                    if (s == "impl") {
                        true
                    } else {
                        if (s == "result") {
                            true
                        } else {
                            if (s == "->") {
                                true
                            } else {
                                if (s == "&rest") {
                                    true
                                } else {
                                    if (s == "_") {
                                        true
                                    } else {
                                        if (s == "t") {
                                            true
                                        } else {
                                            if (s == "nil") {
                                                true
                                            } else {
                                                al_or(
                                                    xan_builtin_type_name_p(s),
                                                    || al_or(
                                                        xan_t9c_syntax_name_p(s),
                                                        || al_or(string_eq_at(s, 0, "__"), || (!(al_truthy(&(xan_t9c_has_letter_p(s, 0))))))
                                                    )
                                                )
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
    )
}

/// True for an inline refinement type spelling `(T (>= result 0))`: a named base type followed by a
/// refinement predicate, read exactly as the compiler's return splitter reads it so a container type
/// such as `(list (list i64))` is never mistaken for one.
pub fn xan_t9c_refined_ty_p(ty: Val) -> bool {
    if pairp(ty) {
        if al_truthy(&(xan_proper_list_p(ty))) {
            if (xan_proper_list_len(ty) == 2) {
                if al_truthy(&(xan_name_sym_p(head(ty)))) {
                    xan_cc_ret_pred_head_p(head(tail(ty)))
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

/// Base type of a possibly inline-refined spelling: the refinement rides into the lowered function,
/// while every trait/impl signature comparison looks at the base type alone.
pub fn xan_t9c_ty_base(ty: Val) -> Val {
    if al_truthy(&(xan_t9c_refined_ty_p(ty))) {
        head(ty)
    } else {
        ty
    }
}

/// A trait method parameter or return type is either the trait's own type variable or a modelled type.
pub fn xan_t9c_mtype_ok_p(ty: Val, tvlc: Val, mts: Val) -> Val {
    let b = xan_t9c_ty_base(ty);
    al_or(
        (if al_truthy(&(xan_name_sym_p(b))) { (xan_t9c_lc(b) == tvlc) } else { None }),
        || xan_t9c_modeled_type_p(b, mts)
    )
}

/// Validate a trait method's typed parameter list: unique names, no sigils, and only modelled or self types.
pub fn xan_t9c_parse_mparams(ps: Val, tvlc: Val, seen: Val, acc: Val, ctx: Val, mts: Val) -> Val {
    if ps.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(ps)) {
        xan_err_cat("Malformed parameter list in ", ctx)
    } else {
        let p = head(ps);
        if (!(pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) == 2) &&
            al_truthy(&(xan_name_sym_p(head(p)))) &&
            (!al_truthy(&(xan_sym_bang_p(head(p))))))) {
            xan_err_cat("Every parameter must be a typed (name type) pair in ", ctx)
        } else if seen.contains_key(xan_t9c_lc(head(p))) {
            xan_err_cat("Duplicate parameter in ", ctx)
        } else if (xan_t9c_lc(head(p)) == "result") {
            xan_err_cat(
                "A trait method may not name a parameter result (result names the return value in contracts) in ",
                ctx
            )
        } else if (!(al_truthy(&(xan_t9c_mtype_ok_p(nth(1, p), tvlc, mts))))) {
            xan_err_cat("Unmodelled trait method parameter type in ", ctx)
        } else {
            xan_t9c_parse_mparams(tail(ps), tvlc, map_put(seen, xan_t9c_lc(head(p)), true), cons(p, acc), ctx, mts)
        }
    }
}

/// Collect the requires/ensures clauses of a trait method, refusing bodies and any capability annotation.
pub fn xan_t9c_parse_contracts(tail_2: Val, acc: Val, ctx: Val) -> Val {
    if tail_2.is_none() {
        cons(true, reverse(acc))
    } else {
        let c = head(tail_2);
        if al_truthy(&(xan_cap_form_p(c))) {
            xan_err_cat("Impure trait method: capability annotations are not allowed in ", ctx)
        } else if (pairp(c) &&
            al_truthy(&(xan_proper_list_p(c))) &&
            symbolp(head(c)) &&
            (al_eq(head(c), sym("requires")) || al_eq(head(c), sym("ensures")))) {
            xan_t9c_parse_contracts(tail(tail_2), cons(c, acc), ctx)
        } else {
            xan_err_cat("Only requires/ensures clauses may follow the return type in ", ctx)
        }
    }
}

/// Supertraits a trait declares, canonical and in declaration order.
pub fn xan_t9c_trec_supers(trec: Val) -> Val {
    if (trec.len() >= 4) {
        al_at(trec, 3)
    } else {
        None
    }
}

/// Default body of a trait method, or nil for a bodyless declaration an impl must supply.
pub fn xan_t9c_mrec_default(mrec: Val) -> Val {
    if (mrec.len() >= 5) {
        al_at(mrec, 4)
    } else {
        None
    }
}

/// Validate one bodyless trait method spec and return its (vec name params ret contracts nil) record.
pub fn xan_t9c_parse_method(spec: Val, tvlc: Val, tname: Val, mts: Val) -> Val {
    let ctx = concat("trait method in trait ", tname.to_string());
    if (!(pairp(spec) && al_truthy(&(xan_proper_list_p(spec))) && (xan_proper_list_len(spec) >= 4))) {
        xan_err_cat("Malformed ", ctx)
    } else if (!(al_truthy(&(xan_name_sym_p(head(spec)))) &&
        (!al_truthy(&(xan_sym_bang_p(head(spec))))) &&
        (!al_truthy(&(xan_has_slash_p(head(spec).to_string())))))) {
        xan_err_cat("Invalid method name in ", ctx)
    } else if al_truthy(&(xan_t9c_reserved_name_p(head(spec)))) {
        xan_err_cat("A trait method may not redefine a builtin or special name: ", head(spec).to_string())
    } else if (!(al_truthy(&(xan_proper_list_p(nth(1, spec)))))) {
        xan_err_cat("Malformed parameter list in ", concat(ctx, concat(": ", head(spec).to_string())))
    } else if (nth(1, spec)).is_none() {
        xan_err_cat(
            "A trait method needs a receiver parameter in ",
            concat(ctx, concat(": ", head(spec).to_string()))
        )
    } else if (!(al_truthy(&(xan_arrow_sym_p(nth(2, spec)))))) {
        xan_err_cat("Missing -> return type in ", concat(ctx, concat(": ", head(spec).to_string())))
    } else if (!(al_truthy(&(xan_t9c_mtype_ok_p(nth(3, spec), tvlc, mts))))) {
        xan_err_cat(
            "Unmodelled trait method return type in ",
            concat(ctx, concat(": ", head(spec).to_string()))
        )
    } else {
        let mctx = concat(ctx, concat(": ", head(spec).to_string()));
        xan_let_ok(
            (pv(xan_t9c_parse_mparams(nth(1, spec), tvlc, HashMap::new(), None, mctx, mts)))(cs(xan_t9c_parse_contracts(tail(tail(tail(tail(spec)))), None, mctx))),
            if (!(xan_t9c_lc(nth(1, head(pv))) == tvlc)) {
                xan_err_cat("A trait method must take the trait type as its first parameter in ", mctx)
            } else {
                cons(true, vec![head(spec), pv, nth(3, spec), cs, None])
            }
        )
    }
}

/// Validate one Wave-T11 default trait method `(def m ((x a) ...) -> R contract... body...)`. Its signature is
/// checked exactly as a bodyless spec; the body is kept so every impl that omits the method inherits it and
/// proves the trait's contracts at its own concrete type.
pub fn xan_t9c_parse_default_method(d: Val, tvlc: Val, tname: Val, mts: Val) -> Val {
    let ctx = concat("default method in trait ", tname.to_string());
    if (!(al_truthy(&(xan_proper_list_p(d))) && (xan_proper_list_len(d) >= 5))) {
        xan_err_cat("Malformed ", ctx)
    } else {
        xan_let_ok(
            (mr(xan_t9c_parse_method_sig(tail(d), tvlc, tname, mts, ctx)))(sp(xan_t9c_split_impl_tail(tail(tail(tail(tail(tail(d))))), None, concat(ctx, concat(": ", head(tail(d)).to_string()))))),
            cons(true, vec![al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), head(sp), tail(sp)])
        )
    }
}

/// Shared signature check of a trait method, over the `(name params -> ret ...)` tail both the bodyless and
/// the default spellings share. It returns the record without contracts or body, which each caller fills in.
pub fn xan_t9c_parse_method_sig(spec: Val, tvlc: Val, tname: Val, mts: Val, ctx: Val) -> Val {
    if (!(pairp(spec) && al_truthy(&(xan_proper_list_p(spec))) && (xan_proper_list_len(spec) >= 4))) {
        xan_err_cat("Malformed ", ctx)
    } else if (!(symbolp(head(spec)) &&
        (!head(spec).is_none()) &&
        (!(al_eq(head(spec), true))) &&
        (!al_truthy(&(xan_sym_bang_p(head(spec))))) &&
        (!al_truthy(&(xan_has_slash_p(head(spec).to_string())))))) {
        xan_err_cat("Invalid method name in ", ctx)
    } else if al_truthy(&(xan_t9c_reserved_name_p(head(spec)))) {
        xan_err_cat("A trait method may not redefine a builtin or special name: ", head(spec).to_string())
    } else if (!(al_truthy(&(xan_proper_list_p(nth(1, spec)))))) {
        xan_err_cat("Malformed parameter list in ", concat(ctx, concat(": ", head(spec).to_string())))
    } else if (nth(1, spec)).is_none() {
        xan_err_cat(
            "A trait method needs a receiver parameter in ",
            concat(ctx, concat(": ", head(spec).to_string()))
        )
    } else if (!(al_truthy(&(xan_arrow_sym_p(nth(2, spec)))))) {
        xan_err_cat("Missing -> return type in ", concat(ctx, concat(": ", head(spec).to_string())))
    } else if (!(al_truthy(&(xan_t9c_mtype_ok_p(nth(3, spec), tvlc, mts))))) {
        xan_err_cat(
            "Unmodelled trait method return type in ",
            concat(ctx, concat(": ", head(spec).to_string()))
        )
    } else {
        let mctx = concat(ctx, concat(": ", head(spec).to_string()));
        xan_let_ok(
            (pv(xan_t9c_parse_mparams(nth(1, spec), tvlc, HashMap::new(), None, mctx, mts)))(),
            if (!(xan_t9c_lc(nth(1, head(pv))) == tvlc)) {
                xan_err_cat("A trait method must take the trait type as its first parameter in ", mctx)
            } else {
                cons(true, vec![head(spec), pv, nth(3, spec)])
            }
        )
    }
}

/// Dispatch one trait member to the bodyless or the default-method parser.
pub fn xan_t9c_parse_trait_item(spec: Val, tvlc: Val, tname: Val, mts: Val) -> Val {
    if (pairp(spec) &&
        al_truthy(&(xan_proper_list_p(spec))) &&
        symbolp(head(spec)) &&
        al_truthy(&(xan_def_head_p(head(spec))))) {
        xan_t9c_parse_default_method(spec, tvlc, tname, mts)
    } else {
        xan_t9c_parse_method(spec, tvlc, tname, mts)
    }
}

/// Validate every method spec of a trait, refusing duplicate method names inside the declaration.
pub fn xan_t9c_parse_methods(ms: Val, tvlc: Val, tname: Val, seen: Val, acc: Val, mts: Val) -> Val {
    if ms.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (m(xan_t9c_parse_trait_item(head(ms), tvlc, tname, mts)))(),
            if seen.contains_key(xan_t9c_lc(al_at(m, 0))) {
                xan_err_cat(
                    "Duplicate trait method ",
                    concat((al_at(m, 0)).to_string(), concat(" in trait ", tname.to_string()))
                )
            } else {
                xan_t9c_parse_methods(tail(ms), tvlc, tname, map_put(seen, xan_t9c_lc(al_at(m, 0)), true), cons(m, acc), mts)
            }
        )
    }
}

/// Register a trait's methods as globally unique call names so every trait call has exactly one owning trait.
pub fn xan_t9c_reg_methods(ms: Val, trlc: Val, mmap: Val) -> Val {
    if ms.is_none() {
        cons(true, mmap)
    } else {
        let mlc = xan_t9c_lc(al_at(head(ms), 0));
        if mmap.contains_key(mlc) {
            xan_err_cat("Trait method name is not unique across traits: ", mlc)
        } else {
            xan_t9c_reg_methods(tail(ms), trlc, map_put(mmap, mlc, trlc))
        }
    }
}

/// Validate one `:super` entry `(Eq a)`: the supertrait must already be declared and must be applied to the
/// declaring trait's own type variable, which keeps a supertrait graph acyclic by construction (a trait can
/// only name traits declared before it).
pub fn xan_t9c_parse_super(e: Val, traits: Val, tvlc: Val, tname: Val) -> Val {
    if (!(pairp(e) &&
        al_truthy(&(xan_proper_list_p(e))) &&
        (xan_proper_list_len(e) == 2) &&
        symbolp(head(e)) &&
        symbolp(nth(1, e)))) {
        xan_err_cat("Malformed :super entry in trait ", tname.to_string())
    } else if (!traits.contains_key(xan_t9c_lc(head(e)))) {
        xan_err_cat(
            "Undeclared supertrait in trait ",
            concat(tname.to_string(), concat(": ", head(e).to_string()))
        )
    } else if (xan_t9c_lc(head(e)) == xan_t9c_lc(tname)) {
        xan_err_cat("A trait may not be its own supertrait: ", tname.to_string())
    } else if (!(xan_t9c_lc(nth(1, e)) == tvlc)) {
        xan_err_cat("A supertrait must be applied to the trait's own type parameter in ", tname.to_string())
    } else {
        cons(true, xan_t9c_lc(head(e)))
    }
}

/// Collect every `:super` entry of one trait, refusing duplicates.
pub fn xan_t9c_parse_supers_loop(es: Val, traits: Val, tvlc: Val, tname: Val, seen: Val, acc: Val) -> Val {
    if es.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (sl(xan_t9c_parse_super(head(es), traits, tvlc, tname)))(),
            if seen.contains_key(sl) {
                xan_err_cat("Duplicate supertrait in trait ", concat(tname.to_string(), concat(": ", sl)))
            } else {
                xan_t9c_parse_supers_loop(tail(es), traits, tvlc, tname, map_put(seen, sl, true), cons(sl, acc))
            }
        )
    }
}

/// Read a `:super` option in either the single `(Eq a)` or the grouped `((Eq a) (Show a))` spelling.
pub fn xan_t9c_parse_supers(sv: Val, traits: Val, tvlc: Val, tname: Val) -> Val {
    if (!(pairp(sv) && al_truthy(&(xan_proper_list_p(sv))))) {
        xan_err_cat("Malformed :super option in trait ", tname.to_string())
    } else if symbolp(head(sv)) {
        xan_t9c_parse_supers_loop(vec![sv], traits, tvlc, tname, HashMap::new(), None)
    } else {
        xan_t9c_parse_supers_loop(sv, traits, tvlc, tname, HashMap::new(), None)
    }
}

/// Add one trait and all of its supertraits to a bound set, bounded by `fuel` so no table can loop the walk.
pub fn xan_t9c_super_add(trlc: Val, traits: Val, acc: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        acc
    } else if al_truthy(&(xan_type_member_p(trlc, acc))) {
        acc
    } else if (!traits.contains_key(trlc)) {
        cons(trlc, acc)
    } else {
        xan_t9c_super_list(xan_t9c_trec_supers(traits.get(trlc)), traits, cons(trlc, acc), al_wrap((fuel - 1)))
    }
}

/// Walk a list of supertraits during the closure.
pub fn xan_t9c_super_list(trlcs: Val, traits: Val, acc: Val, fuel: Val) -> Val {
    if trlcs.is_none() {
        acc
    } else {
        xan_t9c_super_list(tail(trlcs), traits, xan_t9c_super_add(head(trlcs), traits, acc, fuel), fuel)
    }
}

/// Transitive supertrait closure of a bound list: a bound on `Ord` grants every trait `Ord` declares as a
/// supertrait, so a supertrait method call inside a constrained generic is justified by the bound written.
pub fn xan_t9c_super_closure(trlcs: Val, traits: Val) -> Val {
    reverse(xan_t9c_super_list(trlcs, traits, None, 64))
}

/// Every concrete type carrying an impl of `trlc` must also carry one of each supertrait, so a trait call the
/// supertrait bound justifies always has a lowered target.
pub fn xan_t9c_check_super_types(tys: Val, sups: Val, trlc: Val, implset: Val) -> Val {
    if tys.is_none() {
        cons(true, None)
    } else if (!(al_truthy(&(xan_t9c_has_all_impls(sups, xan_t9c_ty_key(head(tys)), implset))))) {
        xan_err_cat(
            "Missing supertrait impl for ",
            concat(trlc, concat(" at type ", xan_t9c_ty_key(head(tys))))
        )
    } else {
        xan_t9c_check_super_types(tail(tys), sups, trlc, implset)
    }
}

/// Check the supertrait obligation of every declared trait against the program's impl set.
pub fn xan_t9c_check_super_impls(trkeys: Val, traits: Val, impltypes: Val, implset: Val) -> Val {
    if trkeys.is_none() {
        cons(true, None)
    } else {
        let sups = xan_t9c_trec_supers(traits.get(head(trkeys)));
        if sups.is_none() {
            xan_t9c_check_super_impls(tail(trkeys), traits, impltypes, implset)
        } else {
            xan_let_ok(
                (_c(xan_t9c_check_super_types(al_map_get_or(impltypes, head(trkeys), None), sups, head(trkeys), implset)))(),
                xan_t9c_check_super_impls(tail(trkeys), traits, impltypes, implset)
            )
        }
    }
}

/// Validate a (trait (Name a) [:super ...] method ...) declaration and register its globally unique method names.
pub fn xan_t9c_add_trait(f: Val, traits: Val, mmap: Val, mts: Val) -> Val {
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    let rest = (if pairp(tail(f)) { tail(tail(f)) } else { None });
    let sup_p = (
        pairp(rest) &&
        (symbolp(head(rest)) && ((xan_t9c_lc(head(rest)) == ":super") && pairp(tail(rest))))
    );
    let sup_v = (if al_truthy(&(sup_p)) { head(tail(rest)) } else { None });
    let ms = (if al_truthy(&(sup_p)) { tail(tail(rest)) } else { rest });
    if (!(pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) == 2) &&
        symbolp(head(hdr)) &&
        symbolp(nth(1, hdr)))) {
        cons(None, "Invalid trait header: expected (trait (Name a) method ...)")
    } else if (head(hdr).is_none() ||
        al_eq(head(hdr), true) ||
        al_truthy(&(xan_sym_bang_p(head(hdr)))) ||
        al_truthy(&(xan_has_slash_p(head(hdr).to_string()))) ||
        al_truthy(&(xan_decl_reserved_type_name_p(xan_t9c_lc(head(hdr)))))) {
        xan_err_cat("Invalid trait name: ", head(hdr).to_string())
    } else if ((nth(1, hdr)).is_none() ||
        al_eq(nth(1, hdr), true) ||
        al_truthy(&(xan_sym_bang_p(nth(1, hdr)))) ||
        al_truthy(&(xan_has_slash_p((nth(1, hdr)).to_string()))) ||
        al_truthy(&(xan_builtin_type_name_p(xan_t9c_lc(nth(1, hdr)))))) {
        xan_err_cat("Invalid trait type parameter in trait ", head(hdr).to_string())
    } else if traits.contains_key(xan_t9c_lc(head(hdr))) {
        xan_err_cat("Duplicate trait declaration: ", head(hdr).to_string())
    } else if ms.is_none() {
        xan_err_cat("Trait declares no methods: ", head(hdr).to_string())
    } else {
        xan_let_ok(
            (sups(
                if al_truthy(&(sup_p)) {
                    xan_t9c_parse_supers(sup_v, traits, xan_t9c_lc(nth(1, hdr)), head(hdr))
                } else {
                    cons(true, None)
                }
            ))(
                mr(xan_t9c_parse_methods(ms, xan_t9c_lc(nth(1, hdr)), head(hdr), HashMap::new(), None, mts)),
                nm(xan_t9c_reg_methods(mr, xan_t9c_lc(head(hdr)), mmap))
            ),
            cons(true, cons(map_put(traits, xan_t9c_lc(head(hdr)), vec![head(hdr), nth(1, hdr), mr, sups]), nm))
        )
    }
}

/// Look up one method record of a trait by its canonical name.
pub fn xan_t9c_find_method(ms: Val, mlc: Val) -> Val {
    if ms.is_none() {
        None
    } else if (xan_t9c_lc(al_at(head(ms), 0)) == mlc) {
        head(ms)
    } else {
        xan_t9c_find_method(tail(ms), mlc)
    }
}

/// Compare an impl member's typed parameters against the trait's, requiring identical names and substituted types.
pub fn xan_t9c_params_match_p(ips: Val, tps: Val, tvlc: Val, tylc: Val) -> Val {
    if (ips.is_none() && tps.is_none()) {
        true
    } else if (ips.is_none() || tps.is_none()) {
        None
    } else if (!(pairp(head(ips)) &&
        al_truthy(&(xan_proper_list_p(head(ips)))) &&
        ((xan_proper_list_len(head(ips)) == 2) ||
            ((xan_proper_list_len(head(ips)) == 3) &&
                al_truthy(&(xan_cc_ret_pred_head_p(nth(2, head(ips))))))) &&
        symbolp(head(head(ips))) &&
        al_truthy(&(xan_t9c_type_expr_p(nth(1, head(ips))))))) {
        None
    } else if (!(xan_t9c_lc(head(head(ips))) == xan_t9c_lc(head(head(tps))))) {
        None
    } else if (!(xan_t9c_ty_key(nth(1, head(ips))) == if (xan_t9c_ty_key(nth(1, head(tps))) == tvlc) {
        tylc
    } else {
        xan_t9c_ty_key(nth(1, head(tps)))
    })) {
        None
    } else {
        xan_t9c_params_match_p(tail(ips), tail(tps), tvlc, tylc)
    }
}

/// Split an impl member's tail into its contract clauses and its body, refusing capability annotations.
pub fn xan_t9c_split_impl_tail(tail_2: Val, acc: Val, ctx: Val) -> Val {
    if tail_2.is_none() {
        xan_err_cat("Empty impl method body in ", ctx)
    } else if al_truthy(&(xan_cap_form_p(head(tail_2)))) {
        xan_err_cat("Impure trait method: capability annotations are not allowed in ", ctx)
    } else if (pairp(head(tail_2)) &&
        al_truthy(&(xan_proper_list_p(head(tail_2)))) &&
        symbolp(head(head(tail_2))) &&
        (al_eq(head(head(tail_2)), sym("requires")) ||
            al_eq(head(head(tail_2)), sym("ensures")) ||
            al_eq(head(head(tail_2)), sym("decreases")))) {
        xan_t9c_split_impl_tail(tail(tail_2), cons(head(tail_2), acc), ctx)
    } else {
        cons(true, cons(reverse(acc), tail_2))
    }
}

/// Tests whether a parameter list binds the name `result`, which a contract reads as the return value.
pub fn xan_t9c_binds_result_p(ps: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if (pairp(head(ps)) &&
        symbolp(head(head(ps))) &&
        (!head(head(ps)).is_none()) &&
        (xan_t9c_lc(head(head(ps))) == "result")) {
        true
    } else if (symbolp(head(ps)) && (!head(ps).is_none()) && (xan_t9c_lc(head(ps)) == "result")) {
        true
    } else {
        xan_t9c_binds_result_p(tail(ps))
    }
}

/// Validate one impl member against its trait method spec and return its lowered record.
pub fn xan_t9c_parse_impl_def(d: Val, trec: Val, trlc: Val, tylc: Val, tname: Val) -> Val {
    let ctx = concat("impl (", concat(tname.to_string(), concat(" ", concat(tylc, ")"))));
    if (!(pairp(d) &&
        al_truthy(&(xan_proper_list_p(d))) &&
        (xan_proper_list_len(d) >= 6) &&
        symbolp(head(d)) &&
        al_eq(head(d), sym("def")))) {
        xan_err_cat("Every member must be a plain typed (def ...) method in ", ctx)
    } else if (!al_truthy(&(xan_name_sym_p(head(tail(d)))))) {
        xan_err_cat("An impl method may not carry type parameters in ", ctx)
    } else if (xan_t9c_find_method(al_at(trec, 2), xan_t9c_lc(head(tail(d))))).is_none() {
        xan_err_cat("Unknown trait method in ", concat(ctx, concat(": ", head(tail(d)).to_string())))
    } else {
        let mrec = xan_t9c_find_method(al_at(trec, 2), xan_t9c_lc(head(tail(d))));
        let mctx = concat(ctx, concat(": ", head(tail(d)).to_string()));
        let ps = nth(2, d);
        let tvlc = xan_t9c_lc(al_at(trec, 1));
        if (!al_truthy(&(xan_proper_list_p(ps)))) {
            xan_err_cat("Malformed parameter list in ", mctx)
        } else if al_truthy(&(xan_t9c_binds_result_p(ps))) {
            xan_err_cat(
                "An impl method may not name a parameter result (result names the return value in contracts) in ",
                mctx
            )
        } else if (!(al_truthy(&(xan_t9c_params_match_p(ps, al_at(mrec, 1), tvlc, tylc))))) {
            xan_err_cat("Impl method signature does not match its trait method in ", mctx)
        } else if (!(al_truthy(&(xan_arrow_sym_p(nth(3, d)))))) {
            xan_err_cat("Missing -> return type in ", mctx)
        } else if (!(xan_t9c_ty_key(xan_t9c_ty_base(nth(4, d))) == {
            let b = xan_t9c_ty_base(al_at(mrec, 2));
            if (xan_t9c_ty_key(b) == tvlc) {
                tylc
            } else {
                xan_t9c_ty_key(b)
            }
        })) {
            xan_err_cat("Impl method return type does not match its trait method in ", mctx)
        } else {
            xan_let_ok(
                (sp(xan_t9c_split_impl_tail(tail(tail(tail(tail(tail(d))))), None, mctx)))(),
                cons(
                    true,
                    vec![
                        head(tail(d)),
                        ps,
                        nth(4, d),
                        xan_append_fast(al_at(mrec, 3), head(sp)),
                        tail(sp),
                        xan_t9c_impl_name(trlc, tylc, xan_t9c_lc(head(tail(d))))
                    ]
                )
            )
        }
    }
}

/// Validate every member of an impl block and index the lowered records by trait, type, and method.
pub fn xan_t9c_parse_impl_defs(ds: Val, trec: Val, trlc: Val, tylc: Val, tname: Val, seen: Val, implmeth: Val) -> Val {
    if ds.is_none() {
        cons(true, cons(seen, implmeth))
    } else {
        xan_let_ok(
            (r(xan_t9c_parse_impl_def(head(ds), trec, trlc, tylc, tname)))(),
            {
                let mlc = xan_t9c_lc(al_at(r, 0));
                if seen.contains_key(mlc) {
                    xan_err_cat("Duplicate impl method ", concat(mlc, concat(" for ", tylc)))
                } else {
                    xan_t9c_parse_impl_defs(tail(ds), trec, trlc, tylc, tname, map_put(seen, mlc, true), map_put(implmeth, xan_t9c_meth_key(trlc, tylc, mlc), r))
                }
            }
        )
    }
}

/// Verify that an impl block implements every method its trait declares, failing closed on a missing one.
/// A method the trait gives a Wave-T11 default body may be omitted: the default is instantiated instead.
pub fn xan_t9c_check_complete(ms: Val, seen: Val, trlc: Val, tylc: Val) -> Val {
    if ms.is_none() {
        cons(true, None)
    } else if (seen.contains_key(xan_t9c_lc(al_at(head(ms), 0))) ||
        (!xan_t9c_mrec_default(head(ms)).is_none())) {
        xan_t9c_check_complete(tail(ms), seen, trlc, tylc)
    } else {
        xan_err_cat(
            "Missing impl method ",
            concat(xan_t9c_lc(al_at(head(ms), 0)), concat(" for ", concat(trlc, concat(" ", tylc))))
        )
    }
}

/// Instantiate every default method an impl block omitted at that impl's concrete type, so the lowered
/// function the trait call resolves to exists and carries the trait's own contracts at that type.
pub fn xan_t9c_fill_defaults(ms: Val, seen: Val, trlc: Val, tylc: Val, tyexpr: Val, tvlc: Val, implmeth: Val, mts: Val) -> Val {
    if ms.is_none() {
        cons(true, implmeth)
    } else {
        let m = head(ms);
        let mlc = xan_t9c_lc(al_at(m, 0));
        let body = xan_t9c_mrec_default(m);
        if (seen.contains_key(mlc) || body.is_none()) {
            xan_t9c_fill_defaults(tail(ms), seen, trlc, tylc, tyexpr, tvlc, implmeth, mts)
        } else {
            let tymap = map_put(HashMap::new(), tvlc, tyexpr);
            let rec = vec![
                al_at(m, 0),
                xan_t9c_subst_params(al_at(m, 1), tymap, None, mts),
                xan_t9c_subst_ty(al_at(m, 2), tymap),
                xan_t9c_subst_body_list(al_at(m, 3), tymap, None, mts),
                xan_t9c_subst_body_list(body, tymap, None, mts),
                xan_t9c_impl_name(trlc, tylc, mlc)
            ];
            xan_t9c_fill_defaults(tail(ms), seen, trlc, tylc, tyexpr, tvlc, map_put(implmeth, xan_t9c_meth_key(trlc, tylc, mlc), rec), mts)
        }
    }
}

/// Append one concrete type to a trait's impl list, keeping monomorphization deterministic.
pub fn xan_t9c_add_impl_type(impltypes: Val, trlc: Val, ty: Val) -> Val {
    map_put(impltypes, trlc, xan_append_fast(al_map_get_or(impltypes, trlc, None), vec![ty]))
}

/// Validate an (impl (Trait Type) def ...) block and lower each member into a verifiable __xat_impl_ function.
pub fn xan_t9c_add_impl(f: Val, traits: Val, implset: Val, implmeth: Val, impltypes: Val, mts: Val) -> Val {
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    let ds = (if pairp(tail(f)) { tail(tail(f)) } else { None });
    if (!(pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) == 2) &&
        symbolp(head(hdr)))) {
        cons(None, "Invalid impl header: expected (impl (Trait Type) def ...)")
    } else if (!traits.contains_key(xan_t9c_lc(head(hdr)))) {
        xan_err_cat("Impl for undeclared trait: ", head(hdr).to_string())
    } else if (!(al_truthy(&(xan_t9c_env_type_p(nth(1, hdr), mts))))) {
        xan_err_cat("Unmodelled trait type in impl of ", head(hdr).to_string())
    } else if implset.contains_key(xan_t9c_impl_key(xan_t9c_lc(head(hdr)), xan_t9c_ty_key(nth(1, hdr)))) {
        xan_err_cat(
            "Duplicate impl: ",
            xan_t9c_impl_key(xan_t9c_lc(head(hdr)), xan_t9c_ty_key(nth(1, hdr)))
        )
    } else if ds.is_none() {
        xan_err_cat("Impl block declares no methods: ", head(hdr).to_string())
    } else {
        let trlc = xan_t9c_lc(head(hdr));
        let tylc = xan_t9c_ty_key(nth(1, hdr));
        let trec = traits.get(trlc);
        xan_let_ok(
            (pr(xan_t9c_parse_impl_defs(ds, trec, trlc, tylc, head(hdr), HashMap::new(), implmeth)))(
                _c(xan_t9c_check_complete(al_at(trec, 2), head(pr), trlc, tylc)),
                fm(xan_t9c_fill_defaults(al_at(trec, 2), head(pr), trlc, tylc, nth(1, hdr), xan_t9c_lc(al_at(trec, 1)), tail(pr), mts))
            ),
            cons(
                true,
                vec![
                    map_put(implset, xan_t9c_impl_key(trlc, tylc), true),
                    fm,
                    xan_t9c_add_impl_type(impltypes, trlc, (if symbolp(nth(1, hdr)) { string_to_symbol(tylc) } else { nth(1, hdr) }))
                ]
            )
        )
    }
}

/// Nesting depth of a type expression, the measure Wave-T11 caps when it monomorphizes a parameterized impl
/// on demand, so `(Ord (list a))` can never build an unbounded tower of list types.
pub fn xan_t9c_ty_depth(ty: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))))) {
        0
    } else {
        al_wrap((1 + xan_t9c_ty_depth_list(tail(ty), 0)))
    }
}

/// Deepest component of a container type expression.
pub fn xan_t9c_ty_depth_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let d = xan_t9c_ty_depth(head(xs));
        xan_t9c_ty_depth_list(tail(xs), (if (d > acc) { d } else { acc }))
    }
}

/// Deepest type a parameterized impl may be monomorphized at.
pub fn xan_t9c_pimpl_depth_cap() -> Val {
    16
}

/// Most monomorphic instances of parameterized impls one program may demand.
pub fn xan_t9c_pimpl_cap() -> Val {
    64
}

/// True for the Wave-T11 parameterized impl spelling `(impl ((a Ord)) (Ord (list a)) def ...)`, whose first
/// element is a constraint list rather than the `(Trait Type)` header of a plain impl.
pub fn xan_t9c_pimpl_form_p(f: Val) -> Val {
    if pairp(tail(f)) {
        if pairp(head(tail(f))) {
            (if al_truthy(&(xan_proper_list_p(head(tail(f))))) { pairp(head(head(tail(f)))) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every type parameter a parameterized impl binds really occurs in the type it implements, so no
/// instance is ever selected with an unsolved parameter.
pub fn xan_t9c_tvs_all_used_p(tvs: Val, tmpl: Val) -> Val {
    if tvs.is_none() {
        true
    } else if (!(al_truthy(&(xan_type_member_p(xan_t9c_lc(head(tvs)), xan_t9c_ty_tvs(tmpl, tvs, None)))))) {
        None
    } else {
        xan_t9c_tvs_all_used_p(tail(tvs), tmpl)
    }
}

/// Validate one parameterized impl and return its (vec trlc tyvars bounds template defs trait-sym) record.
pub fn xan_t9c_parse_pimpl(f: Val, traits: Val) -> Val {
    let cps = head(tail(f));
    let hdr = (if pairp(tail(tail(f))) { nth(2, f) } else { None });
    let ds = (if pairp(tail(tail(f))) { tail(tail(tail(f))) } else { None });
    if (!(pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) == 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()))) {
        cons(
            None,
            "Invalid parameterized impl header: expected (impl ((a Trait)) (Trait (list a)) def ...)"
        )
    } else if (!traits.contains_key(xan_t9c_lc(head(hdr)))) {
        xan_err_cat("Impl for undeclared trait: ", head(hdr).to_string())
    } else if ds.is_none() {
        xan_err_cat("Impl block declares no methods: ", head(hdr).to_string())
    } else {
        xan_let_ok(
            (hv(xan_t9c_parse_ghdr(cps, traits, head(hdr), HashMap::new(), None, None, None)))(),
            {
                let tvs = al_at(hv, 0);
                let tmpl = nth(1, hdr);
                if (!((al_at(hv, 2)).is_none())) {
                    cons(None, "A parameterized impl may not bind an effect parameter")
                } else if tvs.is_none() {
                    cons(None, "A parameterized impl must bind at least one constrained type parameter")
                } else if (!(pairp(tmpl) && al_truthy(&(xan_t9c_type_expr_p(tmpl))))) {
                    xan_err_cat("A parameterized impl needs a container type in impl of ", head(hdr).to_string())
                } else if (!(al_truthy(&(xan_t9c_tvs_all_used_p(tvs, tmpl))))) {
                    xan_err_cat(
                        "Every type parameter must occur in the implemented type in impl of ",
                        head(hdr).to_string()
                    )
                } else {
                    xan_let_ok(
                        (pr(xan_t9c_parse_impl_defs(ds, traits.get(xan_t9c_lc(head(hdr))), xan_t9c_lc(head(hdr)), xan_t9c_ty_key(tmpl), head(hdr), HashMap::new(), HashMap::new())))(_c(xan_t9c_check_complete(al_at(traits.get(xan_t9c_lc(head(hdr))), 2), head(pr), xan_t9c_lc(head(hdr)), xan_t9c_ty_key(tmpl)))),
                        cons(true, vec![xan_t9c_lc(head(hdr)), tvs, al_at(hv, 1), tmpl, ds, head(hdr)])
                    )
                }
            }
        )
    }
}

/// Overlap key of a parameterized impl: its trait plus the head and arity of the type it implements. Two
/// impls sharing one would both match a single concrete type, so the later one is refused.
pub fn xan_t9c_pimpl_key(pi: Val) -> Val {
    concat(al_at(pi, 0), "|", xan_t9c_ty_head(al_at(pi, 3)), "/", (xan_proper_list_len(al_at(pi, 3))).to_string())
}

/// Reject a second parameterized impl whose type could match the same concrete types as an earlier one.
pub fn xan_t9c_check_pimpl_overlap(pis: Val, seen: Val) -> Val {
    if pis.is_none() {
        cons(true, None)
    } else if seen.contains_key(xan_t9c_pimpl_key(head(pis))) {
        xan_err_cat("Overlapping parameterized impls for ", xan_t9c_pimpl_key(head(pis)))
    } else {
        xan_t9c_check_pimpl_overlap(tail(pis), map_put(seen, xan_t9c_pimpl_key(head(pis)), true))
    }
}

/// True when every type parameter of a parameterized impl was solved by matching its type.
pub fn xan_t9c_bm_complete_p(tvs: Val, bm: Val) -> Val {
    if tvs.is_none() {
        true
    } else if (!bm.contains_key(xan_t9c_lc(head(tvs)))) {
        None
    } else {
        xan_t9c_bm_complete_p(tail(tvs), bm)
    }
}

/// True when every solved type argument of a parameterized impl implements the bounds declared on it, so an
/// instance is built only where each element type already carries the impls its methods will call.
pub fn xan_t9c_bounds_ok_p(tvs: Val, trs: Val, bm: Val, implset: Val) -> Val {
    if (tvs.is_none() || trs.is_none()) {
        true
    } else if (!(al_truthy(&(xan_t9c_has_all_impls(head(trs), xan_t9c_ty_key(bm.get(xan_t9c_lc(head(tvs)))), implset))))) {
        None
    } else {
        xan_t9c_bounds_ok_p(tail(tvs), tail(trs), bm, implset)
    }
}

/// Substitute solved type arguments through one impl member, covering its parameter types, its return type
/// and every type position its contracts and body hold.
pub fn xan_t9c_subst_def(d: Val, tymap: Val, tvs: Val, mts: Val) -> Val {
    if (!(pairp(d) &&
        al_truthy(&(xan_proper_list_p(d))) &&
        (xan_proper_list_len(d) >= 4) &&
        al_truthy(&(xan_proper_list_p(nth(2, d)))))) {
        d
    } else {
        cons(
            head(d),
            cons(
                head(tail(d)),
                cons(
                    xan_t9c_subst_params(nth(2, d), tymap, None, mts),
                    xan_t9c_subst_tail(tail(tail(tail(d))), tymap, tvs, mts)
                )
            )
        )
    }
}

/// Substitute through every member of a parameterized impl block.
pub fn xan_t9c_subst_defs(ds: Val, tymap: Val, tvs: Val, mts: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        xan_t9c_subst_defs(tail(ds), tymap, tvs, mts, cons(xan_t9c_subst_def(head(ds), tymap, tvs, mts), acc))
    }
}

/// Monomorphize one parameterized impl at one demanded concrete type, or leave the tables untouched when the
/// type does not match its template or its element types do not carry the bounds it declares.
pub fn xan_t9c_pimpl_try(pi: Val, ty: Val, traits: Val, implset: Val, implmeth: Val, impltypes: Val, genkeys: Val, mts: Val) -> Val {
    if (genkeys.contains_key(xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(ty))) ||
        (xan_t9c_ty_depth(ty) > xan_t9c_pimpl_depth_cap())) {
        cons(true, None)
    } else {
        let u = xan_t9c_unify_ty(al_at(pi, 3), ty, al_at(pi, 1), HashMap::new());
        if (head(u).is_none() ||
            (!(al_truthy(&(xan_t9c_bm_complete_p(al_at(pi, 1), tail(u)))))) ||
            (!(xan_t9c_ty_key(xan_t9c_subst_ty(al_at(pi, 3), tail(u))) == xan_t9c_ty_key(ty))) ||
            (!(al_truthy(&(xan_t9c_bounds_ok_p(al_at(pi, 1), al_at(pi, 2), tail(u), implset)))))) {
            cons(true, None)
        } else if implset.contains_key(xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(ty))) {
            xan_err_cat(
                "Overlapping parameterized and concrete impls for ",
                xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(ty))
            )
        } else {
            xan_t9c_add_impl(cons(
                sym("impl"),
                cons(vec![al_at(pi, 5), ty], xan_t9c_subst_defs(al_at(pi, 4), tail(u), al_at(pi, 1), mts, None))
            ), traits, implset, implmeth, impltypes, mts)
        }
    }
}

/// Try every demanded type against one parameterized impl, accumulating the instances it produces.
pub fn xan_t9c_pimpl_tys(pi: Val, tys: Val, traits: Val, st: Val, mts: Val) -> Val {
    if tys.is_none() {
        cons(true, st)
    } else {
        xan_let_ok(
            (r(xan_t9c_pimpl_try(pi, head(tys), traits, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 6), mts)))(),
            (if r.is_none() { xan_t9c_pimpl_tys(pi, tail(tys), traits, st, mts) } else { (if (al_at(st, 3) >= xan_t9c_pimpl_cap()) { cons(None, "Too many monomorphic instances of parameterized impls (limit 64)") } else { xan_t9c_pimpl_tys(pi, tail(tys), traits, vec![
                al_at(r, 0),
                al_at(r, 1),
                al_at(r, 2),
                al_wrap((al_at(st, 3) + 1)),
                true,
                cons(cons(al_at(pi, 0), xan_t9c_ty_key(head(tys))), al_at(st, 5)),
                map_put(al_at(st, 6), xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(head(tys))), true)
            ], mts) }) })
        )
    }
}

/// One monomorphization round over every parameterized impl.
pub fn xan_t9c_pimpl_round(pis: Val, tys: Val, traits: Val, st: Val, mts: Val) -> Val {
    if pis.is_none() {
        cons(true, st)
    } else {
        xan_let_ok(
            (r(xan_t9c_pimpl_tys(head(pis), tys, traits, st, mts)))(),
            xan_t9c_pimpl_round(tail(pis), tys, traits, r, mts)
        )
    }
}

/// Monomorphize parameterized impls to a fixed point: each round may make a deeper type instantiable (an
/// `(Ord (list a))` impl gives `(list i64)` an impl, which the next round turns into `(list (list i64))`),
/// and the rounds stop at the depth cap or as soon as one adds nothing.
pub fn xan_t9c_pimpl_fix(pis: Val, tys: Val, traits: Val, st: Val, mts: Val, fuel: Val) -> Val {
    if (pis.is_none() || (fuel <= 0)) {
        cons(true, st)
    } else {
        xan_let_ok(
            (r(xan_t9c_pimpl_round(pis, tys, traits, vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), None, al_at(st, 5), al_at(st, 6)], mts)))(),
            if (al_at(r, 4)).is_none() {
                cons(true, r)
            } else {
                xan_t9c_pimpl_fix(pis, tys, traits, r, mts, al_wrap((fuel - 1)))
            }
        )
    }
}

/// Record one candidate receiver type and, so a nested instance can be built from the inside out, every
/// container type nested inside it.
pub fn xan_t9c_demand_add(ty: Val, acc: Val) -> Val {
    if ((!pairp(ty)) ||
        (!al_truthy(&(xan_t9c_type_expr_p(ty)))) ||
        al_truthy(&(xan_t9c_ty_mem_p(ty, acc)))) {
        acc
    } else {
        xan_t9c_demand_add_list(tail(ty), cons(ty, acc))
    }
}

/// Walk the components of a collected type, recording the container types nested in it.
pub fn xan_t9c_demand_add_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_t9c_demand_add_list(tail(xs), xan_t9c_demand_add(head(xs), acc))
    }
}

/// Collect every container type expression a program mentions, the only receiver types a trait call can
/// resolve to. Over-collection is harmless: a candidate that matches no template, or whose element types
/// carry no impl, simply builds nothing.
pub fn xan_t9c_collect_demand(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        if vecp(e) {
            xan_t9c_collect_demand(xan_t9c_push_vec(e, al_wrap((e.len() - 1)), tail(stk)), acc)
        } else if (!pairp(e)) {
            xan_t9c_collect_demand(tail(stk), acc)
        } else if (!al_truthy(&(xan_proper_list_p(e)))) {
            xan_t9c_collect_demand(cons(head(e), cons(tail(e), tail(stk))), acc)
        } else {
            xan_t9c_collect_demand(xan_rev_append(e, tail(stk)), (if al_truthy(&(xan_t9c_container_ty_p(e))) { xan_t9c_demand_add(e, acc) } else { acc }))
        }
    }
}

/// True for a readable container type expression, the shape a parameterized impl's template can match.
pub fn xan_t9c_container_ty_p(e: Val) -> Val {
    if al_truthy(&(xan_t9c_type_expr_p(e))) {
        {
            let h = xan_t9c_ty_head(e);
            ((h == "list") || ((h == "vec") || ((h == "pvec") || (h == "pair"))))
        }
    } else {
        None
    }
}

/// Detect a &rest parameter, which monomorphization does not model.
pub fn xan_t9c_rest_param_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (symbolp(head(ps)) && (xan_t9c_lc(head(ps)) == "&rest")) {
        true
    } else {
        xan_t9c_rest_param_p(tail(ps))
    }
}

/// Validate one type parameter's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
pub fn xan_t9c_parse_trait_bounds(ts: Val, traits: Val, seen: Val, ctx: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else {
        let tr = head(ts);
        if (!al_truthy(&(xan_name_sym_p(tr)))) {
            xan_err_cat("Malformed trait constraint in ", ctx)
        } else if (!traits.contains_key(xan_t9c_lc(tr))) {
            xan_err_cat("Undeclared trait constraint in ", concat(ctx, concat(": ", tr.to_string())))
        } else if seen.contains_key(xan_t9c_lc(tr)) {
            xan_err_cat("Duplicate trait constraint in ", concat(ctx, concat(": ", tr.to_string())))
        } else {
            let tlc = xan_t9c_lc(tr);
            xan_t9c_parse_trait_bounds(tail(ts), traits, map_put(seen, tlc, true), ctx, cons(tlc, acc))
        }
    }
}

/// Trait bounds of one constrained type parameter, closed under supertraits: writing `(a Ord)` where `Ord`
/// declares `:super (Eq a)` bounds `a` by both, so a supertrait method call on `a` is justified and every
/// monomorphic instance is built only at types implementing the whole chain.
pub fn xan_t9c_parse_bounds_closed(ts: Val, traits: Val, ctx: Val) -> Val {
    xan_let_ok(
        (bs(xan_t9c_parse_trait_bounds(ts, traits, HashMap::new(), ctx, None)))(),
        cons(true, xan_t9c_super_closure(bs, traits))
    )
}

/// Validate the parameters of a constrained generic header: every value parameter carries one or more trait bounds.
pub fn xan_t9c_parse_ghdr(ps: Val, traits: Val, gname: Val, seen: Val, tvs: Val, trs: Val, eps: Val) -> Val {
    if ps.is_none() {
        cons(true, vec![reverse(tvs), reverse(trs), reverse(eps)])
    } else {
        let p = head(ps);
        let ctx = concat("constrained generic ", gname.to_string());
        if (symbolp(p) && al_truthy(&(xan_sym_bang_p(p)))) {
            if (!al_truthy(&(xan_eff_var_p(p)))) {
                xan_err_cat("Invalid effect parameter in ", ctx)
            } else if seen.contains_key(xan_t9c_lc(p)) {
                xan_err_cat("Duplicate effect parameter in ", ctx)
            } else {
                xan_t9c_parse_ghdr(tail(ps), traits, gname, map_put(seen, xan_t9c_lc(p), true), tvs, trs, cons(p, eps))
            }
        } else if symbolp(p) {
            xan_err_cat("Every value type parameter must carry a trait constraint in ", ctx)
        } else if (!(pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) >= 2) &&
            symbolp(head(p)))) {
            xan_err_cat("Malformed type parameter constraint in ", ctx)
        } else if (head(p).is_none() ||
            al_eq(head(p), true) ||
            al_truthy(&(xan_sym_bang_p(head(p)))) ||
            al_truthy(&(xan_has_slash_p(head(p).to_string()))) ||
            al_truthy(&(xan_builtin_type_name_p(xan_t9c_lc(head(p)))))) {
            xan_err_cat("Invalid constrained type parameter in ", ctx)
        } else if seen.contains_key(xan_t9c_lc(head(p))) {
            xan_err_cat("Duplicate type parameter in ", ctx)
        } else {
            xan_let_ok(
                (bnds(xan_t9c_parse_bounds_closed(tail(p), traits, ctx)))(),
                xan_t9c_parse_ghdr(tail(ps), traits, gname, map_put(seen, xan_t9c_lc(head(p)), true), cons(head(p), tvs), cons(bnds, trs), eps)
            )
        }
    }
}

/// Validate a constrained generic def and return its (vec head name tyvars traits eparams params tail) record.
pub fn xan_t9c_parse_generic(f: Val, traits: Val) -> Val {
    let hdr = head(tail(f));
    let gname = xan_t9c_hdr_name(hdr);
    let ps = nth(2, f);
    if (gname.is_none() || al_eq(gname, true) || al_truthy(&(xan_has_slash_p(gname.to_string())))) {
        cons(None, "Invalid constrained generic function name")
    } else if al_truthy(&(xan_t9c_reserved_name_p(gname))) {
        xan_err_cat("A constrained generic may not redefine a builtin or special name: ", gname.to_string())
    } else if (!al_truthy(&(xan_proper_list_p(ps)))) {
        xan_err_cat("Malformed parameter list in constrained generic ", gname.to_string())
    } else if al_truthy(&(xan_t9c_rest_param_p(ps))) {
        xan_err_cat("&rest is not supported in constrained generic ", gname.to_string())
    } else {
        xan_let_ok(
            (hv(xan_t9c_parse_ghdr(tail(hdr), traits, gname, HashMap::new(), None, None, None)))(),
            cons(true, vec![head(f), gname, al_at(hv, 0), al_at(hv, 1), al_at(hv, 2), ps, tail(tail(tail(f)))])
        )
    }
}

/// Unwrap an inline refined scalar return type `(T pred)` to `T` only when `T` is a modelled type or a
/// type variable in `tvs`, so parameterized types such as `(vec (or i64 str))` are never misread as refinements.
pub fn xan_t9c_ret_ref_p(rt: Val, tvs: Val, mts: Val) -> Val {
    if pairp(rt) {
        if al_truthy(&(xan_proper_list_p(rt))) {
            if (xan_proper_list_len(rt) == 2) {
                if symbolp(head(rt)) {
                    if pairp(head(tail(rt))) {
                        al_or(
                            xan_t9c_modeled_type_p(head(rt), mts),
                            || (if (!tvs.is_none()) { xan_t9c_member_lc_p(head(rt), tvs) } else { None })
                        )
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

/// Unwrap an inline refined scalar return type `(T pred)` to its base symbol `T`, leaving other shapes untouched.
pub fn xan_t9c_ret_base(rt: Val, tvs: Val, mts: Val) -> Val {
    if al_truthy(&(xan_t9c_ret_ref_p(rt, tvs, mts))) {
        head(rt)
    } else {
        rt
    }
}

/// Declared return type of a plain def form, container types included, or nil when it declares none or is
/// itself parameterized: a parametric def is typed from its signature record, never from an open return type.
pub fn xan_t9c_def_ret(f: Val, mts: Val) -> Val {
    let tail_2 = tail(tail(tail(f)));
    if (pairp(tail_2) &&
        al_truthy(&(xan_arrow_sym_p(head(tail_2)))) &&
        pairp(tail(tail_2)) &&
        symbolp(head(tail(f)))) {
        let base = xan_t9c_ret_base(head(tail(tail_2)), None, mts);
        if al_truthy(&(xan_t9c_type_expr_p(base))) {
            base
        } else {
            None
        }
    } else {
        None
    }
}

/// A struct field spec must be a typed (name type) pair before its operator names can be derived.
pub fn xan_t9c_fieldspecs_ok_p(es: Val) -> Val {
    if es.is_none() {
        true
    } else if (!pairp(es)) {
        None
    } else if (!(pairp(head(es)) &&
        al_truthy(&(xan_proper_list_p(head(es)))) &&
        (xan_proper_list_len(head(es)) >= 2) &&
        symbolp(head(head(es))))) {
        None
    } else {
        xan_t9c_fieldspecs_ok_p(tail(es))
    }
}

/// Accessor names a data variant's fields introduce.
pub fn xan_t9c_var_field_names(vlc: Val, fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        xan_t9c_var_field_names(vlc, tail(fs), cons(string_to_symbol(concat(vlc, "-", xan_t9c_lc(head(head(fs))))), acc))
    }
}

/// Every call head a data declaration introduces: variant constructors, their predicates, and their accessors.
/// An unrecognized variant shape fails the whole program closed rather than leaving a capturable name.
pub fn xan_t9c_data_names(vars: Val, acc: Val) -> Val {
    if vars.is_none() {
        cons(true, acc)
    } else if (symbolp(head(vars)) && (!head(vars).is_none())) {
        xan_t9c_data_names(tail(vars), cons(string_to_symbol(concat(xan_t9c_lc(head(vars)), "-p")), cons(head(vars), acc)))
    } else if (pairp(head(vars)) &&
        al_truthy(&(xan_proper_list_p(head(vars)))) &&
        symbolp(head(head(vars))) &&
        al_truthy(&(xan_t9c_fieldspecs_ok_p(tail(head(vars)))))) {
        let vlc = xan_t9c_lc(head(head(vars)));
        xan_t9c_data_names(tail(vars), xan_t9c_var_field_names(vlc, tail(head(vars)), cons(string_to_symbol(concat(vlc, "-p")), cons(head(head(vars)), acc))))
    } else {
        cons(None, "Unsupported data variant shape in a program that declares traits")
    }
}

/// Every call head a top-level declaration introduces, so no trait method or generic can capture one.
/// Declaration shapes this check cannot read fail closed: silence here would hand the rewriter a free name.
pub fn xan_t9c_decl_names(f: Val) -> Val {
    let hd = head(f);
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    let nm = xan_t9c_hdr_name(hdr);
    let rest = (if pairp(tail(f)) { tail(tail(f)) } else { None });
    if nm.is_none() {
        cons(true, None)
    } else if al_eq(hd, sym("data")) {
        xan_t9c_data_names(rest, vec![nm, string_to_symbol(concat(xan_t9c_lc(nm), "-p"))])
    } else if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
        if al_truthy(&(xan_t9c_fieldspecs_ok_p(rest))) {
            cons(true, cons(nm, xan_struct_op_syms(nm, rest)))
        } else {
            cons(None, "Unsupported struct field shape in a program that declares traits")
        }
    } else {
        cons(true, vec![nm])
    }
}

/// Names a module body contributes to the top level once it is flattened or imported unqualified.
pub fn xan_t9c_module_names(body: Val, acc: Val) -> Val {
    if body.is_none() {
        cons(true, acc)
    } else {
        let f = head(body);
        if (!(pairp(f) && al_truthy(&(xan_proper_list_p(f))) && symbolp(head(f)))) {
            xan_t9c_module_names(tail(body), acc)
        } else if (al_eq(head(f), sym("export")) || al_eq(head(f), sym("export-c"))) {
            xan_t9c_module_names(tail(body), xan_rev_append(tail(f), acc))
        } else if (al_truthy(&(xan_def_head_p(head(f)))) ||
            al_eq(head(f), sym("struct")) ||
            al_eq(head(f), sym("defstruct")) ||
            al_eq(head(f), sym("data")) ||
            al_eq(head(f), sym("type")) ||
            al_eq(head(f), sym("extern-c"))) {
            xan_let_ok(ns(xan_t9c_decl_names(f))(), xan_t9c_module_names(tail(body), xan_rev_append(ns, acc)))
        } else {
            xan_t9c_module_names(tail(body), acc)
        }
    }
}

/// Record declaration-introduced names in the clash table with no return type, so they only ever fail closed.
pub fn xan_t9c_add_decl_names(syms: Val, defret: Val) -> Val {
    if syms.is_none() {
        defret
    } else {
        xan_t9c_add_decl_names(tail(syms), if symbolp(head(syms)) {
            map_put(defret, xan_t9c_lc(head(syms)), cons(None, None))
        } else {
            defret
        })
    }
}

/// Collect every trait, impl, constrained generic, and plain def return type in one pass over the top level.
pub fn xan_t9c_collect_loop(forms: Val, traits: Val, mmap: Val, implset: Val, implmeth: Val, impltypes: Val, gmap: Val, defret: Val, smap: Val, mts: Val) -> Val {
    if forms.is_none() {
        cons(true, vec![traits, mmap, implset, implmeth, impltypes, gmap, defret, smap])
    } else {
        let f = head(forms);
        if (!(pairp(f) && al_truthy(&(xan_proper_list_p(f))) && symbolp(head(f)))) {
            xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts)
        } else if al_eq(head(f), sym("trait")) {
            xan_let_ok(
                (tr(xan_t9c_add_trait(f, traits, mmap, mts)))(),
                xan_t9c_collect_loop(tail(forms), head(tr), tail(tr), implset, implmeth, impltypes, gmap, defret, smap, mts)
            )
        } else if (al_eq(head(f), sym("impl")) && al_truthy(&(xan_t9c_pimpl_form_p(f)))) {
            xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts)
        } else if al_eq(head(f), sym("impl")) {
            xan_let_ok(
                (ir(xan_t9c_add_impl(f, traits, implset, implmeth, impltypes, mts)))(),
                xan_t9c_collect_loop(tail(forms), traits, mmap, al_at(ir, 0), al_at(ir, 1), al_at(ir, 2), gmap, defret, smap, mts)
            )
        } else if (al_eq(head(f), sym("struct")) ||
            al_eq(head(f), sym("defstruct")) ||
            al_eq(head(f), sym("data")) ||
            al_eq(head(f), sym("type")) ||
            al_eq(head(f), sym("extern-c")) ||
            al_eq(head(f), sym("export")) ||
            al_eq(head(f), sym("export-c")) ||
            al_eq(head(f), sym("import"))) {
            xan_let_ok(
                (ns(
                    if (al_eq(head(f), sym("export")) || al_eq(head(f), sym("export-c"))) {
                        cons(true, tail(f))
                    } else {
                        xan_t9c_decl_names(f)
                    }
                ))(),
                xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, xan_t9c_add_decl_names(ns, defret), smap, mts)
            )
        } else if al_eq(head(f), sym("module")) {
            xan_let_ok(
                (ns(xan_t9c_module_names(tail(tail(f)), None)))(),
                xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, xan_t9c_add_decl_names(cons(xan_t9c_hdr_name(head(tail(f))), ns), defret), smap, mts)
            )
        } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
            (xan_proper_list_len(f) >= 4) &&
            al_truthy(&(xan_t9c_constrained_hdr_p(head(tail(f)))))) {
            xan_let_ok(
                (g(xan_t9c_parse_generic(f, traits)))(),
                if gmap.contains_key(xan_t9c_lc(al_at(g, 1))) {
                    xan_err_cat("Duplicate constrained generic: ", (al_at(g, 1)).to_string())
                } else {
                    xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, map_put(gmap, xan_t9c_lc(al_at(g, 1)), g), defret, smap, mts)
                }
            )
        } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
            (xan_proper_list_len(f) >= 4) &&
            (!xan_t9c_hdr_name(head(tail(f))).is_none())) {
            xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, map_put(defret, xan_t9c_lc(xan_t9c_hdr_name(head(tail(f)))), xan_t9c_def_ret(f, mts)), xan_t9c_add_sig(f, smap, mts), mts)
        } else {
            xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts)
        }
    }
}

/// Collect and validate every parameterized impl template of a program, in declaration order.
pub fn xan_t9c_collect_pimpls(forms: Val, traits: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(forms);
        if (!(pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            symbolp(head(f)) &&
            al_eq(head(f), sym("impl")) &&
            al_truthy(&(xan_t9c_pimpl_form_p(f))))) {
            xan_t9c_collect_pimpls(tail(forms), traits, acc)
        } else {
            xan_let_ok(
                (pi(xan_t9c_parse_pimpl(f, traits)))(),
                xan_t9c_collect_pimpls(tail(forms), traits, cons(pi, acc))
            )
        }
    }
}

/// Emit the lowered functions of every impl the monomorphization fixpoint generated, in the order it built
/// them, so an instance of a parameterized impl is verified exactly like a hand-written one.
pub fn xan_t9c_emit_geninsts(pairs: Val, gt: Val, acc: Val) -> Val {
    if pairs.is_none() {
        cons(true, reverse(acc))
    } else {
        let trlc = head(head(pairs));
        let tylc = tail(head(pairs));
        let trec = xan_t9c_gt_traits(gt).get(trlc);
        xan_let_ok(
            (ds(xan_t9c_emit_impl(al_at(trec, 2), trlc, tylc, xan_t9c_gt_implmeth(gt), gt, None)))(),
            xan_t9c_emit_geninsts(tail(pairs), gt, xan_rev_append(ds, acc))
        )
    }
}

/// Type variables of a plain parametric def header, effect variables excluded; nil when the header holds a
/// shape this pass does not read, which leaves the definition without a signature and its calls untyped.
pub fn xan_t9c_hdr_tvs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (!pairp(xs)) {
        None
    } else if (!al_truthy(&(xan_name_sym_p(head(xs))))) {
        None
    } else if al_truthy(&(xan_sym_bang_p(head(xs)))) {
        xan_t9c_hdr_tvs(tail(xs), acc)
    } else {
        xan_t9c_hdr_tvs(tail(xs), cons(head(xs), acc))
    }
}

/// Index one plain parametric def's signature, so a call through it types its result from the call site:
/// `(singletons xs nil)` on a `(list i64)` yields `(list (list i64))`, the receiver its caller dispatches on.
pub fn xan_t9c_add_sig(f: Val, smap: Val, mts: Val) -> Val {
    let hdr = head(tail(f));
    let nm = xan_t9c_hdr_name(hdr);
    let tvs = if (pairp(hdr) && al_truthy(&(xan_proper_list_p(hdr)))) {
        xan_t9c_hdr_tvs(tail(hdr), None)
    } else {
        None
    };
    let ps = nth(2, f);
    let tail_2 = tail(tail(tail(f)));
    let rt = if (pairp(tail_2) && al_truthy(&(xan_arrow_sym_p(head(tail_2)))) && pairp(tail(tail_2))) {
        xan_t9c_ret_base(head(tail(tail_2)), tvs, mts)
    } else {
        None
    };
    if (nm.is_none() ||
        tvs.is_none() ||
        rt.is_none() ||
        (!al_truthy(&(xan_proper_list_p(ps)))) ||
        (!al_truthy(&(xan_t9c_type_expr_p(rt))))) {
        smap
    } else {
        map_put(smap, xan_t9c_lc(nm), vec![tvs, ps, rt])
    }
}

/// Refuse a trait method or generic whose name is also an ordinary definition, which would make a call ambiguous.
pub fn xan_t9c_check_name_clashes(keys: Val, other: Val, what: Val) -> Val {
    if keys.is_none() {
        cons(true, None)
    } else if other.contains_key(head(keys)) {
        xan_err_cat(concat(what, " name collides with another definition: "), head(keys))
    } else {
        xan_t9c_check_name_clashes(tail(keys), other, what)
    }
}

/// Prefix one concrete type onto every tuple of the remaining constraints.
pub fn xan_t9c_tuple_cons(ty: Val, rest: Val, acc: Val) -> Val {
    if rest.is_none() {
        acc
    } else {
        xan_t9c_tuple_cons(ty, tail(rest), cons(cons(ty, head(rest)), acc))
    }
}

/// Join one constraint's impl types with the tuples of the remaining constraints.
pub fn xan_t9c_tuple_join(tys: Val, rest: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xan_t9c_tuple_join(tail(tys), rest, xan_t9c_tuple_cons(head(tys), rest, acc))
    }
}

/// Filter a candidate concrete type list to those that also appear in `other`, preserving order.
pub fn xan_t9c_filter_types(tys: Val, other: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else if al_truthy(&(xan_t9c_ty_mem_p(head(tys), other))) {
        xan_t9c_filter_types(tail(tys), other, cons(head(tys), acc))
    } else {
        xan_t9c_filter_types(tail(tys), other, acc)
    }
}

/// Concrete types implementing every trait in `tr-list`, in declaration order of the first trait.
pub fn xan_t9c_intersect_types_loop(trs: Val, impltypes: Val, cur: Val) -> Val {
    if (trs.is_none() || cur.is_none()) {
        cur
    } else {
        xan_t9c_intersect_types_loop(tail(trs), impltypes, xan_t9c_filter_types(cur, al_map_get_or(impltypes, head(trs), None), None))
    }
}

/// Concrete types satisfying all trait bounds of one constrained type parameter.
pub fn xan_t9c_intersect_types(tr_list: Val, impltypes: Val) -> Val {
    if tr_list.is_none() {
        None
    } else {
        xan_t9c_intersect_types_loop(tail(tr_list), impltypes, al_map_get_or(impltypes, head(tr_list), None))
    }
}

/// Cartesian product of the impl types satisfying each constraint: the exact set of instances that must be verified.
pub fn xan_t9c_tuples(trs: Val, impltypes: Val) -> Val {
    if trs.is_none() {
        vec![None]
    } else {
        xan_t9c_tuple_join(xan_t9c_intersect_types(head(trs), impltypes), xan_t9c_tuples(tail(trs), impltypes), None)
    }
}

/// Every constraint set of a generic needs at least one concrete type implementing all its traits.
pub fn xan_t9c_check_constraints(trs: Val, impltypes: Val, gname: Val) -> Val {
    if trs.is_none() {
        cons(true, None)
    } else if (xan_t9c_intersect_types(head(trs), impltypes)).is_none() {
        xan_err_cat(
            "Missing impl for trait constraint ",
            concat(head(head(trs)), concat(" of ", gname.to_string()))
        )
    } else {
        xan_t9c_check_constraints(tail(trs), impltypes, gname)
    }
}

/// Bind a generic's type variables to one concrete tuple for substitution.
pub fn xan_t9c_bind_tymap(tvs: Val, tys: Val, acc: Val) -> Val {
    if (tvs.is_none() || tys.is_none()) {
        acc
    } else {
        xan_t9c_bind_tymap(tail(tvs), tail(tys), map_put(acc, xan_t9c_lc(head(tvs)), head(tys)))
    }
}

/// Substitute concrete types for type variables inside one type expression.
pub fn xan_t9c_subst_ty(ty: Val, tymap: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none())) {
        al_map_get_or(tymap, xan_t9c_lc(ty), ty)
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty)))) {
        xan_t9c_subst_ty_list(ty, tymap, None)
    } else {
        ty
    }
}

/// Substitute inside each element of a compound type expression.
pub fn xan_t9c_subst_ty_list(tys: Val, tymap: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xan_t9c_subst_ty_list(tail(tys), tymap, cons(xan_t9c_subst_ty(head(tys), tymap), acc))
    }
}

/// Substitute type variables in a typed or inline-refined parameter list, leaving parameter names untouched.
pub fn xan_t9c_subst_params(ps: Val, tymap: Val, acc: Val, mts: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xan_t9c_subst_params(tail(ps), tymap, cons(
            (if (pairp(p) &&
                al_truthy(&(xan_proper_list_p(p))) &&
                (xan_proper_list_len(p) == 2) &&
                symbolp(head(p))) { vec![head(p), xan_t9c_subst_ty(nth(1, p), tymap)] } else { (if (pairp(p) &&
                al_truthy(&(xan_proper_list_p(p))) &&
                (xan_proper_list_len(p) == 3) &&
                symbolp(head(p))) { vec![head(p), xan_t9c_subst_ty(nth(1, p), tymap), xan_t9c_subst_body(nth(2, p), tymap, mts)] } else { p }) }),
            acc
        ), mts)
    }
}

/// Substitute type variables in typed let binders, the only type positions a body can hold besides lambdas.
pub fn xan_t9c_subst_binds(bs: Val, tymap: Val, acc: Val, mts: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let b = head(bs);
        xan_t9c_subst_binds(tail(bs), tymap, cons(
            if (pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) == 2)) {
                vec![
                    if (pairp(head(b)) &&
                            al_truthy(&(xan_proper_list_p(head(b)))) &&
                            (xan_proper_list_len(head(b)) == 2) &&
                            symbolp(head(head(b)))) {
                        vec![head(head(b)), xan_t9c_subst_ty(nth(1, head(b)), tymap)]
                    } else {
                        head(b)
                    },
                    xan_t9c_subst_body(nth(1, b), tymap, mts)
                ]
            } else {
                b
            },
            acc
        ), mts)
    }
}

/// Substitute type variables in the type positions of a body expression, never touching value symbols so a
/// binder that happens to share a type variable's name keeps its meaning.
pub fn xan_t9c_subst_body(e: Val, tymap: Val, mts: Val) -> Val {
    if (!pairp(e)) {
        e
    } else if (!al_truthy(&(xan_proper_list_p(e)))) {
        e
    } else if (!symbolp(head(e))) {
        xan_t9c_subst_body_list(e, tymap, None, mts)
    } else if al_eq(head(e), sym("quote")) {
        e
    } else if ((al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
        (xan_proper_list_len(e) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        cons(
            head(e),
            cons(
                xan_t9c_subst_binds(head(tail(e)), tymap, None, mts),
                xan_t9c_subst_body_list(tail(tail(e)), tymap, None, mts)
            )
        )
    } else if ((al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
        (xan_proper_list_len(e) >= 4) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        cons(
            head(e),
            cons(
                xan_t9c_subst_params(head(tail(e)), tymap, None, mts),
                cons(
                    xan_t9c_subst_body(nth(2, e), tymap, mts),
                    xan_t9c_subst_body_list(tail(tail(tail(e))), tymap, None, mts)
                )
            )
        )
    } else if (al_eq(head(e), sym("lambda")) &&
        (xan_proper_list_len(e) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        cons(
            head(e),
            cons(
                xan_t9c_subst_params(head(tail(e)), tymap, None, mts),
                xan_t9c_subst_tail(tail(tail(e)), tymap, None, mts)
            )
        )
    } else {
        xan_t9c_subst_body_list(e, tymap, None, mts)
    }
}

/// Substitute inside each element of a body form list.
pub fn xan_t9c_subst_body_list(es: Val, tymap: Val, acc: Val, mts: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xan_t9c_subst_body_list(tail(es), tymap, cons(xan_t9c_subst_body(head(es), tymap, mts), acc), mts)
    }
}

/// Substitute type variables across a def tail, covering plain and refined return types and body type positions.
pub fn xan_t9c_subst_tail(tail_2: Val, tymap: Val, tvs: Val, mts: Val) -> Val {
    if (pairp(tail_2) && al_truthy(&(xan_arrow_sym_p(head(tail_2)))) && pairp(tail(tail_2))) {
        let rt = head(tail(tail_2));
        cons(
            head(tail_2),
            cons(
                if al_truthy(&(xan_t9c_ret_ref_p(rt, tvs, mts))) {
                    vec![xan_t9c_subst_ty(head(rt), tymap), xan_t9c_subst_body(head(tail(rt)), tymap, mts)]
                } else {
                    xan_t9c_subst_ty(rt, tymap)
                },
                xan_t9c_subst_body_list(tail(tail(tail_2)), tymap, None, mts)
            )
        )
    } else {
        xan_t9c_subst_body_list(tail_2, tymap, None, mts)
    }
}

/// Declared return base type of a constrained generic, before substitution.
pub fn xan_t9c_gret(g: Val, mts: Val) -> Val {
    let tail_2 = al_at(g, 6);
    if (pairp(tail_2) && al_truthy(&(xan_arrow_sym_p(head(tail_2)))) && pairp(tail(tail_2))) {
        xan_t9c_ret_base(head(tail(tail_2)), al_at(g, 2), mts)
    } else {
        None
    }
}

/// Total builtin predicates whose result is a boolean, keeping common receivers inferable. `and`/`or` are
/// deliberately absent: they return their last operand, not a boolean, so inferring bool from them is unsound.
pub fn xan_t9c_bool_op_p(s: Val) -> Val {
    (
        (s == "not") ||
        (
            (s == "null") ||
            (
                (s == "=") ||
                (
                    (s == "<") ||
                    (
                        (s == ">") ||
                        (
                            (s == "<=") ||
                            (
                                (s == ">=") ||
                                (
                                    (s == "fx=") ||
                                    (
                                        (s == "fx<") ||
                                        ((s == "fx>") || ((s == "fx<=") || ((s == "fx>=") || ((s == "equal") || (s == "eq")))))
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

/// Total builtin operators whose result is an exact integer.
pub fn xan_t9c_int_op_p(s: Val) -> Val {
    (
        (s == "fx+") ||
        (
            (s == "fx-") ||
            (
                (s == "fx*") ||
                (
                    (s == "fxand") ||
                    (
                        (s == "fxor") ||
                        (
                            (s == "fxxor") ||
                            (
                                (s == "fxshl") ||
                                ((s == "fxshr") || ((s == "len") || ((s == "string-length") || (s == "char-code"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Total builtin operators whose result is a string.
pub fn xan_t9c_str_op_p(s: Val) -> Val {
    ((s == "cat") || ((s == "str") || (s == "string-append")))
}

/// Membership test over a list of type variables by canonical name.
pub fn xan_t9c_member_lc_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (xan_t9c_lc(x) == xan_t9c_lc(head(xs))) {
        true
    } else {
        xan_t9c_member_lc_p(x, tail(xs))
    }
}

/// Exact integer arithmetic is i64-typed only when every operand is already known to be an integer, so a float
/// or unknown operand never selects an impl.
pub fn xan_t9c_ring_op_p(s: Val) -> Val {
    ((s == "+") || ((s == "-") || (s == "*")))
}

/// True when every argument expression statically types as i64 (an empty list counts), so a ring op stays i64.
pub fn xan_t9c_all_i64_p(args: Val, env: Val, gt: Val) -> Val {
    if args.is_none() {
        true
    } else if (!pairp(args)) {
        None
    } else {
        let ty = xan_t9c_typeof(head(args), env, gt);
        if (!ty.is_none()) {
            (if (xan_t9c_lc(ty) == "i64") { xan_t9c_all_i64_p(tail(args), env, gt) } else { None })
        } else {
            None
        }
    }
}

/// Static type of an expression restricted to the modelled types an impl may be selected on; a container or
/// unknown type leaves the receiver unresolved, which fails the trait call closed.
pub fn xan_t9c_typeof(e: Val, env: Val, gt: Val) -> Val {
    let ty = xan_t9c_ftypeof(e, env, gt);
    if al_truthy(&(xan_t9c_env_type_p(ty, xan_t9c_gt_mts(gt)))) {
        ty
    } else {
        None
    }
}

/// Full static type of an expression, container types included: what `car`, `cdr`, `at` and `vec-ref` read
/// back out of a `(list T)`, `(vec T)`, `(vec T N)` or `(pair A B)`, and what solves a generic's type
/// arguments. Anything unknown stays nil, so every consumer of a type still fails closed.
pub fn xan_t9c_ftypeof(e: Val, env: Val, gt: Val) -> Val {
    if numberp(e) {
        if al_truthy(&(xan_bigint_lit_p(e))) {
            sym("int")
        } else {
            sym("i64")
        }
    } else if stringp(e) {
        sym("str")
    } else if al_eq(e, true) {
        sym("bool")
    } else if e.is_none() {
        None
    } else if symbolp(e) {
        al_map_get_or(env, xan_t9c_lc(e), None)
    } else if (!pairp(e)) {
        None
    } else if (!al_truthy(&(xan_proper_list_p(e)))) {
        None
    } else if (!symbolp(head(e))) {
        None
    } else {
        xan_t9c_ftypeof_call(e, env, gt)
    }
}

/// Homogeneous list literals supply the element type for a generic parameter `(list T)`.
pub fn xan_t9c_list_elements(xs: Val, ty: Val, env: Val, gt: Val) -> Val {
    if xs.is_none() {
        vec![sym("list"), ty]
    } else if (!pairp(xs)) {
        None
    } else if (!(ty == xan_t9c_ftypeof(head(xs), env, gt))) {
        None
    } else {
        xan_t9c_list_elements(tail(xs), ty, env, gt)
    }
}

/// Return type of a call: trait methods and generics resolve through their records, known functions through their
/// declared return type or signature, container reads through their receiver, and total builtins through a table.
pub fn xan_t9c_ftypeof_call(e: Val, env: Val, gt: Val) -> Val {
    let hd = head(e);
    let hlc = xan_t9c_lc(head(e));
    if xan_t9c_gt_mmap(gt).contains_key(hlc) {
        let trec = xan_t9c_gt_traits(gt).get(xan_t9c_gt_mmap(gt).get(hlc));
        let mrec = xan_t9c_find_method(al_at(trec, 2), hlc);
        if mrec.is_none() {
            None
        } else if (!(xan_t9c_lc(al_at(mrec, 2)) == xan_t9c_lc(al_at(trec, 1)))) {
            al_at(mrec, 2)
        } else if (!pairp(tail(e))) {
            None
        } else {
            xan_t9c_typeof(head(tail(e)), env, gt)
        }
    } else if xan_t9c_gt_gmap(gt).contains_key(hlc) {
        let g = xan_t9c_gt_gmap(gt).get(hlc);
        let sol = xan_t9c_solve(g, tail(e), env, gt);
        if head(sol).is_none() {
            None
        } else {
            let rt = xan_t9c_subst_ty(xan_t9c_gret(g, xan_t9c_gt_mts(gt)), xan_t9c_bind_tymap(al_at(g, 2), tail(sol), HashMap::new()));
            if al_truthy(&(xan_t9c_type_expr_p(rt))) {
                rt
            } else {
                None
            }
        }
    } else if xan_t9c_gt_smap(gt).contains_key(hlc) {
        xan_t9c_sig_ret(xan_t9c_gt_smap(gt).get(hlc), tail(e), env, gt)
    } else if xan_t9c_gt_rmap(gt).contains_key(hlc) {
        xan_t9c_gt_rmap(gt).get(hlc)
    } else if (al_eq(hd, sym("list")) && pairp(tail(e))) {
        let ty = xan_t9c_ftypeof(head(tail(e)), env, gt);
        if al_truthy(&(ty)) {
            xan_t9c_list_elements(tail(tail(e)), ty, env, gt)
        } else {
            None
        }
    } else if al_truthy(&(xan_t9c_bool_op_p(hlc))) {
        sym("bool")
    } else if al_truthy(&(xan_t9c_int_op_p(hlc))) {
        sym("i64")
    } else if al_truthy(&(xan_t9c_str_op_p(hlc))) {
        sym("str")
    } else if (al_truthy(&(xan_t9c_ring_op_p(hlc))) &&
        pairp(tail(e)) &&
        al_truthy(&(xan_t9c_all_i64_p(tail(e), env, gt)))) {
        sym("i64")
    } else if ((xan_proper_list_len(e) == 2) && ((hlc == "car") || (hlc == "cdr"))) {
        let rty = xan_t9c_ftypeof(head(tail(e)), env, gt);
        if (hlc == "car") {
            xan_t9c_car_ty(rty)
        } else {
            xan_t9c_cdr_ty(rty)
        }
    } else if ((xan_proper_list_len(e) == 3) && ((hlc == "at") || (hlc == "vec-ref"))) {
        xan_t9c_vec_elem_ty(xan_t9c_ftypeof(head(tail(e)), env, gt))
    } else if (al_eq(hd, sym("if")) && (xan_proper_list_len(e) == 4)) {
        let a = xan_t9c_ftypeof(nth(2, e), env, gt);
        let b = xan_t9c_ftypeof(nth(3, e), env, gt);
        if ((!a.is_none()) && (!b.is_none()) && (xan_t9c_lc(a) == xan_t9c_lc(b))) {
            a
        } else {
            None
        }
    } else {
        None
    }
}

/// Result type of a call to a plain parametric def: its declared return type with every type parameter the
/// argument types solve substituted in, or nil while one stays open, exactly as the compiler's `xa-tr-inst-ret`.
pub fn xan_t9c_sig_ret(sig: Val, args: Val, env: Val, gt: Val) -> Val {
    if (!(xan_proper_list_len(args) == xan_proper_list_len(al_at(sig, 1)))) {
        None
    } else {
        let u = xan_t9c_unify_params(al_at(sig, 1), args, al_at(sig, 0), HashMap::new(), env, gt);
        if head(u).is_none() {
            None
        } else {
            let rt = xan_t9c_subst_ty(al_at(sig, 2), tail(u));
            if (al_truthy(&(xan_t9c_type_expr_p(rt))) && (xan_t9c_ty_tvs(rt, al_at(sig, 0), None)).is_none()) {
                rt
            } else {
                None
            }
        }
    }
}

/// Lowercase names of the type variables of `tvs` a type expression mentions, so a constraint carried by a
/// container element is checked and an unsolved parameter is detected.
pub fn xan_t9c_ty_tvs(ty: Val, tvs: Val, acc: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(ty))) {
        if (al_truthy(&(xan_t9c_member_lc_p(ty, tvs))) &&
            (!(al_truthy(&(xan_type_member_p(xan_t9c_lc(ty), acc)))))) {
            cons(xan_t9c_lc(ty), acc)
        } else {
            acc
        }
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty)))) {
        xan_t9c_ty_tvs_list(ty, tvs, acc)
    } else {
        acc
    }
}

/// Component walk of `xan-t9c-ty-tvs`.
pub fn xan_t9c_ty_tvs_list(xs: Val, tvs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_t9c_ty_tvs_list(tail(xs), tvs, xan_t9c_ty_tvs(head(xs), tvs, acc))
    }
}

/// Bind type variables by matching one declared type against one inferred type, position by position, keeping
/// the first binding of each variable. Unknown components and shape mismatches bind nothing, so a type the
/// resolver cannot see through leaves its parameter unsolved and the call fails closed.
pub fn xan_t9c_unify_ty(pty: Val, aty: Val, tvs: Val, bm: Val) -> Val {
    if aty.is_none() {
        cons(true, bm)
    } else if (symbolp(pty) && (!pty.is_none()) && al_truthy(&(xan_t9c_member_lc_p(pty, tvs)))) {
        let lc = xan_t9c_lc(pty);
        if (bm.contains_key(lc) && (!(xan_t9c_ty_key(bm.get(lc)) == xan_t9c_ty_key(aty)))) {
            cons(None, "Inconsistent type arguments at a parameter position")
        } else if bm.contains_key(lc) {
            cons(true, bm)
        } else {
            cons(true, map_put(bm, lc, aty))
        }
    } else if symbolp(pty) {
        cons(true, bm)
    } else if (pairp(pty) &&
        al_truthy(&(xan_proper_list_p(pty))) &&
        pairp(aty) &&
        al_truthy(&(xan_proper_list_p(aty))) &&
        (xan_proper_list_len(pty) == xan_proper_list_len(aty)) &&
        symbolp(head(pty)) &&
        symbolp(head(aty)) &&
        (xan_t9c_lc(head(pty)) == xan_t9c_lc(head(aty)))) {
        xan_t9c_unify_ty_list(tail(pty), tail(aty), tvs, bm)
    } else {
        cons(true, bm)
    }
}

/// Component walk of `xan-t9c-unify-ty`.
pub fn xan_t9c_unify_ty_list(ps: Val, as_: Val, tvs: Val, bm: Val) -> Val {
    if (ps.is_none() || as_.is_none()) {
        cons(true, bm)
    } else {
        xan_let_ok(
            (b1(xan_t9c_unify_ty(head(ps), head(as_), tvs, bm)))(),
            xan_t9c_unify_ty_list(tail(ps), tail(as_), tvs, b1)
        )
    }
}

/// Unify every declared parameter type of a signature with the inferred type of its argument.
pub fn xan_t9c_unify_params(ps: Val, args: Val, tvs: Val, bm: Val, env: Val, gt: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        cons(true, bm)
    } else {
        xan_let_ok(
            (b1(xan_t9c_unify_ty(xan_t9c_param_type(head(ps)), xan_t9c_ftypeof(head(args), env, gt), tvs, bm)))(),
            xan_t9c_unify_params(tail(ps), tail(args), tvs, b1, env, gt)
        )
    }
}

/// Extract the declared type from a typed `(name ty)` or inline-refined `(name ty pred)` parameter, or nil.
pub fn xan_t9c_param_type(p: Val) -> Val {
    if (pairp(p) &&
        al_truthy(&(xan_proper_list_p(p))) &&
        symbolp(head(p)) &&
        al_truthy(&({
            let n = xan_proper_list_len(p);
            ((n == 2) || (n == 3))
        }))) {
        nth(1, p)
    } else {
        None
    }
}

/// Match declared parameter types against inferred argument types, binding each type variable consistently.
/// A parameter typed at a bare type variable must have an argument whose modelled type is known, exactly as
/// before; a parameter typed at a container of type variables is unified structurally, so `(xs (list a))`
/// solves `a` from a `(list i64)` argument and an unseen shape simply leaves the variable unsolved.
pub fn xan_t9c_solve_loop(ps: Val, args: Val, env: Val, gt: Val, tvs: Val, bm: Val, gname: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        cons(true, bm)
    } else {
        let pty = xan_t9c_param_type(head(ps));
        if (symbolp(pty) && (!pty.is_none()) && al_truthy(&(xan_t9c_member_lc_p(pty, tvs)))) {
            let tvlc = xan_t9c_lc(pty);
            let aty = xan_t9c_typeof(head(args), env, gt);
            if aty.is_none() {
                xan_err_cat("Cannot infer the concrete type of an argument to constrained generic ", gname)
            } else if (bm.contains_key(tvlc) && (!(xan_t9c_ty_key(bm.get(tvlc)) == xan_t9c_ty_key(aty)))) {
                xan_err_cat("Inconsistent type arguments for constrained generic ", gname)
            } else {
                xan_t9c_solve_loop(tail(ps), tail(args), env, gt, tvs, map_put(bm, tvlc, aty), gname)
            }
        } else if (xan_t9c_ty_tvs(pty, tvs, None)).is_none() {
            xan_t9c_solve_loop(tail(ps), tail(args), env, gt, tvs, bm, gname)
        } else {
            let u = xan_t9c_unify_ty(pty, xan_t9c_ftypeof(head(args), env, gt), tvs, bm);
            if head(u).is_none() {
                xan_err_cat("Inconsistent type arguments for constrained generic ", gname)
            } else {
                xan_t9c_solve_loop(tail(ps), tail(args), env, gt, tvs, tail(u), gname)
            }
        }
    }
}

/// True when `tylc` implements every trait in `tr-list`.
pub fn xan_t9c_has_all_impls(tr_list: Val, tylc: Val, implset: Val) -> Val {
    if tr_list.is_none() {
        true
    } else if (!(implset.contains_key(xan_t9c_impl_key(head(tr_list), tylc)))) {
        None
    } else {
        xan_t9c_has_all_impls(tail(tr_list), tylc, implset)
    }
}

/// Order a solved binding into header order, checking every solution implements every trait bound on it.
pub fn xan_t9c_order_sol(tvs: Val, trs: Val, bm: Val, gt: Val, gname: Val, acc: Val) -> Val {
    if tvs.is_none() {
        cons(true, reverse(acc))
    } else if (!bm.contains_key(xan_t9c_lc(head(tvs)))) {
        xan_err_cat("Unresolved type parameter in call to constrained generic ", gname)
    } else if (!(al_truthy(&(xan_t9c_has_all_impls(head(trs), xan_t9c_ty_key(bm.get(xan_t9c_lc(head(tvs)))), xan_t9c_gt_implset(gt)))))) {
        xan_err_cat("Missing impl for the type argument of constrained generic ", gname)
    } else {
        xan_t9c_order_sol(tail(tvs), tail(trs), bm, gt, gname, cons(bm.get(xan_t9c_lc(head(tvs))), acc))
    }
}

/// Solve a constrained generic's type variables from the inferred argument types at one call site.
pub fn xan_t9c_solve(g: Val, args: Val, env: Val, gt: Val) -> Val {
    if (!(xan_proper_list_len(args) == xan_proper_list_len(al_at(g, 5)))) {
        xan_err_cat("Arity mismatch calling constrained generic ", (al_at(g, 1)).to_string())
    } else {
        xan_let_ok(
            (bm(xan_t9c_solve_loop(al_at(g, 5), args, env, gt, al_at(g, 2), HashMap::new(), (al_at(g, 1)).to_string())))(),
            xan_t9c_order_sol(al_at(g, 2), al_at(g, 3), bm, gt, (al_at(g, 1)).to_string(), None)
        )
    }
}

/// A map's annotation can solve a type argument without making a map a supported trait receiver.
pub fn xan_t9c_param_evidence_p(ty: Val, mts: Val) -> Val {
    al_or(
        xan_t9c_env_type_p(ty, mts),
        || if (xan_t9c_ty_head(ty) == "map") {
            if (xan_proper_list_len(ty) == 3) {
                if al_truthy(&(xan_t9c_env_type_p(nth(1, ty), mts))) {
                    xan_t9c_env_type_p(nth(2, ty), mts)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Type environment of a typed or refined parameter list, holding the modelled types and the containers of
/// modelled types resolution can read an element back out of.
pub fn xan_t9c_param_env(ps: Val, env: Val, mts: Val) -> Val {
    if ps.is_none() {
        env
    } else {
        let p = head(ps);
        let pty = xan_t9c_param_type(p);
        xan_t9c_param_env(tail(ps), (if ((!pty.is_none()) && al_truthy(&(xan_t9c_param_evidence_p(pty, mts)))) { map_put(env, xan_t9c_lc(head(p)), pty) } else { (if (pairp(p) && symbolp(head(p))) { map_del(env, xan_t9c_lc(head(p))) } else { (if symbolp(p) { map_del(env, xan_t9c_lc(p)) } else { env }) }) }), mts)
    }
}

/// Map each parameter whose declared type mentions type variables to those variables, so a trait or generic
/// call inside a generic body is checked against the constraints the header declares, element reads included:
/// a `(list a)` parameter carries `a` exactly as the compiler's template copy types `(car xs)` as `a`.
pub fn xan_t9c_param_tvenv(ps: Val, tvs: Val, env: Val) -> Val {
    if ps.is_none() {
        env
    } else {
        let p = head(ps);
        let pty = xan_t9c_param_type(p);
        let ptvs = xan_t9c_ty_tvs(pty, tvs, None);
        xan_t9c_param_tvenv(tail(ps), tvs, if ((!ptvs.is_none()) && pairp(p) && symbolp(head(p))) {
            map_put(env, xan_t9c_lc(head(p)), ptvs)
        } else {
            env
        })
    }
}

/// Constraint map of a generic header, pairing each type variable with the list of traits it must satisfy.
pub fn xan_t9c_cmap(tvs: Val, trs: Val, acc: Val) -> Val {
    if (tvs.is_none() || trs.is_none()) {
        acc
    } else {
        xan_t9c_cmap(tail(tvs), tail(trs), map_put(acc, xan_t9c_lc(head(tvs)), head(trs)))
    }
}

/// Drop every parameter name from an environment so an inner binder is never read with an outer type.
pub fn xan_t9c_drop_params(ps: Val, env: Val) -> Val {
    if ps.is_none() {
        env
    } else {
        let p = head(ps);
        xan_t9c_drop_params(tail(ps), (if (pairp(p) && symbolp(head(p))) { map_del(env, xan_t9c_lc(head(p))) } else { (if symbolp(p) { map_del(env, xan_t9c_lc(p)) } else { env }) }))
    }
}

/// Forget every symbol a match pattern may bind, so a shadowed binder is never given a stale type.
pub fn xan_t9c_drop_pat(pat: Val, env: Val) -> Val {
    if pairp(pat) {
        xan_t9c_drop_pat(tail(pat), xan_t9c_drop_pat(head(pat), env))
    } else if (symbolp(pat) && (!pat.is_none())) {
        map_del(env, xan_t9c_lc(pat))
    } else {
        env
    }
}

/// Give every symbol a match pattern may bind the scrutinee's type-variable tags (or forget it when the scrutinee
/// carries none), so a value destructured out of a tagged scrutinee keeps every constraint the scrutinee carries.
pub fn xan_t9c_tag_pat(pat: Val, tags: Val, env: Val) -> Val {
    if tags.is_none() {
        xan_t9c_drop_pat(pat, env)
    } else if pairp(pat) {
        xan_t9c_tag_pat(tail(pat), tags, xan_t9c_tag_pat(head(pat), tags, env))
    } else if (symbolp(pat) && (!pat.is_none()) && (!(al_eq(pat, true)))) {
        map_put(env, xan_t9c_lc(pat), tags)
    } else {
        env
    }
}

/// A local binder may never shadow a trait method or constrained generic name: the call head would then be
/// rewritten to a monomorphic target the binder was meant to hide.
pub fn xan_t9c_check_shadow(names: Val, gt: Val, ctx: Val) -> Val {
    if names.is_none() {
        cons(true, None)
    } else if (!symbolp(head(names))) {
        xan_t9c_check_shadow(tail(names), gt, ctx)
    } else if xan_t9c_gt_mmap(gt).contains_key(xan_t9c_lc(head(names))) {
        xan_err_cat(
            "A binder may not shadow trait method ",
            concat(head(names).to_string(), concat(" in ", ctx))
        )
    } else if xan_t9c_gt_gmap(gt).contains_key(xan_t9c_lc(head(names))) {
        xan_err_cat(
            "A binder may not shadow constrained generic ",
            concat(head(names).to_string(), concat(" in ", ctx))
        )
    } else {
        xan_t9c_check_shadow(tail(names), gt, ctx)
    }
}

/// Names bound by a parameter list, used by the shadowing check.
pub fn xan_t9c_param_names(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xan_t9c_param_names(tail(ps), (if (pairp(p) && symbolp(head(p))) { cons(head(p), acc) } else { (if symbolp(p) { cons(p, acc) } else { acc }) }))
    }
}

/// Every symbol a pattern mentions, so a clause can never shadow a trait method name.
pub fn xan_t9c_pat_syms(pat: Val, acc: Val) -> Val {
    if pairp(pat) {
        xan_t9c_pat_syms(tail(pat), xan_t9c_pat_syms(head(pat), acc))
    } else if (symbolp(pat) && (!pat.is_none())) {
        cons(pat, acc)
    } else {
        acc
    }
}

/// An atom is rewritten only to refuse a trait method or generic used as a value, which has no monomorphic target.
pub fn xan_t9c_rw_atom(e: Val, env: Val, gt: Val, ctx: Val) -> Val {
    if (!symbolp(e)) {
        cons(true, e)
    } else if e.is_none() {
        cons(true, e)
    } else if env.contains_key(xan_t9c_lc(e)) {
        cons(true, e)
    } else if xan_t9c_gt_mmap(gt).contains_key(xan_t9c_lc(e)) {
        xan_err_cat("Trait method used as a value: ", concat(e.to_string(), concat(" in ", ctx)))
    } else if xan_t9c_gt_gmap(gt).contains_key(xan_t9c_lc(e)) {
        xan_err_cat("Constrained generic used as a value: ", concat(e.to_string(), concat(" in ", ctx)))
    } else {
        cons(true, e)
    }
}

/// Rewrite each element of a form list, preserving order.
pub fn xan_t9c_rw_items(es: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val, acc: Val) -> Val {
    if es.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (x(xan_t9c_rw(head(es), env, tvenv, cmap, gt, ctx)))(),
            xan_t9c_rw_items(tail(es), env, tvenv, cmap, gt, ctx, cons(x, acc))
        )
    }
}

/// Deduplicated union of two lowercase type-variable tag lists.
pub fn xan_t9c_tvs_union(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if al_truthy(&(xan_type_member_p(head(a), b))) {
        xan_t9c_tvs_union(tail(a), b)
    } else {
        xan_t9c_tvs_union(tail(a), cons(head(a), b))
    }
}

/// Final expression of a non-empty body sequence, or nil when empty.
pub fn xan_t9c_last_expr(es: Val) -> Val {
    if es.is_none() {
        None
    } else if tail(es).is_none() {
        head(es)
    } else {
        xan_t9c_last_expr(tail(es))
    }
}

/// Propagate type-variable tags across `let`/`let*`/`par-let` bindings for expression-level constraint tracking.
pub fn xan_t9c_tvs_binds(bs: Val, seq: Val, itv: Val, ctv: Val, gt: Val) -> Val {
    if bs.is_none() {
        ctv
    } else {
        let b = head(bs);
        let ut = (if al_truthy(&(seq)) { ctv } else { itv });
        if (!(pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) == 2))) {
            xan_t9c_tvs_binds(tail(bs), seq, itv, ctv, gt)
        } else {
            let nm = if (pairp(head(b)) && al_truthy(&(xan_proper_list_p(head(b)))) && symbolp(head(head(b)))) {
                head(head(b))
            } else {
                head(b)
            };
            let tags = xan_t9c_tvs_of(nth(1, b), ut, gt);
            let ntv = (if (!symbolp(nm)) { ctv } else { (if tags.is_none() { map_del(ctv, xan_t9c_lc(nm)) } else { map_put(ctv, xan_t9c_lc(nm), tags) }) });
            xan_t9c_tvs_binds(tail(bs), seq, itv, ntv, gt)
        }
    }
}

/// Give every binder of a `bind`/`mv-let` the same tag set, used when the producer is not a literal
/// `(values ...)` and the pass cannot say which component reaches which binder.
pub fn xan_t9c_tvs_bind_all(ps: Val, tags: Val, env: Val) -> Val {
    if ps.is_none() {
        env
    } else {
        let p = head(ps);
        let nm = (if (pairp(p) && symbolp(head(p))) { head(p) } else { (if symbolp(p) { p } else { None }) });
        xan_t9c_tvs_bind_all(tail(ps), tags, (if nm.is_none() { env } else { (if tags.is_none() { map_del(env, xan_t9c_lc(nm)) } else { map_put(env, xan_t9c_lc(nm), tags) }) }))
    }
}

/// Propagate positional `(values ...)` type-variable tags into `bind`/`mv-let` binders.
pub fn xan_t9c_tvs_bind_vals(ps: Val, vs: Val, itv: Val, ctv: Val, gt: Val) -> Val {
    if ps.is_none() {
        ctv
    } else {
        let p = head(ps);
        let nm = (if (pairp(p) && symbolp(head(p))) { head(p) } else { (if symbolp(p) { p } else { None }) });
        let tags = (if pairp(vs) { xan_t9c_tvs_of(head(vs), itv, gt) } else { None });
        let ntv = (if nm.is_none() { ctv } else { (if tags.is_none() { map_del(ctv, xan_t9c_lc(nm)) } else { map_put(ctv, xan_t9c_lc(nm), tags) }) });
        xan_t9c_tvs_bind_vals(tail(ps), (if pairp(vs) { tail(vs) } else { None }), itv, ntv, gt)
    }
}

/// Union of the type-variable tags of every expression in a list.
pub fn xan_t9c_tvs_items(es: Val, tvenv: Val, gt: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        xan_t9c_tvs_items(tail(es), tvenv, gt, xan_t9c_tvs_union(xan_t9c_tvs_of(head(es), tvenv, gt), acc))
    }
}

/// Union of the tags of every element of a form that is not a proper list with a symbol head (a call through a
/// computed head such as `((lambda (w) w) x)`, or an improper list), walked to its final cdr.
pub fn xan_t9c_tvs_tree(e: Val, tvenv: Val, gt: Val, acc: Val) -> Val {
    if pairp(e) {
        xan_t9c_tvs_tree(tail(e), tvenv, gt, xan_t9c_tvs_union(xan_t9c_tvs_of(head(e), tvenv, gt), acc))
    } else if e.is_none() {
        acc
    } else {
        xan_t9c_tvs_union(xan_t9c_tvs_of(e, tvenv, gt), acc)
    }
}

/// Union of type-variable tags produced across every clause of a `cond` expression: a clause's final body form, or
/// the test itself for a body-less clause, which returns the test's own value.
pub fn xan_t9c_tvs_cond(cls: Val, tvenv: Val, gt: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let c = head(cls);
        xan_t9c_tvs_cond(tail(cls), tvenv, gt, (if (!(pairp(c) && al_truthy(&(xan_proper_list_p(c))))) { acc } else { (if tail(c).is_none() { xan_t9c_tvs_union(xan_t9c_tvs_of(head(c), tvenv, gt), acc) } else { xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(tail(c)), tvenv, gt), acc) }) }))
    }
}

/// Union of type-variable tags produced across every clause body of a `case` expression.
pub fn xan_t9c_tvs_case(cls: Val, tvenv: Val, gt: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let c = head(cls);
        xan_t9c_tvs_case(tail(cls), tvenv, gt, if (pairp(c) && al_truthy(&(xan_proper_list_p(c))) && pairp(tail(c))) {
            xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(tail(c)), tvenv, gt), acc)
        } else {
            acc
        })
    }
}

/// Union of type-variable tags produced across every arm body of a `match` (or `recv-match`) expression, each arm read
/// with its pattern binders carrying the scrutinee's tags `stags` (none for a received message).
pub fn xan_t9c_tvs_match(cls: Val, stags: Val, tvenv: Val, gt: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let c = head(cls);
        xan_t9c_tvs_match(tail(cls), stags, tvenv, gt, if (pairp(c) && al_truthy(&(xan_proper_list_p(c))) && pairp(tail(c))) {
            {
                let ntv = xan_t9c_tag_pat(head(c), stags, tvenv);
                xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(tail(c)), ntv, gt), acc)
            }
        } else {
            acc
        })
    }
}

/// Collect type-variable tags of the arguments passed at parameter positions whose declared type mentions one
/// of the callee type variables in `gtvs`, the variables its return type is built from.
pub fn xan_t9c_tvs_gen_ret(ps: Val, args: Val, gtvs: Val, tvenv: Val, gt: Val, acc: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        acc
    } else {
        let pty = xan_t9c_param_type(head(ps));
        xan_t9c_tvs_gen_ret(tail(ps), tail(args), gtvs, tvenv, gt, if (xan_t9c_ty_tvs(pty, gtvs, None)).is_none() {
            acc
        } else {
            xan_t9c_tvs_union(xan_t9c_tvs_of(head(args), tvenv, gt), acc)
        })
    }
}

/// Compute all caller type variables an expression can evaluate to, closing constraint laundering. Binding forms carry
/// tags into their binders (`let`/`let*`/`par-let`, `bind`/`mv-let` over any producer, nested non-literal ones
/// included, `match` binders destructured out of a tagged scrutinee, `lambda` bodies), branching forms union their
/// arms, and a trait method or generic whose declared result is concrete carries none, nor does a total builtin of any
/// argument type with a fixed scalar result (`xan-t9c-poly-scalar-builtin-p`). Every other call or form
/// (containers such as `list`, `vec`, `pvec`, `vec-make`, `vec-set`, `append`, `reverse`, `pvec-push`, `pvec-set`,
/// accessors, helpers, closures and calls through a computed head) conservatively keeps the union of the tags of all
/// its subexpressions, so no wrapper can silently drop a constraint.
pub fn xan_t9c_tvs_of(e: Val, tvenv: Val, gt: Val) -> Val {
    if (tvenv.is_none() || (tvenv.len() == 0)) {
        None
    } else if (symbolp(e) && (!e.is_none())) {
        al_map_get_or(tvenv, xan_t9c_lc(e), None)
    } else if (!pairp(e)) {
        None
    } else if (!(al_truthy(&(xan_proper_list_p(e))) && symbolp(head(e)))) {
        xan_t9c_tvs_tree(e, tvenv, gt, None)
    } else {
        let hd = head(e);
        let hlc = xan_t9c_lc(head(e));
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            None
        } else if (al_eq(hd, sym("if")) && (xan_proper_list_len(e) == 4)) {
            xan_t9c_tvs_union(xan_t9c_tvs_of(nth(2, e), tvenv, gt), xan_t9c_tvs_of(nth(3, e), tvenv, gt))
        } else if al_eq(hd, sym("cond")) {
            xan_t9c_tvs_cond(tail(e), tvenv, gt, None)
        } else if (al_eq(hd, sym("case")) && (xan_proper_list_len(e) >= 2)) {
            xan_t9c_tvs_case(tail(tail(e)), tvenv, gt, None)
        } else if (al_eq(hd, sym("match")) && (xan_proper_list_len(e) >= 2)) {
            xan_t9c_tvs_match(tail(tail(e)), xan_t9c_tvs_of(head(tail(e)), tvenv, gt), tvenv, gt, None)
        } else if al_eq(hd, sym("recv-match")) {
            xan_t9c_tvs_match(tail(e), None, tvenv, gt, None)
        } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) && pairp(tail(e))) {
            xan_t9c_tvs_of(xan_t9c_last_expr(tail(e)), tvenv, gt)
        } else if al_eq(hd, sym("values")) {
            xan_t9c_tvs_items(tail(e), tvenv, gt, None)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
            (xan_proper_list_len(e) >= 3) &&
            al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
            xan_t9c_tvs_of(xan_t9c_last_expr(tail(tail(e))), xan_t9c_tvs_binds(head(tail(e)), al_eq(hd, sym("let*")), tvenv, tvenv, gt), gt)
        } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
            (xan_proper_list_len(e) >= 4) &&
            al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
            let prod = nth(2, e);
            let vs = if (pairp(prod) && al_truthy(&(xan_proper_list_p(prod))) && al_eq(head(prod), sym("values"))) {
                tail(prod)
            } else {
                None
            };
            let base = xan_t9c_drop_params(head(tail(e)), tvenv);
            let ntv = if vs.is_none() {
                xan_t9c_tvs_bind_all(head(tail(e)), xan_t9c_tvs_of(prod, tvenv, gt), base)
            } else {
                xan_t9c_tvs_bind_vals(head(tail(e)), vs, tvenv, base, gt)
            };
            xan_t9c_tvs_of(xan_t9c_last_expr(tail(tail(tail(e)))), ntv, gt)
        } else if (al_eq(hd, sym("lambda")) &&
            (xan_proper_list_len(e) >= 3) &&
            al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
            xan_t9c_tvs_of(xan_t9c_last_expr(tail(tail(e))), xan_t9c_drop_params(head(tail(e)), tvenv), gt)
        } else if xan_t9c_gt_mmap(gt).contains_key(hlc) {
            let trec = xan_t9c_gt_traits(gt).get(xan_t9c_gt_mmap(gt).get(hlc));
            let mrec = xan_t9c_find_method(al_at(trec, 2), hlc);
            if ((!mrec.is_none()) && (xan_t9c_ty_tvs(al_at(mrec, 2), vec![al_at(trec, 1)], None)).is_none()) {
                None
            } else {
                xan_t9c_tvs_items(tail(e), tvenv, gt, None)
            }
        } else if xan_t9c_gt_gmap(gt).contains_key(hlc) {
            let g = xan_t9c_gt_gmap(gt).get(hlc);
            let gr = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
            let rtvs = xan_t9c_ty_tvs(gr, al_at(g, 2), None);
            if gr.is_none() {
                xan_t9c_tvs_items(tail(e), tvenv, gt, None)
            } else if rtvs.is_none() {
                None
            } else {
                xan_t9c_tvs_gen_ret(al_at(g, 5), tail(e), rtvs, tvenv, gt, None)
            }
        } else if xan_t9c_gt_smap(gt).contains_key(hlc) {
            let sig = xan_t9c_gt_smap(gt).get(hlc);
            let rtvs = xan_t9c_ty_tvs(al_at(sig, 2), al_at(sig, 0), None);
            if rtvs.is_none() {
                None
            } else {
                xan_t9c_tvs_gen_ret(al_at(sig, 1), tail(e), rtvs, tvenv, gt, None)
            }
        } else if ((!tvenv.contains_key(hlc)) &&
            xan_t9c_gt_rmap(gt).contains_key(hlc) &&
            al_truthy(&({
                let rty = xan_t9c_gt_rmap(gt).get(hlc);
                ((!rty.is_none()) && (!al_truthy(&(xan_t9c_dynamic_ann_p(rty)))))
            }))) {
            None
        } else if (((hlc == "get") || (hlc == "map-get")) &&
            (!tvenv.contains_key(hlc)) &&
            (!xan_t9c_gt_rmap(gt).contains_key(hlc))) {
            None
        } else if (al_truthy(&(xan_t9c_poly_scalar_builtin_p(hlc))) &&
            (!tvenv.contains_key(hlc)) &&
            (!xan_t9c_gt_rmap(gt).contains_key(hlc))) {
            None
        } else {
            xan_t9c_tvs_items(e, tvenv, gt, None)
        }
    }
}

/// Total builtins that accept a value of any type and return a fixed scalar type, so their result never carries a
/// caller type variable.
pub fn xan_t9c_poly_scalar_builtin_p(hlc: Val) -> Val {
    al_or(xat9_length_p(hlc), || al_or(xat9_predicate_p(hlc), || (hlc == "str")))
}

/// True when every caller type variable in `tvs` declares trait `trlc` in `cmap`.
pub fn xan_t9c_tvs_have_trait_p(tvs: Val, trlc: Val, cmap: Val) -> Val {
    if tvs.is_none() {
        true
    } else if (!(al_truthy(&(xan_type_member_p(trlc, al_map_get_or(cmap, head(tvs), None)))))) {
        None
    } else {
        xan_t9c_tvs_have_trait_p(tail(tvs), trlc, cmap)
    }
}

/// True when every caller type variable in `tvs` declares every trait required in `req-trs`.
pub fn xan_t9c_tvs_have_all_p(tvs: Val, req_trs: Val, cmap: Val) -> Val {
    if req_trs.is_none() {
        true
    } else if (!(al_truthy(&(xan_t9c_tvs_have_trait_p(tvs, head(req_trs), cmap))))) {
        None
    } else {
        xan_t9c_tvs_have_all_p(tvs, tail(req_trs), cmap)
    }
}

/// Every trait bound the callee type variables of one parameter position carry, so a constraint required
/// through a container element is demanded of the caller exactly as one required directly is.
pub fn xan_t9c_tvs_bounds(ptvs: Val, g_cmap: Val, acc: Val) -> Val {
    if ptvs.is_none() {
        acc
    } else {
        xan_t9c_tvs_bounds(tail(ptvs), g_cmap, xan_append_fast(acc, al_map_get_or(g_cmap, head(ptvs), None)))
    }
}

/// Verify that every argument carrying a caller type variable satisfies all trait bounds of the callee generic,
/// at a bare type-variable parameter and at a container of them alike, and reject a caller type variable passed
/// at a concrete (non-`any`) parameter that mentions no callee type variable.
pub fn xan_t9c_check_gen_args(ps: Val, args: Val, g: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        cons(true, None)
    } else {
        let pty = xan_t9c_param_type(head(ps));
        let ptvs = xan_t9c_ty_tvs(pty, al_at(g, 2), None);
        if ptvs.is_none() {
            let epty = xat9_expand_ann(pty, al_at(gt, 11), HashMap::new());
            if ((!pty.is_none()) &&
                (!al_truthy(&(xan_t9c_dynamic_ann_p(epty)))) &&
                (!((xan_t9c_tvs_of(head(args), tvenv, gt)).is_none())) &&
                (!(al_truthy(&(xan_t9c_arg_mixed_ok_p(epty, head(args), tvenv, gt)))))) {
                xan_err_cat(
                    "Unconstrained call to constrained generic ",
                    concat((al_at(g, 1)).to_string(), concat(" (caller type variable at concrete parameter) in ", ctx))
                )
            } else {
                xan_t9c_check_gen_args(tail(ps), tail(args), g, tvenv, cmap, gt, ctx)
            }
        } else {
            let arg_tvs = xan_t9c_tvs_of(head(args), tvenv, gt);
            let g_cmap = xan_t9c_cmap(al_at(g, 2), al_at(g, 3), HashMap::new());
            let req_trs = xan_t9c_tvs_bounds(ptvs, g_cmap, None);
            if (!(al_truthy(&(xan_t9c_tvs_have_all_p(arg_tvs, req_trs, cmap))))) {
                xan_err_cat(
                    "Unconstrained call to constrained generic ",
                    concat((al_at(g, 1)).to_string(), concat(" in ", ctx))
                )
            } else {
                xan_t9c_check_gen_args(tail(ps), tail(args), g, tvenv, cmap, gt, ctx)
            }
        }
    }
}

/// Rewrite let/let*/par-let bindings, extending the type environment with each binder's declared or inferred type.
/// A parallel `let` or `par-let` reads both environments from the entry scope, so one binder never sees another's tag.
pub fn xan_t9c_rw_binds(bs: Val, cmap: Val, gt: Val, ctx: Val, seq: Val, ienv: Val, itv: Val, cenv: Val, ctv: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(true, vec![reverse(acc), cenv, ctv])
    } else {
        let b = head(bs);
        let ue = (if al_truthy(&(seq)) { cenv } else { ienv });
        let ut = (if al_truthy(&(seq)) { ctv } else { itv });
        if (!(pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) == 2))) {
            cons(None, concat("Malformed let binding in ", ctx))
        } else {
            xan_let_ok(
                (iv(xan_t9c_rw(nth(1, b), ue, ut, cmap, gt, ctx)))(),
                {
                    let nm = if (pairp(head(b)) && al_truthy(&(xan_proper_list_p(head(b)))) && symbolp(head(head(b)))) {
                        head(head(b))
                    } else {
                        head(b)
                    };
                    let dty = if (pairp(head(b)) &&
                            al_truthy(&(xan_proper_list_p(head(b)))) &&
                            (xan_proper_list_len(head(b)) == 2)) {
                        nth(1, head(b))
                    } else {
                        None
                    };
                    let ty = (if al_truthy(&(xan_t9c_env_type_p(dty, xan_t9c_gt_mts(gt)))) { dty } else { (if (!dty.is_none()) { None } else { xan_t9c_ftypeof(nth(1, b), ue, gt) }) });
                    let tvs = xan_t9c_tvs_of(nth(1, b), ut, gt);
                    if (!symbolp(nm)) {
                        cons(None, concat("Malformed let binder in ", ctx))
                    } else if (xan_t9c_gt_mmap(gt).contains_key(xan_t9c_lc(nm)) ||
                        xan_t9c_gt_gmap(gt).contains_key(xan_t9c_lc(nm))) {
                        xan_err_cat("A let binder may not shadow a trait method or constrained generic: ", nm.to_string())
                    } else {
                        xan_t9c_rw_binds(tail(bs), cmap, gt, ctx, seq, ienv, itv, if al_truthy(&(xan_t9c_env_type_p(ty, xan_t9c_gt_mts(gt)))) {
                            map_put(cenv, xan_t9c_lc(nm), ty)
                        } else {
                            map_del(cenv, xan_t9c_lc(nm))
                        }, if (!tvs.is_none()) {
                            map_put(ctv, xan_t9c_lc(nm), tvs)
                        } else {
                            map_del(ctv, xan_t9c_lc(nm))
                        }, cons(vec![head(b), iv], acc))
                    }
                }
            )
        }
    }
}

/// Rewrite a let/let*/par-let form under the environment its own binders establish.
pub fn xan_t9c_rw_let(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    xan_let_ok(
        (br(xan_t9c_rw_binds(head(tail(e)), cmap, gt, ctx, al_eq(head(e), sym("let*")), env, tvenv, env, tvenv, None)))(),
        xan_let_ok(
            (bod(xan_t9c_rw_items(tail(tail(e)), al_at(br, 1), al_at(br, 2), cmap, gt, ctx, None)))(),
            cons(true, cons(head(e), cons(al_at(br, 0), bod)))
        )
    )
}

/// Rewrite a `bind`/`mv-let` form, rejecting shadowed trait/generic names and updating binder environments.
pub fn xan_t9c_rw_bind(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    let ps = head(tail(e));
    let prod = nth(2, e);
    xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(ps, None), gt, ctx)))(pr(xan_t9c_rw(prod, env, tvenv, cmap, gt, ctx))),
        {
            let vs = if (pairp(prod) && al_truthy(&(xan_proper_list_p(prod))) && al_eq(head(prod), sym("values"))) {
                tail(prod)
            } else {
                None
            };
            let nenv = xan_t9c_param_env(ps, env, xan_t9c_gt_mts(gt));
            let ntv = if vs.is_none() {
                xan_t9c_tvs_bind_all(ps, xan_t9c_tvs_of(prod, tvenv, gt), xan_t9c_drop_params(ps, tvenv))
            } else {
                xan_t9c_tvs_bind_vals(ps, vs, tvenv, xan_t9c_drop_params(ps, tvenv), gt)
            };
            xan_let_ok(
                (bod(xan_t9c_rw_items(tail(tail(tail(e))), nenv, ntv, cmap, gt, ctx, None)))(),
                cons(true, cons(head(e), cons(ps, cons(pr, bod))))
            )
        }
    )
}

/// Rewrite a lambda, typing its parameters and shadowing any outer binder of the same name.
pub fn xan_t9c_rw_lambda(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(head(tail(e)), None), gt, ctx)))(tl(xan_t9c_rw_items(tail(tail(e)), xan_t9c_param_env(head(tail(e)), env, xan_t9c_gt_mts(gt)), xan_t9c_drop_params(head(tail(e)), tvenv), cmap, gt, ctx, None))),
        cons(true, cons(head(e), cons(head(tail(e)), tl)))
    )
}

/// Rewrite each match clause body under an environment with the clause's pattern binders removed from the type
/// environment and given the scrutinee's type-variable tags `stags` (`xan-t9c-tag-pat`).
pub fn xan_t9c_rw_clauses(cs: Val, stags: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val, acc: Val) -> Val {
    if cs.is_none() {
        cons(true, reverse(acc))
    } else {
        let c = head(cs);
        if (!(pairp(c) && al_truthy(&(xan_proper_list_p(c))))) {
            xan_t9c_rw_clauses(tail(cs), stags, env, tvenv, cmap, gt, ctx, cons(c, acc))
        } else {
            xan_let_ok(
                (_s(xan_t9c_check_shadow(xan_t9c_pat_syms(head(c), None), gt, ctx)))(bod(xan_t9c_rw_items(tail(c), xan_t9c_drop_pat(head(c), env), xan_t9c_tag_pat(head(c), stags, tvenv), cmap, gt, ctx, None))),
                xan_t9c_rw_clauses(tail(cs), stags, env, tvenv, cmap, gt, ctx, cons(cons(head(c), bod), acc))
            )
        }
    }
}

/// Rewrite each case clause body, leaving every clause key untouched: a key is matched literally, never called.
pub fn xan_t9c_rw_case_clauses(cs: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val, acc: Val) -> Val {
    if cs.is_none() {
        cons(true, reverse(acc))
    } else {
        let c = head(cs);
        if (!(pairp(c) && al_truthy(&(xan_proper_list_p(c))))) {
            xan_t9c_rw_case_clauses(tail(cs), env, tvenv, cmap, gt, ctx, cons(c, acc))
        } else {
            xan_let_ok(
                (bod(xan_t9c_rw_items(tail(c), env, tvenv, cmap, gt, ctx, None)))(),
                xan_t9c_rw_case_clauses(tail(cs), env, tvenv, cmap, gt, ctx, cons(cons(head(c), bod), acc))
            )
        }
    }
}

/// Rewrite a case form; its clause keys are data, so rewriting one would silently change which branch matches.
pub fn xan_t9c_rw_case(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    xan_let_ok(
        (sc(xan_t9c_rw(head(tail(e)), env, tvenv, cmap, gt, ctx)))(cs(xan_t9c_rw_case_clauses(tail(tail(e)), env, tvenv, cmap, gt, ctx, None))),
        cons(true, cons(head(e), cons(sc, cs)))
    )
}

/// Rewrite a match form, keeping its patterns verbatim; a `match` arm's binders carry the scrutinee's tags.
pub fn xan_t9c_rw_match(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    xan_let_ok(
        (sc(xan_t9c_rw(head(tail(e)), env, tvenv, cmap, gt, ctx)))(cs(xan_t9c_rw_clauses(tail(tail(e)), (if al_eq(head(e), sym("match")) { xan_t9c_tvs_of(head(tail(e)), tvenv, gt) } else { None }), env, tvenv, cmap, gt, ctx, None))),
        cons(true, cons(head(e), cons(sc, cs)))
    )
}

/// Resolve a trait method call to its lowered impl function, failing closed on arity, constraint, and impl gaps.
pub fn xan_t9c_rw_trait_call(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    let m = head(e);
    let mlc = xan_t9c_lc(head(e));
    let trlc = xan_t9c_gt_mmap(gt).get(mlc);
    let trec = xan_t9c_gt_traits(gt).get(trlc);
    let mrec = xan_t9c_find_method(al_at(trec, 2), mlc);
    let args = tail(e);
    if (!(xan_proper_list_len(args) == xan_proper_list_len(al_at(mrec, 1)))) {
        xan_err_cat("Trait method call arity mismatch for ", concat(m.to_string(), concat(" in ", ctx)))
    } else if (!(al_truthy(&(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(head(args), tvenv, gt), trlc, cmap))))) {
        xan_err_cat("Unconstrained trait method call: ", concat(m.to_string(), concat(" in ", ctx)))
    } else {
        let rty = xan_t9c_typeof(head(args), env, gt);
        let tvlc = xan_t9c_lc(al_at(trec, 1));
        if rty.is_none() {
            xan_err_cat(
                "Unconstrained trait method call (receiver type unknown): ",
                concat(m.to_string(), concat(" in ", ctx))
            )
        } else if (!(xan_t9c_gt_implset(gt).contains_key(xan_t9c_impl_key(trlc, xan_t9c_ty_key(rty))))) {
            xan_err_cat(
                "Missing impl for trait method call ",
                concat(m.to_string(), concat(" at type ", xan_t9c_ty_key(rty)))
            )
        } else {
            xan_let_ok(
                (_r(xan_t9c_check_recv_args(al_at(mrec, 1), args, tvlc, rty, trlc, env, tvenv, cmap, gt, concat(m.to_string(), concat(" in ", ctx)))))(as_(xan_t9c_rw_items(args, env, tvenv, cmap, gt, ctx, None))),
                cons(true, cons(xan_t9c_impl_name(trlc, xan_t9c_ty_key(rty), mlc), as_))
            )
        }
    }
}

/// Every argument at a parameter the trait declares at its own type variable is a receiver: each must carry
/// the same modelled type and the same trait constraint, so one impl is selected for all of them exactly as
/// the compiler's own check copy demands. Non-receiver parameters declaring a concrete (non-`any`) type reject
/// arguments carrying a caller type variable.
pub fn xan_t9c_check_recv_args(ps: Val, args: Val, tvlc: Val, rty: Val, trlc: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, what: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        cons(true, None)
    } else if (!(symbolp(xan_t9c_param_type(head(ps))) && (xan_t9c_lc(xan_t9c_param_type(head(ps))) == tvlc))) {
        let pty = xan_t9c_param_type(head(ps));
        let arg_tvs = xan_t9c_tvs_of(head(args), tvenv, gt);
        if ((!pty.is_none()) && (!((xan_t9c_ty_tvs(pty, vec![string_to_symbol(tvlc)], None)).is_none()))) {
            if (!(al_truthy(&(xan_t9c_tvs_have_trait_p(arg_tvs, trlc, cmap))))) {
                xan_err_cat("Unconstrained trait method call: ", what)
            } else {
                xan_t9c_check_recv_args(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
            }
        } else if ((!pty.is_none()) &&
            al_truthy(&({
                let epty = xat9_expand_ann(pty, al_at(gt, 11), HashMap::new());
                (
                    (!al_truthy(&(xan_t9c_dynamic_ann_p(epty)))) &&
                    ((!arg_tvs.is_none()) && (!(al_truthy(&(xan_t9c_arg_mixed_ok_p(epty, head(args), tvenv, gt))))))
                )
            }))) {
            xan_err_cat("Unconstrained trait method call (caller type variable at concrete parameter): ", what)
        } else {
            xan_t9c_check_recv_args(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
        }
    } else if (!(al_truthy(&(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(head(args), tvenv, gt), trlc, cmap))))) {
        xan_err_cat("Unconstrained trait method call: ", what)
    } else if (!(al_truthy(&({
        let aty = xan_t9c_typeof(head(args), env, gt);
        (
            ((!aty.is_none()) && (xan_t9c_ty_key(aty) == xan_t9c_ty_key(rty))) ||
            (head(args).is_none() && (xan_t9c_ty_key(rty) == "bool"))
        )
    })))) {
        xan_err_cat("Inconsistent receiver types in trait method call ", what)
    } else {
        xan_t9c_check_recv_args(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
    }
}

/// Resolve a call to a constrained generic into the monomorphic instance its argument types select,
/// after checking that any caller type variable passed in satisfies the callee's trait bounds.
pub fn xan_t9c_rw_generic_call(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    let g = xan_t9c_gt_gmap(gt).get(xan_t9c_lc(head(e)));
    xan_let_ok(
        (sol(xan_t9c_solve(g, tail(e), env, gt)))(
            _ck(xan_t9c_check_gen_args(al_at(g, 5), tail(e), g, tvenv, cmap, gt, ctx)),
            as_(xan_t9c_rw_items(tail(e), env, tvenv, cmap, gt, ctx, None))
        ),
        cons(true, cons(xan_t9c_inst_name(al_at(g, 1), sol), as_))
    )
}

/// Rewrite one expression, resolving every trait method call and constrained generic call to a monomorphic target.
pub fn xan_t9c_rw(e: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val) -> Val {
    if (!pairp(e)) {
        xan_t9c_rw_atom(e, env, gt, ctx)
    } else if (!al_truthy(&(xan_proper_list_p(e)))) {
        cons(true, e)
    } else if (!symbolp(head(e))) {
        xan_t9c_rw_items(e, env, tvenv, cmap, gt, ctx, None)
    } else if (al_eq(head(e), sym("quote")) ||
        al_eq(head(e), sym("__xa_vec_lit")) ||
        al_eq(head(e), sym("__xan_float"))) {
        cons(true, e)
    } else if ((al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
        (xan_proper_list_len(e) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        xan_t9c_rw_let(e, env, tvenv, cmap, gt, ctx)
    } else if ((al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
        (xan_proper_list_len(e) >= 4) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        xan_t9c_rw_bind(e, env, tvenv, cmap, gt, ctx)
    } else if (al_eq(head(e), sym("lambda")) &&
        (xan_proper_list_len(e) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        xan_t9c_rw_lambda(e, env, tvenv, cmap, gt, ctx)
    } else if ((al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) &&
        (xan_proper_list_len(e) >= 2)) {
        xan_t9c_rw_match(e, env, tvenv, cmap, gt, ctx)
    } else if (al_eq(head(e), sym("case")) && (xan_proper_list_len(e) >= 2)) {
        xan_t9c_rw_case(e, env, tvenv, cmap, gt, ctx)
    } else if xan_t9c_gt_mmap(gt).contains_key(xan_t9c_lc(head(e))) {
        xan_t9c_rw_trait_call(e, env, tvenv, cmap, gt, ctx)
    } else if xan_t9c_gt_gmap(gt).contains_key(xan_t9c_lc(head(e))) {
        xan_t9c_rw_generic_call(e, env, tvenv, cmap, gt, ctx)
    } else {
        xan_t9c_rw_items(e, env, tvenv, cmap, gt, ctx, None)
    }
}

/// Rewrite trait/generic calls inside inline parameter refinement predicates `(name ty pred)`.
pub fn xan_t9c_rw_params(ps: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, reverse(acc))
    } else {
        let p = head(ps);
        if (pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) == 3) &&
            symbolp(head(p))) {
            xan_let_ok(
                (pr(xan_t9c_rw(nth(2, p), env, tvenv, cmap, gt, ctx)))(),
                xan_t9c_rw_params(tail(ps), env, tvenv, cmap, gt, ctx, cons(vec![head(p), nth(1, p), pr], acc))
            )
        } else {
            xan_t9c_rw_params(tail(ps), env, tvenv, cmap, gt, ctx, cons(p, acc))
        }
    }
}

/// Rewrite a def's contract/body forms, binding `result` to the return type only inside `ensures` clauses.
pub fn xan_t9c_rw_def_body(es: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val, ret_ty: Val, ret_tvs: Val, acc: Val) -> Val {
    if es.is_none() {
        cons(true, reverse(acc))
    } else {
        let e = head(es);
        let is_ens = if pairp(e) {
            if al_truthy(&(xan_proper_list_p(e))) {
                (symbolp(head(e)) && (xan_t9c_lc(head(e)) == "ensures"))
            } else {
                None
            }
        } else {
            None
        };
        let e_env = if (al_truthy(&(is_ens)) && al_truthy(&(xan_t9c_env_type_p(ret_ty, xan_t9c_gt_mts(gt))))) {
            map_put(env, "result", ret_ty)
        } else {
            env
        };
        let e_tv = if (al_truthy(&(is_ens)) && (!ret_tvs.is_none())) {
            map_put(tvenv, "result", ret_tvs)
        } else {
            tvenv
        };
        xan_let_ok(
            (r(xan_t9c_rw(e, e_env, e_tv, cmap, gt, ctx)))(),
            xan_t9c_rw_def_body(tail(es), env, tvenv, cmap, gt, ctx, ret_ty, ret_tvs, cons(r, acc))
        )
    }
}

/// Rewrite a def tail starting after params: preserve `-> RetType` (rewriting inline refinement preds with `result`),
/// preserve any capability annotation, and rewrite contracts and body forms.
pub fn xan_t9c_rw_tail(tl: Val, env: Val, tvenv: Val, cmap: Val, gt: Val, ctx: Val, ret_tvs: Val) -> Val {
    let has_ret = if pairp(tl) {
        (if al_truthy(&(xan_arrow_sym_p(head(tl)))) { pairp(tail(tl)) } else { None })
    } else {
        None
    };
    let rt = (if al_truthy(&(has_ret)) { head(tail(tl)) } else { None });
    let mts = xan_t9c_gt_mts(gt);
    let is_ref = (if al_truthy(&(has_ret)) { xan_t9c_ret_ref_p(rt, None, mts) } else { None });
    let rbase = (if al_truthy(&(has_ret)) { xan_t9c_ret_base(rt, None, mts) } else { None });
    let rest1 = (if al_truthy(&(has_ret)) { tail(tail(tl)) } else { tl });
    let r_env = (if al_truthy(&(xan_t9c_env_type_p(rbase, mts))) { map_put(env, "result", rbase) } else { env });
    let r_tv = (if (!ret_tvs.is_none()) { map_put(tvenv, "result", ret_tvs) } else { tvenv });
    xan_let_ok(
        (rt2(
            if al_truthy(&(is_ref)) {
                xan_let_ok(
                    (pr(xan_t9c_rw(head(tail(rt)), r_env, r_tv, cmap, gt, ctx)))(),
                    cons(true, vec![head(rt), pr])
                )
            } else {
                cons(true, rt)
            }
        ))(bd(xan_t9c_rw_def_body(rest1, env, tvenv, cmap, gt, ctx, rbase, ret_tvs, None))),
        cons(true, (if al_truthy(&(has_ret)) { cons(head(tl), cons(rt2, bd)) } else { bd }))
    )
}

/// Emit the lowered functions of one impl block in the order its trait declares them, carrying the trait's
/// contracts ahead of the impl's own so every obligation of the trait is proved at the concrete type.
pub fn xan_t9c_emit_impl(ms: Val, trlc: Val, tylc: Val, implmeth: Val, gt: Val, acc: Val) -> Val {
    if ms.is_none() {
        cons(true, reverse(acc))
    } else {
        let r = implmeth.get(xan_t9c_meth_key(trlc, tylc, xan_t9c_lc(al_at(head(ms), 0))));
        let nm = al_at(r, 5);
        let env = xan_t9c_param_env(al_at(r, 1), HashMap::new(), xan_t9c_gt_mts(gt));
        let ctx = concat("impl method ", nm.to_string());
        xan_let_ok(
            (_s(xan_t9c_check_shadow(xan_t9c_param_names(al_at(r, 1), None), gt, ctx)))(
                cs(xan_t9c_rw_def_body(al_at(r, 3), env, HashMap::new(), HashMap::new(), gt, ctx, al_at(r, 2), None, None)),
                bd(xan_t9c_rw_items(al_at(r, 4), env, HashMap::new(), HashMap::new(), gt, ctx, None))
            ),
            xan_t9c_emit_impl(tail(ms), trlc, tylc, implmeth, gt, cons(
                cons(
                    sym("def"),
                    cons(nm, cons(al_at(r, 1), cons(sym("->"), cons(al_at(r, 2), xan_append_fast(cs, bd)))))
                ),
                acc
            ))
        )
    }
}

/// Emit one monomorphic instance of a constrained generic at a concrete type tuple.
pub fn xan_t9c_emit_inst(g: Val, tys: Val, gt: Val) -> Val {
    let tymap = xan_t9c_bind_tymap(al_at(g, 2), tys, HashMap::new());
    let nm = xan_t9c_inst_name(al_at(g, 1), tys);
    let ps0 = xan_t9c_subst_params(al_at(g, 5), tymap, None, xan_t9c_gt_mts(gt));
    let env = xan_t9c_param_env(ps0, HashMap::new(), xan_t9c_gt_mts(gt));
    let tvenv = xan_t9c_param_tvenv(al_at(g, 5), al_at(g, 2), HashMap::new());
    let cmap = xan_t9c_cmap(al_at(g, 2), al_at(g, 3), HashMap::new());
    let gret = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
    let ret_tvs = xan_t9c_ty_tvs(gret, al_at(g, 2), None);
    let ctx = concat("constrained generic instance ", nm.to_string());
    xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(ps0, None), gt, ctx)))(
            ps(xan_t9c_rw_params(ps0, env, tvenv, cmap, gt, ctx, None)),
            tl(xan_t9c_rw_tail(xan_t9c_subst_tail(al_at(g, 6), tymap, al_at(g, 2), xan_t9c_gt_mts(gt)), env, tvenv, cmap, gt, ctx, ret_tvs))
        ),
        cons(
            true,
            cons(
                al_at(g, 0),
                cons((if (al_at(g, 4)).is_none() { nm } else { cons(nm, al_at(g, 4)) }), cons(ps, tl))
            )
        )
    )
}

/// Emit every instance a constrained generic needs, one per concrete type tuple of its constraints.
pub fn xan_t9c_emit_insts(g: Val, tuples: Val, gt: Val, acc: Val) -> Val {
    if tuples.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (i(xan_t9c_emit_inst(g, head(tuples), gt)))(),
            xan_t9c_emit_insts(g, tail(tuples), gt, cons(i, acc))
        )
    }
}

/// Rewrite an ordinary def in place so its parameter refinements, contracts, and body call lowered targets.
pub fn xan_t9c_emit_def(f: Val, gt0: Val) -> Val {
    let gt = xan_t9c_mask_gt(gt0, head(tail(f)));
    let ctx = concat("function ", xan_t9c_hdr_name(head(tail(f))).to_string());
    let env = xan_t9c_param_env(nth(2, f), HashMap::new(), xan_t9c_gt_mts(gt));
    xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(nth(2, f), None), gt, ctx)))(
            ps(xan_t9c_rw_params(nth(2, f), env, HashMap::new(), HashMap::new(), gt, ctx, None)),
            tl(xan_t9c_rw_tail(tail(tail(tail(f))), env, HashMap::new(), HashMap::new(), gt, ctx, None))
        ),
        cons(true, cons(head(f), cons(head(tail(f)), cons(ps, tl))))
    )
}

/// Remove one definition's own type parameter names from the modelled-type set.
pub fn xan_t9c_mask_mts(names: Val, mts: Val) -> Val {
    if (!pairp(names)) {
        mts
    } else if al_truthy(&(xan_name_sym_p(head(names)))) {
        xan_t9c_mask_mts(tail(names), map_del(mts, xan_t9c_lc(head(names))))
    } else if (pairp(head(names)) && symbolp(head(head(names))) && (!head(head(names)).is_none())) {
        xan_t9c_mask_mts(tail(names), map_del(mts, xan_t9c_lc(head(head(names)))))
    } else {
        xan_t9c_mask_mts(tail(names), mts)
    }
}

/// Table of one definition: inside a parameterized def its own type variables shadow any declared type of
/// the same name, so `(def (id a) ((x a)) -> a x)` never reads `a` as a declared struct and selects its impl.
pub fn xan_t9c_mask_gt(gt: Val, hdr: Val) -> Val {
    if (!(pairp(hdr) && al_truthy(&(xan_proper_list_p(hdr))) && pairp(tail(hdr)))) {
        gt
    } else {
        vec![
            al_at(gt, 0),
            al_at(gt, 1),
            al_at(gt, 2),
            al_at(gt, 3),
            al_at(gt, 4),
            al_at(gt, 5),
            al_at(gt, 6),
            al_at(gt, 7),
            xan_t9c_mask_mts(tail(hdr), xan_t9c_gt_mts(gt)),
            al_at(gt, 9),
            al_at(gt, 10),
            al_at(gt, 11)
        ]
    }
}

/// Rewrite one top-level form at a time, replacing trait and impl blocks and constrained generics with lowerings.
pub fn xan_t9c_emit_loop(forms: Val, gt: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(forms);
        if (!(pairp(f) && al_truthy(&(xan_proper_list_p(f))) && symbolp(head(f)))) {
            xan_t9c_emit_loop(tail(forms), gt, cons(f, acc))
        } else if al_eq(head(f), sym("trait")) {
            xan_t9c_emit_loop(tail(forms), gt, acc)
        } else if (al_eq(head(f), sym("impl")) && al_truthy(&(xan_t9c_pimpl_form_p(f)))) {
            xan_t9c_emit_loop(tail(forms), gt, acc)
        } else if al_eq(head(f), sym("impl")) {
            let trlc = xan_t9c_lc(head(head(tail(f))));
            let tylc = xan_t9c_ty_key(nth(1, head(tail(f))));
            let trec = xan_t9c_gt_traits(gt).get(trlc);
            xan_let_ok(
                (ds(xan_t9c_emit_impl(al_at(trec, 2), trlc, tylc, xan_t9c_gt_implmeth(gt), gt, None)))(),
                xan_t9c_emit_loop(tail(forms), gt, xan_rev_append(ds, acc))
            )
        } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
            (xan_proper_list_len(f) >= 4) &&
            al_truthy(&(xan_t9c_constrained_hdr_p(head(tail(f)))))) {
            let g = xan_t9c_gt_gmap(gt).get(xan_t9c_lc(xan_t9c_hdr_name(head(tail(f)))));
            xan_let_ok(
                (_raw(xan_t9c_check_generic_raw(g, gt)))(is(xan_t9c_emit_insts(g, xan_t9c_gt_imap(gt).get(xan_t9c_lc(al_at(g, 1))), gt, None))),
                xan_t9c_emit_loop(tail(forms), gt, xan_rev_append(is, acc))
            )
        } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
            (xan_proper_list_len(f) >= 4) &&
            al_truthy(&(xan_proper_list_p(nth(2, f))))) {
            xan_let_ok((nf(xan_t9c_emit_def(f, gt)))(), xan_t9c_emit_loop(tail(forms), gt, cons(nf, acc)))
        } else {
            xan_t9c_emit_loop(tail(forms), gt, cons(f, acc))
        }
    }
}

/// Seed the return-type table from the program's plain defs, keeping every readable declared return type.
pub fn xan_t9c_rmap_defs(keys: Val, defret: Val, rmap: Val) -> Val {
    if keys.is_none() {
        rmap
    } else {
        let v = defret.get(head(keys));
        xan_t9c_rmap_defs(tail(keys), defret, map_put(rmap, head(keys), (if al_truthy(&(xan_t9c_type_expr_p(v))) { v } else { None })))
    }
}

/// Index the lowered impl functions with their concrete return types, so callers infer through a trait call.
pub fn xan_t9c_rmap_impls(keys: Val, implmeth: Val, rmap: Val) -> Val {
    if keys.is_none() {
        rmap
    } else {
        let r = implmeth.get(head(keys));
        xan_t9c_rmap_impls(tail(keys), implmeth, map_put(rmap, xan_t9c_lc(al_at(r, 5)), (if al_truthy(&(xan_t9c_type_expr_p(al_at(r, 2)))) { al_at(r, 2) } else { None })))
    }
}

/// Index every monomorphic instance with its substituted return type.
pub fn xan_t9c_rmap_insts(g: Val, tuples: Val, rmap: Val, mts: Val) -> Val {
    if tuples.is_none() {
        rmap
    } else {
        let rt = xan_t9c_subst_ty(xan_t9c_gret(g, mts), xan_t9c_bind_tymap(al_at(g, 2), head(tuples), HashMap::new()));
        xan_t9c_rmap_insts(g, tail(tuples), map_put(rmap, xan_t9c_lc(xan_t9c_inst_name(al_at(g, 1), head(tuples))), (if al_truthy(&(xan_t9c_type_expr_p(rt))) { rt } else { None })), mts)
    }
}

/// Build the instance table of every constrained generic, bounding how many instances one program may demand.
pub fn xan_t9c_build_imap(gkeys: Val, gmap: Val, impltypes: Val, imap: Val, rmap: Val, total: Val, mts: Val) -> Val {
    if gkeys.is_none() {
        cons(true, cons(imap, rmap))
    } else {
        let g = gmap.get(head(gkeys));
        xan_let_ok(
            (_c(xan_t9c_check_constraints(al_at(g, 3), impltypes, al_at(g, 1))))(),
            if (xan_t9c_tuple_count(al_at(g, 3), impltypes, 1, 64) > 64) {
                cons(None, "Too many monomorphic instances of constrained generics (limit 64)")
            } else {
                {
                    let tuples = xan_t9c_tuples(al_at(g, 3), impltypes);
                    let n = al_wrap((total + xan_proper_list_len(tuples)));
                    if (n > 64) {
                        cons(None, "Too many monomorphic instances of constrained generics (limit 64)")
                    } else {
                        xan_t9c_build_imap(tail(gkeys), gmap, impltypes, map_put(imap, head(gkeys), tuples), xan_t9c_rmap_insts(g, tuples, rmap, mts), n, mts)
                    }
                }
            }
        )
    }
}

/// Size of one generic's instance product, saturating at `cap` so a huge count is reported, never built.
pub fn xan_t9c_tuple_count(trs: Val, impltypes: Val, acc: Val, cap: Val) -> Val {
    if trs.is_none() {
        acc
    } else if (acc > cap) {
        acc
    } else {
        xan_t9c_tuple_count(tail(trs), impltypes, al_wrap((acc * xan_proper_list_len(xan_t9c_intersect_types(head(trs), impltypes)))), cap)
    }
}

/// Stable partition putting every trait declaration ahead of the rest of the program. Module flattening
/// hoists whole modules above the top level, so without this a module's impl or constrained generic could be
/// collected before the top-level trait it names. Traits keep their order among themselves, so a `:super`
/// still has to name a trait declared before it.
pub fn xan_t9c_traits_first(forms: Val) -> Val {
    xan_append_fast(xan_t9c_pick_traits(forms, true, None), xan_t9c_pick_traits(forms, None, None))
}

/// One side of the trait partition: `want` selects the trait declarations, its negation everything else.
pub fn xan_t9c_pick_traits(forms: Val, want: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let is_tr = if pairp(head(forms)) {
            if al_truthy(&(xan_proper_list_p(head(forms)))) {
                (symbolp(head(head(forms))) && al_eq(head(head(forms)), sym("trait")))
            } else {
                None
            }
        } else {
            None
        };
        xan_t9c_pick_traits(tail(forms), want, if ((al_truthy(&(want)) && al_truthy(&(is_tr))) || (want.is_none() && (!al_truthy(&(is_tr))))) {
            cons(head(forms), acc)
        } else {
            acc
        })
    }
}

/// Desugar Wave-T9C traits, impls, and constrained generics into ordinary verifiable functions, or fail closed.
/// It runs after module flattening and thread expansion, so every trait, impl, method and constrained generic
/// it sees already carries its module-qualified name and every threaded receiver is explicit. `nts` holds the newtypes
/// over a modelled scalar, which carry impls on their own nominal key.
pub fn xan_t9c_desugar(forms0: Val, nts: Val) -> Val {
    if (!al_truthy(&(xan_t9c_present_p(forms0)))) {
        cons(true, forms0)
    } else {
        xan_let_ok(
            (forms1(cons(true, forms0)))(),
            {
                let forms = xan_t9c_traits_first(xan_norm_struct_forms(forms1, None));
                let bad = xan_t9c_scan_reserved(vec![forms]);
                if (!bad.is_none()) {
                    xan_err_cat("Reserved Wave-T9C name is not allowed in source: ", bad)
                } else {
                    let mts = xan_t9c_mts(forms, nts);
                    let sops = xan_t9c_sops(forms, HashMap::new());
                    xan_let_ok(
                        (c(xan_t9c_collect_loop(forms, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), mts)))(),
                        {
                            let traits = al_at(c, 0);
                            let mmap = al_at(c, 1);
                            let gmap = al_at(c, 5);
                            let defret = al_at(c, 6);
                            let smap = al_at(c, 7);
                            xan_let_ok(
                                (pis(xan_t9c_collect_pimpls(forms, traits, None)))(
                                    _po(xan_t9c_check_pimpl_overlap(pis, HashMap::new())),
                                    pst(xan_t9c_pimpl_fix(pis, xan_t9c_collect_demand(vec![forms], None), traits, vec![al_at(c, 2), al_at(c, 3), al_at(c, 4), 0, None, None, HashMap::new()], mts, xan_t9c_pimpl_depth_cap()))
                                ),
                                {
                                    let implset = al_at(pst, 0);
                                    let implmeth = al_at(pst, 1);
                                    let impltypes = al_at(pst, 2);
                                    let geninsts = reverse(al_at(pst, 5));
                                    xan_let_ok(
                                        (_c1(xan_t9c_check_name_clashes(map_keys(mmap), defret, "Trait method")))(
                                            _c2(xan_t9c_check_name_clashes(map_keys(gmap), defret, "Constrained generic")),
                                            _c3(xan_t9c_check_name_clashes(map_keys(mmap), gmap, "Trait method")),
                                            _c4(xan_t9c_check_super_impls(map_keys(traits), traits, impltypes, implset)),
                                            im(xan_t9c_build_imap(map_keys(gmap), gmap, impltypes, HashMap::new(), xan_t9c_rmap_sops(map_keys(sops), sops, xan_t9c_rmap_impls(map_keys(implmeth), implmeth, xan_t9c_rmap_defs(map_keys(defret), defret, HashMap::new()))), 0, mts))
                                        ),
                                        {
                                            let tsigs = xat9_signatures(forms, HashMap::new());
                                            let aerr = xat9_alias_error(tsigs);
                                            if al_truthy(&(aerr)) {
                                                cons(None, aerr)
                                            } else {
                                                let gt = vec![
                                                    traits,
                                                    mmap,
                                                    implset,
                                                    implmeth,
                                                    impltypes,
                                                    gmap,
                                                    tail(im),
                                                    head(im),
                                                    mts,
                                                    smap,
                                                    xan_t9c_pmap(forms, HashMap::new()),
                                                    tsigs
                                                ];
                                                xan_let_ok(
                                                    (main(xan_t9c_emit_loop(forms, gt, None)))(gen(xan_t9c_emit_geninsts(geninsts, gt, None))),
                                                    cons(true, xan_append_fast(gen, main))
                                                )
                                            }
                                        }
                                    )
                                }
                            )
                        }
                    )
                }
            }
        )
    }
}

/// Carry the result types of the operations a struct or data declaration generates into the return-type
/// table, never over a type a definition of the same name already supplied.
pub fn xan_t9c_rmap_sops(keys: Val, sops: Val, rmap: Val) -> Val {
    if keys.is_none() {
        rmap
    } else {
        xan_t9c_rmap_sops(tail(keys), sops, if (al_map_get_or(rmap, head(keys), None)).is_none() {
            map_put(rmap, head(keys), sops.get(head(keys)))
        } else {
            rmap
        })
    }
}

/// Prepare & audit parsed AST forms -> (cons t (vec smap dmap vmap defuns fnmap laws tsigs cg sopmap recursion tmap norm-amap allowed effects)) | (cons nil err)
pub fn xan_prepare_forms(raw_forms0: Val) -> Val {
    xan_let_ok(rf(xan_t21_refine_desugar(raw_forms0))(), xan_prepare_forms_1(rf))
}

/// Prepare & audit forms after the Wave-T21 refinement front end (see `xan-prepare-forms`).
pub fn xan_prepare_forms_1(raw_forms0: Val) -> Val {
    let struct_forms = xan_norm_struct_forms(raw_forms0, None);
    let nts = xan_t21a_nominal_scalars(struct_forms);
    xan_let_ok(
        t21af(xan_t21a_desugar(struct_forms))(
            t18f(xan_t18a_desugar(t21af)),
            nforms(
                if al_truthy(&(xan_mnorm_needed_p(t18f, None))) {
                    xan_mnorm_eval(t18f, None)
                } else {
                    cons(true, t18f)
                }
            ),
            flat(xan_flatten_modules(nforms)),
            threaded(xan_expand_thread_forms(flat)),
            t21f(
                if al_truthy(&(xat21_has_dyn_p(vec![threaded]))) {
                    xan_t21_dyn_desugar(threaded, nforms, xan_t18b_compute_reach(threaded), nts)
                } else {
                    cons(true, threaded)
                }
            ),
            t18bf(xan_t18b_desugar(t21f)),
            t15f(xan_t15_desugar(t18bf)),
            forms(xan_t9c_desugar(t15f, nts)),
            tav(xan_collect_type_arities(forms, HashMap::new(), HashMap::new(), None, HashMap::new())),
            rr(xan_t12_collect_refines(al_at(tav, 2), al_at(tav, 0), al_at(tav, 1), HashMap::new())),
            rawmap(xan_t12_inherit_refines(al_at(tav, 2), xan_t12_max_ref_depth(), tail(rr), head(rr))),
            _ar(xan_t12_check_alias_refines(al_at(tav, 2), tail(rr), rawmap)),
            namap0(xan_validate_and_norm_aliases(al_at(tav, 2), al_at(tav, 0), tail(rr))),
            norm_amap(xan_t12_attach_refines(al_at(tav, 2), rawmap, namap0, HashMap::new())),
            dv(
                xan_collect_decls(
                    forms,
                    al_at(tav, 0),
                    norm_amap,
                    HashMap::new(),
                    None,
                    HashMap::new(),
                    HashMap::new(),
                    None,
                    HashMap::new(),
                    None,
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new()
                )
            )
        ),
        {
            let tmap = al_at(tav, 0);
            let smap = al_at(dv, 0);
            let snames = al_at(dv, 1);
            let dmap = al_at(dv, 2);
            let vmap = al_at(dv, 3);
            let defuns = al_at(dv, 4);
            let fnmap = al_at(dv, 5);
            let laws = al_at(dv, 6);
            let effects = al_at(dv, 7);
            let allowed = al_at(dv, 8);
            xan_let_ok(
                (_a1(xan_audit_all_defuns(defuns, allowed, effects, dmap, smap, vmap, tmap, norm_amap)))(_a2(xan_audit_all_laws(laws, allowed, effects, dmap, smap, vmap, HashMap::new(), tmap, norm_amap))),
                {
                    let cg = xan_build_cg(defuns, fnmap, HashMap::new());
                    let recursion = xan_cg_scan_typed(defuns, cg, HashMap::new());
                    xan_let_ok(
                        (tsigs(xan_build_tsigs(defuns, smap, dmap, recursion, HashMap::new())))(),
                        cons(
                            true,
                            vec![
                                smap,
                                dmap,
                                vmap,
                                defuns,
                                fnmap,
                                laws,
                                tsigs,
                                cg,
                                xan_build_sopmap(snames, smap, HashMap::new()),
                                recursion,
                                tmap,
                                norm_amap,
                                allowed,
                                effects
                            ]
                        )
                    )
                }
            )
        }
    )
}

/// Master Verification Entrypoint for parsed AST forms
/// Returns (cons t (vec defun-cnt spec-cnt law-cnt vc-cnt cert-cnt)) | (cons nil err-msg)
pub fn xan_verify_forms(raw_forms: Val) -> Val {
    xan_let_ok(
        p(xan_prepare_forms(raw_forms))(),
        {
            let smap = al_at(p, 0);
            let dmap = al_at(p, 1);
            let vmap = al_at(p, 2);
            let defuns = al_at(p, 3);
            let fnmap = al_at(p, 4);
            let laws = al_at(p, 5);
            let tsigs = al_at(p, 6);
            let cg = al_at(p, 7);
            let sopmap = al_at(p, 8);
            let tmap = al_at(p, 10);
            let norm_amap = al_at(p, 11);
            xan_let_ok(
                (_cv(xan_t12_check_call_vlens(defuns, fnmap)))(
                    _ec(xan_t12_check_eff_ctors_in(defuns, sopmap, vmap, smap, dmap, tsigs)),
                    vd(
                        xan_verify_all_defuns(
                            defuns,
                            smap,
                            dmap,
                            vmap,
                            fnmap,
                            tsigs,
                            cg,
                            sopmap,
                            al_at(p, 9),
                            tmap,
                            norm_amap,
                            0,
                            0,
                            0
                        )
                    ),
                    vl(xan_verify_all_laws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap, 0, 0, 0))
                ),
                cons(
                    true,
                    vec![
                        xan_proper_list_len(defuns),
                        al_at(vd, 0),
                        al_at(vl, 0),
                        al_wrap((al_at(vd, 1) + al_at(vl, 1))),
                        al_wrap((al_at(vd, 2) + al_at(vl, 2)))
                    ]
                )
            )
        }
    )
}

/// Parse an Alien source string with pure try-parse-lisp (failing closed on floats) and run full verification.
pub fn xan_verify_source(src: String) -> XanRespair {
    xan_let_ok(forms(xan_parse_lisp(src))(), xan_verify_forms(xan_t18c_erase_forms(forms, None)))
}

