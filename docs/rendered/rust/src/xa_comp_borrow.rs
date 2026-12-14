// [Alien pure view (rust) | 57 fns, 0 structs | 0 effectful]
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
        if al_truthy(&(xa_proper_list_p(bang))) {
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

/// Extracts the list of branch body expressions from a validated `__xa_par_vec` thunk list.
pub fn xa_borp_thunk_bodies(ths: Val, acc: Val) -> Val {
    if ths.is_none() {
        reverse(acc)
    } else {
        xa_borp_thunk_bodies(tail(ths), cons(nth(2, head(ths)), acc))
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
        let bodies = xa_borp_thunk_bodies(tail(head(args)), None);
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

