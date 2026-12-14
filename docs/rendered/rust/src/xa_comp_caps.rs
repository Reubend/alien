// [Alien pure view (rust) | 176 fns, 0 structs | 0 effectful]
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

/// Maps one capability name to its bitmask (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16,
/// `actors`=32, `jit`=64, `try`=128, `dyn`=256, `ffi`=512; composites `io+ffi`, `io+fs-ro`, `io+fs-rw` OR theirs).
pub fn xa_cap_one_mask(c: Val) -> Val {
    xa_str_case(
        c,
        "io"(1),
        "fs-ro"(2),
        "fs-rw"(4),
        "fs"(6),
        "net"(8),
        "exec"(16),
        "actors"(32),
        "jit"(64),
        "try"(128),
        "dyn"(256),
        "ffi"(512),
        "io+ffi"(513),
        "io+fs-ro"(3),
        "io+fs-rw"(5),
        t(0)
    )
}

/// Folds a list of capability names into a combined capability bitmask.
pub fn xa_caps_to_mask_loop(caps: Val, acc: Val) -> Val {
    if caps.is_none() {
        acc
    } else {
        xa_caps_to_mask_loop(tail(caps), (acc | xa_cap_one_mask(head(caps))))
    }
}

/// Converts a list of capability name strings into a single integer bitmask.
pub fn xa_caps_to_mask(caps: Val) -> Val {
    xa_caps_to_mask_loop(caps, 0)
}

/// Decodes a capability bitmask back into its ordered list of capability name strings.
pub fn xa_mask_to_caps(mask: Val) -> Val {
    let c9 = (if (!((mask & 512) == 0)) { vec!["ffi"] } else { None });
    let c8 = (if (!((mask & 256) == 0)) { cons("dyn", c9) } else { c9 });
    let c7 = (if (!((mask & 128) == 0)) { cons("try", c8) } else { c8 });
    let c6 = (if (!((mask & 64) == 0)) { cons("jit", c7) } else { c7 });
    let c5 = (if (!((mask & 32) == 0)) { cons("actors", c6) } else { c6 });
    let c4 = (if (!((mask & 16) == 0)) { cons("exec", c5) } else { c5 });
    let c3 = (if (!((mask & 8) == 0)) { cons("net", c4) } else { c4 });
    let c2 = (if (!((mask & 4) == 0)) { cons("fs-rw", c3) } else { c3 });
    let c1 = (if (!((mask & 2) == 0)) { cons("fs-ro", c2) } else { c2 });
    if (!((mask & 1) == 0)) {
        cons("io", c1)
    } else {
        c1
    }
}

/// Inserts a non-nil string into a small deduplicated capability/callee list.
pub fn xa_fncap_add_cap(c: Val, acc: Val) -> Val {
    if c.is_none() {
        acc
    } else if stringp(c) {
        if al_truthy(&(xa_str_in_list_p(c, acc))) {
            acc
        } else {
            cons(c, acc)
        }
    } else if al_truthy(&(xa_fncap_cap_member_p(c, acc))) {
        acc
    } else {
        cons(c, acc)
    }
}

/// Structural membership test for a non-string capability item, so an instantiated call-site effect
/// variable `("euv" e)` merges into an effect union without tripping the string-only fast path.
pub fn xa_fncap_cap_member_p(c: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == c) {
        true
    } else {
        xa_fncap_cap_member_p(c, tail(xs))
    }
}

/// Unions two deduplicated string lists used during per-function capability and escape scanning.
pub fn xa_fncap_union_caps(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xa_fncap_union_caps(tail(cs), xa_fncap_add_cap(head(cs), acc))
    }
}

/// Separates `"dyn"` from concrete capability names in a function's declared capability list.
pub fn xa_fncap_split_dyn(cs: Val, hasdyn: Val, acc: Val) -> Val {
    if cs.is_none() {
        cons(hasdyn, reverse(acc))
    } else if (head(cs) == "dyn") {
        xa_fncap_split_dyn(tail(cs), true, acc)
    } else {
        xa_fncap_split_dyn(tail(cs), hasdyn, cons(head(cs), acc))
    }
}

/// Looks up an external `.xao2` function's recorded capability bitmask under `" ?xc <name>"` in `globs`.
pub fn xa_fncap_ext_lookup(nm: Val, globs: Val) -> Val {
    if globs.is_none() {
        None
    } else {
        let h1 = xa_sb_get(concat(" ?xc ", string_downcase(nm)), globs);
        if h1.is_none().is_none() {
            h1
        } else {
            xa_sb_get(concat(" ?xc ", nm), globs)
        }
    }
}

/// Pushes all test and body expressions of `cond` clauses onto the per-function capability scan stack.
pub fn xa_fncap_push_cond(cls: Val, bnd: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let s1 = (if pairp(cl) { xa_push_exprs_with(bnd, stk, cl) } else { stk });
        xa_fncap_push_cond(tail(cls), bnd, s1)
    }
}

/// Pushes all `case` clause bodies onto the per-function capability scan stack.
pub fn xa_fncap_push_case(cls: Val, bnd: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let s1 = (if pairp(cl) { xa_push_exprs_with(bnd, stk, tail(cl)) } else { stk });
        xa_fncap_push_case(tail(cls), bnd, s1)
    }
}

/// Pushes `let` initializer RHS expressions onto the per-function capability scan stack.
pub fn xa_fncap_push_let_rhss(bnds: Val, bnd: Val, stk: Val) -> Val {
    if bnds.is_none() {
        stk
    } else {
        let b = head(bnds);
        let s1 = (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), bnd), stk) } else { stk });
        xa_fncap_push_let_rhss(tail(bnds), bnd, s1)
    }
}

/// Sequentially pushes `let*` initializer RHSs while extending lexical shadowing `bnd` for capability scanning.
pub fn xa_fncap_push_letstar(bnds: Val, bnd: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(bnd, stk)
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() || pairp(tail(b)).is_none()) {
            xa_fncap_push_letstar(tail(bnds), bnd, stk)
        } else {
            let s1 = cons(cons(nth(1, b), bnd), stk);
            let nm = xa_mac_bnd_var(b).to_string();
            xa_fncap_push_letstar(tail(bnds), xa_avl_put(nm, true, bnd), s1)
        }
    }
}

/// Scan state: (caps_mask calset callist ind effesc escfns esclams pmapfns pmaplams escbis hasu targs evars)
/// Allocates an empty 13-slot capability scan state seeded with initial capability mask `caps0`.
pub fn xa_fncap_st_new(caps0: Val) -> Val {
    vec![caps0, None, None, None, None, None, None, None, None, None, 0, None, None]
}

/// Sets a required capability's bit in slot 0 of the capability scan state.
pub fn xa_fncap_st_cap(st: Val, rc: Val) -> Val {
    if rc.is_none() {
        st
    } else {
        let cm = xa_cap_one_mask(rc);
        let oldm = nth(0, st);
        if ((oldm & cm) == cm) {
            st
        } else {
            vec![
                (oldm | cm),
                nth(1, st),
                nth(2, st),
                nth(3, st),
                nth(4, st),
                nth(5, st),
                nth(6, st),
                nth(7, st),
                nth(8, st),
                nth(9, st),
                nth(10, st),
                nth(11, st),
                nth(12, st)
            ]
        }
    }
}

/// Bitwise-ORs a capability bitmask directly into slot 0 of the capability scan state.
pub fn xa_fncap_st_mask(st: Val, mask: Val) -> Val {
    let oldm = nth(0, st);
    if ((oldm & mask) == mask) {
        st
    } else {
        vec![
            (oldm | mask),
            nth(1, st),
            nth(2, st),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]
    }
}

/// Unions invoked polymorphic effect variable names `evs` into slot 12 (`evars`) of the capability scan state.
pub fn xa_fncap_st_evars(st: Val, evs: Val) -> Val {
    if evs.is_none() {
        st
    } else {
        vec![
            nth(0, st),
            nth(1, st),
            nth(2, st),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            xa_fncap_union_caps(evs, nth(12, st))
        ]
    }
}

/// Records a typed-effect call-site argument entry in slot 11 (`targs`) of the capability scan state.
pub fn xa_fncap_st_targ(st: Val, item: Val) -> Val {
    vec![
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        nth(7, st),
        nth(8, st),
        nth(9, st),
        nth(10, st),
        cons(item, nth(11, st)),
        nth(12, st)
    ]
}

/// Records a direct user-function call dependency in slots 1–2 of the capability scan state.
pub fn xa_fncap_st_callee(st: Val, hn: Val) -> Val {
    if (!((xa_sb_has_p(hn, nth(1, st))).is_none())) {
        st
    } else {
        vec![
            nth(0, st),
            xa_avl_put(hn, true, nth(1, st)),
            cons(hn, nth(2, st)),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]
    }
}

/// Marks slot 3 (`ind`) when a function performs an indirect/dynamic closure call whose target carries no
/// tracked effect; `t` always wins over an earlier effect-tracked `'tracked` marker.
pub fn xa_fncap_st_ind(st: Val) -> Val {
    if al_eq(nth(3, st), true) {
        st
    } else {
        vec![
            nth(0, st),
            nth(1, st),
            nth(2, st),
            true,
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]
    }
}

/// Marks slot 3 (`ind`) as an EFFECT-TRACKED dynamic closure call: the target's effect is published by a
/// type the effect checker already charges the caller for (a callback read out of an `(Router !e)` field,
/// say), so `!dyn` isolation does not have to cover it even when the module has escaping effectful closures.
pub fn xa_fncap_st_ind_tracked(st: Val) -> Val {
    if (nth(3, st)).is_none() {
        vec![
            nth(0, st),
            nth(1, st),
            nth(2, st),
            sym("tracked"),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            nth(10, st),
            nth(11, st),
            nth(12, st)
        ]
    } else {
        st
    }
}

/// Joins two indirection markers: an untracked call (`t`) wins over an effect-tracked one (`'tracked`),
/// which wins over no indirection at all.
pub fn xa_fncap_ind_join(a: Val, b: Val) -> Val {
    if (al_eq(a, true) || al_eq(b, true)) {
        true
    } else if (a.is_none() && b.is_none()) {
        None
    } else if ((a.is_none() || al_eq(a, sym("tracked"))) && (b.is_none() || al_eq(b, sym("tracked")))) {
        sym("tracked")
    } else {
        true
    }
}

/// Records an effectful builtin escaping as a first-class value (setting `effesc`, `caps_mask`, and `escbis`).
pub fn xa_fncap_st_escbi(st: Val, nm: Val, rc: Val) -> Val {
    let nc = (nth(0, st) | xa_cap_one_mask(rc));
    let nb = xa_fncap_add_cap(nm, nth(9, st));
    vec![
        nc,
        nth(1, st),
        nth(2, st),
        nth(3, st),
        true,
        nth(5, st),
        nth(6, st),
        nth(7, st),
        nth(8, st),
        nb,
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]
}

/// Records an effect-carrying parameter or binding escaping as a first-class value: same bookkeeping as
/// `xa-fncap-st-escbi`, but tagged so the `!dyn` diagnostic does not call it an effectful builtin.
pub fn xa_fncap_st_escpv(st: Val, nm: Val, rc: Val) -> Val {
    xa_fncap_st_escbi(st, concat(" ?pv ", nm), rc)
}

/// Records a user function escaping as a first-class value in `escfns` (slot 5) for post-fixpoint effect checks.
pub fn xa_fncap_st_escfn(st: Val, nm: Val) -> Val {
    let nf = xa_fncap_add_cap(nm, nth(5, st));
    vec![
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nf,
        nth(6, st),
        nth(7, st),
        nth(8, st),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]
}

/// Records an escaping `lambda` `(bnd body)` in `esclams` (slot 6) for deferred nested effect analysis.
pub fn xa_fncap_st_esclam(st: Val, nbnd: Val, lbody: Val) -> Val {
    vec![
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        cons(vec![nbnd, lbody], nth(6, st)),
        nth(7, st),
        nth(8, st),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]
}

/// Records a user function passed as a parallel worker (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) for
/// purity verification.
pub fn xa_fncap_st_pmapfn(st: Val, nm: Val) -> Val {
    let np = xa_fncap_add_cap(nm, nth(7, st));
    vec![
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        np,
        nth(8, st),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]
}

/// Records an inline lambda passed as a parallel worker in `pmaplams` (slot 8) for worker-purity verification.
pub fn xa_fncap_st_pmaplam(st: Val, nbnd: Val, lbody: Val) -> Val {
    vec![
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        nth(7, st),
        cons(vec![nbnd, lbody], nth(8, st)),
        nth(9, st),
        nth(10, st),
        nth(11, st),
        nth(12, st)
    ]
}

/// Sets bitmask flags in `hasu` (slot 10): bit 1 marks real uniqueness/arena use, bit 2 marks a typed
/// `let`/`let*`/`lambda`/`bind` annotation wrapper requiring `xa-gtyp-check-mod-lim` and post-typecheck stripping.
pub fn xa_fncap_st_uniq_bit(st: Val, bit: Val) -> Val {
    let old = nth(10, st);
    if ((old & bit) == bit) {
        st
    } else {
        vec![
            nth(0, st),
            nth(1, st),
            nth(2, st),
            nth(3, st),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st),
            nth(8, st),
            nth(9, st),
            (old | bit),
            nth(11, st),
            nth(12, st)
        ]
    }
}

/// Sets bit 1 of `hasu` (slot 10) when `__xa_uniq`, `with-arena`, or a `!T` lambda param is encountered to
/// trigger uniqueness checking.
pub fn xa_fncap_st_uniq(st: Val) -> Val {
    xa_fncap_st_uniq_bit(st, 1)
}

/// Parses a raw parameter type as an explicit effect-annotated `(fn (A ...) R eff)` (unwrapping `(? ...)`), returning `("eff" mask evars)` or `nil`.
pub fn xa_fncap_rawt_fn_eff(rawt: Val) -> Val {
    if (pairp(rawt) &&
        al_truthy(&(xa_proper_list_p(rawt))) &&
        symbolp(head(rawt)) &&
        (string_downcase(head(rawt).to_string()) == "?") &&
        (xa_list_len(tail(rawt)) == 1)) {
        xa_fncap_rawt_fn_eff(nth(1, rawt))
    } else if (pairp(rawt) &&
        al_truthy(&(xa_proper_list_p(rawt))) &&
        symbolp(head(rawt)) &&
        (string_downcase(head(rawt).to_string()) == "or")) {
        xa_fncap_rawt_or_fn_eff(tail(rawt))
    } else if (pairp(rawt) &&
        al_truthy(&(xa_proper_list_p(rawt))) &&
        symbolp(head(rawt)) &&
        (string_downcase(head(rawt).to_string()) == "fn") &&
        (xa_list_len(tail(rawt)) == 3)) {
        xa_parse_fn_type_eff(nth(3, rawt), None, None)
    } else {
        None
    }
}

/// True when a raw union member without an explicit `(fn ... eff)` annotation may still hold an unannotated callable
/// (`any`, bare `fn`/`function`, effect-less `(fn ...)`/`(function ...)`, or a nullable wrapper around one).
pub fn xa_fncap_rawt_may_be_fn_p(rawt: Val) -> Val {
    if rawt.is_none() {
        None
    } else if symbolp(rawt) {
        xa_str_in(string_downcase(rawt.to_string()), "any", "fn", "function")
    } else if (pairp(rawt) && al_truthy(&(xa_proper_list_p(rawt))) && symbolp(head(rawt))) {
        let hs = string_downcase(head(rawt).to_string());
        if al_truthy(&(xa_str_in(hs, "fn", "function"))) {
            true
        } else if ((hs == "?") && (xa_list_len(tail(rawt)) == 1)) {
            xa_fncap_rawt_may_be_fn_p(nth(1, rawt))
        } else {
            None
        }
    } else {
        None
    }
}

/// Worker of `xa-fncap-rawt-or-fn-eff` joining the effects of every effect-annotated callable member in a union,
/// returning `nil` (opaque callable) if any member may hold an unannotated callable or if no member carries an effect.
pub fn xa_fncap_rawt_or_fn_eff_loop(ms: Val, found: Val, mask: Val, evs: Val) -> Val {
    if pairp(ms).is_none() {
        if al_truthy(&(found)) {
            vec!["eff", mask, evs]
        } else {
            None
        }
    } else {
        let m = head(ms);
        let pe = xa_fncap_rawt_fn_eff(m);
        if (!pe.is_none()) {
            xa_fncap_rawt_or_fn_eff_loop(tail(ms), true, (mask | nth(1, pe)), xa_fncap_union_caps(nth(2, pe), evs))
        } else if al_truthy(&(xa_fncap_rawt_may_be_fn_p(m))) {
            None
        } else {
            xa_fncap_rawt_or_fn_eff_loop(tail(ms), found, mask, evs)
        }
    }
}

/// Returns the joined effect spec of all effect-annotated `(fn ...)` members of a union annotation, or `nil` when any
/// member is an unannotated callable (`any`/`fn`/effect-less `(fn ...)`) so impure union arms cannot masquerade as pure.
pub fn xa_fncap_rawt_or_fn_eff(ms: Val) -> Val {
    xa_fncap_rawt_or_fn_eff_loop(ms, None, 0, None)
}

/// Builds initial lexical binding map `bnd0` mapping each parameter to `("eff" mask evars)` if effect-annotated,
/// to `("eff" mask evars "cont")` if it is a CONTAINER of effect-polymorphic callbacks, else `t`. A `"cont"`
/// entry is read only by the effect-tracking test (`xa-fncap-eff-tracked-p`): every escape rule keeps
/// ignoring it, because merely projecting a callback out of such a parameter is not an escape.
/// Binds `nm` to `val` in `bnd`, recording `" ?has_eff_bnd"` whenever `val` carries an effect or tracked status.
pub fn xa_fncap_put_bnd(nm: Val, val: Val, bnd: Val) -> Val {
    if al_eq(val, true) {
        xa_avl_put(nm, true, bnd)
    } else {
        xa_avl_put(" ?has_eff_bnd", true, xa_avl_put(nm, val, bnd))
    }
}

/// Seeds the capability scanner's lexical binding map `bnd` from function parameters with effect-annotated entries marked.
pub fn xa_fncap_init_bnd(params: Val, rawps: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let nm = head(params).to_string();
        let rt = (if pairp(rawps) { head(rawps) } else { None });
        let pe = xa_fncap_rawt_fn_eff(rt);
        let ce = (if pe.is_none() { xa_fncap_rawt_cont_eff(rt) } else { None });
        let rnext = (if pairp(rawps) { tail(rawps) } else { None });
        xa_fncap_init_bnd(tail(params), rnext, xa_fncap_put_bnd(nm, (if (!pe.is_none()) { pe } else { (if (!ce.is_none()) { ce } else { true }) }), acc))
    }
}

/// Effect spec of a parameter whose effect-polymorphic callbacks sit inside a container type
/// (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`), tagged `"cont"`, or `nil` when it carries none or when any
/// other slot of it could hold an unannotated callable (`xa-fncap-rawt-calls-eff-p`), which a projection could read.
pub fn xa_fncap_rawt_cont_eff(rawt: Val) -> Val {
    let pe = xa_fncap_rawt_arg_eff(rawt);
    if (pairp(pe) &&
        (!((nth(2, pe)).is_none())) &&
        al_truthy(&(xa_fncap_rawt_calls_eff_p(vec![rawt])))) {
        vec!["eff", nth(1, pe), nth(2, pe), "cont"]
    } else {
        None
    }
}

/// Extends `bnd` with lambda parameters from `rawps` as plain opaque bindings, never trusting a `(fn ... eff)`
/// annotation on them: nothing verifies what a caller passes to a lambda, so calling one must stay an `ind`/`!dyn` call.
pub fn xa_fncap_bind_lam_params(rawps: Val, bnd: Val) -> Val {
    if rawps.is_none() {
        bnd
    } else {
        let p = head(rawps);
        if (pairp(p) && symbolp(head(p)) && pairp(tail(p))) {
            xa_fncap_bind_lam_params(tail(rawps), xa_avl_put(head(p).to_string(), true, bnd))
        } else if symbolp(p) {
            xa_fncap_bind_lam_params(tail(rawps), xa_avl_put(p.to_string(), true, bnd))
        } else {
            xa_fncap_bind_lam_params(tail(rawps), bnd)
        }
    }
}

/// True when `ps` is a proper list of plain 2-element `(param type)` pairs with no `&rest`, refinements, or
/// `error` parameter shadowing the builtin `error`.
pub fn xa_fncap_stub_params_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else {
        let p = head(ps);
        if (pairp(p) &&
            al_truthy(&(xa_proper_list_p(p))) &&
            (xa_list_len(p) == 2) &&
            symbolp(head(p)) &&
            (!(string_downcase(head(p).to_string()) == "error")) &&
            (!(string_downcase(head(p).to_string()) == "&rest"))) {
            xa_fncap_stub_params_ok_p(tail(ps))
        } else {
            None
        }
    }
}

