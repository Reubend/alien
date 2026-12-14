// [Alien pure view (rust) | 74 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True for the exact borrow head names (lowercased). Matching is by whole name, never by prefix, so `&rest`,
/// `&open` and other `&` markers are never mistaken for a borrow type.
pub fn xa_bor_head_p(s: Val) -> Val {
    xa_str_in(
        s,
        "&vec",
        "&map",
        "&record",
        "&strbuf",
        "&i64-vec",
        "&f64-vec",
        "&f32-vec",
        "&i32-vec",
        "&u8-vec"
    )
}

/// True when a raw type expression is a borrow type: a bare borrow symbol (`&strbuf`) or an application headed by
/// one (`(&vec i64)`).
pub fn xa_bor_type_p(typ: Val) -> Val {
    if al_truthy(&(xa_nt_ntb_p(typ))) {
        true
    } else if (symbolp(typ) && (!typ.is_none())) {
        xa_bor_head_p(string_downcase(typ.to_string()))
    } else if (pairp(typ) && symbolp(head(typ)) && (!head(typ).is_none())) {
        xa_bor_head_p(string_downcase(head(typ).to_string()))
    } else {
        None
    }
}

/// Name of a borrow head with its leading `&` removed (`&vec` -> `vec`).
pub fn xa_bor_tail(s: Val) -> Val {
    let n = s.to_string();
    (&n[1..n.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// The base type a borrow type erases to: `(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`, `(&record ...)` ->
/// `(record ...)`. Any other type is returned unchanged.
pub fn xa_bor_erase(typ: Val) -> Val {
    if al_truthy(&(xa_nt_ntb_p(typ))) {
        nth(1, typ)
    } else if xa_bor_type_p(typ).is_none() {
        typ
    } else if pairp(typ) {
        cons(string_to_symbol(xa_bor_tail(head(typ))), tail(typ))
    } else {
        string_to_symbol(xa_bor_tail(typ))
    }
}

/// The `!` spelling of a borrow type, whose shape rules `xa-type-unique-base` already enforces.
pub fn xa_bor_to_bang(typ: Val) -> Val {
    if pairp(typ) {
        cons(string_to_symbol(concat("!", xa_bor_tail(head(typ)))), tail(typ))
    } else {
        string_to_symbol(concat("!", xa_bor_tail(typ)))
    }
}

/// True when the `!` spelling of a borrow type is a well-formed unique type (the same arities `!` accepts), so
/// `xa-type-unique-base` on it cannot fail.
pub fn xa_bor_valid_bang_p(bang: Val) -> Val {
    if pairp(bang) {
        if al_truthy(&(xa_asm_proper_list_p(bang))) {
            {
                let s = string_downcase(head(bang).to_string());
                let base = (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let argc = xa_list_len(tail(bang));
                if (base == "record") {
                    true
                } else if (base == "vec") {
                    ((argc == 1) || ((argc == 2) && (!xa_vecn_parse(bang).is_none())))
                } else if (base == "map") {
                    (argc == 2)
                } else if al_truthy(&(xa_vecn_packed_kind_p(base))) {
                    ((argc == 1) && (!xa_vecn_parse(bang).is_none()))
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else {
        let s = string_downcase(bang.to_string());
        xa_type_fbip_base_p((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Container base code of a borrow type (`"vec"`, `"map"`, `"strbuf"`, a packed kind), raising
/// `Type error: invalid borrow type <t>` for a malformed one.
pub fn xa_bor_base(typ: Val) -> Val {
    let bang = (if al_truthy(&(xa_nt_ntb_p(typ))) { xa_bor_to_bang(nth(2, typ)) } else { xa_bor_to_bang(typ) });
    if al_truthy(&(xa_bor_valid_bang_p(bang))) {
        xa_type_unique_base(bang)
    } else {
        panic!("{}", concat("Type error: invalid borrow type ", typ.to_string()));
    }
}

/// Message for a borrow type outside the top level of a `def` parameter.
pub fn xa_bor_pos_msg() -> Val {
    "Type error: borrow annotation & is only allowed at the top level of a def parameter"
}

/// Rejects a borrow type in a non-parameter position (a return, binder, field or `&rest` type): returns `t`
/// when `typ` is not a borrow type.
pub fn xa_bor_chk_not_here(typ: Val) -> Val {
    if al_truthy(&(xa_bor_type_p(typ))) {
        panic!("{}", xa_bor_pos_msg());
    } else {
        true
    }
}

/// Rejects a borrow type on a lambda or `bind` parameter.
pub fn xa_bor_chk_lambda_param(typ: Val) -> Val {
    if al_truthy(&(xa_bor_type_p(typ))) {
        panic!("{}", "Type error: borrow annotation & is not supported in lambda/bind");
    } else {
        true
    }
}

/// True for a borrow slot: `(bor . base)` in a uniqueness table or `(bor base fname)` in a checker environment.
pub fn xa_bor_slot_p(x: Val) -> Val {
    (pairp(x) && al_eq(head(x), sym("bor")))
}

/// Uniqueness-table slot for a borrow parameter of container base `base`.
pub fn xa_bor_mk_slot(base: Val) -> Val {
    cons(sym("bor"), base)
}

/// Uniqueness-table slot of one parameter's raw type: a base string for `!`, `(bor . base)` for `&`, else nil.
pub fn xa_bor_param_slot(rawt: Val) -> Val {
    if al_truthy(&(xa_type_is_unique_p(rawt))) {
        xa_type_unique_base(rawt)
    } else if al_truthy(&(xa_bor_type_p(rawt))) {
        xa_bor_mk_slot(xa_bor_base(rawt))
    } else {
        None
    }
}

/// 60-bit borrow mask of a uniqueness list: bit `i` set for a borrow slot at parameter index `i < 60`. A borrow at
/// index 60 or above is checked inside its unit but never published (a cross-unit caller then consumes, which is
/// sound).
pub fn xa_bor_mask(pu: Val, idx: Val, acc: Val) -> Val {
    if (pu.is_none() || (idx >= 60)) {
        acc
    } else if al_truthy(&(xa_bor_slot_p(head(pu)))) {
        xa_bor_mask(tail(pu), (idx + 1), (acc | al_wrap((1 << (idx & 63)))))
    } else {
        xa_bor_mask(tail(pu), (idx + 1), acc)
    }
}

/// Decodes a cross-unit borrow mask into a uniqueness list of arity `ar`, keeping every slot `pu0` already gives
/// and turning a set bit over a nil slot into `(bor . "!any")`.
pub fn xa_bor_mask_merge(bmask: Val, pu0: Val, idx: Val, ar: Val, acc: Val) -> Val {
    if (idx >= ar) {
        reverse(acc)
    } else {
        let s0 = (if pairp(pu0) { head(pu0) } else { None });
        let bit = ((idx < 60) && (!((bmask & al_wrap((1 << (idx & 63)))) == 0)));
        let s1 = (if (al_truthy(&(bit)) && s0.is_none()) { xa_bor_mk_slot("!any") } else { s0 });
        xa_bor_mask_merge(bmask, (if pairp(pu0) { tail(pu0) } else { None }), (idx + 1), ar, cons(s1, acc))
    }
}

/// Checker-environment form of a function's uniqueness list: every borrow slot `(bor . base)` becomes
/// `(bor base fname)` so later diagnostics can name the borrowing function.
pub fn xa_bor_env_pu(pu: Val, fname: Val, acc: Val) -> Val {
    if pu.is_none() {
        reverse(acc)
    } else {
        let s = head(pu);
        xa_bor_env_pu(tail(pu), fname, cons((if al_truthy(&(xa_bor_slot_p(s))) { vec![sym("bor"), tail(s), fname] } else { s }), acc))
    }
}

/// True for a `ubor` checker value (a borrowed container read outside a borrow position).
pub fn xa_bor_val_p(v: Val) -> Val {
    (pairp(v) && al_eq(head(v), sym("ubor")))
}

/// Raises the borrow-escape diagnostic for value `v` with `verb` (`be returned`, `be stored in vec` ...).
pub fn xa_bor_err(v: Val, verb: Val) -> Val {
    panic!("{}", concat("Borrow error: borrowed parameter ", concat(nth(3, v), concat(" of ", concat(nth(4, v), concat(" cannot ", verb))))));
}

/// Raises the borrow-escape diagnostic for a borrowed environment entry slot `(bor base fname)` read as `nm`.
pub fn xa_bor_err_slot(nm: Val, slot: Val, verb: Val) -> Val {
    xa_bor_err(vec![sym("ubor"), nth(1, slot), 0, nm, nth(2, slot)], verb)
}

/// Reads a borrowed variable: a read inside a closure body is a capture (checked first, so even a borrow position
/// inside a `lambda` is rejected); a borrow position yields `'shared`; anything else yields a `ubor` value.
pub fn xa_bor_read(nm: Val, slot: Val, vuid: Val, borrow_p: Val, env: Val) -> Val {
    if (vuid < xa_uq_env_lamfloor(env)) {
        xa_bor_err_slot(nm, slot, "be captured by a closure")
    } else if al_truthy(&(borrow_p)) {
        sym("shared")
    } else {
        vec![sym("ubor"), nth(1, slot), vuid, nm, nth(2, slot)]
    }
}

/// Environment slot 0 of a borrowed alias bound from `ubor` value `v`: the alias obeys the same rules.
pub fn xa_bor_alias_slot(v: Val) -> Val {
    vec![sym("bor"), nth(1, v), nth(4, v)]
}

/// Binds every name of `pnames` as a borrowed alias with slot `slot` (an `mv-let` destructuring a borrowed value).
pub fn xa_bor_bind_alias_list(pnames: Val, vars: Val, ld: Val, ad: Val, uid: Val, slot: Val) -> Val {
    if pnames.is_none() {
        cons(vars, uid)
    } else {
        xa_bor_bind_alias_list(tail(pnames), xa_avl_put(head(pnames).to_string(), vec![slot, ld, ad, uid], vars), ld, ad, (uid + 1), slot)
    }
}

/// Builtins that store an argument inside the container they build or update.
pub fn xa_bor_store_ctor_p(fname: Val) -> Val {
    if stringp(fname) {
        xa_str_in(
            fname,
            "cons",
            "list",
            "list*",
            "vec",
            "map",
            "make-map",
            "pvec",
            "pvec-conj",
            "pvec-set",
            "append",
            "put",
            "map-put",
            "vec-set",
            "vec-set!",
            "vec-push",
            "vec-make",
            "__xa_par_vec",
            "make-vec",
            "hash-set",
            "send",
            "spawn",
            "atom",
            "reset!",
            "box",
            "set-box!"
        )
    } else {
        None
    }
}

/// Decides a `ubor` value reaching a call argument of `fname` at 1-based index `i` with uniqueness slot `pt`:
/// a borrow slot re-lends (accepted, `t`); a result-position form (`return-val`, `values`, `catch-return`)
/// returns it; a constructor stores it; any other slot passes it to a non-borrowing parameter.
pub fn xa_bor_call_arg(v: Val, pt: Val, i: Val, fname: Val) -> Val {
    if al_truthy(&(xa_bor_slot_p(pt))) {
        true
    } else if al_truthy(&(xa_str_in((if stringp(fname) { fname } else { "" }), "return-val", "values", "catch-return"))) {
        xa_bor_err(v, "be returned")
    } else if (pt.is_none() && al_truthy(&(xa_bor_store_ctor_p(fname)))) {
        xa_bor_err(v, concat("be stored in ", fname))
    } else {
        xa_bor_err(v, concat("be passed to non-borrowing parameter ", concat(i.to_string(), concat(" of ", (if stringp(fname) { fname } else { "funcall" })))))
    }
}

/// Collects `(vuid . name)` for every bare-symbol `!T` variable an argument list lends to a borrow slot of `pu`,
/// so the call's `chk-borrows` frame rejects a sibling argument that consumes or updates it.
pub fn xa_bor_collect_lent(args: Val, pu: Val, env: Val, acc: Val) -> Val {
    if (args.is_none() || pu.is_none()) {
        acc
    } else {
        let a0 = head(args);
        if (al_truthy(&(xa_bor_slot_p(head(pu)))) && symbolp(a0) && (!a0.is_none())) {
            let hit = xa_avl_get(a0.to_string(), xa_uq_env_vars(env));
            if ((!hit.is_none()) && stringp(nth(0, tail(hit)))) {
                xa_bor_collect_lent(tail(args), tail(pu), env, cons(cons(nth(3, tail(hit)), a0.to_string()), acc))
            } else {
                xa_bor_collect_lent(tail(args), tail(pu), env, acc)
            }
        } else {
            xa_bor_collect_lent(tail(args), tail(pu), env, acc)
        }
    }
}

/// Binder name of the `let` / `let*` frame directly under a `uniq-cast` frame, for the unique-binder diagnostic.
pub fn xa_bor_cast_binder(rem: Val) -> Val {
    if rem.is_none() {
        "?"
    } else {
        let fr = head(rem);
        if (al_eq(head(fr), sym("let-bnd")) || al_eq(head(fr), sym("letstar-bnd"))) {
            (xa_mac_bnd_var(nth(1, fr))).to_string()
        } else if al_eq(head(fr), sym("par-branch")) {
            concat("par-let branch ", (nth(1, fr)).to_string())
        } else {
            "?"
        }
    }
}

/// Uniqueness-table update for the cross-unit borrow masks ` ?xb <name>` the linker seeded into `globs`: a callee
/// without a local entry in `utbl0` (no XIF1 stub) gets `(bor . "!any")` slots, merged with any ` ?xu` slots
/// `utbl` already holds for it, so a caller lends rather than consumes.
pub fn xa_bor_build_ext(ks: Val, globs: Val, funs: Val, utbl0: Val, utbl: Val) -> Val {
    if ks.is_none() {
        utbl
    } else {
        let k = head(ks);
        if (stringp(k) && (k.len() >= 6) && al_truthy(&(string_eq_at(k, 0, " ?xb ")))) {
            let nm = (&k[5..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let vhit = xa_sb_get(k, globs);
            let bmask = (if vhit.is_none() { 0 } else { tail(vhit) });
            let fhit = xa_sb_get(nm, funs);
            if (numberp(bmask) &&
                (bmask > 0) &&
                (!fhit.is_none()) &&
                (xa_sb_has_p(nm, utbl0)).is_none() &&
                (nth(1, tail(fhit)) > 0)) {
                let old = xa_sb_get_val(nm, utbl);
                let pu0 = (if pairp(old) { head(old) } else { None });
                let pu = xa_bor_mask_merge(bmask, pu0, 0, nth(1, tail(fhit)), None);
                let ut1 = xa_sb_put(
                    " ?has_uniq",
                    true,
                    xa_sb_put(nm, cons(pu, (if pairp(old) { tail(old) } else { None })), utbl)
                );
                xa_bor_build_ext(tail(ks), globs, funs, utbl0, ut1)
            } else {
                xa_bor_build_ext(tail(ks), globs, funs, utbl0, utbl)
            }
        } else {
            xa_bor_build_ext(tail(ks), globs, funs, utbl0, utbl)
        }
    }
}

/// Value of a `drop-shared` frame tagged `tag`: a `ubor` value assigned by `__xa_setq` escapes (`be stored by
/// assignment`), one that is the value arm of `and` / `or` stays borrowed for the enclosing join, and every other
/// dropped value is `'shared`.
pub fn xa_bor_drop(val: Val, tag: Val) -> Val {
    if xa_bor_val_p(val).is_none() {
        sym("shared")
    } else if al_eq(tag, sym("setq")) {
        xa_bor_err(val, "be stored by assignment")
    } else if al_eq(tag, sym("andor")) {
        val
    } else {
        sym("shared")
    }
}

/// Value a body-less `cond` clause contributes: its test value when that is borrowed (the clause returns it), else
/// `'shared`.
pub fn xa_bor_tv(val: Val) -> Val {
    if al_truthy(&(xa_bor_val_p(val))) {
        val
    } else {
        sym("shared")
    }
}

/// Explicit-stack scan: true when any symbol inside a type tree is a borrow head, for positions such as trait method
/// signatures where a borrow may appear at no depth.
pub fn xa_bor_tree_has_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        if (symbolp(x) && (!x.is_none())) {
            if al_truthy(&(xa_bor_head_p(string_downcase(x.to_string())))) {
                true
            } else {
                xa_bor_tree_has_loop(tail(stk))
            }
        } else if pairp(x) {
            xa_bor_tree_has_loop(cons(head(x), cons(tail(x), tail(stk))))
        } else {
            xa_bor_tree_has_loop(tail(stk))
        }
    }
}

/// Rejects a borrow type anywhere in a trait method's parameter or return types.
pub fn xa_bor_chk_trait_sig(ps: Val, ret: Val, mdisp: Val, tdisp: Val) -> Val {
    if al_truthy(&(xa_bor_tree_has_loop(vec![ps, ret]))) {
        panic!("{}", concat("Trait error: borrow annotation & is not supported in the signature of method ", concat(mdisp, concat(" of trait ", tdisp))));
    } else {
        true
    }
}

/// Rejects a user type name beginning with `&` (borrow heads are reserved spellings).
pub fn xa_bor_chk_type_name(nm: Val) -> Val {
    if (stringp(nm) && (nm.len() > 0) && (al_at(nm, 0) == 38)) {
        panic!("{}", "Struct error: type names may not begin with &");
    } else {
        true
    }
}

/// The `!T` part of a uniqueness list: borrow slots become nil, and a list with no `!T` slot left becomes nil, for
/// consumers (contract pre-state copies) that only track owned parameters.
pub fn xa_bor_uniq_only(pu: Val) -> Val {
    if xa_uq_any_nonnull_p(pu).is_none() {
        None
    } else {
        xa_bor_uniq_only_loop(pu, None)
    }
}

/// Worker of `xa-bor-uniq-only`.
pub fn xa_bor_uniq_only_loop(pu: Val, acc: Val) -> Val {
    if pu.is_none() {
        reverse(acc)
    } else {
        xa_bor_uniq_only_loop(tail(pu), cons((if stringp(head(pu)) { head(pu) } else { None }), acc))
    }
}

/// `(name . bmask)` pairs of every public function `names` whose uniqueness slots carry a borrow (`UNIQ_BORROW`).
pub fn xa_bor_collect_bexp(names: Val, utbl: Val, acc: Val) -> Val {
    if (names.is_none() || utbl.is_none()) {
        acc
    } else {
        let fname = head(names);
        let uhit = {
            let h1 = xa_sb_get(fname, utbl);
            if h1.is_none() {
                xa_sb_get(string_downcase(fname), utbl)
            } else {
                h1
            }
        };
        let bm = (if (uhit.is_none() || tail(uhit).is_none()) { 0 } else { xa_bor_mask(head(tail(uhit)), 0, 0) });
        xa_bor_collect_bexp(tail(names), utbl, (if (bm > 0) { cons(cons(string_downcase(fname), bm), acc) } else { acc }))
    }
}

/// `(name . bmask)` pairs of the ` ?xb <name>` extern borrow masks this unit's callers were checked against
/// (`UNIQ_BORROW_CHECKED`).
pub fn xa_bor_collect_bchk(ks: Val, globs: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if (stringp(k) && (k.len() >= 6) && al_truthy(&(string_eq_at(k, 0, " ?xb ")))) {
            let vhit = xa_sb_get(k, globs);
            let bm = (if vhit.is_none() { 0 } else { tail(vhit) });
            xa_bor_collect_bchk(tail(ks), globs, if (numberp(bm) && (bm > 0)) {
                cons(
                    cons((&k[5..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), bm),
                    acc
                )
            } else {
                acc
            })
        } else {
            xa_bor_collect_bchk(tail(ks), globs, acc)
        }
    }
}

/// Checked borrow pairs of a module (empty without globals).
pub fn xa_bor_mod_bchk(mod_: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    if globs.is_none() {
        None
    } else {
        xa_bor_collect_bchk(map_keys(globs), globs, None)
    }
}

/// Prepends one `<tag> <name> <mask>` XAO1 line per pair (sorted by name) onto `acc`.
pub fn xa_bor_emit_lines(tag: Val, pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        xa_bor_emit_lines(tag, tail(pairs), cons(xa_cat5(tag, xa_xao_esc(head(p)), " ", tail(p).to_string(), "\n"), acc))
    }
}

/// XAO1 borrow lines of a unit: `UNIQ_BORROW` for public borrowing functions, `UNIQ_BORROW_CHECKED` for checked
/// externs, each only for a non-zero mask (a borrow-free unit's XAO1 text is unchanged).
pub fn xa_bor_fmt_xao(pubs: Val, mod_: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_bor_emit_lines("UNIQ_BORROW ", xa_xao_sort_pairs(xa_bor_collect_bexp(pubs, xa_cmod_utbl(mod_), None), None), __th_1);
    xa_bor_emit_lines("UNIQ_BORROW_CHECKED ", xa_xao_sort_pairs(xa_bor_mod_bchk(mod_), None), __th_2)
}

/// Records an imported sibling's published borrow mask under ` ?xb <name>` (from its XIF1 stub), so this unit's
/// `UNIQ_BORROW_CHECKED` names every borrow its callers relied on. A `&` at index 60 or above has no bit: the stub's
/// slot is dropped to an ordinary parameter by `xa-bor-cap60`.
pub fn xa_bor_record_xb(name: Val, pu: Val, mod_: Val) -> Val {
    let bm = xa_bor_mask(pu, 0, 0);
    if (bm > 0) {
        xa_cmod_upd(
            mod_,
            _globs,
            xa_sb_put(concat(" ?xb ", string_downcase(name)), bm, xa_cmod_xcmglobs(mod_))
        )
    } else {
        mod_
    }
}

/// A cross-unit uniqueness list with every borrow slot at index 60 or above turned into an ordinary parameter: such a
/// borrow is never published, so a caller in another unit must consume rather than lend (sound, only less precise).
pub fn xa_bor_cap60(pu: Val, idx: Val, acc: Val) -> Val {
    if pu.is_none() {
        reverse(acc)
    } else {
        xa_bor_cap60(tail(pu), (idx + 1), cons((if ((idx >= 60) && al_truthy(&(xa_bor_slot_p(head(pu))))) { None } else { head(pu) }), acc))
    }
}

/// Alias-expanded twin of `xa-bor-chk-trait-sig` over a parsed trait method record `(mlow mdisp params ret ...)`
/// (`params` as `(name . type)` pairs): Pass A runs before alias expansion, so a `(type BV (&vec i64))` alias in a
/// method signature is expanded through the trait context's alias table before the borrow ban is applied.
pub fn xa_bor_chk_trait_rec(rec: Val, tdisp: Val, ctx: Val) -> Val {
    xa_bor_chk_trait_sig(xa_bor_exp_param_tys(nth(2, rec), ctx, None), xa_tr_exp_ty(nth(3, rec), None, ctx), nth(1, rec), tdisp)
}

/// Alias-expanded types of `(name . type)` parameter pairs.
pub fn xa_bor_exp_param_tys(ps: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_bor_exp_param_tys(tail(ps), ctx, (if pairp(p) { cons(xa_tr_exp_ty(tail(p), None, ctx), acc) } else { acc }))
    }
}

/// 60-bit borrow mask of `fname` in uniqueness table `ut` (0 when `ut` is nil or `fname` has no `&` parameters).
pub fn xa_bor_utbl_bmask(fname: Val, ut: Val) -> Val {
    if ut.is_none() {
        0
    } else {
        let uhit = xa_uq_utbl_get(fname, ut);
        if (pairp(uhit) && pairp(tail(uhit)) && pairp(head(tail(uhit)))) {
            xa_bor_mask(head(tail(uhit)), 0, 0)
        } else {
            0
        }
    }
}

/// Returns `cmod` with cross-unit ` ?xu`/` ?xb` masks merged into its uniqueness table (a no-op when absent).
pub fn xa_bor_cmod_with_ext(cmod: Val) -> Val {
    let ut0 = xa_cmod_utbl(cmod);
    let ut1 = xa_uq_build_tbl(xa_cmod_xcmfuns(cmod), ut0, xa_cmod_xcmglobs(cmod));
    if al_eq(ut1, ut0) {
        cmod
    } else {
        xa_cmod_set_utbl(cmod, ut1)
    }
}

/// True when `th` is a zero-arg compiler-generated `par-let` thunk `(lambda () body)`.
pub fn xa_borp_thunk_p(th: Val) -> Val {
    (
        pairp(th) &&
        (
            symbolp(head(th)) &&
            (
                (head(th).to_string() == "lambda") &&
                (
                    pairp(tail(th)) &&
                    ((nth(1, th)).is_none() && (pairp(tail(tail(th))) && tail(tail(tail(th))).is_none()))
                )
            )
        )
    )
}

/// True when every element of `ths` is a `(lambda () body)` thunk.
pub fn xa_borp_thunks_p(ths: Val) -> Val {
    if ths.is_none() {
        true
    } else if pairp(ths).is_none() {
        None
    } else if al_truthy(&(xa_borp_thunk_p(head(ths)))) {
        xa_borp_thunks_p(tail(ths))
    } else {
        None
    }
}

/// True when `args` of `__xa_par_run` is the compiler-generated shape `((__xa_par_vec (lambda () body) ...))`.
pub fn xa_borp_shape_p(args: Val) -> Val {
    if pairp(args) {
        if tail(args).is_none() {
            {
                let v = head(args);
                if pairp(v) {
                    if symbolp(head(v)) {
                        if (head(v).to_string() == "__xa_par_vec") {
                            (if pairp(tail(v)) { xa_borp_thunks_p(tail(v)) } else { None })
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
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `kstk` contains an enclosing `par-branch` frame (lexically nested `par-let`).
pub fn xa_borp_in_branch_p(kstk: Val) -> Val {
    if kstk.is_none() {
        None
    } else if (pairp(head(kstk)) && al_eq(head(head(kstk)), sym("par-branch"))) {
        true
    } else {
        xa_borp_in_branch_p(tail(kstk))
    }
}

/// Raises one of the exact Pillar B diagnostics (B1, B2, B3) for a branch index.
pub fn xa_borp_err(kind: Val, ctx: Val, vnm: Val) -> Val {
    panic!("{}", (if al_eq(kind, sym("b1")) { concat("Borrow error: par-let branch ", concat(ctx.to_string(), concat(" cannot return the borrowed variable ", vnm))) } else { (if al_eq(kind, sym("b2")) { concat("Borrow error: par-let branch ", concat(ctx.to_string(), concat(" cannot consume or update the outer unique variable ", concat(vnm, "; par-let branches may only read it")))) } else { concat("Borrow error: par-let branch ", concat(ctx.to_string(), concat(" cannot assign the outer variable ", vnm))) }) }));
}

/// Enters a compiler-generated `par-let` under the outer lambda floor, or falls back to closure capture when lexically nested.
pub fn xa_borp_eval(args: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if al_truthy(&(xa_borp_in_branch_p(kstk))) {
        xa_uq_eval_fn_args(
            args,
            0,
            None,
            "__xa_par_run",
            env,
            dead,
            uid,
            cons(vec![sym("ret-shared")], kstk),
            state
        )
    } else {
        let bodies = xa_mpat_field_subs(tail(head(args)), None);
        xa_uq_eval(
            head(bodies),
            None,
            env,
            dead,
            uid,
            cons(vec![sym("par-branch"), 1, tail(bodies), dead, uid, env], kstk),
            state
        )
    }
}

/// Rejects a `par-let` branch result that is a borrowed `ubor` or an outer `!T` owner (`vuid < floor`) with B1.
pub fn xa_borp_chk_result(i: Val, val: Val, floor: Val) -> Val {
    if al_truthy(&(xa_bor_val_p(val))) {
        xa_borp_err(sym("b1"), i, nth(3, val))
    } else if (pairp(val) && al_eq(head(val), sym("uvar")) && (nth(2, val) < floor)) {
        xa_borp_err(sym("b1"), i, nth(3, val))
    } else {
        true
    }
}

/// Finds the outer variable name bound to `target-uid` in `vars` (or `"?"` if absent).
pub fn xa_borp_uid_name(ks: Val, vars: Val, target_uid: Val) -> Val {
    if ks.is_none() {
        "?"
    } else {
        let k = head(ks);
        let ent = vars.get(k);
        if (pairp(ent) && (nth(3, ent) == target_uid)) {
            k
        } else {
            xa_borp_uid_name(tail(ks), vars, target_uid)
        }
    }
}

/// Rejects any outer unique variable (`uid < floor` live before `par-let`) consumed inside branch `i` with B2.
pub fn xa_borp_outer_dead(i: Val, us: Val, stop: Val, pre_dead: Val, floor: Val, env: Val, found: Val) -> Val {
    if (us.is_none() || al_eq(us, stop)) {
        if found.is_none() {
            true
        } else {
            let vars = xa_uq_env_vars(env);
            xa_borp_err(sym("b2"), i, xa_borp_uid_name((if vars.is_none() { None } else { map_keys(vars) }), vars, found))
        }
    } else {
        let u = head(us);
        let hit = ((u < floor) && (xa_uq_dead_has_p(u, pre_dead)).is_none());
        xa_borp_outer_dead(i, tail(us), stop, pre_dead, floor, env, (if al_truthy(&(hit)) { u } else { found }))
    }
}

/// Continuation for a `par-branch` frame: enforces B1/B2 on branch `i`, then advances to the next branch or exits with `'shared`.
pub fn xa_borp_cont(fr: Val, val: Val, dead: Val, uid: Val, rem: Val, state: Val) -> Val {
    let i = nth(1, fr);
    let bodies = nth(2, fr);
    let pre_dead = nth(3, fr);
    let floor = nth(4, fr);
    let env = nth(5, fr);
    let _rchk = xa_borp_chk_result(i, val, floor);
    let _dchk = xa_borp_outer_dead(i, tail(dead), tail(pre_dead), pre_dead, floor, env, None);
    if bodies.is_none() {
        xa_uq_cont(sym("shared"), pre_dead, uid, rem, state)
    } else {
        xa_uq_eval(
            head(bodies),
            None,
            env,
            pre_dead,
            uid,
            cons(vec![sym("par-branch"), (i + 1), tail(bodies), pre_dead, uid, env], rem),
            state
        )
    }
}

/// Rejects `__xa_setq` of a global (`hit` nil) or outer local (`vuid < floor`) inside any enclosing `par-branch` with B3.
pub fn xa_borp_chk_setq(vn: Val, hit: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        true
    } else if (pairp(head(kstk)) && al_eq(head(head(kstk)), sym("par-branch"))) {
        let fr = head(kstk);
        let i = nth(1, fr);
        let floor = nth(4, fr);
        if (hit.is_none() || (nth(3, tail(hit)) < floor)) {
            xa_borp_err(sym("b3"), i, vn)
        } else {
            xa_borp_chk_setq(vn, hit, tail(kstk))
        }
    } else {
        xa_borp_chk_setq(vn, hit, tail(kstk))
    }
}

/// True when `sk` holds at least one valid PTW container kind (single kind symbol or non-empty `pidx -> kind` map).
pub fn xa_air_ptw_sk_nonempty_p(sk: Val) -> Val {
    if sk.is_none() {
        None
    } else if symbolp(sk) {
        xa_air_ptw_kind_ok_p(sk)
    } else if mapp(sk) {
        (sk.len() > 0)
    } else {
        None
    }
}

/// Uniform kind symbol when every entry in `kmap` shares one kind, else nil (heterogeneous `'mix` or empty).
// local
fn xa_air_ptw_kmap_uniform(ks: Val, kmap: Val, cur: Val) -> Val {
    if ks.is_none() {
        cur
    } else {
        let k = kmap.get(head(ks));
        if k.is_none() {
            None
        } else if cur.is_none() {
            xa_air_ptw_kmap_uniform(tail(ks), kmap, k)
        } else if al_eq(k, cur) {
            xa_air_ptw_kmap_uniform(tail(ks), kmap, cur)
        } else {
            None
        }
    }
}

/// Return the single uniform kind symbol of `sk` (for GFP return-kind seeding), or nil for heterogeneous `'mix` maps.
pub fn xa_air_ptw_sk_uniform(sk: Val) -> Val {
    if sk.is_none() {
        None
    } else if symbolp(sk) {
        if al_truthy(&(xa_air_ptw_kind_ok_p(sk))) {
            sk
        } else {
            None
        }
    } else if mapp(sk) {
        xa_air_ptw_kmap_uniform(map_keys(sk), sk, None)
    } else {
        None
    }
}

/// True when at least two entries of `plist` require the same container kind `want-k` (requiring disjoint provenance roots).
pub fn xa_air_ptw_kind_dup_p(plist: Val, sk: Val, want_k: Val, seen: Val) -> Val {
    if plist.is_none() {
        None
    } else if al_eq(xa_air_ptw_param_kind(sk, head(head(plist))), want_k) {
        if al_truthy(&(seen)) {
            true
        } else {
            xa_air_ptw_kind_dup_p(tail(plist), sk, want_k, true)
        }
    } else {
        xa_air_ptw_kind_dup_p(tail(plist), sk, want_k, seen)
    }
}

/// Seed entry provenance state `pnm -> ('any . pidx)` for local demand-driven writable-param discovery.
// local
fn xa_air_ptw_seed_prov(vps: Val, acc: Val) -> Val {
    if vps.is_none() {
        acc
    } else {
        let p = head(vps);
        xa_air_ptw_seed_prov(tail(vps), map_put(acc, tail(p), cons(sym("any"), head(p))))
    }
}

/// Transfer one block's instructions for local provenance discovery (propagates entry param index across copies and FBIP sets).
// local
fn xa_air_ptw_prov_xfer(insts: Val, i: Val, n: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        if ((op == "l.copy") || (op == "h.refine")) {
            let v = (if pairp(args) { xa_air_pwf_var(head(args)) } else { None });
            let vk = (if v.is_none() { None } else { st.get(v) });
            let st1 = (if dst.is_none() { st } else { (if vk.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, vk) }) });
            xa_air_ptw_prov_xfer(insts, al_wrap((i + 1)), n, st1)
        } else if ((op == "call.rt") && al_truthy(&(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args))))) {
            let v = (if (pairp(args) && pairp(tail(args))) { xa_air_pwf_var(nth(1, args)) } else { None });
            let ve = (if v.is_none() { None } else { st.get(v) });
            let st1 = if ((!ve.is_none()) && (!dst.is_none())) {
                map_put(st, dst, ve)
            } else {
                xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
            };
            xa_air_ptw_prov_xfer(insts, al_wrap((i + 1)), n, st1)
        } else {
            xa_air_ptw_prov_xfer(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st))
        }
    }
}

/// Single RPO pass for local entry-parameter provenance discovery.
// local
fn xa_air_ptw_prov_pass(rpo: Val, blocks: Val, preds: Val, deadf: Val, exits: Val, entry_st: Val, strict_p: Val) -> Val {
    if rpo.is_none() {
        exits
    } else {
        let b = head(rpo);
        if deadf.contains_key(b) {
            xa_air_ptw_prov_pass(tail(rpo), blocks, preds, deadf, exits, entry_st, strict_p)
        } else {
            let blk = al_vec_ref(blocks, b);
            let es = preds.get(b);
            let bps = xa_air_blk_params(blk);
            let st0 = (if ((b == 0) && es.is_none()) { entry_st } else { (if (b == 0) { tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, HashMap::new(), None, strict_p, deadf)) } else { {
                let jr = xa_air_ptw_join_edges(es, exits, bps, HashMap::new(), HashMap::new(), true, strict_p, deadf);
                xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
            } }) });
            let insts = xa_air_blk_insts(blk);
            let st1 = xa_air_ptw_prov_xfer(insts, 0, xa_air_v_ninsts(insts), st0);
            xa_air_ptw_prov_pass(tail(rpo), blocks, preds, deadf, map_put(exits, b, st1), entry_st, strict_p)
        }
    }
}

/// Bounded fixpoint for local entry-parameter provenance discovery.
// local
fn xa_air_ptw_prov_fp(rpo: Val, blocks: Val, preds: Val, deadf: Val, est: Val, exits: Val, prev: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        None
    } else {
        let nex = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, exits, est, (!prev.is_none()));
        if ((!prev.is_none()) && (nex == prev)) {
            nex
        } else {
            xa_air_ptw_prov_fp(rpo, blocks, preds, deadf, est, nex, nex, al_wrap((rounds - 1)))
        }
    }
}

/// Flatten per-block provenance exits `ex` into a `var -> pidx` map for caller-to-callee argument resolution.
// local
fn xa_air_ptw_flat_st(ks: Val, st: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let r = xa_air_ptw_vroot(st.get(k));
        xa_air_ptw_flat_st(tail(ks), st, (if numberp(r) { map_put(acc, k, r) } else { acc }))
    }
}

/// Collect `var -> pidx` across all converged blocks in `ex` (seeded with direct entry params `vps`).
// local
fn xa_air_ptw_flat_exits(bs: Val, ex: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        let st = ex.get(head(bs));
        xa_air_ptw_flat_exits(tail(bs), ex, (if st.is_none() { acc } else { xa_air_ptw_flat_st(map_keys(st), st, acc) }))
    }
}

/// Map each local setter site's container root to its required kind in `kmap`; returns `(kmap . unmatched-p)` or `'conflict`.
// local
fn xa_air_ptw_sites_kmap(sites: Val, ex: Val, kmap: Val, unm: Val) -> Val {
    if sites.is_none() {
        cons(kmap, unm)
    } else {
        let s = head(sites);
        let st = ex.get(nth(0, s));
        let ve = (if st.is_none() { None } else { st.get(nth(4, s)) });
        let pidx = xa_air_ptw_vroot(ve);
        let sk = nth(5, s);
        if (!numberp(pidx)) {
            xa_air_ptw_sites_kmap(tail(sites), ex, kmap, true)
        } else {
            let old = kmap.get(pidx);
            if ((!old.is_none()) && (!(al_eq(old, sk)))) {
                sym("conflict")
            } else if (old.is_none() && (kmap.len() >= 4)) {
                sym("conflict")
            } else {
                xa_air_ptw_sites_kmap(tail(sites), ex, map_put(kmap, pidx, sk), unm)
            }
        }
    }
}

/// Take at most `n` entries from list `xs` in order.
// local
fn xa_air_ptw_take_n(xs: Val, n: i64, acc: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        reverse(acc)
    } else {
        xa_air_ptw_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Build a uniform `pidx -> sk` map for every `(pidx . _)` in `plist`.
// local
fn xa_air_ptw_uniform_kmap(plist: Val, sk: Val, acc: Val) -> Val {
    if plist.is_none() {
        acc
    } else {
        xa_air_ptw_uniform_kmap(tail(plist), sk, map_put(acc, head(head(plist)), sk))
    }
}

/// Try uniform-kind prefixes of `vps` of lengths `k..4` in ascending order so unannotated non-container tail params stay out.
// local
fn xa_air_ptw_try_uniform_prefix(k: Val, rpo: Val, blocks: Val, preds: Val, deadf: Val, sites: Val, vps: Val, sk0: Val) -> Val {
    if (k > 4) {
        None
    } else {
        let vk = xa_air_ptw_take_n(vps, k, None);
        if al_truthy(&(xa_air_ptw_local_sites_ok_p(rpo, blocks, preds, deadf, sites, vk, sk0))) {
            vec![vk, xa_air_ptw_uniform_kmap(vk, sk0, HashMap::new())]
        } else if (xa_list_len(vk) < k) {
            None
        } else {
            xa_air_ptw_try_uniform_prefix(al_wrap((k + 1)), rpo, blocks, preds, deadf, sites, vps, sk0)
        }
    }
}

/// Discover exact `(plist kmap prov-m)` for one PTW candidate (supports `'mix` kinds and up to 4 writable params), or nil.
/// Uses forward RPO pass `ex1` to seed `prov-m` (and callee-rejoined loop-param sites) so back-edges fed by callee twin
/// returns do not erase entry-param provenance before `prop-kinds`; `xa-air-ptw-verify-fp` enforces full strict soundness.
pub fn xa_air_ptw_infer_local(rpo: Val, blocks: Val, preds: Val, deadf: Val, sites: Val, vps: Val, callees: Val) -> Val {
    let est = xa_air_ptw_seed_prov(vps, HashMap::new());
    let ex1 = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, HashMap::new(), est, None);
    let ex = xa_air_ptw_prov_fp(rpo, blocks, preds, deadf, est, ex1, ex1, 7);
    let pm0 = xa_air_ptw_flat_st(map_keys(est), est, HashMap::new());
    let pm1 = xa_air_ptw_flat_exits(map_keys(ex1), ex1, pm0);
    let prov_m = (if ex.is_none() { pm1 } else { xa_air_ptw_flat_exits(map_keys(ex), ex, pm1) });
    if sites.is_none() {
        vec![None, HashMap::new(), prov_m]
    } else if ex.is_none() {
        None
    } else {
        let kr0 = xa_air_ptw_sites_kmap(sites, ex, HashMap::new(), None);
        let kr = if (pairp(kr0) && al_truthy(&(tail(kr0))) && pairp(callees)) {
            xa_air_ptw_sites_kmap(sites, ex1, HashMap::new(), None)
        } else {
            kr0
        };
        if al_eq(kr, sym("conflict")) {
            None
        } else if (!al_truthy(&(tail(kr)))) {
            let km = head(kr);
            if (km.len() == 0) {
                None
            } else {
                vec![xa_air_ptw_filter_vps(vps, km, None), km, prov_m]
            }
        } else if pairp(callees) {
            vec![xa_air_ptw_filter_vps(vps, head(kr), None), head(kr), prov_m]
        } else {
            let sk0 = xa_air_ptw_sites_kind(sites, None);
            if (sk0.is_none() || al_eq(sk0, sym("mix"))) {
                None
            } else {
                let pr = xa_air_ptw_try_uniform_prefix(1, rpo, blocks, preds, deadf, sites, vps, sk0);
                if pr.is_none() {
                    None
                } else {
                    vec![nth(0, pr), nth(1, pr), prov_m]
                }
            }
        }
    }
}

/// Merge callee `cplist`/`csk` parameter demands for call args `cargs` into caller `kmap`, or return `'conflict`.
// local
fn xa_air_ptw_prop_merge_args(cplist: Val, cargs: Val, csk: Val, prov_m: Val, kmap: Val) -> Val {
    if (cplist.is_none() || al_eq(kmap, sym("conflict"))) {
        kmap
    } else {
        let cidx = head(head(cplist));
        let ck = xa_air_ptw_param_kind(csk, cidx);
        let ca = nth(cidx, cargs);
        let cv = (if ca.is_none() { None } else { xa_air_pwf_var(ca) });
        let pidx = (if cv.is_none() { None } else { prov_m.get(cv) });
        if (ck.is_none() || (!numberp(pidx))) {
            xa_air_ptw_prop_merge_args(tail(cplist), cargs, csk, prov_m, kmap)
        } else {
            let old = kmap.get(pidx);
            if ((!old.is_none()) && (!(al_eq(old, ck)))) {
                sym("conflict")
            } else if (old.is_none() && (kmap.len() >= 4)) {
                sym("conflict")
            } else {
                xa_air_ptw_prop_merge_args(tail(cplist), cargs, csk, prov_m, map_put(kmap, pidx, ck))
            }
        }
    }
}

/// Propagate per-param writable kind demands from candidate callees `cs` into caller `kmap` (up to 4 writable params).
pub fn xa_air_ptw_prop_callees(cs: Val, cands: Val, prov_m: Val, kmap: Val) -> Val {
    if (cs.is_none() || al_eq(kmap, sym("conflict"))) {
        kmap
    } else {
        let c = head(cs);
        let cr = cands.get(head(tail(c)));
        if (cr.is_none() || (!al_truthy(&(xa_air_ptw_sk_nonempty_p(cr[3]))))) {
            xa_air_ptw_prop_callees(tail(cs), cands, prov_m, kmap)
        } else {
            xa_air_ptw_prop_callees(tail(cs), cands, prov_m, xa_air_ptw_prop_merge_args(cr[1], tail(tail(c)), cr[3], prov_m, kmap))
        }
    }
}

/// Self-test helper verifying 3-param same-kind pairwise aliasing rejection (`0==1`, `0==2`, `1==2`) and heterogeneous
/// `'mix` kind-map validation (including mixed `{i64, f64, f64}` aliasing rejection) in `xa-air-ptw-call-args-ok-p`.
pub fn xa_air_ptw_st_mix3_ok_p() -> Val {
    let st = map_put(map_put(map_put(map_put(map_put(HashMap::new(), "a", cons(sym("f64"), "ra")), "b", cons(sym("f64"), "rb")), "c", cons(sym("f64"), "rc")), "iv", cons(sym("i64"), "ri")), "uv", cons(sym("u8"), "ru"));
    let pl3 = vec![cons(0, "p0"), cons(1, "p1"), cons(2, "p2")];
    let km3 = map_put(map_put(map_put(HashMap::new(), 0, sym("i64")), 1, sym("f64")), 2, sym("u8"));
    let km_dup = map_put(map_put(map_put(HashMap::new(), 0, sym("i64")), 1, sym("f64")), 2, sym("f64"));
    if al_truthy(&(xa_air_ptw_call_args_ok_p(
            pl3,
            vec![vec![sym("var"), "a"], vec![sym("var"), "b"], vec![sym("var"), "c"]],
            st,
            sym("f64")
        ))) {
        if (!(al_truthy(&(xa_air_ptw_call_args_ok_p(
                pl3,
                vec![vec![sym("var"), "a"], vec![sym("var"), "a"], vec![sym("var"), "c"]],
                st,
                sym("f64")
            ))))) {
            if (!(al_truthy(&(xa_air_ptw_call_args_ok_p(
                    pl3,
                    vec![vec![sym("var"), "a"], vec![sym("var"), "b"], vec![sym("var"), "a"]],
                    st,
                    sym("f64")
                ))))) {
                if (!(al_truthy(&(xa_air_ptw_call_args_ok_p(
                        pl3,
                        vec![vec![sym("var"), "a"], vec![sym("var"), "b"], vec![sym("var"), "b"]],
                        st,
                        sym("f64")
                    ))))) {
                    if al_truthy(&(xa_air_ptw_call_args_ok_p(
                            pl3,
                            vec![vec![sym("var"), "iv"], vec![sym("var"), "a"], vec![sym("var"), "uv"]],
                            st,
                            km3
                        ))) {
                        if (!(al_truthy(&(xa_air_ptw_call_args_ok_p(
                                pl3,
                                vec![vec![sym("var"), "a"], vec![sym("var"), "iv"], vec![sym("var"), "uv"]],
                                st,
                                km3
                            ))))) {
                            if al_truthy(&(xa_air_ptw_call_args_ok_p(
                                    pl3,
                                    vec![vec![sym("var"), "iv"], vec![sym("var"), "a"], vec![sym("var"), "b"]],
                                    st,
                                    km_dup
                                ))) {
                                (!(al_truthy(&(xa_air_ptw_call_args_ok_p(
                                    pl3,
                                    vec![vec![sym("var"), "iv"], vec![sym("var"), "a"], vec![sym("var"), "a"]],
                                    st,
                                    km_dup
                                )))))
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