/// True when `val` is a literal 5-element `(lambda ((p0 T0) ...) -> R (error "<msg>"))` stub with no header
/// contracts/refinements and unshadowed builtin `error` (not in `bnd`, `funs`, or its own parameters), so its
/// declared effect annotation stays sound even under `--no-typecheck`.
pub fn xa_fncap_pure_err_lam_p(val: Val, bnd: Val, funs: Val) -> Val {
    if pairp(val) {
        if al_truthy(&(xa_proper_list_p(val))) {
            if (xa_list_len(val) == 5) {
                if symbolp(head(val)) {
                    if (string_downcase(head(val).to_string()) == "lambda") {
                        if al_truthy(&(xa_fncap_stub_params_ok_p(nth(1, val)))) {
                            if symbolp(nth(2, val)) {
                                if ((nth(2, val)).to_string() == "->") {
                                    if (xa_sb_has_p("error", bnd)).is_none() {
                                        if (xa_sb_has_p("error", funs)).is_none() {
                                            {
                                                let body = nth(4, val);
                                                if pairp(body) {
                                                    if al_truthy(&(xa_proper_list_p(body))) {
                                                        (
                                                            (xa_list_len(body) == 2) &&
                                                            (symbolp(head(body)) && ((head(body).to_string() == "error") && stringp(nth(1, body))))
                                                        )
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

/// Extracts an explicit `(fn ... eff)` effect annotation from a typed `let` binding's 3-arg `(__xa_uniq _ rhs (quote T))`
/// RHS, trusting it only for a literal lambda whose body the checker itself walks (or an unshadowed pure
/// `(error "<msg>")` stub when `--no-typecheck` is set), never for an opaque value.
pub fn xa_fncap_let_bnd_peff(b: Val, notc: Val, bnd: Val, funs: Val) -> Val {
    if (pairp(b).is_none() || pairp(tail(b)).is_none()) {
        None
    } else {
        let rhs = nth(1, b);
        if (pairp(rhs) &&
            symbolp(head(rhs)) &&
            (head(rhs).to_string() == "__xa_uniq") &&
            pairp(tail(rhs)) &&
            pairp(tail(tail(rhs))) &&
            pairp(tail(tail(tail(rhs)))) &&
            pairp(nth(3, rhs)) &&
            (head(nth(3, rhs)) == sym("quote")) &&
            pairp(tail(nth(3, rhs)))) {
            let pe = xa_fncap_rawt_fn_eff(nth(1, nth(3, rhs)));
            let val = nth(2, rhs);
            if (pairp(val) &&
                symbolp(head(val)) &&
                (string_downcase(head(val).to_string()) == "lambda") &&
                (notc.is_none() ||
                    ((!(al_eq(funs, sym("no-funs")))) && al_truthy(&(xa_fncap_pure_err_lam_p(val, bnd, funs)))))) {
                pe
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Extends `bnd` with parallel `let` bindings, preserving typed `(fn ... eff)` annotations when typechecking is enabled.
pub fn xa_fncap_bind_let_bnds(bnds: Val, bnd: Val, notc: Val) -> Val {
    if bnds.is_none() {
        bnd
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b))) {
            let nm = xa_mac_bnd_var(b).to_string();
            let pe = xa_fncap_let_bnd_peff(b, notc, bnd, sym("no-funs"));
            xa_fncap_bind_let_bnds(tail(bnds), xa_fncap_put_bnd(nm, (if pe.is_none() { true } else { pe }), bnd), notc)
        } else {
            xa_fncap_bind_let_bnds(tail(bnds), bnd, notc)
        }
    }
}

/// Sequentially pushes `let*` initializer RHSs while extending `bnd` with explicit `(fn ... eff)` annotations when typechecking is enabled.
pub fn xa_fncap_push_letstar_eff(bnds: Val, bnd: Val, stk: Val, notc: Val) -> Val {
    if bnds.is_none() {
        cons(bnd, stk)
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() || pairp(tail(b)).is_none()) {
            xa_fncap_push_letstar_eff(tail(bnds), bnd, stk, notc)
        } else {
            let s1 = cons(cons(nth(1, b), bnd), stk);
            let nm = xa_mac_bnd_var(b).to_string();
            let pe = xa_fncap_let_bnd_peff(b, notc, bnd, sym("no-funs"));
            xa_fncap_push_letstar_eff(tail(bnds), xa_fncap_put_bnd(nm, (if pe.is_none() { true } else { pe }), bnd), s1, notc)
        }
    }
}

/// Effect carried by a parameter whose EFFECT-POLYMORPHIC callbacks sit INSIDE a container
/// (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`, `(tuple i64 (fn (A) R !e))`), so an effectful function
/// may be built into such an argument exactly as it may be passed directly, bounded by the effect the call
/// site instantiates. Only the argument-checking path uses this wider search; a parameter's own binding
/// keeps the narrow `xa-fncap-rawt-fn-eff` reading, and a nominal effect argument such as `(Router !e)` is
/// left to the precise generic checker.
pub fn xa_fncap_rawt_arg_eff(rawt: Val) -> Val {
    let direct = xa_fncap_rawt_fn_eff(rawt);
    if (!direct.is_none()) {
        direct
    } else if (pairp(rawt).is_none() || xa_proper_list_p(rawt).is_none() || symbolp(head(rawt)).is_none()) {
        None
    } else {
        let hs = string_downcase(head(rawt).to_string());
        if (hs == "fn") {
            None
        } else {
            xa_fncap_rawt_arg_eff_list(tail(rawt), None)
        }
    }
}

/// Returns the single EFFECT-POLYMORPHIC callback effect a container type's arguments agree on, `nil` when
/// there is none, or `'multi` when two different ones appear (which no single positional effect can
/// describe). Only an effect variable widens the escape rule: a container of concretely effectful callbacks
/// keeps the historical "cannot escape as first-class value without !dyn" treatment.
pub fn xa_fncap_rawt_arg_eff_list(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else {
        let pe = xa_fncap_rawt_arg_eff(head(xs));
        if al_eq(pe, sym("multi")) {
            sym("multi")
        } else if (pe.is_none() || (nth(2, pe)).is_none()) {
            xa_fncap_rawt_arg_eff_list(tail(xs), acc)
        } else if acc.is_none() {
            xa_fncap_rawt_arg_eff_list(tail(xs), pe)
        } else if (acc == pe) {
            xa_fncap_rawt_arg_eff_list(tail(xs), acc)
        } else {
            sym("multi")
        }
    }
}

/// Collects `(idx . ("eff" mask evars))` entries for all effect-carrying parameters of `rawps`.
/// Effect an argument at this parameter must satisfy. A direct `(fn ... eff)` annotation always counts; a
/// container's element effect counts only when the callee itself declares every effect variable it names,
/// because only then can the callee propagate that effect to its own caller.
pub fn xa_fncap_param_eff(rawt: Val, decl: Val) -> Val {
    let direct = xa_fncap_rawt_fn_eff(rawt);
    if (!direct.is_none()) {
        direct
    } else {
        let pe = xa_fncap_rawt_arg_eff(rawt);
        if (pairp(pe) && al_truthy(&(xa_fncap_evars_all_in_p(nth(2, pe), decl)))) {
            pe
        } else {
            None
        }
    }
}

/// Tests whether every effect variable name in `evs` is declared in `target`.
pub fn xa_fncap_evars_all_in_p(evs: Val, target: Val) -> Val {
    if evs.is_none() {
        true
    } else if (stringp(head(evs)) && al_truthy(&(xa_str_in_list_p(head(evs), target)))) {
        xa_fncap_evars_all_in_p(tail(evs), target)
    } else {
        None
    }
}

/// Collect declared effect-parameter indices for a generic function signature.
pub fn xa_fncap_eff_params_loop(rawps: Val, idx: Val, decl: Val, acc: Val) -> Val {
    if rawps.is_none() {
        reverse(acc)
    } else {
        let pe = xa_fncap_param_eff(head(rawps), decl);
        xa_fncap_eff_params_loop(tail(rawps), (idx + 1), decl, (if pe.is_none() { acc } else { cons(cons(idx, pe), acc) }))
    }
}

/// Looks up the list of effect-annotated `(idx . eff)` parameters for `callee` from `stypes` (`nil` if none).
pub fn xa_fncap_callee_eff_params(callee: Val, stypes: Val) -> Val {
    if stypes.is_none() {
        None
    } else {
        let ghit = xa_sb_get_val(concat(" ?gfn:", callee), stypes);
        if ghit.is_none() {
            None
        } else {
            xa_fncap_eff_params_loop(head(ghit), 0, xa_sb_get_val(concat(" ?fneffdecl:", callee), stypes), None)
        }
    }
}

/// Returns the `("eff" mask evars)` spec for positional index `idx` from an `eps` alist, or `nil`.
pub fn xa_fncap_eff_param_at(idx: Val, eps: Val) -> Val {
    if eps.is_none() {
        None
    } else if (head(head(eps)) == idx) {
        tail(head(eps))
    } else {
        xa_fncap_eff_param_at(idx, tail(eps))
    }
}

/// Checks whether `bnd` binds `nm` to an unshadowed effect-annotated parameter `("eff" mask evars)`, returning it or `nil`.
/// A `"cont"` container binding is deliberately NOT returned here: projecting a callback out of a container
/// is not a call of it and not an escape of it, so every caller of this lookup keeps its previous behavior.
pub fn xa_fncap_bnd_peff(nm: Val, bnd: Val) -> Val {
    let pe = xa_fncap_bnd_peff_any(nm, bnd);
    if ((!pe.is_none()) && (xa_nth_safe(3, pe)).is_none()) {
        pe
    } else {
        None
    }
}

/// Same lookup as `xa-fncap-bnd-peff`, but container (`"cont"`) bindings count too: used only to decide
/// whether a dynamic call target is effect-tracked.
pub fn xa_fncap_bnd_peff_any(nm: Val, bnd: Val) -> Val {
    let bh = xa_avl_get(nm, bnd);
    if ((!bh.is_none()) && pairp(tail(bh)) && (head(tail(bh)) == "eff")) {
        tail(bh)
    } else {
        None
    }
}

/// Builtins that read a callback back out of a container: the effect an effect-tracked container publishes
/// travels with the element, so calling that element is still an accounted dynamic call.
pub fn xa_fncap_proj_bi_p(bn: Val) -> Val {
    xa_str_in(
        bn,
        "car",
        "cdr",
        "at",
        "vec-ref",
        "pvec-get",
        "get",
        "get-or",
        "map-get",
        "map-get-or",
        "vec-get-or",
        "pvec-get-or",
        "list-head-or",
        "first",
        "second",
        "third",
        "last",
        "rest"
    )
}

/// True when module function `fn` publishes an effect variable in its declared return type, EVERY such variable
/// also occurs in one of its parameter types, and every callable slot of that return type is an effect-annotated
/// function type (`xa-fncap-rawt-calls-eff-p`), so whatever a projection reads out of the result carries an effect
/// the call site binds from an argument (a generated `Router-routes` field accessor, say). A return effect variable
/// no parameter mentions is bound by nothing at a call site (`(def (get-h !e) ((r any)) -> (fn (map) map !e) ...)`),
/// and an `any` or effect-less slot (`(pair (fn (i64) i64 !e) any)`) charges no effect, so neither makes a dynamic
/// call through the result effect-tracked.
pub fn xa_fncap_fn_ret_evars_p(fn_: Val, stypes: Val) -> Val {
    let ghit = (if stypes.is_none() { None } else { xa_sb_get_val(concat(" ?gfn:", fn_), stypes) });
    if ghit.is_none() {
        None
    } else {
        let revs = xa_fncap_rawt_evars(vec![tail(ghit)], None);
        if (!revs.is_none()) {
            if al_truthy(&(xa_fncap_evars_all_in_p(revs, xa_fncap_rawt_evars(head(ghit), None)))) {
                xa_fncap_rawt_calls_eff_p(vec![tail(ghit)])
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when every component of the raw types in worklist `stk` that can hold a callable is a function type with an
/// explicit effect annotation. Scalars qualify; `any`, a bare `fn`, an effect-less `(fn (A) R)`, a bare container
/// name, a type parameter and a nominal type do not, since a call through such a slot charges no known effect.
pub fn xa_fncap_rawt_calls_eff_p(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if numberp(x) {
            xa_fncap_rawt_calls_eff_p(rem)
        } else if symbolp(x) {
            if al_truthy(&(xa_fncap_rawt_scalar_p(string_downcase(x.to_string())))) {
                xa_fncap_rawt_calls_eff_p(rem)
            } else {
                None
            }
        } else if (pairp(x).is_none() || xa_proper_list_p(x).is_none() || symbolp(head(x)).is_none()) {
            None
        } else {
            let hs = string_downcase(head(x).to_string());
            if (hs == "fn") {
                if xa_fncap_rawt_fn_eff(x).is_none() {
                    None
                } else {
                    xa_fncap_rawt_calls_eff_p(rem)
                }
            } else if al_truthy(&(xa_str_in(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "map", "future"))) {
                xa_fncap_rawt_calls_eff_p(xa_rev_prepend(tail(x), rem))
            } else if al_truthy(&(xa_fncap_rawt_scalar_p(hs))) {
                xa_fncap_rawt_calls_eff_p(rem)
            } else {
                None
            }
        }
    }
}

/// Base type names whose values are never callable (numbers, strings, symbols, actor handles, strbuf, packed vectors).
pub fn xa_fncap_rawt_scalar_p(s: Val) -> Val {
    al_or(
        xa_str_in(
            s,
            "i64",
            "f64",
            "f32",
            "i32",
            "u8",
            "bool",
            "str",
            "sym",
            "nil",
            "slice",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid"
        ),
        || xa_str_in(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
    )
}

/// Collects the effect variables a worklist of raw types passes as NOMINAL effect arguments (the `!e` of
/// `(r (Router !e))` or `(r (Router (!e !io)))`). A function type's own effect slot is skipped: the typed-effect
/// argument checks already cover a callback passed there, while nothing outside the type checker sees a nominal arg.
pub fn xa_fncap_rawt_nom_evars(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let ev = xa_eff_token_name(x);
            xa_fncap_rawt_nom_evars(rem, (if stringp(ev) { xa_fncap_add_cap(ev, acc) } else { acc }))
        } else if (pairp(x).is_none() || xa_proper_list_p(x).is_none()) {
            xa_fncap_rawt_nom_evars(rem, acc)
        } else if (symbolp(head(x)) && (string_downcase(head(x).to_string()) == "fn")) {
            let ps = xa_nth_safe(1, x);
            let r1 = cons(xa_nth_safe(2, x), rem);
            xa_fncap_rawt_nom_evars((if al_truthy(&(xa_proper_list_p(ps))) { xa_rev_prepend(ps, r1) } else { r1 }), acc)
        } else if al_truthy(&(xa_eff_list_targ_p(x))) {
            xa_fncap_rawt_nom_evars(xa_rev_prepend(x, rem), acc)
        } else {
            xa_fncap_rawt_nom_evars(xa_rev_prepend(tail(x), rem), acc)
        }
    }
}

/// True when module function `fn` declares an effect variable that one of its parameters takes as a nominal
/// effect argument (`(r (Router !e))`). Only a DIRECT call lets the type checker instantiate that variable from
/// the argument and charge the caller for it, so a `funcall`/`apply`/`spawn` naming `fn` is an unaccounted
/// dynamic call (`(funcall dispatch io-router req)` would otherwise run the `!io` handler uncharged).
pub fn xa_fncap_fn_nom_evars_p(fn_: Val, stypes: Val) -> Val {
    let ghit = (if stypes.is_none() { None } else { xa_sb_get_val(concat(" ?gfn:", fn_), stypes) });
    (
        (!ghit.is_none()) &&
        (
            (!((xa_sb_get_val(concat(" ?fneffdecl:", fn_), stypes)).is_none())) &&
            (!((xa_fncap_rawt_nom_evars(head(ghit), None)).is_none()))
        )
    )
}

/// Tests whether a dynamic call target expression is EFFECT-TRACKED: an effect-annotated binding, a
/// projection out of one (seen through a `__xa_uniq` binder tag), an ADT `match` field read whose accessor would be
/// tracked (the checker types the binder as that accessor call), or a call to a function whose declared return type
/// publishes an effect variable.
/// The effect checker already charges the caller for such a call, so it is not the unaccounted `any`-typed
/// dynamic call that `!dyn` isolation exists to catch; `xa-fncap-pass2-loop` exempts it.
pub fn xa_fncap_eff_tracked_p(e: Val, bnd: Val, stypes: Val, depth: Val) -> Val {
    if (depth > 8) {
        None
    } else if symbolp(e) {
        let bh = xa_avl_get(e.to_string(), bnd);
        (
            (!bh.is_none()) &&
            (
                al_eq(tail(bh), sym("tracked-val")) ||
                (!((xa_fncap_bnd_peff_any(e.to_string(), bnd)).is_none()))
            )
        )
    } else if (pairp(e).is_none() ||
        xa_proper_list_p(e).is_none() ||
        symbolp(head(e)).is_none() ||
        pairp(tail(e)).is_none()) {
        None
    } else if (!((xa_sb_has_p(head(e).to_string(), bnd)).is_none())) {
        None
    } else if al_truthy(&(xa_trdyn_dynm_callee_p(e))) {
        true
    } else if ((head(e).to_string() == "__xa_uniq") && pairp(tail(tail(e)))) {
        let spec = xa_gtyp_mfld_spec(tail(e));
        al_or(
            (if (!spec.is_none()) { xa_fncap_fn_ret_evars_p(head(spec).to_string(), stypes) } else { None }),
            || xa_fncap_eff_tracked_p(nth(2, e), bnd, stypes, (depth + 1))
        )
    } else {
        let hn = string_downcase(head(e).to_string());
        if al_truthy(&(xa_fncap_fn_ret_evars_p(hn, stypes))) {
            true
        } else if (xa_bi_name(hn) == "nth") {
            xa_fncap_eff_tracked_p(xa_nth_safe(2, e), bnd, stypes, (depth + 1))
        } else if al_truthy(&(xa_fncap_proj_bi_p(xa_bi_name(hn)))) {
            xa_fncap_eff_tracked_p(nth(1, e), bnd, stypes, (depth + 1))
        } else {
            None
        }
    }
}

/// Marks `bnd` as being OUTSIDE the enclosing function's return position, so an effect-polymorphic value
/// escaping here is not covered by the declared return type's effect variables. Only a function whose return
/// type publishes an effect variable pays for the marker, so the common path allocates nothing.
pub fn xa_fncap_noret(bnd: Val, effctx: Val) -> Val {
    if ((xa_nth_safe(4, effctx)).is_none() || (!((xa_sb_has_p(" ?noret", bnd)).is_none()))) {
        bnd
    } else {
        xa_avl_put(" ?noret", true, bnd)
    }
}

/// Pure constructors that build the returned value itself (including the in-place field update a generated
/// struct updater emits): return-position status propagates into their arguments and into nothing else, so a
/// callback reaching the return value through one of them is still published by the declared return type.
/// `values` is excluded on purpose: nothing here says WHICH component a callback lands in, and C2's
/// `(values (NoBox 0) (vec-set slot 0 f))` hides `f` in the component that publishes no effect.
pub fn xa_fncap_ret_ctor_p(hn: Val, bnd: Val) -> Val {
    if (xa_sb_has_p(hn, bnd)).is_none() {
        xa_str_in(
            xa_bi_name(hn),
            "list",
            "vec",
            "__xa_vec_lit",
            "cons",
            "tuple",
            "pair",
            "vec-set",
            "put",
            "map-put",
            "__xa_raw_i64_struct",
            "__xa_raw_f64_struct"
        )
    } else {
        None
    }
}

/// Fast-guarded wrapper around `xa-fncap-eff-tracked-p` skipping the walk when neither `bnd` has effect-tracked
/// bindings nor the module declares any return-effect-polymorphic functions.
pub fn xa_fncap_eff_tracked_ctx_p(rhs: Val, bnd: Val, effctx: Val) -> Val {
    let idx = xa_nth_safe(6, effctx);
    if ((!idx.is_none()) && (al_at(idx, 3)).is_none() && (xa_sb_has_p(" ?has_eff_bnd", bnd)).is_none()) {
        xa_trdyn_dynm_callee_p(rhs)
    } else {
        xa_fncap_eff_tracked_p(rhs, bnd, nth(0, effctx), 0)
    }
}

/// Binding value a `let`/`let*` name takes in the capability scanner: a trusted explicit `(fn ... eff)`
/// annotation when there is one, `'tracked-val` when the initializer is an effect-tracked projection (so
/// calling the name later stays an accounted dynamic call), else an opaque `t`.
pub fn xa_fncap_let_bnd_val(b: Val, rhs: Val, bnd: Val, funs: Val, effctx: Val) -> Val {
    let pe = xa_fncap_let_bnd_peff(b, xa_nth_safe(3, effctx), bnd, funs);
    if (!pe.is_none()) {
        pe
    } else if al_truthy(&(xa_fncap_eff_tracked_ctx_p(rhs, bnd, effctx))) {
        sym("tracked-val")
    } else {
        true
    }
}

/// Verifies every effect variable in `evars` is declared in `effdecl-set` on `curfn`, raising a capability error if missing.
pub fn xa_fncap_chk_evars_decl(evars: Val, effdecl_set: Val, curfn: Val, what: Val) -> Val {
    if evars.is_none() {
        true
    } else if ((!effdecl_set.is_none()) && al_truthy(&(xa_sb_has_p(head(evars), effdecl_set)))) {
        xa_fncap_chk_evars_decl(tail(evars), effdecl_set, curfn, what)
    } else {
        panic!("{}", concat("Capability error in ", concat(curfn, concat(": ", concat(what, concat(" requires effect !", concat(head(evars), concat(" not declared on ", curfn))))))));
    }
}

/// Formats a capability bitmask as `()`, `!cap`, or `(!c1 !c2 ...)` for effect error diagnostics.
pub fn xa_fncap_fmt_mask_loop(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        concat(acc, ")")
    } else {
        let sep = (if (acc.len() == 1) { "" } else { " " });
        xa_fncap_fmt_mask_loop(tail(cs), concat(acc, concat(sep, concat("!", head(cs)))))
    }
}

/// Formats a capability bitmask into readable surface syntax (`()`, `!io`, `(!io !fs)`).
pub fn xa_fncap_fmt_mask(mask: Val) -> Val {
    if (mask == 0) {
        "()"
    } else {
        let cs = xa_mask_to_caps(mask);
        if tail(cs).is_none() {
            concat("!", head(cs))
        } else {
            xa_fncap_fmt_mask_loop(cs, "(")
        }
    }
}

/// Tests whether any effect variable in `evs` appears in `target-list`.
pub fn xa_fncap_any_in_list_p(evs: Val, target_list: Val) -> Val {
    if (evs.is_none() || target_list.is_none()) {
        None
    } else if al_truthy(&(xa_str_in_list_p(head(evs), target_list))) {
        true
    } else {
        xa_fncap_any_in_list_p(tail(evs), target_list)
    }
}

/// Classifies higher-order builtins (`spawn`=0, `xa-try`=1, `pmap`=2, `funcall`/`apply`=3, `pmap-vec`=4,
/// `pfold`=5, `__xa_future`=6, `__xa_par_run`=7), stripping `__xa_b_` builtin aliases.
pub fn xa_fncap_ho_kind(hn0: Val) -> Val {
    let hn = xa_bi_name(hn0);
    if (hn.len() < 4) {
        None
    } else {
        match al_at(hn, 0) {
            95 => {
                if (hn == "__xa_future") {
                    6
                } else if (hn == "__xa_par_run") {
                    7
                } else {
                    None
                }
            }
            97 => {
                if (hn == "apply") {
                    3
                } else {
                    None
                }
            }
            102 => {
                if (hn == "funcall") {
                    3
                } else {
                    None
                }
            }
            109 => {
                if (hn == "map-fold") {
                    3
                } else {
                    None
                }
            }
            112 => {
                if (hn == "pmap") {
                    2
                } else if (hn == "pmap-vec") {
                    4
                } else if (hn == "pfold") {
                    5
                } else {
                    None
                }
            }
            115 => {
                if (hn == "spawn") {
                    0
                } else {
                    None
                }
            }
            120 => {
                if (hn == "xa-try") {
                    1
                } else {
                    None
                }
            }
            _ => {
                None
            }
        }
    }
}

/// Returns the capability required directly by a higher-order op (`"actors"` for `spawn`/`pmap`, `"try"` for `xa-try`).
pub fn xa_fncap_ho_req(kind: Val) -> Val {
    if ((kind == 0) || (kind == 2)) {
        "actors"
    } else if (kind == 1) {
        "try"
    } else {
        None
    }
}

/// Recognizes an inline `(lambda ...)` argument so higher-order calls can analyze its body directly.
pub fn xa_fncap_is_inline_lam_p(x: Val) -> Val {
    (pairp(x) && (symbolp(head(x)) && ((head(x).to_string() == "lambda") && pairp(tail(x)))))
}

/// Identifies parallel worker forms (`pmap`, `pmap-vec`, `pfold`, `__xa_future`, `__xa_par_run`) whose
/// worker must be pure.
pub fn xa_fncap_pure_worker_kind_p(kind: Val) -> Val {
    ((kind == 2) || ((kind == 4) || ((kind == 5) || ((kind == 6) || (kind == 7)))))
}

/// Validates a worker argument passed to a parallel form, rejecting effectful builtins and `extern-c` foreign
/// functions (`stypes`) and recording user fns/lambdas for purity checks.
pub fn xa_fncap_scan_pure_arg(targ: Val, kind: Val, bnd: Val, funs: Val, stypes: Val, st: Val, sr: Val) -> Val {
    if (symbolp(targ) && (xa_sb_has_p(targ.to_string(), bnd)).is_none()) {
        let tn = targ.to_string();
        if al_truthy(&(xa_sb_has_p(tn, funs))) {
            cons(xa_fncap_st_pmapfn(st, tn), sr)
        } else {
            let ext_p = xa_extern_c_p(tn, stypes);
            let rc = (if al_truthy(&(ext_p)) { "ffi" } else { xa_op_required_cap(tn) });
            let thk = (if al_truthy(&(ext_p)) { None } else { xa_fncap_ho_kind(tn) });
            if (!rc.is_none()) {
                panic!("{}", if (kind == 2) {
    "Capability error: pmap worker function must be pure"
} else {
    "Capability error: worker function must be pure"
});
            } else if ((thk == 4) || (thk == 5) || (thk == 6) || (thk == 7)) {
                panic!("{}", concat("Capability error: ", concat(tn, " cannot be used as first-class value (worker purity requires direct call)")));
            } else if (thk == 2) {
                panic!("{}", "Capability error: indirect pmap call cannot verify worker purity");
            } else if ((!thk.is_none()) || xa_builtin_info(tn).is_none()) {
                cons(xa_fncap_st_pmaplam(st, bnd, vec![vec![sym("funcall"), None]]), sr)
            } else {
                cons(st, sr)
            }
        }
    } else if (symbolp(targ) && (!((xa_fncap_bnd_peff(targ.to_string(), bnd)).is_none()))) {
        let pe = xa_fncap_bnd_peff(targ.to_string(), bnd);
        if ((nth(1, pe) == 0) && (nth(2, pe)).is_none()) {
            cons(st, sr)
        } else {
            panic!("{}", if (kind == 2) {
    "Capability error: pmap worker function must be pure"
} else {
    "Capability error: worker function must be pure"
});
        }
    } else if al_truthy(&(xa_fncap_is_inline_lam_p(targ))) {
        let lh = xa_parse_lambda_hdr(tail(targ));
        let _lhok = xa_chk_lam_hdr_types(lh);
        let nbnd = xa_sym_set_add_list(nth(1, lh), bnd);
        let lbody = nth(4, lh);
        let st1 = (if al_truthy(&(xa_uq_ps_has_uniq_p(nth(0, lh)))) { xa_fncap_st_uniq(st) } else { st });
        let st2 = if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
            xa_fncap_st_uniq_bit(st1, 2)
        } else {
            st1
        };
        cons(xa_fncap_st_pmaplam(st2, nbnd, lbody), sr)
    } else {
        cons(xa_fncap_st_pmaplam(st, bnd, vec![vec![sym("funcall"), None]]), cons(cons(targ, bnd), sr))
    }
}

/// Scans every thunk inside `(__xa_par_vec ...)` for `par-let` worker purity.
pub fn xa_fncap_scan_par_vec(elems: Val, kind: Val, bnd: Val, funs: Val, stypes: Val, st: Val, sr: Val) -> Val {
    if elems.is_none() {
        cons(st, sr)
    } else {
        let res = xa_fncap_scan_pure_arg(head(elems), kind, bnd, funs, stypes, st, sr);
        xa_fncap_scan_par_vec(tail(elems), kind, bnd, funs, stypes, head(res), tail(res))
    }
}

/// Analyzes higher-order calls (`spawn`, `xa-try`, `funcall`/`apply`, `pmap*`, `pfold`, `par-let`, `future`)
/// for caps, indirection, and worker purity.
pub fn xa_fncap_scan_ho(kind: Val, args: Val, bnd: Val, rem: Val, funs: Val, st: Val, effctx: Val) -> Val {
    let st0 = xa_fncap_st_cap(st, xa_fncap_ho_req(kind));
    let nbd = xa_fncap_noret(bnd, effctx);
    if pairp(args).is_none() {
        if (kind == 7) {
            xa_fncap_scan_loop(rem, funs, xa_fncap_st_pmaplam(st0, bnd, vec![vec![sym("funcall"), None]]), effctx)
        } else {
            xa_fncap_scan_loop(rem, funs, st0, effctx)
        }
    } else if (kind == 7) {
        let a0 = head(args);
        if (tail(args).is_none() &&
            pairp(a0) &&
            symbolp(head(a0)) &&
            (head(a0).to_string() == "__xa_par_vec")) {
            let pr = xa_fncap_scan_par_vec(tail(a0), kind, bnd, funs, nth(0, effctx), st0, rem);
            xa_fncap_scan_loop(tail(pr), funs, head(pr), effctx)
        } else {
            xa_fncap_scan_loop(xa_push_exprs_with(nbd, rem, args), funs, xa_fncap_st_pmaplam(st0, bnd, vec![vec![sym("funcall"), None]]), effctx)
        }
    } else if (kind == 5) {
        let rest1 = tail(args);
        if pairp(rest1) {
            let sr0 = xa_push_exprs_with(nbd, rem, tail(rest1));
            let p0 = xa_fncap_scan_pure_arg(head(args), kind, bnd, funs, nth(0, effctx), st0, sr0);
            let p1 = xa_fncap_scan_pure_arg(head(rest1), kind, bnd, funs, nth(0, effctx), head(p0), tail(p0));
            xa_fncap_scan_loop(tail(p1), funs, head(p1), effctx)
        } else {
            let p0 = xa_fncap_scan_pure_arg(head(args), kind, bnd, funs, nth(0, effctx), st0, rem);
            xa_fncap_scan_loop(tail(p0), funs, head(p0), effctx)
        }
    } else if al_truthy(&(xa_fncap_pure_worker_kind_p(kind))) {
        let sr0 = xa_push_exprs_with(nbd, rem, tail(args));
        let p0 = xa_fncap_scan_pure_arg(head(args), kind, bnd, funs, nth(0, effctx), st0, sr0);
        xa_fncap_scan_loop(tail(p0), funs, head(p0), effctx)
    } else {
        let targ = head(args);
        let sr = xa_push_exprs_with(nbd, rem, tail(args));
        if (symbolp(targ) && (!((xa_fncap_bnd_peff(targ.to_string(), bnd)).is_none()))) {
            let pe = xa_fncap_bnd_peff(targ.to_string(), bnd);
            let _evok = xa_fncap_chk_evars_decl(nth(2, pe), nth(2, effctx), nth(1, effctx), concat("calling ", targ.to_string()));
            xa_fncap_scan_loop(sr, funs, xa_fncap_st_evars(xa_fncap_st_mask(st0, nth(1, pe)), nth(2, pe)), effctx)
        } else if (symbolp(targ) && (xa_sb_has_p(targ.to_string(), bnd)).is_none()) {
            let tn = targ.to_string();
            if al_truthy(&(xa_sb_has_p(tn, funs))) {
                xa_fncap_scan_loop(sr, funs, xa_fncap_st_callee(if al_truthy(&(xa_fncap_fn_nom_evars_p(tn, nth(0, effctx)))) {
                    xa_fncap_st_ind(st0)
                } else {
                    st0
                }, tn), effctx)
            } else {
                let ext_p = xa_extern_c_p(tn, nth(0, effctx));
                let rc = (if al_truthy(&(ext_p)) { "ffi" } else { xa_op_required_cap(tn) });
                let thk = (if al_truthy(&(ext_p)) { None } else { xa_fncap_ho_kind(tn) });
                if (!rc.is_none()) {
                    if (thk == 2) {
                        panic!("{}", "Capability error: indirect pmap call cannot verify worker purity");
                    } else {
                        let st1 = xa_fncap_st_cap(st0, rc);
                        let st2 = (if (al_truthy(&(ext_p)) || (!thk.is_none())) { xa_fncap_st_ind(st1) } else { st1 });
                        xa_fncap_scan_loop(sr, funs, st2, effctx)
                    }
                } else if ((thk == 4) || (thk == 5) || (thk == 6) || (thk == 7)) {
                    panic!("{}", concat("Capability error: ", concat(tn, " cannot be used as first-class value (worker purity requires direct call)")));
                } else if ((!thk.is_none()) || xa_builtin_info(tn).is_none()) {
                    xa_fncap_scan_loop(sr, funs, xa_fncap_st_ind(st0), effctx)
                } else {
                    xa_fncap_scan_loop(sr, funs, st0, effctx)
                }
            }
        } else if al_truthy(&(xa_fncap_is_inline_lam_p(targ))) {
            let lh = xa_parse_lambda_hdr(tail(targ));
            let _lhok = xa_chk_lam_hdr_types(lh);
            let nbnd = xa_sym_set_add_list(nth(1, lh), bnd);
            let lbody = nth(4, lh);
            let st1 = (if al_truthy(&(xa_uq_ps_has_uniq_p(nth(0, lh)))) { xa_fncap_st_uniq(st0) } else { st0 });
            let st2 = xa_fncap_st_uniq_bit(st1, if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
                10
            } else {
                8
            });
            xa_fncap_scan_loop(xa_push_exprs_with(nbnd, sr, lbody), funs, st2, effctx)
        } else {
            xa_fncap_scan_loop(cons(cons(targ, nbd), sr), funs, if ((kind == 3) &&
                    (xa_nth_safe(3, effctx)).is_none() &&
                    al_truthy(&(xa_fncap_eff_tracked_ctx_p(targ, bnd, effctx)))) {
                xa_fncap_st_ind_tracked(st0)
            } else {
                xa_fncap_st_ind(st0)
            }, effctx)
        }
    }
}

/// Checks direct call arguments against a callee's effect-annotated parameters, expanding an inline
/// container constructor in an effect-checked position first so its elements are checked one by one.
pub fn xa_fncap_scan_eff_args(callee: Val, args: Val, idx: Val, eps: Val, bnd: Val, funs: Val, stypes: Val, notc: Val, st: Val, sr: Val) -> Val {
    let ex = xa_fncap_expand_eff_args(args, idx, eps, bnd, None, None, idx);
    xa_fncap_scan_eff_args_loop(callee, head(ex), idx, tail(ex), bnd, funs, stypes, notc, st, sr)
}

/// Expands an inline container constructor sitting in an effect-checked argument position into its own
/// elements (each inheriting the container's element effect), returning `(args . eps)` for one flat
/// tail-recursive scan. The non-element parts of the constructor (a `put` receiver and key) follow the
/// elements with no effect entry, so they are still scanned as ordinary arguments. Everything else is
/// passed through unchanged.
pub fn xa_fncap_expand_eff_args(args: Val, idx: Val, eps: Val, bnd: Val, aacc: Val, eacc: Val, nidx: Val) -> Val {
    if args.is_none() {
        cons(reverse(aacc), eacc)
    } else {
        let a = head(args);
        let pe = xa_fncap_eff_param_at(idx, eps);
        let sp = (if pe.is_none() { None } else { xa_fncap_cont_split(a, bnd) });
        if (!sp.is_none()) {
            let es = head(sp);
            let os = tail(sp);
            let ne = xa_list_len(es);
            xa_fncap_expand_eff_args(tail(args), (idx + 1), eps, bnd, xa_rev_prepend(os, xa_rev_prepend(es, aacc)), xa_fncap_all_eff_eps(es, nidx, pe, eacc), (nidx + (ne + xa_list_len(os))))
        } else {
            xa_fncap_expand_eff_args(tail(args), (idx + 1), eps, bnd, cons(a, aacc), (if pe.is_none() { eacc } else { cons(cons(nidx, pe), eacc) }), (nidx + 1))
        }
    }
}

/// Worker of `xa-fncap-scan-eff-args` partitioning already-expanded call arguments into `targs` vs normal
pub fn xa_fncap_scan_eff_args_loop(callee: Val, args: Val, idx: Val, eps: Val, bnd: Val, funs: Val, stypes: Val, notc: Val, st: Val, sr: Val) -> Val {
    if args.is_none() {
        cons(st, sr)
    } else {
        let a = head(args);
        let pe = xa_fncap_eff_param_at(idx, eps);
        if pe.is_none() {
            xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st, cons(cons(a, bnd), sr))
        } else {
            let emask = nth(1, pe);
            let eevars = nth(2, pe);
            let ecnt = xa_nth_safe(3, pe);
            if (a.is_none() || numberp(a) || stringp(a)) {
                xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st, sr)
            } else if al_truthy(&(xa_fncap_is_inline_lam_p(a))) {
                let lh = xa_parse_lambda_hdr(tail(a));
                let _lhok = xa_chk_lam_hdr_types(lh);
                let nbnd = xa_sym_set_add_list(nth(1, lh), bnd);
                let st1 = (if al_truthy(&(xa_uq_ps_has_uniq_p(nth(0, lh)))) { xa_fncap_st_uniq(st) } else { st });
                let st2 = if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
                    xa_fncap_st_uniq_bit(st1, 2)
                } else {
                    st1
                };
                let st3 = xa_fncap_st_targ(st2, vec![callee, emask, eevars, sym("lam"), vec![nbnd, nth(4, lh)], ecnt]);
                xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st3, sr)
            } else if (symbolp(a) && (!((xa_fncap_bnd_peff(a.to_string(), bnd)).is_none()))) {
                let st1 = xa_fncap_st_targ(st, vec![callee, emask, eevars, sym("peff"), xa_fncap_bnd_peff(a.to_string(), bnd), ecnt]);
                xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, st1, sr)
            } else if (symbolp(a) && (xa_sb_has_p(a.to_string(), bnd)).is_none()) {
                let sn = a.to_string();
                if al_truthy(&(xa_sb_has_p(sn, funs))) {
                    xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, (if (!((xa_fncap_callee_eff_params(sn, stypes)).is_none())) { xa_fncap_st_targ(xa_fncap_st_callee(xa_fncap_st_ind(st), sn), vec![callee, emask, eevars, sym("dyn"), None, ecnt]) } else { (if ((!stypes.is_none()) && (!((xa_sb_get_val(concat(" ?fneffdecl:", sn), stypes)).is_none()))) { xa_fncap_st_targ(xa_fncap_st_ind(st), vec![callee, emask, eevars, sym("dyn"), None, ecnt]) } else { xa_fncap_st_targ(st, vec![callee, emask, eevars, sym("fn"), sn, ecnt]) }) }), sr)
                } else if (!xa_builtin_info(xa_bi_name(sn)).is_none()) {
                    let ext_p = xa_extern_c_p(sn, stypes);
                    let rc = (if al_truthy(&(ext_p)) { "ffi" } else { xa_op_required_cap(sn) });
                    let thk = (if al_truthy(&(ext_p)) { None } else { xa_fncap_ho_kind(sn) });
                    let bm = (if rc.is_none() { 0 } else { xa_cap_one_mask(rc) });
                    if ((thk == 2) || (thk == 4) || (thk == 5) || (thk == 6) || (thk == 7)) {
                        panic!("{}", concat("Capability error: ", concat(sn, " cannot be used as first-class value (worker purity requires direct call)")));
                    } else if (!thk.is_none()) {
                        xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ(xa_fncap_st_mask(xa_fncap_st_ind(st), bm), vec![callee, emask, eevars, sym("dyn"), None, ecnt]), sr)
                    } else {
                        xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ(st, vec![callee, emask, eevars, sym("bi"), cons(sn, bm), ecnt]), sr)
                    }
                } else {
                    xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ(xa_fncap_st_ind(st), vec![callee, emask, eevars, sym("dyn"), None, ecnt]), cons(cons(a, bnd), sr))
                }
            } else {
                xa_fncap_scan_eff_args_loop(callee, tail(args), (idx + 1), eps, bnd, funs, stypes, notc, xa_fncap_st_targ(if (notc.is_none() && al_truthy(&(xa_fncap_eff_tracked_p(a, bnd, stypes, 0)))) {
                    xa_fncap_st_ind_tracked(st)
                } else {
                    xa_fncap_st_ind(st)
                }, vec![callee, emask, eevars, sym("dyn"), None, ecnt]), cons(cons(a, bnd), sr))
            }
        }
    }
}

/// Classifies an inline container constructor argument whose elements land in a parameter whose element
/// type carries the callee's effect: `1` for a `list`/`vec` literal (every argument is an element), `2` for
/// a `put`/`map-put` insertion (only the value is), `0` for anything else.
pub fn xa_fncap_cont_kind(a: Val, bnd: Val) -> Val {
    if (pairp(a).is_none() ||
        symbolp(head(a)).is_none() ||
        xa_proper_list_p(a).is_none() ||
        pairp(tail(a)).is_none() ||
        (!((xa_sb_has_p(head(a).to_string(), bnd)).is_none()))) {
        0
    } else {
        let bn = xa_bi_name(head(a).to_string());
        if al_truthy(&(xa_str_in(bn, "list", "vec", "__xa_vec_lit"))) {
            1
        } else if (al_truthy(&(xa_str_in(bn, "put", "map-put"))) && (xa_list_len(tail(a)) == 3)) {
            2
        } else {
            0
        }
    }
}

/// Recognizes an inline container constructor argument (`(list ...)`, `(vec ...)`, `#(...)`,
/// `(put m k v)`) whose elements land in a parameter whose element type carries the callee's effect, so
/// each element is checked against that effect instead of counting as an unconstrained escape.
pub fn xa_fncap_container_ctor_p(a: Val, bnd: Val) -> Val {
    (xa_fncap_cont_kind(a, bnd) > 0)
}

/// Tags each argument of a `list`/`vec` literal as an element candidate for `xa-fncap-cont-split-loop`.
pub fn xa_fncap_cont_items(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_fncap_cont_items(tail(xs), cons(cons(head(xs), true), acc))
    }
}

/// Worklist flattening nested container constructors into `(elems . others)`: an item marked an element
/// candidate becomes an element unless it is itself a container, in which case its own parts are queued.
/// `n` bounds the work so a pathological literal cannot blow up the scan; exceeding it gives up (`nil`),
/// which leaves the argument opaque exactly as before this expansion existed.
pub fn xa_fncap_cont_split_loop(stk: Val, bnd: Val, elems: Val, others: Val, n: Val) -> Val {
    if stk.is_none() {
        cons(reverse(elems), reverse(others))
    } else if (n > 512) {
        None
    } else {
        let it = head(stk);
        let x = head(it);
        let rem = tail(stk);
        let k = xa_fncap_cont_kind(x, bnd);
        if (k == 1) {
            xa_fncap_cont_split_loop(xa_append_fast(xa_fncap_cont_items(tail(x), None), rem), bnd, elems, others, (n + 1))
        } else if (k == 2) {
            let as_ = tail(x);
            xa_fncap_cont_split_loop(cons(cons(nth(0, as_), None), cons(cons(nth(1, as_), None), cons(cons(nth(2, as_), true), rem))), bnd, elems, others, (n + 1))
        } else if tail(it).is_none() {
            xa_fncap_cont_split_loop(rem, bnd, elems, cons(x, others), (n + 1))
        } else {
            xa_fncap_cont_split_loop(rem, bnd, cons(x, elems), others, (n + 1))
        }
    }
}

/// Splits a container-constructor argument into the element expressions that inherit the parameter's
/// element effect and the remaining sub-expressions that stay ordinary arguments, flattening nested
/// containers so `(list (list io-fn))` and `(put (make-map) "k" io-fn)` are checked element by element.
/// Returns `(elems . others)`, or `nil` when the argument is not a container constructor.
pub fn xa_fncap_cont_split(a: Val, bnd: Val) -> Val {
    if (xa_fncap_container_ctor_p(a, bnd)).is_none() {
        None
    } else {
        xa_fncap_cont_split_loop(vec![cons(a, true)], bnd, None, None, 0)
    }
}

/// Prepends onto `acc` a positional effect entry for EVERY element of a container constructor, each
/// carrying the element effect `pe` of the parameter the container flows into, tagged `"cont"` so the
/// module-wide laundering check can tell a closure built into a container from one passed directly.
pub fn xa_fncap_all_eff_eps(xs: Val, idx: Val, pe: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_fncap_all_eff_eps(tail(xs), (idx + 1), pe, cons(cons(idx, vec!["eff", nth(1, pe), nth(2, pe), "cont"]), acc))
    }
}

/// Returns `(name . eps)` when the target of a `funcall`/`apply`/`spawn` is an unshadowed user function with
/// effect-typed callback parameters (whose arguments must be checked like a direct call's), else `nil`.
pub fn xa_fncap_cb_target(args: Val, bnd: Val, funs: Val, stypes: Val) -> Val {
    if (pairp(args) &&
        symbolp(head(args)) &&
        (!head(args).is_none()) &&
        (xa_sb_has_p(head(args).to_string(), bnd)).is_none()) {
        let tn = head(args).to_string();
        if al_truthy(&(xa_sb_has_p(tn, funs))) {
            let eps = xa_fncap_callee_eff_params(tn, stypes);
            if eps.is_none() {
                None
            } else {
                cons(tn, eps)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Records an unchecked dynamic (`'dyn`, plus `ind`) argument for every effect-typed parameter at index >= `from`
/// (the ones an `apply`/`spawn` feeds from a runtime list).
pub fn xa_fncap_dyn_eff_params(callee: Val, eps: Val, from: Val, st: Val) -> Val {
    if eps.is_none() {
        st
    } else if (head(head(eps)) >= from) {
        let pe = tail(head(eps));
        xa_fncap_dyn_eff_params(callee, tail(eps), from, xa_fncap_st_targ(xa_fncap_st_ind(st), vec![callee, nth(1, pe), nth(2, pe), sym("dyn"), None]))
    } else {
        xa_fncap_dyn_eff_params(callee, tail(eps), from, st)
    }
}

/// Scans `(funcall F a ...)`, `(apply F a ... xs)` or `(spawn F xs)` for a user function F with effect-typed
/// callback parameters: positional arguments get the direct-call typed-effect checks, list-fed ones count as `'dyn`.
pub fn xa_fncap_scan_ho_cb(bn: Val, cbt: Val, args: Val, bnd: Val, rem: Val, funs: Val, st: Val, effctx: Val) -> Val {
    let tn = head(cbt);
    let eps = tail(cbt);
    let rest = tail(args);
    let nrest = xa_list_len(rest);
    let abnd = xa_fncap_noret(bnd, effctx);
    let npos = (if (bn == "funcall") { nrest } else { (if ((bn == "apply") && (nrest > 0)) { (nrest - 1) } else { 0 }) });
    let td = xa_take_drop(rest, npos, None);
    let pr = xa_fncap_scan_eff_args(tn, head(td), 0, eps, abnd, funs, nth(0, effctx), xa_nth_safe(3, effctx), xa_fncap_st_callee(st, tn), xa_push_exprs_with(abnd, rem, tail(td)));
    let st1 = (if (bn == "funcall") { head(pr) } else { xa_fncap_dyn_eff_params(tn, eps, npos, head(pr)) });
    let st2 = if al_truthy(&(xa_fncap_fn_nom_evars_p(tn, nth(0, effctx)))) {
        xa_fncap_st_ind(st1)
    } else {
        st1
    };
    xa_fncap_scan_loop(tail(pr), funs, st2, effctx)
}

/// Pushes only compound expressions and symbols from `xs` paired with `bnd` onto the capability scan stack,
/// skipping inert literals (numbers, strings, `nil`, `t`, floats).
pub fn xa_fncap_push_exprs(bnd: Val, acc: Val, xs: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let x = head(xs);
        xa_fncap_push_exprs(bnd, (if (pairp(x) || symbolp(x)) { cons(cons(x, bnd), acc) } else { acc }), tail(xs))
    }
}

/// Sets `hasu` bit 16 on capability scan state `st` when `nm` names a function with `!unique` parameters in `fidx`.
pub fn xa_fncap_mark_uq_name(st: Val, nm: Val, effctx: Val) -> Val {
    let idx = xa_nth_safe(6, effctx);
    if (idx.is_none() || (idx.len() < 5)) {
        st
    } else {
        let up = al_at(idx, 4);
        if up.is_none() {
            st
        } else if head(up).contains_key(nm) {
            xa_fncap_st_uniq_bit(st, 16)
        } else if (al_truthy(&(xa_str_has_upper_p(nm, 0, nm.len()))) &&
            tail(up).contains_key(string_downcase(nm))) {
            xa_fncap_st_uniq_bit(st, 16)
        } else {
            st
        }
    }
}

/// True when any name in list `nms` matches an entry in string-keyed uniqueness table `up` `(exact-map . low-map)`.
pub fn xa_fncap_names_in_up_p(nms: Val, up: Val) -> Val {
    if nms.is_none() {
        None
    } else {
        let nm = head(nms);
        if (head(up).contains_key(nm) ||
            (al_truthy(&(xa_str_has_upper_p(nm, 0, nm.len()))) &&
                tail(up).contains_key(string_downcase(nm)))) {
            true
        } else {
            xa_fncap_names_in_up_p(tail(nms), up)
        }
    }
}

/// True when any typed-effect argument in `targs` (recursing into `'lamrec`) references a `!unique`-param function in `up`.
pub fn xa_fncap_targs_in_up_p(stk: Val, up: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ta = head(stk);
        let rem = tail(stk);
        let kind = nth(3, ta);
        let aval = nth(4, ta);
        if al_eq(kind, sym("fn")) {
            if (head(up).contains_key(aval) ||
                (al_truthy(&(xa_str_has_upper_p(aval, 0, aval.len()))) &&
                    tail(up).contains_key(string_downcase(aval)))) {
                true
            } else {
                xa_fncap_targs_in_up_p(rem, up)
            }
        } else if al_eq(kind, sym("lamrec")) {
            xa_fncap_targs_in_up_p(xa_append_fast(nth(9, aval), rem), up)
        } else {
            xa_fncap_targs_in_up_p(rem, up)
        }
    }
}

/// Builds a string-keyed `(exact-map . low-map)` of `!unique`-parameter function names from `utbl` for fused scanning.
pub fn xa_fncap_build_upstr_loop(ks: Val, utbl: Val, em: Val, lm: Val) -> Val {
    if ks.is_none() {
        if (em.len() == 0) {
            None
        } else {
            cons(em, lm)
        }
    } else {
        let fn_ = head(ks);
        let uhit = xa_sb_get_val(fn_, utbl);
        if (pairp(uhit) && (!head(uhit).is_none())) {
            xa_fncap_build_upstr_loop(tail(ks), utbl, map_put(em, fn_, true), map_put(lm, string_downcase(fn_), true))
        } else {
            xa_fncap_build_upstr_loop(tail(ks), utbl, em, lm)
        }
    }
}

/// Builds the string-keyed `!unique`-parameter set from `utbl`'s `" ?uq_pfns"` list (falling back to all `utbl` keys).
pub fn xa_fncap_build_upstr(utbl: Val) -> Val {
    if utbl.is_none() {
        None
    } else {
        let pfns = xa_sb_get_val(" ?uq_pfns", utbl);
        if (!pfns.is_none()) {
            xa_fncap_build_upstr_loop(pfns, utbl, HashMap::new(), HashMap::new())
        } else {
            xa_fncap_build_upstr_loop(map_keys(utbl), utbl, HashMap::new(), HashMap::new())
        }
    }
}

/// True when capability summary `rec1` needs uniqueness checking (uses `with-arena`/`__xa_uniq`/unique lambda or
/// references any `!unique`-parameter function via calls, escapes, parallel workers, or typed-effect args).
pub fn xa_fncap_rec_needs_uq_p(rec1: Val, fidx: Val) -> Val {
    let h = nth(9, rec1);
    if (!((h & 17) == 0)) {
        true
    } else if (fidx.is_none() || (fidx.len() < 5) || (al_at(fidx, 4)).is_none()) {
        None
    } else {
        let up = al_at(fidx, 4);
        al_or(
            xa_fncap_names_in_up_p(nth(2, rec1), up),
            || al_or(
                xa_fncap_names_in_up_p(nth(6, rec1), up),
                || (if (!((nth(10, rec1)).is_none())) { xa_fncap_targs_in_up_p(nth(10, rec1), up) } else { None })
            )
        )
    }
}

/// Scans a non-special call form `(hn args...)`, validating `xa-try` thunk arity, higher-order calls,
/// `extern-c` calls, local effect variables, and callee typed-effect arguments.
pub fn xa_fncap_scan_call(hn: Val, args: Val, bnd: Val, rem: Val, funs: Val, st: Val, effctx: Val) -> Val {
    let abnd = if ((xa_nth_safe(4, effctx)).is_none() || al_truthy(&(xa_fncap_ret_ctor_p(hn, bnd)))) {
        bnd
    } else {
        xa_fncap_noret(bnd, effctx)
    };
    let s1 = xa_fncap_push_exprs(abnd, rem, args);
    let st0 = xa_fncap_mark_uq_name(st, hn, effctx);
    let st_2 = if ((hn == "vec-make") || (hn == "__xa_b_vec-make")) {
        xa_fncap_st_uniq_bit(st0, 16)
    } else {
        st0
    };
    if (((hn == "__xa_b_xa-try") ||
            ((hn == "xa-try") &&
                (xa_sb_has_p(hn, bnd)).is_none() &&
                (xa_sb_get_val(hn, funs)).is_none() &&
                (xa_extern_c_p(hn, nth(0, effctx))).is_none())) &&
        pairp(args) &&
        tail(args).is_none() &&
        al_truthy(&(xa_fncap_is_inline_lam_p(head(args)))) &&
        pairp(head(tail(head(args))))) {
        panic!("{}", concat("Type error: xa-try expects a 0-argument thunk, got ", concat(xa_list_len(head(tail(head(args)))).to_string(), "-arg lambda")));
    } else if ((hn == "__xa_par_run") || (hn == "__xa_future")) {
        xa_fncap_scan_ho(xa_fncap_ho_kind(hn), args, bnd, rem, funs, st_2, effctx)
    } else if ((hn == "__xa_par_vec") || (hn == "__xa_par_ref")) {
        xa_fncap_scan_loop(s1, funs, st_2, effctx)
    } else {
        let bh = xa_avl_get(hn, bnd);
        if (!bh.is_none()) {
            let bv = tail(bh);
            if (pairp(bv) && (head(bv) == "eff") && (xa_nth_safe(3, bv)).is_none()) {
                let _evok = xa_fncap_chk_evars_decl(nth(2, bv), nth(2, effctx), nth(1, effctx), concat("calling ", hn));
                let st1 = xa_fncap_st_evars(xa_fncap_st_mask(st_2, nth(1, bv)), nth(2, bv));
                xa_fncap_scan_loop(s1, funs, st1, effctx)
            } else if al_eq(bv, sym("local-lam")) {
                xa_fncap_scan_loop(s1, funs, st_2, effctx)
            } else {
                xa_fncap_scan_loop(s1, funs, xa_fncap_st_ind(st_2), effctx)
            }
        } else if al_truthy(&(xa_extern_c_p(hn, nth(0, effctx)))) {
            xa_fncap_scan_loop(s1, funs, xa_fncap_st_cap(st_2, "ffi"), effctx)
        } else {
            let frec = xa_sb_get_val(hn, funs);
            if (!frec.is_none()) {
                if (xa_list_len(args) == nth(1, frec)) {
                    let st1 = xa_fncap_st_callee(st_2, hn);
                    let idx = xa_nth_safe(6, effctx);
                    let eps = if (!idx.is_none()) {
                        {
                            let epm = al_at(idx, 2);
                            if epm.is_none() {
                                None
                            } else {
                                epm.get(hn)
                            }
                        }
                    } else {
                        xa_fncap_callee_eff_params(hn, nth(0, effctx))
                    };
                    if eps.is_none() {
                        xa_fncap_scan_loop(s1, funs, st1, effctx)
                    } else {
                        let pr = xa_fncap_scan_eff_args(hn, args, 0, eps, abnd, funs, nth(0, effctx), xa_nth_safe(3, effctx), st1, rem);
                        xa_fncap_scan_loop(tail(pr), funs, head(pr), effctx)
                    }
                } else {
                    xa_fncap_scan_loop(s1, funs, xa_fncap_st_ind(st_2), effctx)
                }
            } else {
                let hk = xa_fncap_ho_kind(hn);
                let cbt = if ((hk == 0) || (hk == 3)) {
                    xa_fncap_cb_target(args, bnd, funs, nth(0, effctx))
                } else {
                    None
                };
                if (!cbt.is_none()) {
                    xa_fncap_scan_ho_cb(xa_bi_name(hn), cbt, args, bnd, rem, funs, xa_fncap_st_cap(st_2, xa_fncap_ho_req(hk)), effctx)
                } else if (!hk.is_none()) {
                    xa_fncap_scan_ho(hk, args, bnd, rem, funs, st_2, effctx)
                } else {
                    let bn = xa_bi_name(hn);
                    let s2 = if (((bn == "null") || (bn == "not") || (bn == "functionp")) &&
                            pairp(args) &&
                            tail(args).is_none() &&
                            symbolp(head(args)) &&
                            al_truthy(&(xa_sb_has_p(" ?has_eff_bnd", bnd))) &&
                            (!((xa_fncap_bnd_peff(head(args).to_string(), bnd)).is_none()))) {
                        rem
                    } else {
                        s1
                    };
                    xa_fncap_scan_loop(s2, funs, xa_fncap_st_cap(st_2, xa_op_call_required_cap(hn, args)), effctx)
                }
            }
        }
    }
}

/// Tests whether symbol name `nm` appears in a list of binding symbols `syms`.
pub fn xa_fncap_sym_in_list_p(nm: Val, syms: Val) -> Val {
    if syms.is_none() {
        None
    } else if (symbolp(head(syms)) && (head(syms).to_string() == nm)) {
        true
    } else {
        xa_fncap_sym_in_list_p(nm, tail(syms))
    }
}

/// Counts bindings in `bnds` whose bound variable name equals `nm` to detect duplicate parallel `let` binders.
pub fn xa_fncap_dup_bnd_p(nm: Val, bnds: Val, cnt: Val) -> Val {
    if pairp(bnds).is_none() {
        (cnt > 1)
    } else if (pairp(head(bnds)) &&
        symbolp(xa_mac_bnd_var(head(bnds))) &&
        (xa_mac_bnd_var(head(bnds)).to_string() == nm)) {
        xa_fncap_dup_bnd_p(nm, tail(bnds), (cnt + 1))
    } else {
        xa_fncap_dup_bnd_p(nm, tail(bnds), cnt)
    }
}

/// Tests whether any parameter spec in a lambda's `rawps` carries an explicit `(fn ... eff)` effect annotation.
pub fn xa_fncap_lam_has_eff_param_p(rawps: Val) -> Val {
    if pairp(rawps).is_none() {
        None
    } else if (pairp(head(rawps)) &&
        pairp(tail(head(rawps))) &&
        (!((xa_fncap_rawt_fn_eff(nth(1, head(rawps)))).is_none()))) {
        true
    } else {
        xa_fncap_lam_has_eff_param_p(tail(rawps))
    }
}

/// Pushes every RHS of a `let` binding list onto the direct-call escape-check stack, returning `'bad` on malformed entries.
pub fn xa_fncap_direct_push_let_rhss(bnds: Val, in_lam: Val, stk: Val) -> Val {
    if bnds.is_none() {
        stk
    } else if pairp(bnds).is_none() {
        sym("bad")
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() || pairp(tail(b)).is_none()) {
            sym("bad")
        } else {
            xa_fncap_direct_push_let_rhss(tail(bnds), in_lam, cons(cons(nth(1, b), in_lam), stk))
        }
    }
}

/// Checks whether any binding in a `let` binding list shadows `nm`, returning `'bad` on malformed binding lists.
pub fn xa_fncap_direct_let_shadows_p(bnds: Val, nm: Val) -> Val {
    if bnds.is_none() {
        None
    } else if pairp(bnds).is_none() {
        sym("bad")
    } else if (pairp(head(bnds)).is_none() || symbolp(xa_mac_bnd_var(head(bnds))).is_none()) {
        sym("bad")
    } else if (xa_mac_bnd_var(head(bnds)).to_string() == nm) {
        true
    } else {
        xa_fncap_direct_let_shadows_p(tail(bnds), nm)
    }
}

/// Sequentially pushes `let*` RHSs (and `body` if `nm` is never shadowed) onto the direct-call escape-check stack.
pub fn xa_fncap_direct_push_letstar(bnds: Val, body: Val, nm: Val, in_lam: Val, stk: Val) -> Val {
    if bnds.is_none() {
        xa_push_exprs_with(in_lam, stk, body)
    } else if pairp(bnds).is_none() {
        sym("bad")
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() || pairp(tail(b)).is_none() || symbolp(xa_mac_bnd_var(b)).is_none()) {
            sym("bad")
        } else {
            let s1 = cons(cons(nth(1, b), in_lam), stk);
            if (xa_mac_bnd_var(b).to_string() == nm) {
                s1
            } else {
                xa_fncap_direct_push_letstar(tail(bnds), body, nm, in_lam, s1)
            }
        }
    }
}

/// Pushes all `cond` clause expressions onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
pub fn xa_fncap_direct_push_cond(cls: Val, in_lam: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else if (pairp(cls).is_none() || pairp(head(cls)).is_none() || xa_proper_list_p(head(cls)).is_none()) {
        sym("bad")
    } else {
        xa_fncap_direct_push_cond(tail(cls), in_lam, xa_push_exprs_with(in_lam, stk, head(cls)))
    }
}

/// Pushes all `case` clause bodies (skipping key datums) onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
pub fn xa_fncap_direct_push_case(cls: Val, in_lam: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else if (pairp(cls).is_none() || pairp(head(cls)).is_none() || xa_proper_list_p(head(cls)).is_none()) {
        sym("bad")
    } else {
        xa_fncap_direct_push_case(tail(cls), in_lam, xa_push_exprs_with(in_lam, stk, tail(head(cls))))
    }
}

/// Explicit-stack escape verifier proving local binding `nm` is never mutated, never captured by any nested `lambda`,
/// and never referenced outside direct same-level call head position `(nm arg ...)`.
pub fn xa_fncap_var_direct_loop(stk: Val, nm: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = head(it);
        let in_lam = tail(it);
        if symbolp(expr) {
            if (expr.to_string() == nm) {
                None
            } else {
                xa_fncap_var_direct_loop(rem, nm)
            }
        } else if pairp(expr).is_none() {
            xa_fncap_var_direct_loop(rem, nm)
        } else if xa_proper_list_p(expr).is_none() {
            None
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, expr), nm)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_fncap_var_direct_loop(rem, nm)
                } else if __xar_case_k == sym("let") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        None
                    } else {
                        let s1 = xa_fncap_direct_push_let_rhss(head(args), in_lam, rem);
                        let sh = xa_fncap_direct_let_shadows_p(head(args), nm);
                        if (al_eq(s1, sym("bad")) || al_eq(sh, sym("bad"))) {
                            None
                        } else {
                            xa_fncap_var_direct_loop((if al_truthy(&(sh)) { s1 } else { xa_push_exprs_with(in_lam, s1, tail(args)) }), nm)
                        }
                    }
                } else if __xar_case_k == sym("let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        None
                    } else {
                        let s1 = xa_fncap_direct_push_letstar(head(args), tail(args), nm, in_lam, rem);
                        if al_eq(s1, sym("bad")) {
                            None
                        } else {
                            xa_fncap_var_direct_loop(s1, nm)
                        }
                    }
                } else if __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        pairp(tail(tail(args))).is_none() ||
                        xa_proper_list_p(head(args)).is_none()) {
                        None
                    } else {
                        let sh = xa_fncap_sym_in_list_p(nm, xa_pure_param_names(head(args), None));
                        let s1 = cons(
                            cons(nth(1, args), in_lam),
                            (if al_truthy(&(sh)) { rem } else { xa_push_exprs_with(in_lam, rem, tail(tail(args))) })
                        );
                        xa_fncap_var_direct_loop(s1, nm)
                    }
                } else if __xar_case_k == sym("lambda") {
                    if pairp(args).is_none() {
                        None
                    } else {
                        let lh = xa_parse_lambda_hdr(args);
                        if al_truthy(&(xa_fncap_sym_in_list_p(nm, nth(1, lh)))) {
                            xa_fncap_var_direct_loop(rem, nm)
                        } else {
                            xa_fncap_var_direct_loop(xa_push_exprs_with(true, rem, nth(4, lh)), nm)
                        }
                    }
                } else if __xar_case_k == sym("cond") {
                    let s1 = xa_fncap_direct_push_cond(args, in_lam, rem);
                    if al_eq(s1, sym("bad")) {
                        None
                    } else {
                        xa_fncap_var_direct_loop(s1, nm)
                    }
                } else if __xar_case_k == sym("case") {
                    if pairp(args).is_none() {
                        None
                    } else {
                        let s1 = xa_fncap_direct_push_case(tail(args), in_lam, cons(cons(head(args), in_lam), rem));
                        if al_eq(s1, sym("bad")) {
                            None
                        } else {
                            xa_fncap_var_direct_loop(s1, nm)
                        }
                    }
                } else if __xar_case_k == sym("if") || __xar_case_k == sym("and") || __xar_case_k == sym("or") || __xar_case_k == sym("progn") || __xar_case_k == sym("catch-return") || __xar_case_k == sym("return-val") || __xar_case_k == sym("values") || __xar_case_k == sym("with-arena") {
                    xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)
                } else {
                    let hn = hd.to_string();
                    if (hn == "__xa_vec_lit") {
                        xa_fncap_var_direct_loop(rem, nm)
                    } else if (hn == "__xa_setq") {
                        if (pairp(args).is_none() || pairp(tail(args)).is_none() || symbolp(head(args)).is_none()) {
                            None
                        } else if (head(args).to_string() == nm) {
                            None
                        } else {
                            xa_fncap_var_direct_loop(cons(cons(nth(1, args), in_lam), rem), nm)
                        }
                    } else if (hn == "__xa_uniq") {
                        if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                            None
                        } else {
                            xa_fncap_var_direct_loop(cons(cons(nth(1, args), in_lam), rem), nm)
                        }
                    } else if (hn == "__xa_while") {
                        xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)
                    } else if (hn == nm) {
                        if al_truthy(&(in_lam)) {
                            None
                        } else {
                            xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)
                        }
                    } else {
                        xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm)
                    }
                }
            }
        }
    }
}

/// Processes parallel `let` bindings for `xa-fncap-scan-loop`: inlines non-escaping local lambda bodies directly into
/// the enclosing scan state (binding `'local-lam` in `nbnd`) so direct calls require no `!dyn`. An initializer is
/// scanned outside return position, and a name bound to an effect-tracked projection keeps that status.
pub fn xa_fncap_scan_let_bnds(bnds: Val, allb: Val, body: Val, obnd: Val, nbnd: Val, funs: Val, st: Val, stk: Val, effctx: Val) -> Val {
    if pairp(bnds).is_none() {
        vec![nbnd, st, stk]
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() || pairp(tail(b)).is_none()) {
            xa_fncap_scan_let_bnds(tail(bnds), allb, body, obnd, nbnd, funs, st, stk, effctx)
        } else {
            let v0 = head(b);
            let rhs = nth(1, b);
            let nm = xa_mac_bnd_var(b).to_string();
            if (symbolp(v0) &&
                (!v0.is_none()) &&
                tail(tail(b)).is_none() &&
                al_truthy(&(xa_fncap_is_inline_lam_p(rhs))) &&
                (xa_fncap_dup_bnd_p(nm, allb, 0)).is_none() &&
                al_truthy(&({
                    let lh = xa_parse_lambda_hdr(tail(rhs));
                    if (xa_fncap_lam_has_eff_param_p(nth(0, lh))).is_none() {
                        xa_fncap_var_direct_loop(xa_push_exprs_with(None, None, body), nm)
                    } else {
                        None
                    }
                }))) {
                let lh = xa_parse_lambda_hdr(tail(rhs));
                let lbnd = xa_fncap_bind_lam_params(nth(0, lh), xa_fncap_noret(obnd, effctx));
                let st1 = (if al_truthy(&(xa_uq_ps_has_uniq_p(nth(0, lh)))) { xa_fncap_st_uniq(st) } else { st });
                let st2 = xa_fncap_st_uniq_bit(st1, if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
                    10
                } else {
                    8
                });
                let stk1 = xa_push_exprs_with(lbnd, stk, nth(4, lh));
                xa_fncap_scan_let_bnds(tail(bnds), allb, body, obnd, xa_avl_put(nm, sym("local-lam"), nbnd), funs, st2, stk1, effctx)
            } else {
                xa_fncap_scan_let_bnds(tail(bnds), allb, body, obnd, xa_fncap_put_bnd(nm, xa_fncap_let_bnd_val(b, rhs, obnd, funs, effctx), nbnd), funs, st, cons(cons(rhs, xa_fncap_noret(obnd, effctx)), stk), effctx)
            }
        }
    }
}

/// Processes sequential `let*` bindings for `xa-fncap-scan-loop`, inlining non-escaping local lambda bodies directly
/// into the enclosing scan state (binding `'local-lam`) when remaining bindings and body only direct-call it.
pub fn xa_fncap_scan_letstar_bnds(bnds: Val, body: Val, cbnd: Val, funs: Val, st: Val, stk: Val, effctx: Val) -> Val {
    if pairp(bnds).is_none() {
        vec![cbnd, st, stk]
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() || pairp(tail(b)).is_none()) {
            xa_fncap_scan_letstar_bnds(tail(bnds), body, cbnd, funs, st, stk, effctx)
        } else {
            let v0 = head(b);
            let rhs = nth(1, b);
            let nm = xa_mac_bnd_var(b).to_string();
            let tail_2 = tail(bnds);
            if (symbolp(v0) &&
                (!v0.is_none()) &&
                tail(tail(b)).is_none() &&
                al_truthy(&(xa_fncap_is_inline_lam_p(rhs))) &&
                al_truthy(&({
                    let lh = xa_parse_lambda_hdr(tail(rhs));
                    if (xa_fncap_lam_has_eff_param_p(nth(0, lh))).is_none() {
                        {
                            let s0 = xa_fncap_direct_push_letstar(tail_2, body, nm, None, None);
                            (if (!(al_eq(s0, sym("bad")))) { xa_fncap_var_direct_loop(s0, nm) } else { None })
                        }
                    } else {
                        None
                    }
                }))) {
                let lh = xa_parse_lambda_hdr(tail(rhs));
                let lbnd = xa_fncap_bind_lam_params(nth(0, lh), xa_fncap_noret(cbnd, effctx));
                let st1 = (if al_truthy(&(xa_uq_ps_has_uniq_p(nth(0, lh)))) { xa_fncap_st_uniq(st) } else { st });
                let st2 = xa_fncap_st_uniq_bit(st1, if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
                    10
                } else {
                    8
                });
                let stk1 = xa_push_exprs_with(lbnd, stk, nth(4, lh));
                xa_fncap_scan_letstar_bnds(tail_2, body, xa_avl_put(nm, sym("local-lam"), cbnd), funs, st2, stk1, effctx)
            } else {
                xa_fncap_scan_letstar_bnds(tail_2, body, xa_fncap_put_bnd(nm, xa_fncap_let_bnd_val(b, rhs, cbnd, funs, effctx), cbnd), funs, st, cons(cons(rhs, xa_fncap_noret(cbnd, effctx)), stk), effctx)
            }
        }
    }
}

/// Pushes a sequential expression list onto `stk`, marking every non-final expression outside return position (`?noret`).
pub fn xa_fncap_push_seq(bnd: Val, stk: Val, exprs: Val, effctx: Val) -> Val {
    if ((xa_nth_safe(4, effctx)).is_none() || al_truthy(&(xa_sb_has_p(" ?noret", bnd)))) {
        xa_push_exprs_with(bnd, stk, exprs)
    } else {
        xa_fncap_push_body_loop(bnd, xa_fncap_noret(bnd, effctx), exprs, stk)
    }
}

/// Pushes `cond` clauses onto `stk`: a body-less clause `(test)` returns `test` (keeps `bnd`); otherwise `test` and
/// non-final body expressions are marked outside return position (`?noret`).
pub fn xa_fncap_push_cond_ret(cls: Val, bnd: Val, stk: Val, effctx: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        let s1 = if pairp(cl) {
            if tail(cl).is_none() {
                cons(cons(head(cl), bnd), stk)
            } else {
                cons(cons(head(cl), xa_fncap_noret(bnd, effctx)), xa_fncap_push_seq(bnd, stk, tail(cl), effctx))
            }
        } else {
            stk
        };
        xa_fncap_push_cond_ret(tail(cls), bnd, s1, effctx)
    }
}

/// Pushes `case` clause bodies onto `stk`, marking non-final body expressions outside return position (`?noret`).
pub fn xa_fncap_push_case_ret(cls: Val, bnd: Val, stk: Val, effctx: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        let s1 = (if pairp(cl) { xa_fncap_push_seq(bnd, stk, tail(cl), effctx) } else { stk });
        xa_fncap_push_case_ret(tail(cls), bnd, s1, effctx)
    }
}

/// Pushes an `if` form's test (outside return position, skipped when testing an effect-tracked param) and branches.
pub fn xa_fncap_push_if_ret(args: Val, bnd: Val, stk: Val, effctx: Val) -> Val {
    if pairp(args).is_none() {
        stk
    } else {
        let skip_test = if symbolp(head(args)) {
            if al_truthy(&(xa_sb_has_p(" ?has_eff_bnd", bnd))) {
                (!((xa_fncap_bnd_peff(head(args).to_string(), bnd)).is_none()))
            } else {
                None
            }
        } else {
            None
        };
        if al_truthy(&(skip_test)) {
            xa_fncap_push_exprs(bnd, stk, tail(args))
        } else {
            cons(cons(head(args), xa_fncap_noret(bnd, effctx)), xa_fncap_push_exprs(bnd, stk, tail(args)))
        }
    }
}

/// Component types of a declared `(values T0 T1 ...)` return type, or `nil` for any other return type.
pub fn xa_fncap_values_comps(rawret: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_proper_list_p(rawret))) &&
        symbolp(head(rawret)) &&
        (string_downcase(head(rawret).to_string()) == "values")) {
        tail(rawret)
    } else {
        None
    }
}

/// Pushes the operands of a `(values ...)`, keeping return-position status only on the components whose
/// declared return-type slot publishes an effect variable. C2 hid an effectful callback in the `(vec any)`
/// component of a `(values (Box !e) (vec any))` return, which publishes none and must not be covered.
pub fn xa_fncap_push_values_loop(args: Val, idx: Val, comps: Val, bnd: Val, nbnd: Val, stk: Val) -> Val {
    if pairp(args).is_none() {
        stk
    } else {
        xa_fncap_push_values_loop(tail(args), (idx + 1), comps, bnd, nbnd, cons(
            cons(
                head(args),
                (if (xa_fncap_rawt_evars(vec![xa_nth_safe(idx, comps)], None)).is_none() { nbnd } else { bnd })
            ),
            stk
        ))
    }
}

/// Entry point of `xa-fncap-push-values-loop`, skipped when the function publishes no effect variable at all.
pub fn xa_fncap_push_values(args: Val, bnd: Val, rem: Val, effctx: Val) -> Val {
    if (xa_nth_safe(4, effctx)).is_none() {
        xa_push_exprs_with(bnd, rem, args)
    } else {
        xa_fncap_push_values_loop(args, 0, xa_fncap_values_comps(xa_nth_safe(5, effctx)), bnd, xa_fncap_noret(bnd, effctx), rem)
    }
}

/// Explicit-stack per-function capability/effect scanner tracking caps, callees, escapes (escaping `!e` callbacks need
/// `!e` declared), parallel workers, typed-effect args, and `!T`/typed binders (alias-expanded `!` binders rejected).
pub fn xa_fncap_scan_loop(stk: Val, funs: Val, st: Val, effctx: Val) -> Val {
    if stk.is_none() {
        st
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = head(it);
        let bnd = tail(it);
        if symbolp(expr) {
            let nm = expr.to_string();
            let bh = xa_avl_get(nm, bnd);
            if bh.is_none() {
                if (((nm.len() > 0) && (al_at(nm, 0) == 95) && ((nm == "__xa_par_run") || (nm == "__xa_future"))) ||
                    al_eq(expr, sym("pmap")) ||
                    al_eq(expr, sym("pmap-vec")) ||
                    al_eq(expr, sym("pfold"))) {
                    panic!("{}", concat("Capability error: ", concat(nm, " cannot be used as first-class value (worker purity requires direct call)")));
                } else {
                    let st0 = xa_fncap_mark_uq_name(st, nm, effctx);
                    let rc = (if al_truthy(&(xa_extern_c_p(nm, nth(0, effctx)))) { "ffi" } else { xa_op_required_cap(nm) });
                    if (!rc.is_none()) {
                        xa_fncap_scan_loop(rem, funs, xa_fncap_st_escbi(st0, nm, rc), effctx)
                    } else if al_truthy(&(xa_sb_has_p(nm, funs))) {
                        xa_fncap_scan_loop(rem, funs, xa_fncap_st_escfn(st0, nm), effctx)
                    } else {
                        xa_fncap_scan_loop(rem, funs, st0, effctx)
                    }
                }
            } else if (xa_sb_has_p(" ?has_eff_bnd", bnd)).is_none() {
                xa_fncap_scan_loop(rem, funs, st, effctx)
            } else {
                let bv = tail(bh);
                if (pairp(bv) &&
                    (head(bv) == "eff") &&
                    (xa_nth_safe(3, bv)).is_none() &&
                    ((!(nth(1, bv) == 0)) || (!((nth(2, bv)).is_none())))) {
                    let _evok = xa_fncap_chk_evars_decl(nth(2, bv), nth(2, effctx), nth(1, effctx), concat("escaping ", nm));
                    let retok = if (xa_sb_has_p(" ?noret", bnd)).is_none() {
                        xa_fncap_evars_all_in_p(nth(2, bv), xa_nth_safe(4, effctx))
                    } else {
                        None
                    };
                    let st1 = xa_fncap_st_evars(xa_fncap_st_mask(st, nth(1, bv)), nth(2, bv));
                    xa_fncap_scan_loop(rem, funs, (if (!(nth(1, bv) == 0)) { xa_fncap_st_escpv(st1, nm, head(xa_mask_to_caps(nth(1, bv)))) } else { (if al_truthy(&(retok)) { st1 } else { xa_fncap_st_escpv(st1, nm, "dyn") }) }), effctx)
                } else {
                    xa_fncap_scan_loop(rem, funs, st, effctx)
                }
            }
        } else if pairp(expr).is_none() {
            xa_fncap_scan_loop(rem, funs, st, effctx)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_fncap_scan_loop(xa_push_exprs_with(bnd, rem, expr), funs, xa_fncap_st_ind(st), effctx)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_fncap_scan_loop(rem, funs, st, effctx)
                } else if __xar_case_k == sym("let") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_fncap_scan_loop(rem, funs, st, effctx)
                    } else {
                        let bnds = head(args);
                        let body = tail(args);
                        let lr = xa_fncap_scan_let_bnds(bnds, bnds, body, bnd, bnd, funs, st, rem, effctx);
                        xa_fncap_scan_loop(xa_fncap_push_seq(nth(0, lr), nth(2, lr), body, effctx), funs, nth(1, lr), effctx)
                    }
                } else if __xar_case_k == sym("let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_fncap_scan_loop(rem, funs, st, effctx)
                    } else {
                        let body = tail(args);
                        let lr = xa_fncap_scan_letstar_bnds(head(args), body, bnd, funs, st, rem, effctx);
                        xa_fncap_scan_loop(xa_fncap_push_seq(nth(0, lr), nth(2, lr), body, effctx), funs, nth(1, lr), effctx)
                    }
                } else if __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                        xa_fncap_scan_loop(rem, funs, st, effctx)
                    } else {
                        let _uqok = xa_chk_binder_uniq_loop(head(args));
                        let _nvok = xa_chk_binder_not_values_loop(head(args));
                        let nbnd = xa_sym_set_add_list(xa_pure_param_names(head(args), None), bnd);
                        let st1 = if al_truthy(&(xa_pure_typed_binder_p(head(args)))) {
                            xa_fncap_st_uniq_bit(st, 10)
                        } else {
                            st
                        };
                        let s1 = cons(
                            cons(nth(1, args), xa_fncap_noret(bnd, effctx)),
                            xa_fncap_push_seq(nbnd, rem, tail(tail(args)), effctx)
                        );
                        xa_fncap_scan_loop(s1, funs, st1, effctx)
                    }
                } else if __xar_case_k == sym("lambda") {
                    if pairp(args).is_none() {
                        xa_fncap_scan_loop(rem, funs, st, effctx)
                    } else {
                        let lh = xa_parse_lambda_hdr(args);
                        let _rtok = if (al_truthy(&(nth(2, lh))) && al_truthy(&(xa_lam_ret_has_uniq_p(nth(3, lh))))) {
                            panic!("{}", "Type error: uniqueness annotation ! is not supported in lambda return type")
                        } else {
                            true
                        };
                        let _lhok = xa_chk_lam_hdr_types(lh);
                        let nbnd = xa_sym_set_add_list(nth(1, lh), bnd);
                        let st1 = (if al_truthy(&(xa_uq_ps_has_uniq_p(nth(0, lh)))) { xa_fncap_st_uniq(st) } else { st });
                        let st2 = xa_fncap_st_uniq_bit(st1, if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
                            10
                        } else {
                            8
                        });
                        xa_fncap_scan_loop(rem, funs, xa_fncap_st_esclam(st2, nbnd, nth(4, lh)), effctx)
                    }
                } else if __xar_case_k == sym("cond") {
                    xa_fncap_scan_loop(xa_fncap_push_cond_ret(args, bnd, rem, effctx), funs, st, effctx)
                } else if __xar_case_k == sym("case") {
                    if pairp(args).is_none() {
                        xa_fncap_scan_loop(rem, funs, st, effctx)
                    } else {
                        let s1 = cons(cons(head(args), xa_fncap_noret(bnd, effctx)), rem);
                        xa_fncap_scan_loop(xa_fncap_push_case_ret(tail(args), bnd, s1, effctx), funs, st, effctx)
                    }
                } else if __xar_case_k == sym("if") {
                    xa_fncap_scan_loop(xa_fncap_push_if_ret(args, bnd, rem, effctx), funs, st, effctx)
                } else if __xar_case_k == sym("and") || __xar_case_k == sym("progn") || __xar_case_k == sym("catch-return") {
                    xa_fncap_scan_loop(xa_fncap_push_seq(bnd, rem, args, effctx), funs, st, effctx)
                } else if __xar_case_k == sym("or") {
                    xa_fncap_scan_loop(xa_fncap_push_exprs(bnd, rem, args), funs, st, effctx)
                } else if __xar_case_k == sym("return-val") {
                    xa_fncap_scan_loop(xa_fncap_push_exprs(xa_fncap_noret(bnd, effctx), rem, args), funs, st, effctx)
                } else if __xar_case_k == sym("values") {
                    xa_fncap_scan_loop(xa_fncap_push_values(args, bnd, rem, effctx), funs, st, effctx)
                } else if __xar_case_k == sym("with-arena") {
                    xa_fncap_scan_loop(xa_fncap_push_seq(bnd, rem, args, effctx), funs, xa_fncap_st_uniq(st), effctx)
                } else {
                    let hn = hd.to_string();
                    if ((hn.len() > 0) && (al_at(hn, 0) == 95)) {
                        if (hn == "__xa_vec_lit") {
                            xa_fncap_scan_loop(rem, funs, st, effctx)
                        } else if (hn == "__xa_setq") {
                            let s1 = if pairp(tail(args)) {
                                cons(cons(nth(1, args), xa_fncap_noret(bnd, effctx)), rem)
                            } else {
                                rem
                            };
                            xa_fncap_scan_loop(s1, funs, xa_fncap_st_uniq_bit(st, 4), effctx)
                        } else if (al_truthy(&(xa_nt_cast_head_p(hn))) && pairp(tail(args))) {
                            xa_fncap_scan_loop(cons(cons(nth(1, args), bnd), rem), funs, st, effctx)
                        } else if (hn == "__xa_uniq") {
                            let s1 = (if pairp(tail(args)) { cons(cons(nth(1, args), bnd), rem) } else { rem });
                            let b1 = (if (pairp(args) && (!head(args).is_none())) { 1 } else { 0 });
                            let b2 = (if (pairp(tail(args)) && pairp(tail(tail(args)))) { 2 } else { 0 });
                            let bits = (8 | (b1 | b2));
                            let st1 = xa_fncap_st_uniq_bit(st, bits);
                            xa_fncap_scan_loop(s1, funs, st1, effctx)
                        } else if (hn == "__xa_while") {
                            xa_fncap_scan_loop(xa_push_exprs_with(xa_fncap_noret(bnd, effctx), rem, args), funs, st, effctx)
                        } else {
                            xa_fncap_scan_call(hn, args, bnd, rem, funs, st, effctx)
                        }
                    } else {
                        xa_fncap_scan_call(hn, args, bnd, rem, funs, st, effctx)
                    }
                }
            }
        }
    }
}

/// Extracts `'lam` payload `(nbnd lbody)` entries from `targs` onto `acc` for transitive worklist scanning.
pub fn xa_fncap_targs_lams(targs: Val, acc: Val) -> Val {
    if targs.is_none() {
        acc
    } else {
        let ta = head(targs);
        xa_fncap_targs_lams(tail(targs), (if al_eq(nth(3, ta), sym("lam")) { cons(nth(4, ta), acc) } else { acc }))
    }
}

/// Bitwise-ORs required capability masks of escaping effectful builtins from typed-effect callbacks into `mask`;
/// a name an `(extern-c ...)` of the module binds (`stypes`) is a foreign function, charged `!ffi`.
pub fn xa_fncap_escbis_mask(escbis: Val, stypes: Val, mask: Val) -> Val {
    if escbis.is_none() {
        mask
    } else {
        let rc = if al_truthy(&(xa_extern_c_p(head(escbis), stypes))) {
            "ffi"
        } else {
            xa_op_required_cap(head(escbis))
        };
        xa_fncap_escbis_mask(tail(escbis), stypes, (if rc.is_none() { mask } else { (mask | xa_cap_one_mask(rc)) }))
    }
}

/// Explicit-worklist analyzer computing transitive caps, indirection, escaping/worker refs, nested typed-effect
/// args, invoked effect variables, and nested escaping lambdas of an escaping or worker lambda.
pub fn xa_fncap_analyze_lam_work(work: Val, funs: Val, caps: Val, ind: Val, effesc: Val, callist: Val, escfns: Val, pmapfns: Val, pmaplams: Val, escbis: Val, hasu: Val, targs: Val, evars: Val, esclams: Val, effctx: Val) -> Val {
    if work.is_none() {
        vec![caps, ind, effesc, callist, escfns, pmapfns, pmaplams, escbis, hasu, targs, evars, esclams]
    } else {
        let lam = head(work);
        let nbnd = nth(0, lam);
        let lbody = nth(1, lam);
        let lst = xa_fncap_scan_loop(xa_push_exprs_with(nbnd, None, lbody), funs, xa_fncap_st_new(0), effctx);
        let nwork0 = xa_append_fast(nth(6, lst), tail(work));
        let nwork = xa_fncap_targs_lams(nth(11, lst), nwork0);
        xa_fncap_analyze_lam_work(nwork, funs, (nth(0, lst) | caps), (if al_truthy(&(ind)) { ind } else { nth(3, lst) }), (if al_truthy(&(effesc)) { effesc } else { nth(4, lst) }), xa_fncap_union_caps(nth(2, lst), callist), xa_fncap_union_caps(nth(5, lst), escfns), xa_fncap_union_caps(nth(7, lst), pmapfns), xa_append_fast(nth(8, lst), pmaplams), xa_fncap_union_caps(nth(9, lst), escbis), (hasu | nth(10, lst)), xa_append_fast(nth(11, lst), targs), xa_fncap_union_caps(nth(12, lst), evars), xa_append_fast(nth(6, lst), esclams), effctx)
    }
}

/// Analyzes all typed-effect call-site arguments (`'lam` entries scanned into `'lamrec` records that keep slot 5, the
/// container-expansion flag `xa-fncap-targs-cont-ee-p` reads), propagating worker-purity targets, indirection, `hasu`,
/// and nested escaping closures/fns/builtins while keeping outer callbacks out of `esclams`.
pub fn xa_fncap_analyze_targs_loop(todo: Val, funs: Val, effctx: Val, ind: Val, effesc: Val, escfns: Val, pmapfns: Val, pmaplams: Val, escbis: Val, hasu: Val, esclams: Val, acc: Val) -> Val {
    if todo.is_none() {
        vec![ind, pmapfns, pmaplams, hasu, reverse(acc), effesc, escfns, escbis, esclams]
    } else {
        let ta = head(todo);
        let kind = nth(3, ta);
        if al_eq(kind, sym("lam")) {
            let lr = xa_fncap_analyze_lam_work(vec![nth(4, ta)], funs, 0, None, None, None, None, None, None, None, 0, None, None, None, effctx);
            let ntodo = xa_append_fast(nth(9, lr), tail(todo));
            let nta = vec![nth(0, ta), nth(1, ta), nth(2, ta), sym("lamrec"), lr, xa_nth_safe(5, ta)];
            xa_fncap_analyze_targs_loop(ntodo, funs, effctx, (if al_truthy(&(ind)) { ind } else { nth(1, lr) }), (if al_truthy(&(effesc)) { effesc } else { nth(2, lr) }), xa_fncap_union_caps(nth(4, lr), escfns), xa_fncap_union_caps(nth(5, lr), pmapfns), xa_append_fast(nth(6, lr), pmaplams), xa_fncap_union_caps(nth(7, lr), escbis), (hasu | nth(8, lr)), xa_append_fast(nth(11, lr), esclams), cons(nta, acc))
        } else {
            xa_fncap_analyze_targs_loop(tail(todo), funs, effctx, ind, effesc, escfns, pmapfns, pmaplams, escbis, hasu, esclams, cons(ta, acc))
        }
    }
}

/// Analyzes a list of captured lambdas individually (including nested typed-effect call args) and aggregates
/// their combined capabilities, dependencies, uniqueness flags, and analyzed typed-effect arguments.
pub fn xa_fncap_analyze_lams(lams: Val, funs: Val, caps: Val, ind: Val, callist: Val, escfns: Val, pmapfns: Val, pmaplams: Val, hasu: Val, targs: Val, effctx: Val, acc: Val) -> Val {
    if lams.is_none() {
        vec![caps, ind, callist, escfns, pmapfns, pmaplams, hasu, reverse(acc), targs]
    } else {
        let r0 = xa_fncap_analyze_lam_work(vec![head(lams)], funs, 0, None, None, None, None, None, None, None, 0, None, None, None, effctx);
        let tr = if (nth(9, r0)).is_none() {
            vec![None, None, None, 0, None, None, None, None, None]
        } else {
            xa_fncap_analyze_targs_loop(nth(9, r0), funs, effctx, None, None, None, None, None, None, 0, None, None)
        };
        let atargs = nth(4, tr);
        let r = vec![
            nth(0, r0),
            al_or(nth(1, r0), || nth(0, tr)),
            al_or(nth(2, r0), || nth(5, tr)),
            nth(3, r0),
            xa_fncap_union_caps(nth(6, tr), nth(4, r0)),
            xa_fncap_union_caps(nth(1, tr), nth(5, r0)),
            xa_append_fast(nth(2, tr), nth(6, r0)),
            xa_fncap_union_caps(nth(7, tr), nth(7, r0)),
            (nth(8, r0) | nth(3, tr)),
            atargs,
            nth(10, r0)
        ];
        xa_fncap_analyze_lams(tail(lams), funs, (nth(0, r) | caps), (if al_truthy(&(ind)) { ind } else { nth(1, r) }), xa_fncap_union_caps(nth(3, r), callist), xa_fncap_union_caps(nth(4, r), escfns), xa_fncap_union_caps(nth(5, r), pmapfns), xa_append_fast(nth(6, r), pmaplams), (hasu | nth(8, r)), xa_append_fast(atargs, targs), effctx, cons(r, acc))
    }
}

/// Tests whether any callee dependency is an external declaration lacking `.xao2` capability metadata
/// (forcing conservative `ind`).
pub fn xa_fncap_has_unknown_ext_p(deps: Val, funs: Val, globs: Val) -> Val {
    if deps.is_none() {
        None
    } else {
        let d = head(deps);
        let frec = xa_sb_get_val(d, funs);
        if ((!frec.is_none()) && (nth(3, frec)).is_none() && (xa_fncap_ext_lookup(d, globs)).is_none()) {
            true
        } else {
            xa_fncap_has_unknown_ext_p(tail(deps), funs, globs)
        }
    }
}

/// Transitively analyzes nested parallel-worker lambdas discovered inside outer parallel workers,
/// preserving all nested typed-effect arguments for capability propagation and checking.
pub fn xa_fncap_collect_plams_loop(todo: Val, funs: Val, ind: Val, pmapfns: Val, pelams: Val, hasu: Val, ptargs: Val, effctx: Val) -> Val {
    if todo.is_none() {
        vec![ind, pmapfns, pelams, hasu, ptargs]
    } else {
        let pr = xa_fncap_analyze_lams(todo, funs, 0, None, None, None, None, None, 0, None, effctx, None);
        xa_fncap_collect_plams_loop(nth(5, pr), funs, (if al_truthy(&(ind)) { ind } else { nth(1, pr) }), xa_fncap_union_caps(nth(4, pr), pmapfns), xa_append_fast(nth(7, pr), pelams), (hasu | nth(6, pr)), xa_append_fast(nth(8, pr), ptargs), effctx)
    }
}

/// Pushes a function body onto the scan stack, marking every form but the last as outside return position:
/// only the value the function actually returns is published by its declared return type, so a callback
/// escaping into an earlier statement is not covered by the return type's effect variables.
pub fn xa_fncap_push_body_loop(bnd: Val, nbnd: Val, exprs: Val, acc: Val) -> Val {
    if pairp(exprs).is_none() {
        acc
    } else if pairp(tail(exprs)).is_none() {
        cons(cons(head(exprs), bnd), acc)
    } else {
        xa_fncap_push_body_loop(bnd, nbnd, tail(exprs), cons(cons(head(exprs), nbnd), acc))
    }
}

/// Entry point of `xa-fncap-push-body-loop`, skipped entirely when the function publishes no effect
/// variable in its return type (then no escape is ever covered and the marker would only cost work).
pub fn xa_fncap_push_body(bnd: Val, exprs: Val, effctx: Val) -> Val {
    if (xa_nth_safe(4, effctx)).is_none() {
        xa_push_exprs_with(bnd, None, exprs)
    } else {
        xa_fncap_push_body_loop(bnd, xa_fncap_noret(bnd, effctx), exprs, None)
    }
}

/// Scans an expression list and all nested escaping/worker/typed-effect lambdas into an 11-slot function capability summary record.
pub fn xa_fncap_scan_exprs(exprs: Val, bnd0: Val, funs: Val, globs: Val, effctx: Val) -> Val {
    let st0 = xa_fncap_scan_loop(xa_fncap_push_body(bnd0, exprs, effctx), funs, xa_fncap_st_new(0), effctx);
    if ((nth(6, st0)).is_none() && (nth(8, st0)).is_none() && (nth(11, st0)).is_none()) {
        let prop0 = xa_fncap_union_caps(xa_trdyn_drop_thunks(nth(5, st0), None), nth(2, st0));
        let own_ind = xa_fncap_ind_join(nth(3, st0), (if al_truthy(&(xa_fncap_has_unknown_ext_p(prop0, funs, globs))) { true } else { None }));
        vec![
            nth(0, st0),
            own_ind,
            prop0,
            nth(4, st0),
            nth(5, st0),
            None,
            nth(7, st0),
            None,
            nth(9, st0),
            nth(10, st0),
            None
        ]
    } else {
        let tr = xa_fncap_analyze_targs_loop(nth(11, st0), funs, effctx, None, None, None, None, None, None, 0, None, None);
        let all_elam_raw = xa_append_fast(nth(8, tr), nth(6, st0));
        let er = xa_fncap_analyze_lams(all_elam_raw, funs, 0, None, None, None, None, None, 0, None, effctx, None);
        let all_plams = xa_append_fast(nth(2, tr), xa_append_fast(nth(8, st0), nth(5, er)));
        let pr = xa_fncap_collect_plams_loop(all_plams, funs, None, None, None, 0, None, effctx);
        let all_targs = xa_append_fast(nth(4, tr), xa_append_fast(nth(8, er), nth(4, pr)));
        let all_effesc = al_or(nth(4, st0), || nth(5, tr));
        let all_escfns = xa_fncap_union_caps(nth(6, tr), nth(5, st0));
        let all_escbis = xa_fncap_union_caps(nth(7, tr), nth(9, st0));
        let prop0 = xa_fncap_union_caps(xa_trdyn_drop_thunks(nth(3, er), None), xa_fncap_union_caps(nth(2, er), xa_fncap_union_caps(xa_trdyn_drop_thunks(all_escfns, None), nth(2, st0))));
        let own_ind = xa_fncap_ind_join(nth(3, st0), xa_fncap_ind_join(nth(1, er), xa_fncap_ind_join(nth(0, tr), xa_fncap_ind_join(nth(0, pr), (if al_truthy(&(xa_fncap_has_unknown_ext_p(prop0, funs, globs))) { true } else { None })))));
        let caps0 = (xa_fncap_escbis_mask(nth(7, tr), nth(0, effctx), 0) | (nth(0, er) | nth(0, st0)));
        let all_pfns = xa_fncap_union_caps(nth(1, tr), xa_fncap_union_caps(nth(1, pr), xa_fncap_union_caps(nth(4, er), nth(7, st0))));
        let hasu = (nth(10, st0) | (nth(6, er) | (nth(3, tr) | nth(3, pr))));
        vec![
            caps0,
            own_ind,
            prop0,
            all_effesc,
            all_escfns,
            nth(7, er),
            all_pfns,
            nth(2, pr),
            all_escbis,
            hasu,
            all_targs
        ]
    }
}

/// Collects every effect variable a raw type expression mentions, so an escaping effect-polymorphic value
/// is allowed exactly when the function's declared return type publishes that effect to its caller.
pub fn xa_fncap_rawt_evars(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let ev = xa_eff_token_name(x);
            xa_fncap_rawt_evars(rem, (if stringp(ev) { xa_fncap_add_cap(ev, acc) } else { acc }))
        } else if pairp(x) {
            xa_fncap_rawt_evars(cons(head(x), cons(tail(x), rem)), acc)
        } else {
            xa_fncap_rawt_evars(rem, acc)
        }
    }
}

/// Early-out predicate testing whether a raw type expression tree contains any `!e` effect variable token.
pub fn xa_fncap_rawt_has_evar_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if stringp(xa_eff_token_name(x)) {
                true
            } else {
                xa_fncap_rawt_has_evar_p(rem)
            }
        } else if pairp(x) {
            xa_fncap_rawt_has_evar_p(cons(head(x), cons(tail(x), rem)))
        } else {
            xa_fncap_rawt_has_evar_p(rem)
        }
    }
}

/// True when any element of a raw parameter type list is a compound list (only compound types can carry `(fn ... eff)`).
pub fn xa_fncap_rawps_has_pair_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if pairp(head(ps)) {
        true
    } else {
        xa_fncap_rawps_has_pair_p(tail(ps))
    }
}

/// Single pass over `stypes` keys indexing `" ?gfn:"` and `" ?fneffdecl:"` entries and detecting return-effect polymorphism.
pub fn xa_fncap_index_stypes(ks: Val, stypes: Val, gfn: Val, fneff: Val, retp: Val) -> Val {
    if ks.is_none() {
        vec![gfn, fneff, retp]
    } else {
        let k = head(ks);
        let n = k.len();
        if ((n >= 6) && al_truthy(&(string_eq_at(k, 0, " ?gfn:")))) {
            let fn_ = (&k[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let g = stypes.get(k);
            let nretp = if (al_truthy(&(retp)) || tail(g).is_none()) {
                retp
            } else {
                xa_fncap_rawt_has_evar_p(vec![tail(g)])
            };
            xa_fncap_index_stypes(tail(ks), stypes, map_put(gfn, fn_, g), fneff, nretp)
        } else if ((n >= 12) && al_truthy(&(string_eq_at(k, 0, " ?fneffdecl:")))) {
            xa_fncap_index_stypes(tail(ks), stypes, gfn, map_put(fneff, (&k[12..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), stypes.get(k)), retp)
        } else {
            xa_fncap_index_stypes(tail(ks), stypes, gfn, fneff, retp)
        }
    }
}

/// Precomputes effect-annotated parameter lists for every function in `gfn` that declares compound parameter types.
pub fn xa_fncap_build_epm(ks: Val, gfn: Val, fneff: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let fn_ = head(ks);
        let rawps = head(gfn.get(fn_));
        if al_truthy(&(xa_fncap_rawps_has_pair_p(rawps))) {
            let eps = xa_fncap_eff_params_loop(rawps, 0, (if fneff.is_none() { None } else { fneff.get(fn_) }), None);
            xa_fncap_build_epm(tail(ks), gfn, fneff, (if eps.is_none() { acc } else { map_put(acc, fn_, eps) }))
        } else {
            xa_fncap_build_epm(tail(ks), gfn, fneff, acc)
        }
    }
}

/// Builds compact lookup tables `#(gfn-idx fneff-idx eff-params-idx has-ret-evars-p upstr)` once per `xa-check-fn-caps-mod`.
pub fn xa_fncap_build_idx(stypes: Val, upstr: Val) -> Val {
    if (stypes.is_none() ||
        ((xa_sb_has_p(" ?has_gen", stypes)).is_none() &&
            (xa_sb_has_p(" ?has_fneffdecl", stypes)).is_none())) {
        vec![None, None, None, None, upstr]
    } else {
        let ir = xa_fncap_index_stypes(map_keys(stypes), stypes, HashMap::new(), HashMap::new(), None);
        let gfn0 = nth(0, ir);
        let fneff0 = nth(1, ir);
        let retp = nth(2, ir);
        let gfn = (if (gfn0.len() == 0) { None } else { gfn0 });
        let fneff = (if (fneff0.len() == 0) { None } else { fneff0 });
        let epm0 = if gfn.is_none() {
            None
        } else {
            xa_fncap_build_epm(map_keys(gfn), gfn, fneff, HashMap::new())
        };
        let epm = (if (epm0.is_none() || (epm0.len() == 0)) { None } else { epm0 });
        vec![gfn, fneff, epm, retp, upstr]
    }
}

/// Scans one function into `(rec1 . has5-p)`, or `nil` for extern/bodyless declarations, using precomputed `fidx`.
pub fn xa_fncap_init_one(fn_: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, notc: Val, fidx: Val) -> Val {
    let frec = xa_sb_get_val(fn_, funs);
    if (frec.is_none() || (nth(3, frec)).is_none()) {
        None
    } else {
        let params = nth(2, frec);
        let body = nth(3, frec);
        let gfn = (if fidx.is_none() { None } else { al_at(fidx, 0) });
        let fneff = (if fidx.is_none() { None } else { al_at(fidx, 1) });
        let ghit = (if (!fidx.is_none()) { (if gfn.is_none() { None } else { gfn.get(fn_) }) } else { (if stypes.is_none() { None } else { xa_sb_get_val(concat(" ?gfn:", fn_), stypes) }) });
        let rawps = (if ghit.is_none() { None } else { head(ghit) });
        let bnd0 = xa_fncap_init_bnd(params, rawps, None);
        let efdecl = (if (!fidx.is_none()) { (if fneff.is_none() { None } else { fneff.get(fn_) }) } else { (if (stypes.is_none() || (xa_sb_has_p(" ?has_fneffdecl", stypes)).is_none()) { None } else { xa_sb_get_val(concat(" ?fneffdecl:", fn_), stypes) }) });
        let efset = (if efdecl.is_none() { None } else { xa_str_list_to_avl(efdecl, None) });
        let retefs = if (ghit.is_none() || tail(ghit).is_none() || ((!fidx.is_none()) && (al_at(fidx, 3)).is_none())) {
            None
        } else {
            xa_fncap_rawt_evars(vec![tail(ghit)], None)
        };
        let effctx = vec![stypes, fn_, efset, notc, retefs, (if ghit.is_none() { None } else { tail(ghit) }), fidx];
        let rec = xa_fncap_scan_exprs(body, bnd0, funs, globs, effctx);
        let chit = xa_sb_get(fn_, fncaps);
        let cspec = (if (chit.is_none() || tail(chit).is_none()) { None } else { tail(chit) });
        let dcaps = (if cspec.is_none() { None } else { head(cspec) });
        let rec1 = if al_truthy(&(xa_str_in_list_p("dyn", dcaps))) {
            {
                let c1 = (256 | nth(0, rec));
                vec![
                    c1,
                    nth(1, rec),
                    nth(2, rec),
                    nth(3, rec),
                    nth(4, rec),
                    nth(5, rec),
                    nth(6, rec),
                    nth(7, rec),
                    nth(8, rec),
                    nth(9, rec),
                    nth(10, rec)
                ]
            }
        } else {
            rec
        };
        cons(rec1, (!tail(tail(tail(tail(frec)))).is_none()))
    }
}

/// True when a scanned function summary may need post-typecheck let/lambda annotation stripping.
pub fn xa_fncap_rec_needs_la_p(rec1: Val, has5: Val) -> Val {
    if al_truthy(&(has5)) {
        has5
    } else {
        (
            (!((nth(9, rec1) & 10) == 0)) ||
            (
                (!((nth(5, rec1)).is_none())) ||
                ((!((nth(7, rec1)).is_none())) || (!((nth(10, rec1)).is_none())))
            )
        )
    }
}

/// Sequential capability-summary scanner over `names`, collecting `tbl`, `depnames`, `hasu`, and per-feature function sets.
pub fn xa_fncap_init_info_seq(names: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, notc: Val, fidx: Val, tbl: Val, depnames: Val, hasu: Val, uqfns: Val, lafns: Val, sqfns: Val) -> Val {
    if names.is_none() {
        vec![tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)]
    } else {
        let fn_ = head(names);
        let r = xa_fncap_init_one(fn_, fncaps, funs, globs, stypes, notc, fidx);
        if r.is_none() {
            xa_fncap_init_info_seq(tail(names), fncaps, funs, globs, stypes, notc, fidx, tbl, depnames, hasu, uqfns, lafns, sqfns)
        } else {
            let rec1 = head(r);
            let has5 = tail(r);
            let h = nth(9, rec1);
            let ndep = if ((nth(2, rec1)).is_none() && (nth(10, rec1)).is_none()) {
                depnames
            } else {
                cons(fn_, depnames)
            };
            let nuq = if al_truthy(&(xa_fncap_rec_needs_uq_p(rec1, fidx))) {
                map_put(uqfns, fn_, true)
            } else {
                uqfns
            };
            let nla = (if al_truthy(&(xa_fncap_rec_needs_la_p(rec1, has5))) { cons(fn_, lafns) } else { lafns });
            let nsq = (if ((h & 4) == 0) { sqfns } else { cons(fn_, sqfns) });
            xa_fncap_init_info_seq(tail(names), fncaps, funs, globs, stypes, notc, fidx, xa_sb_put(fn_, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq)
        }
    }
}

/// Worker loop scanning one slice of function names into IPC-safe `(fn rec1 has5)` or `('deep . fn)` entries.
pub fn xa_fncap_init_chunk_loop(names: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, notc: Val, fidx: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(names);
        let r = xa_fncap_init_one(fn_, fncaps, funs, globs, stypes, notc, fidx);
        if r.is_none() {
            xa_fncap_init_chunk_loop(tail(names), fncaps, funs, globs, stypes, notc, fidx, acc)
        } else {
            let rec1 = head(r);
            let has5 = tail(r);
            xa_fncap_init_chunk_loop(tail(names), fncaps, funs, globs, stypes, notc, fidx, cons(
                if al_truthy(&(xa_ast_exceeds_depth_p(rec1, 200))) {
                    cons(sym("deep"), fn_)
                } else {
                    vec![fn_, rec1, has5]
                },
                acc
            ))
        }
    }
}

/// `pmap-vec` worker entry scanning one slice of functions for `xa-fncap-init-info-par`.
pub fn xa_fncap_init_chunk_worker(task: Val) -> Val {
    xa_fncap_init_chunk_loop(al_at(task, 0), al_at(task, 1), al_at(task, 2), al_at(task, 3), al_at(task, 4), al_at(task, 5), al_at(task, 6), None)
}

/// Builds the vector of chunk tasks for parallel `xa-fncap-init-info-par`.
pub fn xa_fncap_mk_init_tasks(chunks: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, notc: Val, fidx: Val, acc: Val) -> Val {
    if chunks.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_fncap_mk_init_tasks(tail(chunks), fncaps, funs, globs, stypes, notc, fidx, cons(vec![head(chunks), fncaps, funs, globs, stypes, notc, fidx], acc))
    }
}

/// Merges one chunk's `(fn rec1 has5)` / `('deep . fn)` records into the capability summary tables in exact order.
pub fn xa_fncap_merge_init_items(items: Val, tbl: Val, depnames: Val, hasu: Val, uqfns: Val, lafns: Val, sqfns: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, notc: Val, fidx: Val) -> Val {
    if items.is_none() {
        vec![tbl, depnames, hasu, uqfns, lafns, sqfns]
    } else {
        let it = head(items);
        if al_eq(head(it), sym("deep")) {
            let fn_ = tail(it);
            let r = xa_fncap_init_one(fn_, fncaps, funs, globs, stypes, notc, fidx);
            let rec1 = head(r);
            let has5 = tail(r);
            let h = nth(9, rec1);
            let ndep = if ((nth(2, rec1)).is_none() && (nth(10, rec1)).is_none()) {
                depnames
            } else {
                cons(fn_, depnames)
            };
            let nuq = if al_truthy(&(xa_fncap_rec_needs_uq_p(rec1, fidx))) {
                map_put(uqfns, fn_, true)
            } else {
                uqfns
            };
            let nla = (if al_truthy(&(xa_fncap_rec_needs_la_p(rec1, has5))) { cons(fn_, lafns) } else { lafns });
            let nsq = (if ((h & 4) == 0) { sqfns } else { cons(fn_, sqfns) });
            xa_fncap_merge_init_items(tail(items), xa_sb_put(fn_, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq, fncaps, funs, globs, stypes, notc, fidx)
        } else {
            let fn_ = nth(0, it);
            let rec1 = nth(1, it);
            let has5 = nth(2, it);
            let h = nth(9, rec1);
            let ndep = if ((nth(2, rec1)).is_none() && (nth(10, rec1)).is_none()) {
                depnames
            } else {
                cons(fn_, depnames)
            };
            let nuq = if al_truthy(&(xa_fncap_rec_needs_uq_p(rec1, fidx))) {
                map_put(uqfns, fn_, true)
            } else {
                uqfns
            };
            let nla = (if al_truthy(&(xa_fncap_rec_needs_la_p(rec1, has5))) { cons(fn_, lafns) } else { lafns });
            let nsq = (if ((h & 4) == 0) { sqfns } else { cons(fn_, sqfns) });
            xa_fncap_merge_init_items(tail(items), xa_sb_put(fn_, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq, fncaps, funs, globs, stypes, notc, fidx)
        }
    }
}

/// Merges all parallel chunk vectors from `xa-fncap-init-info-par` in exact chunk order.
pub fn xa_fncap_merge_init_vec(res_vec: Val, idx: Val, n: Val, tbl: Val, depnames: Val, hasu: Val, uqfns: Val, lafns: Val, sqfns: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, notc: Val, fidx: Val) -> Val {
    if (idx >= n) {
        vec![tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)]
    } else {
        let m = xa_fncap_merge_init_items(al_at(res_vec, idx), tbl, depnames, hasu, uqfns, lafns, sqfns, fncaps, funs, globs, stypes, notc, fidx);
        xa_fncap_merge_init_vec(res_vec, al_wrap((idx + 1)), n, nth(0, m), nth(1, m), nth(2, m), nth(3, m), nth(4, m), nth(5, m), fncaps, funs, globs, stypes, notc, fidx)
    }
}

/// Scans all module functions to build initial capability records using precomputed `fidx`, parallelizing via
/// `pmap-vec` only for large non-sandbox modules (>=1024 defs) so small/medium compiles stay single-threaded with no extra GC.
pub fn xa_fncap_init_info_par(names: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, notc: Val, fidx: Val, sb: Val) -> Val {
    let n = xa_list_len(names);
    if (sb.is_none() && (n >= 1024)) {
        let nw = 8;
        let chunks = xa_o2_split_names_loop(names, nw, al_wrap(al_div(n, nw)), al_mod(n, nw), None);
        let tasks = xa_fncap_mk_init_tasks(chunks, fncaps, funs, globs, stypes, notc, fidx, None);
        let rv = pmap_vec(xa_fncap_init_chunk_worker, tasks);
        xa_fncap_merge_init_vec(rv, 0, rv.len(), HashMap::new(), None, 0, HashMap::new(), None, None, fncaps, funs, globs, stypes, notc, fidx)
    } else {
        xa_fncap_init_info_seq(names, fncaps, funs, globs, stypes, notc, fidx, HashMap::new(), None, 0, HashMap::new(), None, None)
    }
}

/// Scans all module functions to build initial capability records (adding bit 256 for `!dyn`, seeding effect-annotated
/// params in `bnd0`) and tracks uniqueness/typed-binder usage.
pub fn xa_fncap_init_info(names: Val, fncaps: Val, funs: Val, globs: Val, stypes: Val, tbl: Val, depnames: Val, hasu: Val, notc: Val) -> Val {
    let fidx = xa_fncap_build_idx(stypes, None);
    let r = xa_fncap_init_info_seq(names, fncaps, funs, globs, stypes, notc, fidx, (if tbl.is_none() { HashMap::new() } else { tbl }), depnames, hasu, HashMap::new(), None, None);
    vec![nth(0, r), nth(1, r), nth(2, r)]
}

/// Bitwise-ORs inferred capability masks from all direct and external `.xao2` dependencies into `mask`.
pub fn xa_fncap_merge_deps(deps: Val, info: Val, globs: Val, mask: Val) -> Val {
    if deps.is_none() {
        mask
    } else {
        let d = head(deps);
        let irec = xa_sb_get_val(d, info);
        if (!irec.is_none()) {
            xa_fncap_merge_deps(tail(deps), info, globs, (nth(0, irec) | mask))
        } else {
            let xhit = xa_fncap_ext_lookup(d, globs);
            if xhit.is_none() {
                xa_fncap_merge_deps(tail(deps), info, globs, mask)
            } else {
                xa_fncap_merge_deps(tail(deps), info, globs, (tail(xhit) | mask))
            }
        }
    }
}

/// Explicit-worklist helper computing the transitive capability bitmask of analyzed typed-effect arguments.
pub fn xa_fncap_targ_mask_work(stk: Val, info: Val, globs: Val, stypes: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let ta = head(stk);
        let rem = tail(stk);
        let kind = nth(3, ta);
        let aval = nth(4, ta);
        if al_eq(kind, sym("fn")) {
            xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | xa_fncap_fn_mask(aval, info, globs)))
        } else if al_eq(kind, sym("bi")) {
            xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | tail(aval)))
        } else if al_eq(kind, sym("peff")) {
            xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | nth(1, aval)))
        } else if al_eq(kind, sym("lamrec")) {
            let m1 = xa_fncap_merge_deps(nth(3, aval), info, globs, nth(0, aval));
            let m2 = xa_fncap_merge_deps(xa_trdyn_drop_thunks(nth(4, aval), None), info, globs, m1);
            let nrem = xa_append_fast(nth(9, aval), rem);
            xa_fncap_targ_mask_work(nrem, info, globs, stypes, (acc | m2))
        } else {
            xa_fncap_targ_mask_work(rem, info, globs, stypes, acc)
        }
    }
}

/// Explicit-worklist predicate testing whether any typed-effect arg (including those nested in analyzed lambda
/// arguments) passes an unchecked dynamic value (`'dyn`).
pub fn xa_fncap_targs_has_dyn_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ta = head(stk);
        let kind = nth(3, ta);
        if al_eq(kind, sym("dyn")) {
            true
        } else if al_eq(kind, sym("lamrec")) {
            xa_fncap_targs_has_dyn_p(xa_append_fast(nth(9, nth(4, ta)), tail(stk)))
        } else {
            xa_fncap_targs_has_dyn_p(tail(stk))
        }
    }
}

/// Explicit-worklist predicate testing whether any typed-effect arg invokes a polymorphic effect var, effect-poly fn, or dynamic call (`ind`).
pub fn xa_fncap_targs_has_poly_or_ind_p(stk: Val, funs: Val, info: Val, globs: Val, stypes: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ta = head(stk);
        let rem = tail(stk);
        let kind = nth(3, ta);
        let aval = nth(4, ta);
        if al_eq(kind, sym("dyn")) {
            true
        } else if (al_eq(kind, sym("peff")) && (!((nth(2, aval)).is_none()))) {
            true
        } else if al_eq(kind, sym("fn")) {
            let irec = xa_sb_get_val(aval, info);
            if (((!stypes.is_none()) && (!((xa_sb_get_val(concat(" ?fneffdecl:", aval), stypes)).is_none()))) ||
                al_truthy(&(xa_fncap_unknown_ext_p(aval, funs, info, globs))) ||
                ((!irec.is_none()) && al_truthy(&(nth(1, irec))))) {
                true
            } else {
                xa_fncap_targs_has_poly_or_ind_p(rem, funs, info, globs, stypes)
            }
        } else if al_eq(kind, sym("lamrec")) {
            if (al_truthy(&(nth(1, aval))) || (!((nth(10, aval)).is_none()))) {
                true
            } else {
                xa_fncap_targs_has_poly_or_ind_p(xa_append_fast(nth(9, aval), rem), funs, info, globs, stypes)
            }
        } else {
            xa_fncap_targs_has_poly_or_ind_p(rem, funs, info, globs, stypes)
        }
    }
}

/// Propagates polymorphic call-site argument capability masks into the caller's bitmask when `callee` declares `!e` or `!dyn`.
pub fn xa_fncap_merge_targs(targs: Val, fncaps: Val, info: Val, globs: Val, stypes: Val, mask: Val) -> Val {
    if targs.is_none() {
        mask
    } else {
        let ta = head(targs);
        let callee = nth(0, ta);
        let eevars = nth(2, ta);
        let cdecl = if (eevars.is_none() || stypes.is_none()) {
            None
        } else {
            xa_sb_get_val(concat(" ?fneffdecl:", callee), stypes)
        };
        let prop = al_or(
            xa_fncap_any_in_list_p(eevars, cdecl),
            || (if (!eevars.is_none()) { xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs) } else { None })
        );
        if al_truthy(&(prop)) {
            let am = xa_fncap_targ_mask_work(vec![ta], info, globs, stypes, 0);
            xa_fncap_merge_targs(tail(targs), fncaps, info, globs, stypes, (mask | am))
        } else {
            xa_fncap_merge_targs(tail(targs), fncaps, info, globs, stypes, mask)
        }
    }
}

/// Enforces monomorphic and polymorphic capability bounds on all typed-effect call-site arguments in `targs`.
pub fn xa_fncap_check_targs_loop(fn_: Val, effdecl_set: Val, targs: Val, funs: Val, fncaps: Val, info: Val, globs: Val, stypes: Val) -> Val {
    if targs.is_none() {
        true
    } else {
        let ta = head(targs);
        let callee = nth(0, ta);
        let emask = nth(1, ta);
        let eevars = nth(2, ta);
        let kind = nth(3, ta);
        let aval = nth(4, ta);
        let amask = xa_fncap_targ_mask_work(vec![ta], info, globs, stypes, 0);
        if eevars.is_none() {
            if (!((amask & emask) == amask)) {
                panic!("{}", concat("Capability error in ", concat(fn_, concat(": argument to ", concat(callee, concat(" has effect ", concat(xa_fncap_fmt_mask(amask), concat(" exceeding expected ", xa_fncap_fmt_mask(emask)))))))));
            } else if al_truthy(&(xa_fncap_targs_has_poly_or_ind_p(vec![ta], funs, info, globs, stypes))) {
                panic!("{}", concat("Capability error in ", concat(fn_, concat(": polymorphic or dynamic effect argument to ", concat(callee, concat(" exceeds expected ", xa_fncap_fmt_mask(emask)))))));
            } else {
                xa_fncap_check_targs_loop(fn_, effdecl_set, tail(targs), funs, fncaps, info, globs, stypes)
            }
        } else {
            let cdecl = (if stypes.is_none() { None } else { xa_sb_get_val(concat(" ?fneffdecl:", callee), stypes) });
            let prop = al_or(
                xa_fncap_any_in_list_p(eevars, cdecl),
                || xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs)
            );
            let _evok = (if (al_eq(kind, sym("peff")) && al_truthy(&(prop))) { xa_fncap_chk_evars_decl(nth(2, aval), effdecl_set, fn_, concat("call to ", callee)) } else { (if (al_eq(kind, sym("lamrec")) && al_truthy(&(prop)) && (!((nth(10, aval)).is_none()))) { xa_fncap_chk_evars_decl(nth(10, aval), effdecl_set, fn_, concat("call to ", callee)) } else { true }) });
            xa_fncap_check_targs_loop(fn_, effdecl_set, tail(targs), funs, fncaps, info, globs, stypes)
        }
    }
}

/// Tests whether any typed-effect call-site argument passes an effectful callable into a `!dyn` callee (escaping effects).
pub fn xa_fncap_targs_dyn_ee_p(targs: Val, funs: Val, fncaps: Val, info: Val, globs: Val, stypes: Val) -> Val {
    if targs.is_none() {
        None
    } else {
        let ta = head(targs);
        let callee = nth(0, ta);
        let eevars = nth(2, ta);
        if ((!eevars.is_none()) &&
            al_truthy(&(xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs))) &&
            ((!(xa_fncap_targ_mask_work(vec![ta], info, globs, stypes, 0) == 0)) ||
                al_truthy(&(xa_fncap_targs_has_poly_or_unk_p(vec![ta], funs, info, globs))))) {
            true
        } else {
            xa_fncap_targs_dyn_ee_p(tail(targs), funs, fncaps, info, globs, stypes)
        }
    }
}

/// Tests whether any typed-effect call-site argument admitted an EFFECTFUL (or effect-unknown) callable where it
/// becomes a first-class value the callee hands back: a container expanded at an effect-checked parameter, or a
/// parameter whose effect variable the callee publishes in its declared return type, so the callable may come
/// back out through the return value (a generated constructor such as `make-Router` or `HBox` always does, and
/// so does `(def (wrap !e) ((f (fn (i64) i64 !e))) -> (fn (i64) i64 !e) !e f)`). Either way the closure can reach
/// an `any`-typed or otherwise untyped slot, where an unaccounted dynamic call invokes it with no effect charged.
/// Marking the module `has-ee` forces every such unaccounted dynamic call to declare `!dyn` (and every parallel
/// worker to stay free of dynamic calls), while an effect-tracked one stays legal. `encl` names the function whose
/// arguments `targs` are (nil at top level): a merely polymorphic argument it re-publishes is left to its callers.
pub fn xa_fncap_targs_cont_ee_p(targs: Val, encl: Val, funs: Val, info: Val, globs: Val, stypes: Val) -> Val {
    if targs.is_none() {
        None
    } else {
        let ta = head(targs);
        let cont = (!((xa_nth_safe(5, ta)).is_none()));
        if ((al_truthy(&(cont)) || al_truthy(&(xa_fncap_ret_pubs_evars_p(nth(0, ta), nth(2, ta), stypes)))) &&
            ((!(xa_fncap_targ_mask_work(vec![ta], info, globs, stypes, 0) == 0)) ||
                (al_truthy(&(xa_fncap_targs_has_poly_or_unk_p(vec![ta], funs, info, globs))) &&
                    (al_truthy(&(cont)) || (xa_fncap_targ_repub_p(ta, encl, funs, info, globs, stypes)).is_none())))) {
            true
        } else {
            xa_fncap_targs_cont_ee_p(tail(targs), encl, funs, info, globs, stypes)
        }
    }
}

/// True when a polymorphic typed-effect argument `ta` carries only effect variables (a parameter's own `!e`, or
/// those a lambda calls through) that the enclosing function `encl` publishes in its declared return type, as
/// `(acr-child-spec id start)` does passing `start` on to `make-ChildSpec`. The callable then leaves `encl` only
/// with a value whose type names those variables, so every caller instantiating them with an effectful callable
/// is itself marked by `xa-fncap-targs-cont-ee-p`, the same rule that lets `encl` return such a value at all.
pub fn xa_fncap_targ_repub_p(ta: Val, encl: Val, funs: Val, info: Val, globs: Val, stypes: Val) -> Val {
    let kind = nth(3, ta);
    let aval = nth(4, ta);
    let evs = (if al_eq(kind, sym("peff")) { nth(2, aval) } else { (if (al_eq(kind, sym("lamrec")) &&
        (xa_fncap_targs_has_poly_or_unk_p(nth(9, aval), funs, info, globs)).is_none()) { nth(10, aval) } else { None }) });
    let ghit = if (encl.is_none() || stypes.is_none()) {
        None
    } else {
        xa_sb_get_val(concat(" ?gfn:", encl), stypes)
    };
    (
        (!evs.is_none()) &&
        (
            (!ghit.is_none()) &&
            (xa_gtyp_evars_minus(evs, xa_fncap_rawt_evars(vec![tail(ghit)], None), None)).is_none()
        )
    )
}

/// True when `callee`'s declared return type mentions one of the effect variables `evs` that a typed-effect
/// parameter of it carries, so a callable passed at that parameter may be returned or built into the result.
pub fn xa_fncap_ret_pubs_evars_p(callee: Val, evs: Val, stypes: Val) -> Val {
    if (evs.is_none() || stypes.is_none()) {
        None
    } else {
        let ghit = xa_sb_get_val(concat(" ?gfn:", callee), stypes);
        if (!ghit.is_none()) {
            xa_fncap_any_in_list_p(evs, xa_fncap_rawt_evars(vec![tail(ghit)], None))
        } else {
            None
        }
    }
}

/// Module-wide `xa-fncap-targs-cont-ee-p` sweep across every analyzed function record.
pub fn xa_fncap_any_cont_ee_p(names: Val, funs: Val, info: Val, globs: Val, stypes: Val) -> Val {
    if names.is_none() {
        None
    } else {
        let rec = xa_sb_get_val(head(names), info);
        if ((!rec.is_none()) &&
            al_truthy(&(xa_fncap_targs_cont_ee_p(nth(10, rec), head(names), funs, info, globs, stypes)))) {
            true
        } else {
            xa_fncap_any_cont_ee_p(tail(names), funs, info, globs, stypes)
        }
    }
}

/// Runs one inter-procedural capability propagation sweep across functions with dependencies or polymorphic effect calls.
pub fn xa_fncap_fp_step(names: Val, fncaps: Val, info: Val, globs: Val, stypes: Val, changed: Val) -> Val {
    if names.is_none() {
        cons(changed, info)
    } else {
        let fn_ = head(names);
        let rec = xa_sb_get_val(fn_, info);
        if rec.is_none() {
            xa_fncap_fp_step(tail(names), fncaps, info, globs, stypes, changed)
        } else {
            let ocaps = nth(0, rec);
            let ncaps0 = xa_fncap_merge_deps(nth(2, rec), info, globs, ocaps);
            let ncaps = xa_fncap_merge_targs(nth(10, rec), fncaps, info, globs, stypes, ncaps0);
            if (!(ncaps == ocaps)) {
                let nrec = vec![
                    ncaps,
                    nth(1, rec),
                    nth(2, rec),
                    nth(3, rec),
                    nth(4, rec),
                    nth(5, rec),
                    nth(6, rec),
                    nth(7, rec),
                    nth(8, rec),
                    nth(9, rec),
                    nth(10, rec)
                ];
                xa_fncap_fp_step(tail(names), fncaps, xa_sb_put(fn_, nrec, info), globs, stypes, true)
            } else {
                xa_fncap_fp_step(tail(names), fncaps, info, globs, stypes, changed)
            }
        }
    }
}

/// Iterates `xa-fncap-fp-step` to a least fixpoint computing transitive capability masks across the call graph.
pub fn xa_fncap_fp_loop(names: Val, fncaps: Val, info: Val, globs: Val, stypes: Val) -> Val {
    if names.is_none() {
        info
    } else {
        let st = xa_fncap_fp_step(names, fncaps, info, globs, stypes, None);
        if al_truthy(&(head(st))) {
            xa_fncap_fp_loop(names, fncaps, tail(st), globs, stypes)
        } else {
            tail(st)
        }
    }
}

/// Verifies every capability declared on a function (other than `!dyn`) is permitted by the module's `--caps` allowlist.
pub fn xa_fncap_chk_decl_allowed(fn_: Val, dcaps: Val, allowed: Val) -> Val {
    if dcaps.is_none() {
        true
    } else {
        let dc = head(dcaps);
        if ((dc == "dyn") || al_truthy(&(xa_cap_allowed_p(dc, allowed)))) {
            xa_fncap_chk_decl_allowed(fn_, tail(dcaps), allowed)
        } else {
            panic!("{}", concat("Capability error in ", concat(fn_, concat(": declared !", concat(dc, " not allowed by module --caps")))));
        }
    }
}

/// Verifies every transitively required capability is declared on the function (enforcing pure-by-default semantics).
pub fn xa_fncap_chk_inf_caps(fn_: Val, icaps: Val, deffcaps: Val, hasdecl: Val, rawstr: Val) -> Val {
    if icaps.is_none() {
        true
    } else {
        let ic = head(icaps);
        if al_truthy(&(xa_cap_allowed_p(ic, deffcaps))) {
            xa_fncap_chk_inf_caps(fn_, tail(icaps), deffcaps, hasdecl, rawstr)
        } else if al_truthy(&(hasdecl)) {
            panic!("{}", concat("Capability error in ", concat(fn_, concat(": requires !", concat(ic, concat(" not in ", rawstr))))));
        } else {
            panic!("{}", concat("Capability error in ", concat(fn_, concat(": requires !", concat(ic, concat(" (functions are pure by default; annotate !", concat(ic, " if intended)")))))));
        }
    }
}

/// Looks up a function's transitive capability bitmask from local `info` or external `.xao2` `globs`.
pub fn xa_fncap_fn_mask(nm: Val, info: Val, globs: Val) -> Val {
    let irec = xa_sb_get_val(nm, info);
    if (!irec.is_none()) {
        nth(0, irec)
    } else {
        let xhit = xa_fncap_ext_lookup(nm, globs);
        if xhit.is_none() {
            0
        } else {
            tail(xhit)
        }
    }
}

/// Checks whether a function is an external declaration with no `.xao2` capability summary (treated as
/// potentially effectful).
pub fn xa_fncap_unknown_ext_p(nm: Val, funs: Val, info: Val, globs: Val) -> Val {
    if (xa_sb_has_p(nm, info)).is_none() {
        if (xa_fncap_ext_lookup(nm, globs)).is_none() {
            {
                let frec = xa_sb_get_val(nm, funs);
                ((!frec.is_none()) && (nth(3, frec)).is_none())
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether a local or external function carries the `!dyn` dynamic-effect permission.
pub fn xa_fncap_fn_hasdyn_p(nm: Val, fncaps: Val, info: Val, globs: Val) -> Val {
    let irec = xa_sb_get_val(nm, info);
    if (!irec.is_none()) {
        if (!((nth(0, irec) & 256) == 0)) {
            true
        } else {
            let chit = xa_sb_get(nm, fncaps);
            if (chit.is_none() || tail(chit).is_none()) {
                None
            } else {
                head(xa_fncap_split_dyn(head(tail(chit)), None, None))
            }
        }
    } else {
        let xhit = xa_fncap_ext_lookup(nm, globs);
        if xhit.is_none() {
            None
        } else {
            (!((tail(xhit) & 256) == 0))
        }
    }
}

/// Enforces that every user function passed as a parallel worker
/// (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) is strictly pure.
pub fn xa_fncap_check_pmapfns(fn_: Val, pmapfns: Val, funs: Val, info: Val, globs: Val) -> Val {
    if pmapfns.is_none() {
        true
    } else {
        let pfn = head(pmapfns);
        if ((!(xa_fncap_fn_mask(pfn, info, globs) == 0)) ||
            al_truthy(&(xa_fncap_unknown_ext_p(pfn, funs, info, globs)))) {
            panic!("{}", concat("Capability error in ", concat(fn_, concat(": pmap target ", concat(pfn, " must be pure")))));
        } else {
            xa_fncap_check_pmapfns(fn_, tail(pmapfns), funs, info, globs)
        }
    }
}

/// Tests whether any dependency of a lambda is effectful, unknown-extern, or (when `chk-dyn`) carries `!dyn`.
pub fn xa_fncap_any_dep_eff_p(deps: Val, funs: Val, info: Val, globs: Val, chk_dyn: Val, fncaps: Val) -> Val {
    if deps.is_none() {
        None
    } else {
        let d = head(deps);
        if ((!(xa_fncap_fn_mask(d, info, globs) == 0)) ||
            al_truthy(&(xa_fncap_unknown_ext_p(d, funs, info, globs))) ||
            (al_truthy(&(chk_dyn)) && al_truthy(&(xa_fncap_fn_hasdyn_p(d, fncaps, info, globs))))) {
            true
        } else {
            xa_fncap_any_dep_eff_p(tail(deps), funs, info, globs, chk_dyn, fncaps)
        }
    }
}

/// Explicit-worklist predicate testing whether any typed-effect arg inside an escaping or worker lambda
/// invokes a polymorphic effect var or passes an unknown external function (excluding plain `'dyn` indirection,
/// which already sets `ind` and is enforced by pass 2 and `xa-fncap-check-pmap-ind`).
pub fn xa_fncap_targs_has_poly_or_unk_p(stk: Val, funs: Val, info: Val, globs: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ta = head(stk);
        let rem = tail(stk);
        let kind = nth(3, ta);
        let aval = nth(4, ta);
        if (al_eq(kind, sym("peff")) && (!((nth(2, aval)).is_none()))) {
            true
        } else if (al_eq(kind, sym("fn")) && al_truthy(&(xa_fncap_unknown_ext_p(aval, funs, info, globs)))) {
            true
        } else if al_eq(kind, sym("lamrec")) {
            if (!((nth(10, aval)).is_none())) {
                true
            } else {
                xa_fncap_targs_has_poly_or_unk_p(xa_append_fast(nth(9, aval), rem), funs, info, globs)
            }
        } else {
            xa_fncap_targs_has_poly_or_unk_p(rem, funs, info, globs)
        }
    }
}

/// Decides whether a lambda record can perform or escape any side effect (directly or via callees,
/// polymorphic effect vars, nested typed-effect calls, or nested escapes). A dyn pack's thunks do not make the
/// lambda effectful (packing is a pure allocation), though an effectful one still marks the module's escape flag
/// in `xa-fncap-check-elams`.
pub fn xa_fncap_lam_eff_p(lam: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val) -> Val {
    if (!(nth(0, lam) == 0)) {
        true
    } else {
        al_or(
            nth(2, lam),
            || if (!((nth(7, lam)).is_none())) {
                true
            } else {
                if (!((xa_nth_safe(10, lam)).is_none())) {
                    true
                } else {
                    if (!(xa_fncap_targ_mask_work(nth(9, lam), info, globs, stypes, 0) == 0)) {
                        true
                    } else {
                        al_or(
                            xa_fncap_targs_has_poly_or_unk_p(nth(9, lam), funs, info, globs),
                            || al_or(
                                xa_fncap_any_dep_eff_p(nth(3, lam), funs, info, globs, true, fncaps),
                                || al_or(
                                    xa_fncap_any_dep_eff_p(xa_trdyn_drop_thunks(nth(4, lam), None), funs, info, globs, true, fncaps),
                                    || xa_fncap_any_dep_eff_p(nth(5, lam), funs, info, globs, true, fncaps)
                                )
                            )
                        )
                    }
                }
            }
        )
    }
}

/// Enforces that every inline parallel-worker lambda is strictly pure.
pub fn xa_fncap_check_pelams(fn_: Val, pelams: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val) -> Val {
    if pelams.is_none() {
        true
    } else if al_truthy(&(xa_fncap_lam_eff_p(head(pelams), funs, info, globs, fncaps, stypes))) {
        panic!("{}", concat("Capability error in ", concat(fn_, ": pmap worker function must be pure")));
    } else {
        xa_fncap_check_pelams(fn_, tail(pelams), funs, info, globs, fncaps, stypes)
    }
}

/// Describes an escaping first-class value in the `!dyn` diagnostic: an effect-carrying parameter or
/// binding recorded by `xa-fncap-st-escpv` reads as one (a struct field carrying both `!e` and a concrete
/// effect is not a builtin), every other entry is an effectful builtin.
pub fn xa_fncap_esc_what(nm: Val) -> Val {
    if ((nm.len() > 5) &&
        ((&nm[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == " ?pv ")) {
        concat("effect-carrying value ", (&nm[5..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        concat("effectful builtin ", nm)
    }
}

/// Enforces that effectful builtins cannot escape as first-class values from non-`!dyn` functions and tracks
/// module-wide `has-ee`.
pub fn xa_fncap_check_escbis(fn_: Val, hasdyn: Val, istop: Val, escbis: Val, has_ee: Val) -> Val {
    if escbis.is_none() {
        has_ee
    } else if (istop.is_none() && hasdyn.is_none()) {
        panic!("{}", concat("Capability error in ", concat(fn_, concat(": ", concat(xa_fncap_esc_what(head(escbis)), " cannot escape as first-class value without !dyn")))));
    } else {
        true
    }
}

/// Enforces that effectful user functions cannot escape as first-class values from non-`!dyn` functions and
/// updates `has-ee`.
pub fn xa_fncap_check_escfns(fn_: Val, hasdyn: Val, istop: Val, escfns: Val, funs: Val, info: Val, globs: Val, has_ee: Val) -> Val {
    if escfns.is_none() {
        has_ee
    } else {
        let efn = head(escfns);
        if ((!(xa_fncap_fn_mask(efn, info, globs) == 0)) ||
            al_truthy(&(xa_fncap_unknown_ext_p(efn, funs, info, globs)))) {
            if (istop.is_none() && hasdyn.is_none() && xa_trdyn_thunk_fn_p(efn).is_none()) {
                panic!("{}", concat("Capability error in ", concat(fn_, concat(": effectful function ", concat(efn, " cannot escape as first-class value without !dyn")))));
            } else {
                xa_fncap_check_escfns(fn_, hasdyn, istop, tail(escfns), funs, info, globs, true)
            }
        } else {
            xa_fncap_check_escfns(fn_, hasdyn, istop, tail(escfns), funs, info, globs, has_ee)
        }
    }
}

/// Enforces that effectful closures cannot escape as first-class values from non-`!dyn` functions and updates `has-ee`.
pub fn xa_fncap_check_elams(fn_: Val, hasdyn: Val, istop: Val, elams: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val, has_ee: Val) -> Val {
    if elams.is_none() {
        has_ee
    } else if al_truthy(&(xa_fncap_lam_eff_p(head(elams), funs, info, globs, fncaps, stypes))) {
        if (istop.is_none() && hasdyn.is_none()) {
            panic!("{}", concat("Capability error in ", concat(fn_, ": effectful closure cannot escape as first-class value without !dyn")));
        } else {
            xa_fncap_check_elams(fn_, hasdyn, istop, tail(elams), funs, info, globs, fncaps, stypes, true)
        }
    } else {
        xa_fncap_check_elams(fn_, hasdyn, istop, tail(elams), funs, info, globs, fncaps, stypes, if al_truthy(&(has_ee)) {
            has_ee
        } else {
            xa_fncap_any_dep_eff_p(xa_trdyn_keep_thunks(nth(4, head(elams)), None), funs, info, globs, true, fncaps)
        })
    }
}

/// Checks whether any external `.xao2` dependency carries `!dyn` (bit 256), propagating `has-ee` across
/// compilation units.
pub fn xa_fncap_deps_ext_dyneff_p(deps: Val, info: Val, globs: Val) -> Val {
    if deps.is_none() {
        None
    } else {
        let d = head(deps);
        if (xa_sb_has_p(d, info)).is_none() {
            let xhit = xa_fncap_ext_lookup(d, globs);
            if ((!xhit.is_none()) && numberp(tail(xhit)) && (!((tail(xhit) & 256) == 0))) {
                true
            } else {
                xa_fncap_deps_ext_dyneff_p(tail(deps), info, globs)
            }
        } else {
            xa_fncap_deps_ext_dyneff_p(tail(deps), info, globs)
        }
    }
}

/// Pass 1 of capability enforcement: checks declared caps, typed-effect call-site bounds, parallel-worker purity,
/// effectful escapes, and records ` ?xf <fn>` masks.
pub fn xa_fncap_pass1_loop(names: Val, fncaps: Val, funs: Val, info: Val, globs: Val, stypes: Val, check_mod_p: Val, allowed_mod: Val, has_modcaps: Val, has_ee: Val) -> Val {
    if names.is_none() {
        cons(has_ee, globs)
    } else {
        let fn_ = head(names);
        let rec = xa_sb_get_val(fn_, info);
        if rec.is_none() {
            xa_fncap_pass1_loop(tail(names), fncaps, funs, info, globs, stypes, check_mod_p, allowed_mod, has_modcaps, has_ee)
        } else {
            let chit = xa_sb_get(fn_, fncaps);
            let cspec = (if (chit.is_none() || tail(chit).is_none()) { None } else { tail(chit) });
            let hasdecl = (!cspec.is_none());
            let dcaps = (if al_truthy(&(hasdecl)) { head(cspec) } else { None });
            let rawstr = (if al_truthy(&(hasdecl)) { tail(cspec) } else { "" });
            let hasdyn = xa_str_in_list_p("dyn", dcaps);
            let efdecl = if (stypes.is_none() || (xa_sb_has_p(" ?has_fneffdecl", stypes)).is_none()) {
                None
            } else {
                xa_sb_get_val(concat(" ?fneffdecl:", fn_), stypes)
            };
            let efset = (if efdecl.is_none() { None } else { xa_str_list_to_avl(efdecl, None) });
            let _mck = if (al_truthy(&(check_mod_p)) && al_truthy(&(has_modcaps))) {
                xa_fncap_chk_decl_allowed(fn_, dcaps, allowed_mod)
            } else {
                true
            };
            let _tck = xa_fncap_check_targs_loop(fn_, efset, nth(10, rec), funs, fncaps, info, globs, stypes);
            let _pfk = xa_fncap_check_pmapfns(fn_, nth(6, rec), funs, info, globs);
            let _plk = xa_fncap_check_pelams(fn_, nth(7, rec), funs, info, globs, fncaps, stypes);
            let ee1 = xa_fncap_check_escbis(fn_, hasdyn, None, nth(8, rec), has_ee);
            let ee2 = xa_fncap_check_escfns(fn_, hasdyn, None, nth(4, rec), funs, info, globs, ee1);
            let ee3 = xa_fncap_check_elams(fn_, hasdyn, None, nth(5, rec), funs, info, globs, fncaps, stypes, ee2);
            let imask = nth(0, rec);
            let _cck = if (imask == 0) {
                true
            } else {
                xa_fncap_chk_inf_caps(fn_, xa_mask_to_caps(imask), dcaps, hasdecl, rawstr)
            };
            let ee4 = if al_truthy(&(ee3)) {
                ee3
            } else {
                al_or(
                    xa_fncap_targs_dyn_ee_p(nth(10, rec), funs, fncaps, info, globs, stypes),
                    || xa_fncap_deps_ext_dyneff_p(nth(2, rec), info, globs)
                )
            };
            let dmask = xa_caps_to_mask(dcaps);
            let globs1 = xa_sb_put(
                concat(" ?xd ", string_downcase(fn_)),
                dmask,
                xa_sb_put(concat(" ?xf ", string_downcase(fn_)), imask, globs)
            );
            xa_fncap_pass1_loop(tail(names), fncaps, funs, info, globs1, stypes, check_mod_p, allowed_mod, has_modcaps, ee4)
        }
    }
}

/// Checks whether any parallel-worker lambda performs an indirect/dynamic closure call, directly or through a callee
/// it calls (`xa-fncap-deps-poly-or-ind-p`).
pub fn xa_fncap_pelams_ind_p(pelams: Val, info: Val, stypes: Val) -> Val {
    if pelams.is_none() {
        None
    } else if al_truthy(&(nth(1, head(pelams)))) {
        true
    } else if al_truthy(&(xa_fncap_deps_poly_or_ind_p(nth(3, head(pelams)), info, stypes))) {
        true
    } else {
        xa_fncap_pelams_ind_p(tail(pelams), info, stypes)
    }
}

/// True when one of the direct callees `deps` of a parallel worker is effect-polymorphic (` ?fneffdecl:`), so its
/// effect at the call depends on arguments this pass cannot see (`(dispatch r x)` on an `(Router !io)`), or makes an
/// effect-tracked dynamic call of its own (`ind` = `'tracked`), whose callback the type checker charges only to that
/// callee's caller. Once effectful closures escape, either can run one inside the worker, which must stay pure. A
/// callee with an untracked dynamic call is left to pass 2, which requires `!dyn` of it (and so purity checks reject it).
pub fn xa_fncap_deps_poly_or_ind_p(deps: Val, info: Val, stypes: Val) -> Val {
    if deps.is_none() {
        None
    } else if al_truthy(&(xa_fncap_dep_poly_or_ind_p(head(deps), info, stypes))) {
        true
    } else {
        xa_fncap_deps_poly_or_ind_p(tail(deps), info, stypes)
    }
}

/// One callee of `xa-fncap-deps-poly-or-ind-p`.
pub fn xa_fncap_dep_poly_or_ind_p(d: Val, info: Val, stypes: Val) -> Val {
    let irec = xa_sb_get_val(d, info);
    (
        ((!irec.is_none()) && al_eq(nth(1, irec), sym("tracked"))) ||
        ((!stypes.is_none()) && (!((xa_sb_get_val(concat(" ?fneffdecl:", d), stypes)).is_none())))
    )
}

/// Checks whether any parallel-worker target function performs an indirect/dynamic or effect-polymorphic call, itself
/// or through a direct callee (`xa-fncap-deps-poly-or-ind-p`); a worker with effect-typed callback parameters counts
/// too, since its arguments (list elements, fold accumulators) are unchecked.
pub fn xa_fncap_pmapfns_ind_p(pmapfns: Val, info: Val, stypes: Val) -> Val {
    if pmapfns.is_none() {
        None
    } else {
        let pfn = head(pmapfns);
        let irec = xa_sb_get_val(pfn, info);
        if (((!irec.is_none()) && al_truthy(&(nth(1, irec)))) ||
            ((!irec.is_none()) && al_truthy(&(xa_fncap_deps_poly_or_ind_p(nth(2, irec), info, stypes)))) ||
            ((!stypes.is_none()) && (!((xa_sb_get_val(concat(" ?fneffdecl:", pfn), stypes)).is_none()))) ||
            (!((xa_fncap_callee_eff_params(pfn, stypes)).is_none()))) {
            true
        } else {
            xa_fncap_pmapfns_ind_p(tail(pmapfns), info, stypes)
        }
    }
}

/// Rejects dynamic closure calls inside parallel workers whenever the module has escaping effectful closures (`has-ee`).
pub fn xa_fncap_check_pmap_ind(fn_: Val, pmapfns: Val, pelams: Val, info: Val, stypes: Val, has_ee: Val, has_pi: Val) -> Val {
    if (pmapfns.is_none() && pelams.is_none()) {
        has_pi
    } else {
        let l_ind = xa_fncap_pelams_ind_p(pelams, info, stypes);
        let f_ind = xa_fncap_pmapfns_ind_p(pmapfns, info, stypes);
        if (al_truthy(&(l_ind)) && al_truthy(&(has_ee))) {
            panic!("{}", "Capability error: pmap worker lambda cannot perform dynamic closure call when module has escaping effectful closures");
        } else if (al_truthy(&(f_ind)) && al_truthy(&(has_ee))) {
            panic!("{}", concat("Capability error in ", concat(fn_, ": pmap target cannot perform dynamic closure call when module has escaping effectful closures")));
        } else {
            (if al_truthy(&(has_pi)) { has_pi } else { (if al_truthy(&(l_ind)) { l_ind } else { f_ind }) })
        }
    }
}

/// Maps each parameter symbol of a function to its 0-based positional index (keyed by name string) in an AVL table.
pub fn xa_fncap_param_idx_map(pnames: Val, idx: Val, acc: Val) -> Val {
    if pnames.is_none() {
        acc
    } else {
        xa_fncap_param_idx_map(tail(pnames), (idx + 1), xa_avl_put(head(pnames).to_string(), idx, acc))
    }
}

/// Checks whether an integer parameter index is already recorded in `xs`.
pub fn xa_fncap_int_in_list_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_fncap_int_in_list_p(x, tail(xs))
    }
}

/// Walks a function body to verify all dynamic calls target unshadowed parameters of the function directly,
/// returning the list of invoked parameter indices or `'bad` if any other indirect call occurs.
pub fn xa_fncap_param_ind_loop(stk: Val, pmap: Val, pset: Val, funs: Val, info: Val, globs: Val, stypes: Val, pidxs: Val) -> Val {
    if stk.is_none() {
        pidxs
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = head(it);
        let sh = tail(it);
        if pairp(expr).is_none() {
            xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                sym("bad")
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                } else if __xar_case_k == sym("let") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    } else {
                        let bnds = head(args);
                        let s1 = xa_fncap_push_let_rhss(bnds, sh, rem);
                        let nsh = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), sh);
                        xa_fncap_param_ind_loop(xa_push_exprs_with(nsh, s1, tail(args)), pmap, pset, funs, info, globs, stypes, pidxs)
                    }
                } else if __xar_case_k == sym("let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    } else {
                        let lr = xa_fncap_push_letstar(head(args), sh, rem);
                        xa_fncap_param_ind_loop(xa_push_exprs_with(head(lr), tail(lr), tail(args)), pmap, pset, funs, info, globs, stypes, pidxs)
                    }
                } else if __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                        xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    } else {
                        let nsh = xa_sym_set_add_list(xa_pure_param_names(head(args), None), sh);
                        let s1 = cons(cons(nth(1, args), sh), xa_push_exprs_with(nsh, rem, tail(tail(args))));
                        xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                    }
                } else if __xar_case_k == sym("lambda") {
                    if pairp(args).is_none() {
                        xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    } else {
                        let lh = xa_parse_lambda_hdr(args);
                        let allb = xa_sym_set_add_list(nth(1, lh), xa_sym_set_add_list(pset, sh));
                        let lr = xa_fncap_analyze_lam_work(vec![vec![allb, nth(4, lh)]], funs, 0, None, None, None, None, None, None, None, 0, None, None, None, vec![stypes, "", None]);
                        if (al_truthy(&(nth(1, lr))) || al_truthy(&(xa_fncap_has_unknown_ext_p(nth(3, lr), funs, globs)))) {
                            sym("bad")
                        } else {
                            xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                        }
                    }
                } else if __xar_case_k == sym("cond") {
                    xa_fncap_param_ind_loop(xa_fncap_push_cond(args, sh, rem), pmap, pset, funs, info, globs, stypes, pidxs)
                } else if __xar_case_k == sym("case") {
                    if pairp(args).is_none() {
                        xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    } else {
                        xa_fncap_param_ind_loop(cons(cons(head(args), sh), xa_fncap_push_case(tail(args), sh, rem)), pmap, pset, funs, info, globs, stypes, pidxs)
                    }
                } else if __xar_case_k == sym("if") || __xar_case_k == sym("and") || __xar_case_k == sym("or") || __xar_case_k == sym("progn") || __xar_case_k == sym("catch-return") || __xar_case_k == sym("return-val") || __xar_case_k == sym("values") || __xar_case_k == sym("with-arena") {
                    xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                } else {
                    let hn = hd.to_string();
                    if (hn == "__xa_vec_lit") {
                        xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
                    } else if ((hn == "__xa_setq") || (hn == "__xa_uniq")) {
                        let s1 = (if pairp(tail(args)) { cons(cons(nth(1, args), sh), rem) } else { rem });
                        xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                    } else if (hn == "__xa_while") {
                        xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                    } else if al_truthy(&(xa_sb_has_p(hn, sh))) {
                        sym("bad")
                    } else if (!((xa_avl_get(hn, pmap)).is_none())) {
                        let pidx = tail(xa_avl_get(hn, pmap));
                        let np = (if al_truthy(&(xa_fncap_int_in_list_p(pidx, pidxs))) { pidxs } else { cons(pidx, pidxs) });
                        xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, np)
                    } else if (!((xa_sb_get_val(hn, funs)).is_none())) {
                        let frec = xa_sb_get_val(hn, funs);
                        if ((xa_list_len(args) == nth(1, frec)) &&
                            (xa_fncap_unknown_ext_p(hn, funs, info, globs)).is_none() &&
                            (xa_fncap_callee_eff_params(hn, stypes)).is_none() &&
                            (stypes.is_none() || (xa_sb_get_val(concat(" ?fneffdecl:", hn), stypes)).is_none())) {
                            xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                        } else {
                            sym("bad")
                        }
                    } else {
                        let hk = xa_fncap_ho_kind(hn);
                        if hk.is_none() {
                            xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                        } else if (hk == 3) {
                            if pairp(args).is_none() {
                                sym("bad")
                            } else {
                                let t0 = head(args);
                                let s1 = xa_push_exprs_with(sh, rem, tail(args));
                                if (symbolp(t0) && (xa_sb_has_p(t0.to_string(), sh)).is_none()) {
                                    let tn = t0.to_string();
                                    let ph = xa_avl_get(tn, pmap);
                                    if (!ph.is_none()) {
                                        let pidx = tail(ph);
                                        let np = (if al_truthy(&(xa_fncap_int_in_list_p(pidx, pidxs))) { pidxs } else { cons(pidx, pidxs) });
                                        xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, np)
                                    } else if (al_truthy(&(xa_sb_has_p(tn, funs))) &&
                                        (xa_fncap_unknown_ext_p(tn, funs, info, globs)).is_none() &&
                                        (stypes.is_none() || (xa_sb_get_val(concat(" ?fneffdecl:", tn), stypes)).is_none())) {
                                        xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                                    } else if ((!xa_builtin_info(xa_bi_name(tn)).is_none()) &&
                                        xa_fncap_ho_kind(tn).is_none() &&
                                        (xa_extern_c_p(tn, stypes)).is_none()) {
                                        xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                                    } else {
                                        sym("bad")
                                    }
                                } else if al_truthy(&(xa_fncap_is_inline_lam_p(t0))) {
                                    let lh = xa_parse_lambda_hdr(tail(t0));
                                    let nsh = xa_sym_set_add_list(nth(1, lh), sh);
                                    xa_fncap_param_ind_loop(xa_push_exprs_with(nsh, s1, nth(4, lh)), pmap, pset, funs, info, globs, stypes, pidxs)
                                } else {
                                    sym("bad")
                                }
                            }
                        } else if ((hk == 0) || (hk == 1)) {
                            if pairp(args).is_none() {
                                sym("bad")
                            } else {
                                let t0 = head(args);
                                let s1 = xa_push_exprs_with(sh, rem, tail(args));
                                if al_truthy(&(xa_fncap_is_inline_lam_p(t0))) {
                                    let lh = xa_parse_lambda_hdr(tail(t0));
                                    let nsh = xa_sym_set_add_list(nth(1, lh), sh);
                                    xa_fncap_param_ind_loop(xa_push_exprs_with(nsh, s1, nth(4, lh)), pmap, pset, funs, info, globs, stypes, pidxs)
                                } else if (symbolp(t0) &&
                                    (xa_sb_has_p(t0.to_string(), sh)).is_none() &&
                                    al_truthy(&(xa_sb_has_p(t0.to_string(), funs))) &&
                                    (xa_fncap_unknown_ext_p(t0.to_string(), funs, info, globs)).is_none() &&
                                    (stypes.is_none() || (xa_sb_get_val(concat(" ?fneffdecl:", t0.to_string()), stypes)).is_none())) {
                                    xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
                                } else {
                                    sym("bad")
                                }
                            }
                        } else {
                            xa_fncap_param_ind_loop(xa_push_exprs_with(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs)
                        }
                    }
                }
            }
        }
    }
}

