// [Alien pure view (rust) | 130 fns, 0 structs | 0 effectful]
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
        } else if ((op == "l.select") && (xa_list_len(args) == 3) && (!dst.is_none())) {
            let va = xa_air_pwf_var(nth(1, args));
            let vb = xa_air_pwf_var(nth(2, args));
            let mv = if (va.is_none() || vb.is_none()) {
                None
            } else {
                xa_air_ptw_meet_val(st.get(va), st.get(vb))
            };
            let st1 = (if mv.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, mv) });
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

/// Self-test helper verifying root-PTW `cold-ok` `fbox` alignment (rejecting `fbox` after `call ro_id`, accepting clean `fbox`)
/// and `ext-tc` kill-on-return in `xa-air-ptw-root-xfer`.
pub fn xa_air_ptw_st_root_fbox_ok_p() -> Val {
    let i_ro = xa_air_mk_inst(
        vec![vec!["y", "i64"]],
        "call",
        vec![vec![sym("imm-sym"), "ro_id"], vec![sym("var"), "i"]],
        None,
        None,
        None
    );
    let i_al = xa_air_mk_inst(
        vec![vec!["p0", "ptr"]],
        "l.alloc",
        vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]],
        None,
        None,
        None
    );
    let i_st = xa_air_mk_inst(
        None,
        "l.store",
        vec![
            vec![sym("imm-type"), "f64"],
            vec![sym("var"), "p0"],
            vec![sym("imm-i"), 8],
            vec![sym("var"), "fv"]
        ],
        None,
        None,
        None
    );
    let i_tg = xa_air_mk_inst(
        vec![vec!["bx", "val"]],
        "l.tag",
        vec![vec![sym("var"), "p0"], vec![sym("imm-i"), 5]],
        None,
        None,
        None
    );
    let i_fb = xa_air_mk_inst(
        vec![vec!["v1", "val"]],
        "call.rt",
        vec![
            vec![sym("imm-sym"), "rt_fbip_f64_vec_set"],
            vec![sym("var"), "v"],
            vec![sym("var"), "i"],
            vec![sym("var"), "bx"]
        ],
        None,
        None,
        None
    );
    let i_lf = xa_air_mk_inst(
        vec![vec!["v2", "val"]],
        "call",
        vec![vec![sym("imm-sym"), "leaf_f"], vec![sym("var"), "v1"], vec![sym("var"), "i"]],
        None,
        None,
        None
    );
    let i_ex = xa_air_mk_inst(
        vec![vec!["c", "val"]],
        "call",
        vec![vec![sym("imm-sym"), "b_ext"], vec![sym("var"), "v"]],
        None,
        None,
        None
    );
    let i_l2 = xa_air_mk_inst(
        vec![vec!["v3", "val"]],
        "call",
        vec![vec![sym("imm-sym"), "leaf_f"], vec![sym("var"), "v"], vec![sym("var"), "i"]],
        None,
        None,
        None
    );
    let rec_l = vec![None, vec![cons(0, "v")], None, sym("f64"), None, None, None, None, None, None, None];
    let tw = map_put(map_put(HashMap::new(), "leaf_f", rec_l), "b_ext", rec_l);
    let env = vec![
        tw,
        map_put(HashMap::new(), "ro_id", true),
        map_put(HashMap::new(), "leaf_f", sym("f64")),
        map_put(HashMap::new(), "b_ext", true)
    ];
    let st0 = map_put(HashMap::new(), "v", cons(sym("f64"), "v"));
    let uses = map_put(map_put(HashMap::new(), "p0", 2), "bx", 1);
    let r_neg = xa_air_ptw_root_xfer(vec![i_ro, i_al, i_st, i_tg, i_fb, i_lf], 0, 6, true, st0, env, uses, HashMap::new(), None, 0, None);
    let r_pos = xa_air_ptw_root_xfer(vec![i_al, i_st, i_tg, i_fb, i_lf], 0, 5, true, st0, env, uses, HashMap::new(), None, 0, None);
    let r_ext = xa_air_ptw_root_xfer(vec![i_ex, i_l2], 0, 2, None, st0, env, uses, HashMap::new(), None, 0, None);
    (
        (head(r_neg).len() == 0) &&
        (
            (head(tail(r_neg)) == 0) &&
            (
                (head(r_pos).len() > 0) &&
                ((head(tail(r_pos)) == 1) && ((head(r_ext).len() == 0) && (head(tail(r_ext)) == 1)))
            )
        )
    )
}

/// Construct a prefixed fresh block/SSA name `<pfx><tag>_<sfx>`.
pub fn xa_air_ptw_nm_p(pfx: Val, s: Val, fs: Val) -> Val {
    concat(pfx, concat(s, concat("_", fs)))
}

/// True when operand `op` is a `var` carrying the `"fix"` fact in `valtbl`.
pub fn xa_air_ptw_val_fix_p(op: Val, valtbl: Val) -> Val {
    if (!valtbl.is_none()) {
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(op), valtbl), "fix")
        } else {
            None
        }
    } else {
        None
    }
}

/// Match a 4-inst cold `fbox` sequence (`l.alloc 16 4312`, `l.store f64`, `l.tag 5`, `call.rt rt_fbip_f{64,32}_vec_set`)
/// starting at `insts[k]`, verifying local-only uses of `p0` (2) and `bx` (1); returns `(kind v idx fv dst)` or nil.
pub fn xa_air_ptw_match_fbox_at(insts: Val, k: i64, n: i64, uses: Val) -> Val {
    if (al_wrap((k + 4)) > n) {
        None
    } else {
        let i0 = xa_air_v_inst_at(insts, k);
        let i1 = xa_air_v_inst_at(insts, al_wrap((k + 1)));
        let i2 = xa_air_v_inst_at(insts, al_wrap((k + 2)));
        let i3 = xa_air_v_inst_at(insts, al_wrap((k + 3)));
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        let a3 = xa_air_inst_args(i3);
        let p0 = xa_air_pwf_dst(i0);
        let bx = xa_air_pwf_dst(i2);
        let dst = xa_air_pwf_dst(i3);
        let rtn = if ((xa_air_pwf_op(i3) == "call.rt") && (xa_list_len(a3) == 4) && (!dst.is_none())) {
            xa_air_v_callee_name(a3)
        } else {
            None
        };
        let kind = (if (rtn == "rt_fbip_f64_vec_set") { sym("f64") } else { (if (rtn == "rt_fbip_f32_vec_set") { sym("f32") } else { None }) });
        if ((!kind.is_none()) &&
            (!p0.is_none()) &&
            (!bx.is_none()) &&
            xa_air_inst_attrs(i0).is_none() &&
            xa_air_inst_attrs(i1).is_none() &&
            xa_air_inst_attrs(i2).is_none() &&
            xa_air_inst_attrs(i3).is_none() &&
            (xa_air_pwf_op(i0) == "l.alloc") &&
            (a0 == vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]]) &&
            (xa_air_pwf_op(i1) == "l.store") &&
            (xa_list_len(a1) == 4) &&
            (nth(0, a1) == vec![sym("imm-type"), "f64"]) &&
            (xa_air_pwf_var(nth(1, a1)) == p0) &&
            (nth(2, a1) == vec![sym("imm-i"), 8]) &&
            (xa_air_pwf_op(i2) == "l.tag") &&
            (xa_list_len(a2) == 2) &&
            (xa_air_pwf_var(nth(0, a2)) == p0) &&
            (nth(1, a2) == vec![sym("imm-i"), 5]) &&
            (xa_air_pwf_var(nth(3, a3)) == bx) &&
            (xa_air_ipa_get_cnt(uses, p0) == 2) &&
            (xa_air_ipa_get_cnt(uses, bx) == 1)) {
            vec![kind, nth(1, a3), nth(2, a3), nth(3, a1), dst]
        } else {
            None
        }
    }
}

/// Add a `"fix"` fact to `vt` for every `l.fix.word` result of `insts[i..n)` (a fixnum by construction).
// local
fn xa_air_ptw_fixword_vt_insts(insts: Val, i: i64, n: i64, vt: Val) -> Val {
    if (i >= n) {
        vt
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let d = xa_air_pwf_dst(ins);
        let e = (if d.is_none() { None } else { vt.get(d) });
        xa_air_ptw_fixword_vt_insts(insts, al_wrap((i + 1)), n, if ((!d.is_none()) && (xa_air_pwf_op(ins) == "l.fix.word")) {
            map_put(vt, d, if pairp(e) {
                vec![nth(0, e), nth(1, e), cons("fix", nth(2, e))]
            } else {
                vec![d, "val", vec!["fix"]]
            })
        } else {
            vt
        })
    }
}

/// Fixnum-augmented value table over `blocks[b..nb)` for cold `rt_fbip_i64_vec_set` expansion.
pub fn xa_air_ptw_fixword_vt(blocks: Val, b: i64, nb: i64, vt: Val) -> Val {
    if (b >= nb) {
        vt
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_ptw_fixword_vt(blocks, al_wrap((b + 1)), nb, xa_air_ptw_fixword_vt_insts(insts, 0, xa_air_v_ninsts(insts), vt))
    }
}

/// Match an expandable 1-inst `rt_fbip_*_vec_set` at `insts[k]`: `(tag rk v idx val dst width)` or nil.
pub fn xa_air_ptw_match_fbip1_at(insts: Val, k: i64, valtbl: Val) -> Val {
    let ins = xa_air_v_inst_at(insts, k);
    let args = xa_air_inst_args(ins);
    let dst = xa_air_pwf_dst(ins);
    let rtn = if ((xa_air_pwf_op(ins) == "call.rt") &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(args) == 4) &&
            (!dst.is_none())) {
        xa_air_v_callee_name(args)
    } else {
        None
    };
    if rtn.is_none() {
        None
    } else if (rtn == "rt_fbip_i32_vec_set") {
        vec![sym("i32"), sym("i32"), nth(1, args), nth(2, args), nth(3, args), dst, 0]
    } else if (rtn == "rt_fbip_u8_vec_set") {
        vec![sym("u8"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 0]
    } else if ((rtn == "rt_fbip_i64_vec_set") && al_truthy(&(xa_air_ptw_val_fix_p(nth(3, args), valtbl)))) {
        vec![sym("i64"), sym("i64"), nth(1, args), nth(2, args), nth(3, args), dst, 0]
    } else if (rtn == "rt_fbip_u8_vec_set_u16") {
        vec![sym("u8w"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 2]
    } else if (rtn == "rt_fbip_u8_vec_set_u32") {
        vec![sym("u8w"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 4]
    } else if (rtn == "rt_fbip_u8_vec_set_u56") {
        vec![sym("u8w"), sym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 7]
    } else {
        None
    }
}

/// Match any expandable cold FBIP setter at `insts[k]` whose container is proven of matching kind in `b-st`.
/// Returns `(tag step rk v idx val-or-fv dst width)` or nil.
pub fn xa_air_ptw_match_cold_at(insts: Val, k: i64, n: i64, b_st: Val, uses: Val, valtbl: Val) -> Val {
    let fb = xa_air_ptw_match_fbox_at(insts, k, n, uses);
    if (!fb.is_none()) {
        let vnm = xa_air_pwf_var(nth(1, fb));
        if ((!vnm.is_none()) && al_eq(xa_air_ptw_vk(b_st.get(vnm)), nth(0, fb))) {
            vec![sym("fbox"), 4, nth(0, fb), nth(1, fb), nth(2, fb), nth(3, fb), nth(4, fb), 0]
        } else {
            None
        }
    } else {
        let f1 = xa_air_ptw_match_fbip1_at(insts, k, valtbl);
        if f1.is_none() {
            None
        } else {
            let vnm = xa_air_pwf_var(nth(2, f1));
            if ((!vnm.is_none()) && al_eq(xa_air_ptw_vk(b_st.get(vnm)), nth(1, f1))) {
                vec![nth(0, f1), 1, nth(1, f1), nth(2, f1), nth(3, f1), nth(4, f1), nth(5, f1), nth(6, f1)]
            } else {
                None
            }
        }
    }
}

/// Emit prefixed `u8` word-store instructions for `width` in `{2, 4, 7}`.
// local
fn xa_air_ptw_u8w_st_p(width: Val, v_op: Val, v_bi: Val, v_iv: Val, pfx: Val, fs: Val) -> Val {
    let t1 = xa_air_ptw_nm_p(pfx, "wt1", fs);
    let s1 = xa_air_ptw_nm_p(pfx, "ws1", fs);
    let t2 = xa_air_ptw_nm_p(pfx, "wt2", fs);
    let s2 = xa_air_ptw_nm_p(pfx, "ws2", fs);
    let t3 = xa_air_ptw_nm_p(pfx, "wt3", fs);
    if (width == 2) {
        vec![
            xa_air_mk_inst(
                vec![vec![t1, "i16"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i16"], vec![sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), t1]
                ],
                None,
                None,
                None
            )
        ]
    } else if (width == 4) {
        vec![
            xa_air_mk_inst(
                vec![vec![t1, "i32"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i32"], vec![sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), t1]
                ],
                None,
                None,
                None
            )
        ]
    } else {
        vec![
            xa_air_mk_inst(
                vec![vec![t1, "i32"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i32"], vec![sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), t1]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![s1, "i64"]],
                "l.shr",
                vec![vec![sym("var"), v_iv], vec![sym("imm-i"), 32]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![t2, "i16"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i16"], vec![sym("var"), s1]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 15],
                    vec![sym("var"), t2]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![s2, "i64"]],
                "l.shr",
                vec![vec![sym("var"), v_iv], vec![sym("imm-i"), 48]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![t3, "i8"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i8"], vec![sym("var"), s2]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i8"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 17],
                    vec![sym("var"), t3]
                ],
                None,
                None,
                None
            )
        ]
    }
}

/// Build zero-alloc `nogc` index-check + negative-wrap prefix `(b0 b1 b2 b2b b-oob)` jumping to `b-ok(bi)` or `b-oob`.
// local
fn xa_air_ptw_exp_idx_blks(enm: Val, bid: Val, v_op: Val, idx_op: Val, b_ok: Val, pfx: Val, fs: Val) -> Val {
    let b_idx = xa_air_ptw_nm_p(pfx, "idx", fs);
    let b_neg = xa_air_ptw_nm_p(pfx, "neg", fs);
    let b_ng2 = xa_air_ptw_nm_p(pfx, "ng2", fs);
    let b_oob = xa_air_ptw_nm_p(pfx, "oob", fs);
    let v_wi = xa_air_ptw_nm_p(pfx, "wi", fs);
    let v_itg = xa_air_ptw_nm_p(pfx, "itg", fs);
    let v_iok = xa_air_ptw_nm_p(pfx, "iok", fs);
    let v_i = xa_air_ptw_nm_p(pfx, "i", fs);
    let v_n = xa_air_ptw_nm_p(pfx, "n", fs);
    let v_ic = xa_air_ptw_nm_p(pfx, "ic", fs);
    let v_lt0 = xa_air_ptw_nm_p(pfx, "lt0", fs);
    let v_i2 = xa_air_ptw_nm_p(pfx, "i2", fs);
    let v_u2 = xa_air_ptw_nm_p(pfx, "u2", fs);
    let b0 = xa_air_mk_blk(
        bid,
        enm,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(vec![vec![v_wi, "i64"]], "l.val.bits", vec![idx_op], None, None, None),
                xa_air_mk_inst(
                    vec![vec![v_itg, "i64"]],
                    "l.and",
                    vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 7]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![v_iok, "b1"]],
                    "l.eq",
                    vec![vec![sym("var"), v_itg], vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), v_iok], vec![sym("blk-ref"), b_idx, None], vec![sym("blk-ref"), b_oob, None]],
            None,
            None
        ),
        vec!["cold"]
    );
    let b1 = xa_air_mk_blk(
        0,
        b_idx,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![v_i, "i64"]],
                    "l.sar",
                    vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 3]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![v_n, "i64"]],
                    "l.load",
                    vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![v_ic, "b1"]],
                    "l.ult",
                    vec![vec![sym("var"), v_i], vec![sym("var"), v_n]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), v_ic],
                vec![sym("blk-ref"), b_ok, vec![vec![sym("var"), v_i]]],
                vec![sym("blk-ref"), b_neg, None]
            ],
            None,
            None
        ),
        vec!["cold"]
    );
    let b2 = xa_air_mk_blk(
        0,
        b_neg,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![v_lt0, "b1"]],
                    "l.lt",
                    vec![vec![sym("var"), v_i], vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), v_lt0], vec![sym("blk-ref"), b_ng2, None], vec![sym("blk-ref"), b_oob, None]],
            None,
            None
        ),
        vec!["cold"]
    );
    let b2b = xa_air_mk_blk(
        0,
        b_ng2,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![v_i2, "i64"]],
                    "l.add",
                    vec![vec![sym("var"), v_i], vec![sym("var"), v_n]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![v_u2, "b1"]],
                    "l.ult",
                    vec![vec![sym("var"), v_i2], vec![sym("var"), v_n]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), v_u2],
                vec![sym("blk-ref"), b_ok, vec![vec![sym("var"), v_i2]]],
                vec![sym("blk-ref"), b_oob, None]
            ],
            None,
            None
        ),
        vec!["cold"]
    );
    let b_ob = xa_air_mk_blk(
        0,
        b_oob,
        None,
        xa_air_list_to_vec(None),
        xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "bounds"]], None, None),
        vec!["cold"]
    );
    vec![b0, b1, b2, b2b, b_ob]
}

/// Build zero-alloc `nogc` blocks for an `i32`/`u8`/`i64` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
// local
fn xa_air_ptw_exp_int_blks(m: Val, enm: Val, bid: Val, pfx: Val, fs: Val, jbn: Val, jargs: Val) -> Val {
    let tag = nth(0, m);
    let v_op = nth(3, m);
    let idx_op = nth(4, m);
    let val_op = nth(5, m);
    let is_i32 = al_eq(tag, sym("i32"));
    let is_i64 = al_eq(tag, sym("i64"));
    let b_cv = xa_air_ptw_nm_p(pfx, "cv", fs);
    let b_nv = xa_air_ptw_nm_p(pfx, "nv", fs);
    let b_rg = xa_air_ptw_nm_p(pfx, "rg", fs);
    let b_st = xa_air_ptw_nm_p(pfx, "st", fs);
    let b_ti = xa_air_ptw_nm_p(pfx, "ti", fs);
    let b_rng = xa_air_ptw_nm_p(pfx, "rng", fs);
    let v_bi = xa_air_ptw_nm_p(pfx, "bi", fs);
    let v_wv = xa_air_ptw_nm_p(pfx, "wv", fs);
    let v_vtg = xa_air_ptw_nm_p(pfx, "vtg", fs);
    let v_vok = xa_air_ptw_nm_p(pfx, "vok", fs);
    let v_big = xa_air_ptw_nm_p(pfx, "big", fs);
    let v_iv = xa_air_ptw_nm_p(pfx, "iv", fs);
    let v_tr = xa_air_ptw_nm_p(pfx, "tr", fs);
    let v_sx = xa_air_ptw_nm_p(pfx, "sx", fs);
    let v_rok = xa_air_ptw_nm_p(pfx, "rok", fs);
    let ib = xa_air_ptw_exp_idx_blks(enm, bid, v_op, idx_op, b_cv, pfx, fs);
    let b3 = xa_air_mk_blk(
        0,
        b_cv,
        vec![vec![v_bi, "i64", None]],
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(vec![vec![v_wv, "i64"]], "l.val.bits", vec![val_op], None, None, None),
                xa_air_mk_inst(
                    vec![vec![v_vtg, "i64"]],
                    "l.and",
                    vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 7]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![v_vok, "b1"]],
                    "l.eq",
                    vec![vec![sym("var"), v_vtg], vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), v_vok],
                vec![sym("blk-ref"), (if al_truthy(&(is_i64)) { b_st } else { b_rg }), None],
                vec![sym("blk-ref"), (if al_truthy(&(is_i64)) { b_ti } else { b_nv }), None]
            ],
            None,
            None
        ),
        vec!["cold"]
    );
    let b6 = xa_air_mk_blk(
        0,
        b_st,
        None,
        xa_air_list_to_vec(
            (if al_truthy(&(is_i64)) { vec![
                xa_air_mk_inst(
                    vec![vec![v_iv, "i64"]],
                    "l.sar",
                    vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 3]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    None,
                    "l.storex",
                    vec![
                        vec![sym("imm-type"), "i64"],
                        v_op,
                        vec![sym("var"), v_bi],
                        vec![sym("imm-i"), 8],
                        vec![sym("imm-i"), 11],
                        vec![sym("var"), v_iv]
                    ],
                    None,
                    None,
                    None
                )
            ] } else { (if al_truthy(&(is_i32)) { vec![
                xa_air_mk_inst(
                    None,
                    "l.storex",
                    vec![
                        vec![sym("imm-type"), "i32"],
                        v_op,
                        vec![sym("var"), v_bi],
                        vec![sym("imm-i"), 4],
                        vec![sym("imm-i"), 11],
                        vec![sym("var"), v_tr]
                    ],
                    None,
                    None,
                    None
                )
            ] } else { vec![
                xa_air_mk_inst(
                    vec![vec![v_tr, "i8"]],
                    "l.trunc",
                    vec![vec![sym("imm-type"), "i8"], vec![sym("var"), v_iv]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    None,
                    "l.storex",
                    vec![
                        vec![sym("imm-type"), "i8"],
                        v_op,
                        vec![sym("var"), v_bi],
                        vec![sym("imm-i"), 1],
                        vec![sym("imm-i"), 11],
                        vec![sym("var"), v_tr]
                    ],
                    None,
                    None,
                    None
                )
            ] }) })
        ),
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jbn, jargs]], None, None),
        vec!["cold"]
    );
    let b8 = xa_air_mk_blk(
        0,
        b_ti,
        None,
        xa_air_list_to_vec(None),
        xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "int"]], None, None),
        vec!["cold"]
    );
    if al_truthy(&(is_i64)) {
        cons(head(ib), xa_append_fast(tail(ib), vec![b3, b6, b8]))
    } else {
        let b4 = xa_air_mk_blk(
            0,
            b_nv,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_big, "b1"]],
                        "l.eq",
                        vec![vec![sym("var"), v_vtg], vec![sym("imm-i"), 6]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_big], vec![sym("blk-ref"), b_rng, None], vec![sym("blk-ref"), b_ti, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b5 = xa_air_mk_blk(
            0,
            b_rg,
            None,
            xa_air_list_to_vec(
                if al_truthy(&(is_i32)) {
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_iv, "i64"]],
                            "l.sar",
                            vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_tr, "i32"]],
                            "l.trunc",
                            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), v_iv]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_sx, "i64"]],
                            "l.sext",
                            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), v_tr]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_rok, "b1"]],
                            "l.eq",
                            vec![vec![sym("var"), v_sx], vec![sym("var"), v_iv]],
                            None,
                            None,
                            None
                        )
                    ]
                } else {
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_iv, "i64"]],
                            "l.sar",
                            vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_rok, "b1"]],
                            "l.ule",
                            vec![vec![sym("var"), v_iv], vec![sym("imm-i"), 255]],
                            None,
                            None,
                            None
                        )
                    ]
                }
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_rok], vec![sym("blk-ref"), b_st, None], vec![sym("blk-ref"), b_rng, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b9 = xa_air_mk_blk(
            0,
            b_rng,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        vec![vec![sym("imm-sym"), (if al_truthy(&(is_i32)) { "rt_err_i32_rng" } else { "rt_err_u8_rng" })]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term("unreachable", None, None, None),
            vec!["cold"]
        );
        cons(head(ib), xa_append_fast(tail(ib), vec![b3, b4, b5, b6, b8, b9]))
    }
}

/// Build zero-alloc `nogc` blocks for an `fbox` or `u8w` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
// local
fn xa_air_ptw_exp_other_blks(m: Val, enm: Val, bid: Val, pfx: Val, fs: Val, jbn: Val, jargs: Val) -> Val {
    let tag = nth(0, m);
    let rk = nth(2, m);
    let v_op = nth(3, m);
    let idx_op = nth(4, m);
    let val_op = nth(5, m);
    let w = nth(7, m);
    if al_eq(tag, sym("fbox")) {
        let b_st = xa_air_ptw_nm_p(pfx, "fst", fs);
        let v_bi = xa_air_ptw_nm_p(pfx, "fbi", fs);
        let v_f32 = xa_air_ptw_nm_p(pfx, "ff32", fs);
        let ib = xa_air_ptw_exp_idx_blks(enm, bid, v_op, idx_op, b_st, pfx, fs);
        let bst = xa_air_mk_blk(
            0,
            b_st,
            vec![vec![v_bi, "i64", None]],
            xa_air_list_to_vec(
                if al_eq(rk, sym("f64")) {
                    vec![
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            vec![
                                vec![sym("imm-type"), "f64"],
                                v_op,
                                vec![sym("var"), v_bi],
                                vec![sym("imm-i"), 8],
                                vec![sym("imm-i"), 11],
                                val_op
                            ],
                            None,
                            None,
                            None
                        )
                    ]
                } else {
                    vec![
                        xa_air_mk_inst(vec![vec![v_f32, "f32"]], "l.cvt.f32.f64", vec![val_op], None, None, None),
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            vec![
                                vec![sym("imm-type"), "f32"],
                                v_op,
                                vec![sym("var"), v_bi],
                                vec![sym("imm-i"), 4],
                                vec![sym("imm-i"), 11],
                                vec![sym("var"), v_f32]
                            ],
                            None,
                            None,
                            None
                        )
                    ]
                }
            ),
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jbn, jargs]], None, None),
            vec!["cold"]
        );
        cons(head(ib), xa_append_fast(tail(ib), vec![bst]))
    } else {
        let b_i1 = xa_air_ptw_nm_p(pfx, "wi1", fs);
        let b_i2 = xa_air_ptw_nm_p(pfx, "wi2", fs);
        let b_cv = xa_air_ptw_nm_p(pfx, "wcv", fs);
        let b_st = xa_air_ptw_nm_p(pfx, "wst", fs);
        let b_oob = xa_air_ptw_nm_p(pfx, "woob", fs);
        let b_ti = xa_air_ptw_nm_p(pfx, "wti", fs);
        let v_wi = xa_air_ptw_nm_p(pfx, "wwi", fs);
        let v_itg = xa_air_ptw_nm_p(pfx, "wit", fs);
        let v_iok = xa_air_ptw_nm_p(pfx, "wik", fs);
        let v_i = xa_air_ptw_nm_p(pfx, "wi", fs);
        let v_n = xa_air_ptw_nm_p(pfx, "wn", fs);
        let v_okn = xa_air_ptw_nm_p(pfx, "won", fs);
        let v_lim = xa_air_ptw_nm_p(pfx, "wlm", fs);
        let v_ic = xa_air_ptw_nm_p(pfx, "wic", fs);
        let v_wv = xa_air_ptw_nm_p(pfx, "wwv", fs);
        let v_vtg = xa_air_ptw_nm_p(pfx, "wvt", fs);
        let v_vok = xa_air_ptw_nm_p(pfx, "wvk", fs);
        let v_iv = xa_air_ptw_nm_p(pfx, "wiv", fs);
        let b0 = xa_air_mk_blk(
            bid,
            enm,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(vec![vec![v_wi, "i64"]], "l.val.bits", vec![idx_op], None, None, None),
                    xa_air_mk_inst(
                        vec![vec![v_itg, "i64"]],
                        "l.and",
                        vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 7]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_iok, "b1"]],
                        "l.eq",
                        vec![vec![sym("var"), v_itg], vec![sym("imm-i"), 0]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_iok], vec![sym("blk-ref"), b_i1, None], vec![sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b1 = xa_air_mk_blk(
            0,
            b_i1,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_i, "i64"]],
                        "l.sar",
                        vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_n, "i64"]],
                        "l.load",
                        vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_okn, "b1"]],
                        "l.ule",
                        vec![vec![sym("imm-i"), al_wrap((w - 1))], vec![sym("var"), v_n]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_okn], vec![sym("blk-ref"), b_i2, None], vec![sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b2 = xa_air_mk_blk(
            0,
            b_i2,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_lim, "i64"]],
                        "l.sub",
                        vec![vec![sym("var"), v_n], vec![sym("imm-i"), al_wrap((w - 1))]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_ic, "b1"]],
                        "l.ult",
                        vec![vec![sym("var"), v_i], vec![sym("var"), v_lim]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_ic], vec![sym("blk-ref"), b_cv, None], vec![sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b3 = xa_air_mk_blk(
            0,
            b_cv,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(vec![vec![v_wv, "i64"]], "l.val.bits", vec![val_op], None, None, None),
                    xa_air_mk_inst(
                        vec![vec![v_vtg, "i64"]],
                        "l.and",
                        vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 7]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_vok, "b1"]],
                        "l.eq",
                        vec![vec![sym("var"), v_vtg], vec![sym("imm-i"), 0]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_vok], vec![sym("blk-ref"), b_st, None], vec![sym("blk-ref"), b_ti, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b4 = xa_air_mk_blk(
            0,
            b_st,
            None,
            xa_air_list_to_vec(
                cons(
                    xa_air_mk_inst(
                        vec![vec![v_iv, "i64"]],
                        "l.sar",
                        vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    ),
                    xa_air_ptw_u8w_st_p(w, v_op, v_i, v_iv, pfx, fs)
                )
            ),
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jbn, jargs]], None, None),
            vec!["cold"]
        );
        let b5 = xa_air_mk_blk(
            0,
            b_oob,
            None,
            xa_air_list_to_vec(None),
            xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "bounds"]], None, None),
            vec!["cold"]
        );
        let b6 = xa_air_mk_blk(
            0,
            b_ti,
            None,
            xa_air_list_to_vec(None),
            xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "int"]], None, None),
            vec!["cold"]
        );
        cons(b0, vec![b1, b2, b3, b4, b5, b6])
    }
}

/// Dispatch cold expansion block construction for any match `m` from `xa-air-ptw-match-cold-at`.
// local
fn xa_air_ptw_build_exp_blks(m: Val, enm: Val, bid: Val, pfx: Val, fs: Val, jbn: Val, jargs: Val) -> Val {
    let tag = nth(0, m);
    if (al_eq(tag, sym("i32")) || al_eq(tag, sym("u8")) || al_eq(tag, sym("i64"))) {
        xa_air_ptw_exp_int_blks(m, enm, bid, pfx, fs, jbn, jargs)
    } else {
        xa_air_ptw_exp_other_blks(m, enm, bid, pfx, fs, jbn, jargs)
    }
}

/// Step proven-writable state `st` across one non-matched prefix instruction `ins` inside a cold block (kills on unsafe ops).
// local
fn xa_air_ptw_cold_step_st(ins: Val, st: Val) -> Val {
    let op = xa_air_pwf_op(ins);
    let args = xa_air_inst_args(ins);
    let dst = xa_air_pwf_dst(ins);
    if ((op == "l.copy") || (op == "h.refine")) {
        let v = (if pairp(args) { xa_air_pwf_var(head(args)) } else { None });
        let vk = (if v.is_none() { None } else { st.get(v) });
        if dst.is_none() {
            st
        } else if vk.is_none() {
            xa_air_pwf_kill(st, dst)
        } else {
            map_put(st, dst, vk)
        }
    } else if ((op == "l.select") && (xa_list_len(args) == 3) && (!dst.is_none())) {
        let va = xa_air_pwf_var(nth(1, args));
        let vb = xa_air_pwf_var(nth(2, args));
        let mv = if (va.is_none() || vb.is_none()) {
            None
        } else {
            xa_air_ptw_meet_val(st.get(va), st.get(vb))
        };
        if mv.is_none() {
            xa_air_pwf_kill(st, dst)
        } else {
            map_put(st, dst, mv)
        }
    } else if (al_truthy(&(xa_air_pwf_safe_inst_p(ins))) ||
        al_truthy(&(xa_air_ptw_ovf_alu_p(op))) ||
        ((op == "call.rt") &&
            (al_truthy(&(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args)))) ||
                al_truthy(&(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args))))))) {
        xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
    } else {
        HashMap::new()
    }
}

/// Collect instruction slice `insts[i..n)` into a list.
// local
fn xa_air_ptw_inst_slice(insts: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_ptw_inst_slice(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))
    }
}

/// Find the first expandable cold FBIP setter in `insts[k..n)`: returns `(k m st-at-k)` or nil.
// local
fn xa_air_ptw_find_cold_split(insts: Val, k: i64, n: i64, st: Val, uses: Val, valtbl: Val) -> Val {
    if ((k >= n) || (st.len() == 0)) {
        None
    } else {
        let m = xa_air_ptw_match_cold_at(insts, k, n, st, uses, valtbl);
        if (!m.is_none()) {
            vec![k, m, st]
        } else {
            xa_air_ptw_find_cold_split(insts, al_wrap((k + 1)), n, xa_air_ptw_cold_step_st(xa_air_v_inst_at(insts, k), st), uses, valtbl)
        }
    }
}

/// Strictly tail-recursive cold-block split loop accumulating `(head . extras)` in reverse into `acc`.
// local
fn xa_air_ptw_split_cold_loop(blk: Val, b: i64, b_st: Val, uses: Val, valtbl: Val, pfx: Val, step: i64, acc: Val) -> Val {
    if ((step >= 64) ||
        b_st.is_none() ||
        (b_st.len() == 0) ||
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))))) ||
        (!xa_air_blk_params(blk).is_none())) {
        if acc.is_none() {
            None
        } else {
            let rs = reverse(cons(blk, acc));
            cons(head(rs), tail(rs))
        }
    } else {
        let insts = xa_air_blk_insts(blk);
        let n = xa_air_v_ninsts(insts);
        let hit = xa_air_ptw_find_cold_split(insts, 0, n, b_st, uses, valtbl);
        if hit.is_none() {
            if acc.is_none() {
                None
            } else {
                let rs = reverse(cons(blk, acc));
                cons(head(rs), tail(rs))
            }
        } else {
            let k = nth(0, hit);
            let m = nth(1, hit);
            let st = nth(2, hit);
            let slen = nth(1, m);
            let v_op = nth(3, m);
            let dst = nth(6, m);
            let term = xa_air_blk_term(blk);
            let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
            let fs = (if (step == 0) { b.to_string() } else { concat(b.to_string(), concat("_", step.to_string())) });
            let sole_jump = (
                (k == 0) &&
                (
                    (slen == n) &&
                    (
                        (!term.is_none()) &&
                        (
                            (xa_air_term_op(term).to_string() == "jump") &&
                            (
                                pairp(targs) &&
                                (
                                    tail(targs).is_none() &&
                                    (
                                        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
                                        (xa_air_ipa_get_cnt(uses, dst) == xa_air_ptw_count_var_ops(xa_air_v_op_arg2(head(targs)), dst, 0))
                                    )
                                )
                            )
                        )
                    )
                )
            );
            if al_truthy(&(sole_jump)) {
                let jbn = xa_air_v_op_arg1(head(targs));
                let jargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(head(targs)), map_put(HashMap::new(), dst, v_op), None);
                let er = xa_air_ptw_build_exp_blks(m, xa_air_blk_name(blk), (if acc.is_none() { b } else { 0 }), pfx, fs, jbn, jargs);
                if acc.is_none() {
                    er
                } else {
                    let rs = xa_append_fast(reverse(acc), cons(head(er), tail(er)));
                    cons(head(rs), tail(rs))
                }
            } else {
                let ct_nm = xa_air_ptw_nm_p(pfx, "ct", fs);
                let copy_i = xa_air_mk_inst(
                    vec![vec![dst, "val"]],
                    "h.refine",
                    vec![v_op, vec![sym("imm-fact"), vec!["kind", xa_air_ptw_kind_str(nth(2, m))]]],
                    None,
                    None,
                    None
                );
                let ct_ins = xa_air_list_to_vec(cons(copy_i, xa_air_ptw_inst_slice(insts, al_wrap((k + slen)), n, None)));
                let ct_blk = xa_air_mk_blk(0, ct_nm, None, ct_ins, term, vec!["cold"]);
                let vnm = xa_air_pwf_var(v_op);
                let st1 = map_put(st, dst, st.get(vnm));
                if (k == 0) {
                    let er = xa_air_ptw_build_exp_blks(m, xa_air_blk_name(blk), (if acc.is_none() { b } else { 0 }), pfx, fs, ct_nm, None);
                    xa_air_ptw_split_cold_loop(ct_blk, b, st1, uses, valtbl, pfx, al_wrap((step + 1)), xa_rev_prepend(cons(head(er), tail(er)), acc))
                } else {
                    let en_nm = xa_air_ptw_nm_p(pfx, "en", fs);
                    let hd_blk = xa_air_mk_blk(
                        (if acc.is_none() { b } else { 0 }),
                        xa_air_blk_name(blk),
                        None,
                        xa_air_list_to_vec(xa_air_ptw_inst_slice(insts, 0, k, None)),
                        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), en_nm, None]], None, None),
                        xa_air_blk_attrs(blk)
                    );
                    let er = xa_air_ptw_build_exp_blks(m, en_nm, 0, pfx, fs, ct_nm, None);
                    xa_air_ptw_split_cold_loop(ct_blk, b, st1, uses, valtbl, pfx, al_wrap((step + 1)), xa_rev_prepend(cons(hd_blk, cons(head(er), tail(er))), acc))
                }
            }
        }
    }
}

/// Generalized cold FBIP block splitter/expander: handles 1-inst, 4-inst fbox, prefix-sunk, and cfg-dce-merged
/// cold blocks (up to 16 splits/block), returning `(head-blk . extra-blks)` or nil when no expansion applies.
pub fn xa_air_ptw_split_cold_blk(blk: Val, b: i64, b_st: Val, uses: Val, valtbl: Val, pfx: Val, step: i64) -> Val {
    xa_air_ptw_split_cold_loop(blk, b, b_st, uses, valtbl, pfx, step, None)
}

/// Expand all proven cold FBIP blocks across `blocks[b..nb)` using `xa-air-ptw-split-cold-blk`.
pub fn xa_air_ptw_inline_cold_blks_ex(blocks: Val, b: i64, nb: i64, name_st: Val, uses: Val, valtbl: Val, pfx: Val, acc: Val, extra: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(xa_append_fast(reverse(acc), extra))
    } else {
        let blk = al_vec_ref(blocks, b);
        let b_st = name_st.get(xa_air_blk_name(blk));
        let er = xa_air_ptw_split_cold_blk(blk, b, b_st, uses, valtbl, pfx, 0);
        if er.is_none() {
            xa_air_ptw_inline_cold_blks_ex(blocks, al_wrap((b + 1)), nb, name_st, uses, valtbl, pfx, cons(blk, acc), extra)
        } else {
            xa_air_ptw_inline_cold_blks_ex(blocks, al_wrap((b + 1)), nb, name_st, uses, valtbl, pfx, cons(head(er), acc), xa_append_fast(extra, tail(er)))
        }
    }
}

/// Compute block-name -> entry-state map from converged `exits`, `preds`, `est`, and `deadf`.
pub fn xa_air_ptw_name_entries(blocks: Val, i: i64, nb: i64, preds: Val, exits: Val, est: Val, deadf: Val, acc: Val) -> Val {
    if (i >= nb) {
        acc
    } else if deadf.contains_key(i) {
        xa_air_ptw_name_entries(blocks, al_wrap((i + 1)), nb, preds, exits, est, deadf, acc)
    } else {
        let blk = al_vec_ref(blocks, i);
        let es = preds.get(i);
        let bps = xa_air_blk_params(blk);
        let st0 = (if ((i == 0) && es.is_none()) { est } else { (if (i == 0) { tail(xa_air_ptw_join_edges(es, exits, bps, est, HashMap::new(), None, true, deadf)) } else { {
            let jr = xa_air_ptw_join_edges(es, exits, bps, HashMap::new(), HashMap::new(), true, true, deadf);
            xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
        } }) });
        xa_air_ptw_name_entries(blocks, al_wrap((i + 1)), nb, preds, exits, est, deadf, (if (st0.len() > 0) { map_put(acc, xa_air_blk_name(blk), st0) } else { acc }))
    }
}

/// Scan one reachable body block `insts[i..n)` for `lv-wdisp` safety, allowing expandable cold FBIP setters.
// local
fn xa_air_opt_loop_wf_scan_insts(insts: Val, i: i64, n: i64, cold_p: Val, uses: Val, valtbl: Val, exp_calls: Val, exp_reqs: Val, has_exp: Val) -> Val {
    if (i >= n) {
        vec![true, exp_calls, exp_reqs, has_exp]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        if al_truthy(&(xa_air_pwf_safe_inst_p(ins))) {
            xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, uses, valtbl, exp_calls, exp_reqs, has_exp)
        } else if ((op == "call.rt") &&
            (al_truthy(&(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args)))) ||
                al_truthy(&(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args)))))) {
            xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, uses, valtbl, exp_calls, exp_reqs, has_exp)
        } else if al_truthy(&(cold_p)) {
            let fb = xa_air_ptw_match_fbox_at(insts, i, n, uses);
            if ((!fb.is_none()) && (!((xa_air_pwf_var(nth(1, fb))).is_none()))) {
                xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 4)), n, cold_p, uses, valtbl, map_put(exp_calls, nth(4, fb), nth(1, fb)), cons(cons(xa_air_pwf_var(nth(1, fb)), nth(0, fb)), exp_reqs), true)
            } else {
                let f1 = xa_air_ptw_match_fbip1_at(insts, i, valtbl);
                if ((!f1.is_none()) && (!((xa_air_pwf_var(nth(2, f1))).is_none()))) {
                    xa_air_opt_loop_wf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, uses, valtbl, map_put(exp_calls, nth(5, f1), nth(2, f1)), cons(cons(xa_air_pwf_var(nth(2, f1)), nth(1, f1)), exp_reqs), true)
                } else {
                    sym("no")
                }
            }
        } else {
            sym("no")
        }
    }
}

/// True when terminator `term` is safe inside a writable-versioned loop body.
// local
fn xa_air_opt_loop_wf_term_ok_p(term: Val) -> Val {
    let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
    (
        (top == "jump") ||
        (
            (top == "br") ||
            (
                (top == "switch") ||
                ((top == "ret") || ((top == "trap") || ((top == "unreachable") || (top == "tailcall"))))
            )
        )
    )
}

/// Scan all reachable body blocks `ids` for `lv-wdisp` safety + expandable cold FBIP blocks; returns `(exp-blks exp-calls exp-reqs)` or `'no`.
pub fn xa_air_opt_loop_wf_scan_rs(ids: Val, blocks: Val, uses: Val, valtbl: Val, exp_blks: Val, exp_calls: Val, exp_reqs: Val) -> Val {
    if ids.is_none() {
        vec![exp_blks, exp_calls, exp_reqs]
    } else {
        let b = head(ids);
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let cold_p = if al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) {
            xa_air_blk_params(blk).is_none()
        } else {
            None
        };
        if (al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            (!al_truthy(&(xa_air_opt_loop_wf_term_ok_p(xa_air_blk_term(blk)))))) {
            sym("no")
        } else {
            let insts = xa_air_blk_insts(blk);
            let r = xa_air_opt_loop_wf_scan_insts(insts, 0, insts.len(), cold_p, uses, valtbl, exp_calls, exp_reqs, None);
            if al_eq(r, sym("no")) {
                sym("no")
            } else {
                xa_air_opt_loop_wf_scan_rs(tail(ids), blocks, uses, valtbl, (if al_truthy(&(nth(3, r))) { map_put(exp_blks, b, true) } else { exp_blks }), nth(1, r), nth(2, r))
            }
        }
    }
}

/// O(N) memoized identity worklist resolving `ws` to one common length-stable header param `hp`, stepping through `exp-calls`.
// local
fn xa_air_opt_loop_ident_ex_wl(ws: Val, lp: Val, fx: Val, rs: Val, exp_calls: Val, seen: Val, hp: Val, n: i64) -> Val {
    if ws.is_none() {
        hp
    } else if ((n > 256) || (!al_truthy(&(xa_air_opt_licm_var_p(head(ws)))))) {
        None
    } else {
        let vn = nth(1, head(ws));
        if seen.contains_key(vn) {
            xa_air_opt_loop_ident_ex_wl(tail(ws), lp, fx, rs, exp_calls, seen, hp, n)
        } else {
            let site = xa_air_opt_licm_site(vn, fx[2], fx[0]);
            let b = (if pairp(site) { nth(0, site) } else { None });
            let ins = (if pairp(site) { nth(1, site) } else { None });
            if b.is_none() {
                None
            } else if (!ins.is_none()) {
                let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
                let args = xa_air_inst_args(ins);
                let ec = exp_calls.get(vn);
                if (!ec.is_none()) {
                    xa_air_opt_loop_ident_ex_wl(cons(ec, tail(ws)), lp, fx, rs, exp_calls, map_put(seen, vn, true), hp, al_wrap((n + 1)))
                } else if (((op == "l.copy") || (op == "h.refine")) && pairp(args)) {
                    xa_air_opt_loop_ident_ex_wl(cons(head(args), tail(ws)), lp, fx, rs, exp_calls, map_put(seen, vn, true), hp, al_wrap((n + 1)))
                } else if ((op == "l.select") && (xa_list_len(args) == 3)) {
                    xa_air_opt_loop_ident_ex_wl(cons(nth(1, args), cons(nth(2, args), tail(ws))), lp, fx, rs, exp_calls, map_put(seen, vn, true), hp, al_wrap((n + 1)))
                } else {
                    None
                }
            } else if (b == lp[0]) {
                if (!hp.is_none()) {
                    if (hp == vn) {
                        xa_air_opt_loop_ident_ex_wl(tail(ws), lp, fx, rs, exp_calls, seen, hp, n)
                    } else {
                        None
                    }
                } else if al_truthy(&(xa_air_opt_loop_lenstable_p(vn, lp, fx))) {
                    xa_air_opt_loop_ident_ex_wl(tail(ws), lp, fx, rs, exp_calls, seen, vn, n)
                } else {
                    None
                }
            } else if (!lp[1].contains_key(b)) {
                None
            } else {
                let blk = al_vec_ref(fx[0], b);
                let as_ = xa_air_opt_loop_in_args(
                    xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0),
                    xa_air_opt_licm_body_order(fx[3].get(b), rs, None),
                    fx[0],
                    xa_air_blk_name(blk),
                    None
                );
                if (al_eq(as_, sym("no")) || as_.is_none()) {
                    None
                } else {
                    xa_air_opt_loop_ident_ex_wl(xa_append_fast(as_, tail(ws)), lp, fx, rs, exp_calls, map_put(seen, vn, true), hp, al_wrap((n + 1)))
                }
            }
        }
    }
}

/// Resolve every `(vnm . rk)` in `reqs` (setter sites + cold FBIP blocks) to length-stable `hps` (<= 4) with exact kind facts.
pub fn xa_air_opt_loop_wf_hps_ex(reqs: Val, lp: Val, fx: Val, rs: Val, exp_calls: Val, acc: Val, kmap: Val) -> Val {
    if reqs.is_none() {
        if acc.is_none() {
            sym("no")
        } else {
            cons(acc, kmap)
        }
    } else {
        let req = head(reqs);
        let vnm = head(req);
        let rk = tail(req);
        let kstr = xa_air_ptw_kind_str(rk);
        let hp = if kstr.is_none() {
            None
        } else {
            xa_air_opt_loop_ident_ex_wl(vec![vec![sym("var"), vnm]], lp, fx, rs, exp_calls, HashMap::new(), None, 0)
        };
        let k = if hp.is_none() {
            -1
        } else {
            xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), hp, 0)
        };
        let la = (if (k < 0) { None } else { nth(k, lp[6]) });
        let la_ok = if (!hp.is_none()) {
            if al_truthy(&(xa_air_opt_licm_var_p(la))) {
                (if (nth(1, la) == hp) {
                    hp
                } else {
                    xa_air_opt_loop_ident_ex_wl(vec![la], lp, fx, rs, exp_calls, HashMap::new(), None, 0)
                } == hp)
            } else {
                None
            }
        } else {
            None
        };
        let kind_ok = if al_truthy(&(la_ok)) {
            xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(hp, fx[2]), kstr)
        } else {
            None
        };
        let old_k = (if al_truthy(&(kind_ok)) { kmap.get(hp) } else { None });
        if ((!al_truthy(&(kind_ok))) || ((!old_k.is_none()) && (!(al_eq(old_k, rk))))) {
            sym("no")
        } else if (!old_k.is_none()) {
            xa_air_opt_loop_wf_hps_ex(tail(reqs), lp, fx, rs, exp_calls, acc, kmap)
        } else if (kmap.len() >= 4) {
            sym("no")
        } else {
            xa_air_opt_loop_wf_hps_ex(tail(reqs), lp, fx, rs, exp_calls, cons(hp, acc), map_put(kmap, hp, rk))
        }
    }
}

/// Collect `(v . kind)` requirements from setter sites `sites` onto `acc`.
pub fn xa_air_opt_loop_wf_site_reqs(sites: Val, acc: Val) -> Val {
    if sites.is_none() {
        acc
    } else {
        xa_air_opt_loop_wf_site_reqs(tail(sites), cons(cons(nth(4, head(sites)), nth(5, head(sites))), acc))
    }
}

/// True when no key in map `m` starts with `pfx`.
// local
fn xa_air_opt_loop_pfx_free_m(m: Val, pfx: Val) -> Val {
    xa_air_opt_bw_pfx_free_m(m, pfx)
}

/// Pick a fresh `"lvw<k>_"` prefix absent from `blkidx`, `valtbl`, and `taken`.
// local
fn xa_air_opt_loop_lvw_pfx(k: i64, blkidx: Val, valtbl: Val, taken: Val) -> Val {
    let p = concat("lvw", concat(k.to_string(), "_"));
    if (al_truthy(&(xa_air_opt_loop_pfx_free_m(blkidx, p))) &&
        al_truthy(&(xa_air_opt_loop_pfx_free_m(valtbl, p))) &&
        al_truthy(&(xa_air_opt_loop_pfx_free_m(taken, p)))) {
        p
    } else {
        xa_air_opt_loop_lvw_pfx(al_wrap((k + 1)), blkidx, valtbl, taken)
    }
}

/// Build cloned `c-bst` (`cloned_v -> (rk . hp)`) from `exp-reqs`, `vmap`, and `kmap`.
// local
fn xa_air_opt_loop_wf_clone_st(exp_reqs: Val, vmap: Val, lp: Val, fx: Val, rs: Val, exp_calls: Val, kmap: Val, acc: Val) -> Val {
    if exp_reqs.is_none() {
        acc
    } else {
        let req = head(exp_reqs);
        let ov = head(req);
        let rk = tail(req);
        let hp = xa_air_opt_loop_ident_ex_wl(vec![vec![sym("var"), ov]], lp, fx, rs, exp_calls, HashMap::new(), None, 0);
        let cv0 = vmap.get(ov);
        let cv = (if cv0.is_none() { ov } else { xa_air_pwf_var(cv0) });
        xa_air_opt_loop_wf_clone_st(tail(exp_reqs), vmap, lp, fx, rs, exp_calls, kmap, if (stringp(cv) && (!hp.is_none()) && al_eq(kmap.get(hp), rk)) {
            map_put(acc, cv, cons(rk, hp))
        } else {
            acc
        })
    }
}

/// Copy `"fix"` facts across `vmap` into cloned `valtbl` so `rt_fbip_i64_vec_set` expansion sees cloned `fix` vars.
// local
fn xa_air_opt_loop_wf_clone_vt(ks: Val, vmap: Val, vt0: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let ov = head(ks);
        let cv0 = vmap.get(ov);
        let cv = (if cv0.is_none() { None } else { xa_air_pwf_var(cv0) });
        let ent = vt0.get(ov);
        xa_air_opt_loop_wf_clone_vt(tail(ks), vmap, vt0, (if (stringp(cv) && pairp(ent)) { map_put(acc, cv, ent) } else { acc }))
    }
}

/// True when any instruction in `blks` still calls an `rt_fbip_*_vec_set` routine (fail-closed expansion check).
// local
fn xa_air_opt_loop_has_fbip_blks_p(blks: Val) -> Val {
    if blks.is_none() {
        None
    } else {
        let ins = xa_air_blk_insts(head(blks));
        let n = ins.len();
        if al_truthy(&(xa_air_opt_loop_has_fbip_insts_p(ins, 0, n))) {
            true
        } else {
            xa_air_opt_loop_has_fbip_blks_p(tail(blks))
        }
    }
}

/// True when any instruction in `ins[i..n)` calls an `rt_fbip_*_vec_set` runtime routine.
// local
fn xa_air_opt_loop_has_fbip_insts_p(ins: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let in0 = al_vec_ref(ins, i);
        if ((xa_air_pwf_op(in0) == "call.rt") &&
            al_truthy(&(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(in0)))))) {
            true
        } else {
            xa_air_opt_loop_has_fbip_insts_p(ins, al_wrap((i + 1)), n)
        }
    }
}

/// Walk cloned blocks `cblks`, expanding every block in `cm` via `xa-air-ptw-split-cold-blk` (fails closed -> `'fail`).
// local
fn xa_air_opt_loop_wf_exp_walk(cblks: Val, cm: Val, c_bst: Val, uses: Val, vt: Val, pfx: Val, bid: i64, acc: Val, extra: Val) -> Val {
    if cblks.is_none() {
        xa_append_fast(reverse(acc), extra)
    } else {
        let blk = head(cblks);
        let bn = xa_air_blk_name(blk);
        if (!cm.contains_key(bn)) {
            xa_air_opt_loop_wf_exp_walk(tail(cblks), cm, c_bst, uses, vt, pfx, al_wrap((bid + 1)), cons(blk, acc), extra)
        } else {
            let er = xa_air_ptw_split_cold_blk(blk, bid, c_bst, uses, vt, pfx, 0);
            if (er.is_none() || al_truthy(&(xa_air_opt_loop_has_fbip_blks_p(cons(head(er), tail(er)))))) {
                sym("fail")
            } else {
                xa_air_opt_loop_wf_exp_walk(tail(cblks), cm, c_bst, uses, vt, pfx, al_wrap((bid + 1)), cons(head(er), acc), xa_append_fast(extra, tail(er)))
            }
        }
    }
}

/// Map original block ids `ids` through `blocks` and `bmap` into a set of cloned block names.
// local
fn xa_air_opt_loop_wf_clone_bset(ids: Val, blocks: Val, bmap: Val, acc: Val) -> Val {
    if ids.is_none() {
        acc
    } else {
        let cn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, head(ids))));
        xa_air_opt_loop_wf_clone_bset(tail(ids), blocks, bmap, (if cn.is_none() { acc } else { map_put(acc, cn, true) }))
    }
}

/// Expand reachable cold FBIP blocks in fast-clone `cblks` under writable plan `wf`; returns expanded `cblks` or `'fail`.
pub fn xa_air_opt_loop_wf_expand_clone(cblks: Val, wf: Val, lp: Val, fx: Val, blocks: Val, bmap: Val, vmap: Val, taken: Val) -> Val {
    let exp_blks = nth(4, wf);
    if (exp_blks.is_none() || (exp_blks.len() == 0)) {
        cblks
    } else {
        let cv = xa_air_list_to_vec(cblks);
        let uses = xa_air_pwf_uses(cv, 0, cv.len(), HashMap::new());
        let vt = xa_air_opt_loop_wf_clone_vt(map_keys(vmap), vmap, fx[2], fx[2]);
        let c_bst = xa_air_opt_loop_wf_clone_st(nth(7, wf), vmap, lp, fx, nth(8, wf), nth(5, wf), nth(6, wf), HashMap::new());
        let cm = xa_air_opt_loop_wf_clone_bset(map_keys(exp_blks), blocks, bmap, HashMap::new());
        let pfx = xa_air_opt_loop_lvw_pfx(0, fx[1], fx[2], taken);
        xa_air_opt_loop_wf_exp_walk(cblks, cm, c_bst, uses, vt, pfx, 0, None, None)
    }
}

/// True when `fn` is already a whole-function zero-alloc leaf PTW candidate (PTW hoists writability at function entry
/// without duplicating the loop inside the wrapper or blocking `uiv_` induction-variable descaling).
// local
fn xa_air_opt_loop_wbce_ptw_insts_p(insts: Val, i: i64, n: i64, cold_p: Val, uses: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        if (al_truthy(&(xa_air_pwf_safe_inst_p(ins))) || al_truthy(&(xa_air_ptw_ovf_alu_p(op)))) {
            xa_air_opt_loop_wbce_ptw_insts_p(insts, al_wrap((i + 1)), n, cold_p, uses)
        } else if ((op == "call.rt") &&
            al_truthy(&({
                let rtn = xa_air_v_callee_name(args);
                al_or(
                    xa_air_ptw_trap_rt_p(rtn),
                    || al_or(xa_air_ptw_fbip_rt_p(rtn), || xa_air_ptw_ro_rt_p(rtn))
                )
            }))) {
            xa_air_opt_loop_wbce_ptw_insts_p(insts, al_wrap((i + 1)), n, cold_p, uses)
        } else if (al_truthy(&(cold_p)) && (!((xa_air_ptw_match_fbox_at(insts, i, n, uses)).is_none()))) {
            xa_air_opt_loop_wbce_ptw_insts_p(insts, al_wrap((i + 4)), n, cold_p, uses)
        } else {
            None
        }
    }
}

/// True when every block in `blocks[b..nb)` is a safe zero-alloc leaf block for whole-function PTW hoisting.
// local
fn xa_air_opt_loop_wbce_ptw_blks_p(blocks: Val, b: i64, nb: i64, uses: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let cold_p = if al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) {
            xa_air_blk_params(blk).is_none()
        } else {
            None
        };
        if (al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            (!((top == "jump") ||
                (top == "br") ||
                (top == "switch") ||
                (top == "ret") ||
                (top == "trap") ||
                (top == "unreachable")))) {
            None
        } else {
            let ins = xa_air_blk_insts(blk);
            if al_truthy(&(xa_air_opt_loop_wbce_ptw_insts_p(ins, 0, ins.len(), cold_p, uses))) {
                xa_air_opt_loop_wbce_ptw_blks_p(blocks, al_wrap((b + 1)), nb, uses)
            } else {
                None
            }
        }
    }
}

/// Skip pre-PTW `'wbce` loop duplication when `fn` is already a self-contained zero-alloc leaf PTW candidate.
pub fn xa_air_opt_loop_wbce_skip_ptw_p(fn_: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let nl = nm.len();
    let at = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if (nb >= 2) {
        if al_truthy(&(xa_air_v_has_attr_p(at, "loop-opt"))) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-calls"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
                            if (!al_truthy(&(xa_air_ptw_forbid_attr_p(fn_)))) {
                                if (!((nl >= 5) && al_truthy(&(string_eq_at(nm, al_wrap((nl - 5)), "__pwf"))))) {
                                    if (!al_truthy(&(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_blkidx(fn_)))))) {
                                        if (!al_truthy(&(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_valtbl(fn_)))))) {
                                            if (!((xa_air_ptw_pick_params(xa_air_blk_params(blocks[0]), 0, 8, None)).is_none())) {
                                                xa_air_opt_loop_wbce_ptw_blks_p(blocks, 0, nb, xa_air_pwf_uses(blocks, 0, nb, HashMap::new()))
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
    } else {
        None
    }
}

/// IV-free writable-only loop versioning (`'wbce`) for non-counted/indirect loops: hoists `sandbox != 2`,
/// `rt_w1d_vec_writable`, and pairwise disjointness into one `lv-wdisp` block and expands cold FBIP blocks in the clone.
pub fn xa_air_opt_loop_wbce(fn_: Val, fx: Val, lp: Val) -> Val {
    let wf = xa_air_opt_loop_wf_plan(fx, lp, None, None, None);
    if wf.is_none() {
        None
    } else {
        let blocks = fx[0];
        let rg = xa_air_opt_loop_region(lp, fx);
        let defs = xa_air_opt_loop_defs(tail(rg), blocks, HashMap::new());
        let us = map_keys(xa_air_opt_loop_out_uses(blocks, 0, blocks.len(), head(rg), defs, HashMap::new()));
        let lc = if us.is_none() {
            cons(HashMap::new(), HashMap::new())
        } else {
            xa_air_opt_loop_lcssa_multi(lp, fx, rg, defs, HashMap::new())
        };
        if al_eq(lc, sym("no")) {
            None
        } else {
            let dk = xa_air_opt_loop_disp(lp, fx, tail(lc));
            let wc = xa_air_opt_loop_wf_conds(wf, dk[2], xa_air_opt_loop_ms(dk[3]), None, fx);
            let ok = (if wc.is_none() { None } else { xa_air_opt_loop_all(head(wc), tail(wc), fx) });
            if ok.is_none() {
                None
            } else {
                let ms = tail(ok);
                let cl = xa_air_opt_loop_clone(xa_air_opt_loop_cur_blks(tail(rg), head(lc), blocks, None), fx, "_lf", ms[1]);
                let bmap = cl[1];
                let hn = lp[5];
                let fh = bmap.get(hn);
                let cb1 = xa_air_opt_loop_wf_force(nth(0, wf), cl[0], blocks, bmap, nth(3, wf));
                let cb2 = xa_air_opt_loop_wf_expand_clone(cb1, wf, lp, fx, blocks, bmap, cl[2], cl[3]);
                if al_eq(cb2, sym("fail")) {
                    None
                } else {
                    let cb3 = xa_air_opt_loop_mark_fh(cb2, fh);
                    let dps = xa_air_sroa_param_vars(dk[1], None);
                    let d1 = xa_air_mk_blk(
                        -1,
                        dk[0],
                        dk[1],
                        xa_air_list_to_vec(reverse(ms[0])),
                        xa_air_mk_term(
                            "br",
                            vec![head(ok), vec![sym("blk-ref"), fh, dps], vec![sym("blk-ref"), hn, dps]],
                            None,
                            None
                        ),
                        vec!["lv-wdisp"]
                    );
                    cons(xa_air_opt_loop_assemble(fn_, fx, lp, head(lc), cons(d1, cb3), dk[0]), vec![hn, fh])
                }
            }
        }
    }
}

/// True when any block in `blocks[b..nb)` has a `"handler"` attribute.
// local
fn xa_air_ptw_root_has_handler_p(blocks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
        true
    } else {
        xa_air_ptw_root_has_handler_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when any instruction or tailcall in `blocks[b..nb)` directly calls a function in `twins`.
// local
fn xa_air_ptw_root_has_twin_call_p(blocks: Val, b: i64, nb: i64, twins: Val) -> Val {
    if ((b >= nb) || (twins.len() == 0)) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let ins = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tc_hit = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "tailcall") &&
                (
                    pairp(ta) &&
                    (
                        al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym")) &&
                        twins.contains_key(xa_air_v_op_arg1(head(ta)).to_string())
                    )
                )
            )
        );
        if (al_truthy(&(tc_hit)) ||
            al_truthy(&(xa_air_ptw_root_insts_twin_p(ins, 0, xa_air_v_ninsts(ins), twins)))) {
            true
        } else {
            xa_air_ptw_root_has_twin_call_p(blocks, al_wrap((b + 1)), nb, twins)
        }
    }
}

/// True when any direct `call` in `insts[i..n)` targets a function present in `twins`.
// local
fn xa_air_ptw_root_insts_twin_p(insts: Val, i: i64, n: i64, twins: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let in0 = xa_air_v_inst_at(insts, i);
        let as_ = xa_air_inst_args(in0);
        if ((xa_air_pwf_op(in0) == "call") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            twins.contains_key(xa_air_v_op_arg1(head(as_)).to_string())) {
            true
        } else {
            xa_air_ptw_root_insts_twin_p(insts, al_wrap((i + 1)), n, twins)
        }
    }
}

/// Discovery-only kill-on-unsafe transfer for root PTW candidates (`env = (twins ro-fns retp ext-tc)`).
// local
fn xa_air_ptw_root_prov_insts(insts: Val, i: i64, n: i64, cold_ok: Val, st: Val, env: Val, uses: Val, valtbl: Val) -> Val {
    if ((i >= n) || (st.len() == 0)) {
        st
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        let twins = nth(0, env);
        let ro_fns = nth(1, env);
        let retp = nth(2, env);
        let ext_tc = nth(3, env);
        let fb = if (al_truthy(&(cold_ok)) && (i < 64)) {
            xa_air_ptw_match_fbox_at(insts, i, n, uses)
        } else {
            None
        };
        if (!fb.is_none()) {
            let v = xa_air_pwf_var(nth(1, fb));
            let ve = (if v.is_none() { None } else { st.get(v) });
            if (!ve.is_none()) {
                xa_air_ptw_root_prov_insts(insts, al_wrap((i + 4)), n, cold_ok, map_put(st, nth(4, fb), ve), env, uses, valtbl)
            } else {
                HashMap::new()
            }
        } else if ((op == "l.copy") || (op == "h.refine")) {
            let v = (if pairp(args) { xa_air_pwf_var(head(args)) } else { None });
            let vk = (if v.is_none() { None } else { st.get(v) });
            xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, cold_ok, (if dst.is_none() { st } else { (if vk.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, vk) }) }), env, uses, valtbl)
        } else if ((op == "l.select") && (xa_list_len(args) == 3) && (!dst.is_none())) {
            let va = xa_air_pwf_var(nth(1, args));
            let vb = xa_air_pwf_var(nth(2, args));
            let mv = if (va.is_none() || vb.is_none()) {
                None
            } else {
                xa_air_ptw_meet_val(st.get(va), st.get(vb))
            };
            xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, cold_ok, (if mv.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, mv) }), env, uses, valtbl)
        } else if ((op == "call.rt") && al_truthy(&(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args))))) {
            let v = (if (pairp(args) && pairp(tail(args))) { xa_air_pwf_var(nth(1, args)) } else { None });
            let ve = (if v.is_none() { None } else { st.get(v) });
            let exp_ok = if al_truthy(&(cold_ok)) {
                (!((xa_air_ptw_match_fbip1_at(insts, i, valtbl)).is_none()))
            } else {
                None
            };
            if ve.is_none() {
                HashMap::new()
            } else {
                xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, exp_ok, (if dst.is_none() { st } else { map_put(st, dst, ve) }), env, uses, valtbl)
            }
        } else if (al_truthy(&(xa_air_pwf_safe_inst_p(ins))) ||
            al_truthy(&(xa_air_ptw_ovf_alu_p(op))) ||
            ((op == "call.rt") &&
                (al_truthy(&(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args)))) ||
                    al_truthy(&(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args))))))) {
            xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, cold_ok, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl)
        } else if ((op == "call") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof")))))) {
            let cn = xa_air_v_op_arg1(head(args)).to_string();
            let cr = twins.get(cn);
            if ((!cr.is_none()) && ext_tc.contains_key(cn)) {
                HashMap::new()
            } else if (!cr.is_none()) {
                let rk = retp.get(cn);
                let cpl = cr[1];
                let c0 = if ((!rk.is_none()) && pairp(cpl) && tail(cpl).is_none()) {
                    nth(head(head(cpl)), tail(args))
                } else {
                    None
                };
                let cv = (if c0.is_none() { None } else { xa_air_pwf_var(c0) });
                let ve = (if cv.is_none() { None } else { st.get(cv) });
                let st1 = (if dst.is_none() { st } else { (if (!ve.is_none()) { map_put(st, dst, ve) } else { xa_air_pwf_kill(st, dst) }) });
                xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, None, st1, env, uses, valtbl)
            } else if ro_fns.contains_key(cn) {
                xa_air_ptw_root_prov_insts(insts, al_wrap((i + 1)), n, None, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl)
            } else {
                HashMap::new()
            }
        } else {
            HashMap::new()
        }
    }
}

/// Single RPO provenance discovery pass for root PTW candidates.
// local
fn xa_air_ptw_root_prov_pass(rpo: Val, blocks: Val, preds: Val, exits: Val, est: Val, env: Val, uses: Val, valtbl: Val) -> Val {
    if rpo.is_none() {
        exits
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let es = preds.get(b);
        let bps = xa_air_blk_params(blk);
        let cold_p = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
            bps.is_none()
        } else {
            None
        };
        let st0 = (if ((b == 0) && es.is_none()) { est } else { (if (b == 0) { tail(xa_air_ptw_join_edges(es, exits, bps, est, HashMap::new(), None, None, HashMap::new())) } else { {
            let jr = xa_air_ptw_join_edges(es, exits, bps, HashMap::new(), HashMap::new(), true, None, HashMap::new());
            xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
        } }) });
        let insts = xa_air_blk_insts(blk);
        let st1 = xa_air_ptw_root_prov_insts(insts, 0, xa_air_v_ninsts(insts), cold_p, st0, env, uses, valtbl);
        xa_air_ptw_root_prov_pass(tail(rpo), blocks, preds, map_put(exits, b, st1), est, env, uses, valtbl)
    }
}

/// Collect `kmap` demands from direct twin calls/tailcalls across `blocks[b..nb)` using flattened `prov-m`.
// local
fn xa_air_ptw_root_call_kmap(blocks: Val, b: i64, nb: i64, twins: Val, prov_m: Val, kmap: Val) -> Val {
    if ((b >= nb) || al_eq(kmap, sym("conflict"))) {
        kmap
    } else {
        let blk = al_vec_ref(blocks, b);
        let ins = xa_air_blk_insts(blk);
        let km1 = xa_air_ptw_root_inst_kmap(ins, 0, xa_air_v_ninsts(ins), twins, prov_m, kmap);
        let tm = xa_air_blk_term(blk);
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let km2 = if ((!(al_eq(km1, sym("conflict")))) &&
                (!tm.is_none()) &&
                (xa_air_term_op(tm).to_string() == "tailcall") &&
                pairp(ta) &&
                al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym")) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof")))))) {
            {
                let cr = twins.get(xa_air_v_op_arg1(head(ta)).to_string());
                if cr.is_none() {
                    km1
                } else {
                    xa_air_ptw_prop_merge_args(cr[1], tail(ta), cr[3], prov_m, km1)
                }
            }
        } else {
            km1
        };
        xa_air_ptw_root_call_kmap(blocks, al_wrap((b + 1)), nb, twins, prov_m, km2)
    }
}

/// Accumulate `kmap` demands from direct `twins` calls across `insts[i..n)`.
// local
fn xa_air_ptw_root_inst_kmap(insts: Val, i: i64, n: i64, twins: Val, prov_m: Val, kmap: Val) -> Val {
    if ((i >= n) || al_eq(kmap, sym("conflict"))) {
        kmap
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let args = xa_air_inst_args(ins);
        let cr = if ((xa_air_pwf_op(ins) == "call") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof")))))) {
            twins.get(xa_air_v_op_arg1(head(args)).to_string())
        } else {
            None
        };
        let km1 = if cr.is_none() {
            kmap
        } else {
            xa_air_ptw_prop_merge_args(cr[1], tail(args), cr[3], prov_m, kmap)
        };
        xa_air_ptw_root_inst_kmap(insts, al_wrap((i + 1)), n, twins, prov_m, km1)
    }
}

/// Strict kill-on-unsafe instruction transfer for root PTW verification and call-site retargeting.
/// `cold-ok` stays true only while every earlier op in the cold block is accepted by `xa-air-ptw-cold-step-st`/expander;
/// non-tail calls to `ext-tc` twins retarget the call itself but kill `st1` to `(map)` on return.
// local
fn xa_air_ptw_root_xfer(insts: Val, i: i64, n: i64, cold_ok: Val, st: Val, env: Val, uses: Val, valtbl: Val, rw_p: Val, nrt: i64, acc: Val) -> Val {
    if (i >= n) {
        cons(st, cons(nrt, acc))
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        let twins = nth(0, env);
        let ro_fns = nth(1, env);
        let retp = nth(2, env);
        let ext_tc = nth(3, env);
        let fb = if (al_truthy(&(cold_ok)) && (i < 64) && (st.len() > 0)) {
            xa_air_ptw_match_fbox_at(insts, i, n, uses)
        } else {
            None
        };
        if ((!fb.is_none()) &&
            al_truthy(&({
                let v = xa_air_pwf_var(nth(1, fb));
                ((!v.is_none()) && al_eq(xa_air_ptw_vk(st.get(v)), nth(0, fb)))
            }))) {
            let v = xa_air_pwf_var(nth(1, fb));
            let ve = st.get(v);
            let acc1 = if al_truthy(&(rw_p)) {
                cons(
                    xa_air_v_inst_at(insts, al_wrap((i + 3))),
                    cons(
                        xa_air_v_inst_at(insts, al_wrap((i + 2))),
                        cons(xa_air_v_inst_at(insts, al_wrap((i + 1))), cons(ins, acc))
                    )
                )
            } else {
                acc
            };
            xa_air_ptw_root_xfer(insts, al_wrap((i + 4)), n, cold_ok, map_put(st, nth(4, fb), ve), env, uses, valtbl, rw_p, nrt, acc1)
        } else if ((op == "l.copy") || (op == "h.refine")) {
            let v = (if pairp(args) { xa_air_pwf_var(head(args)) } else { None });
            let vk = (if v.is_none() { None } else { st.get(v) });
            let st1 = (if dst.is_none() { st } else { (if vk.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, vk) }) });
            xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, cold_ok, st1, env, uses, valtbl, rw_p, nrt, (if al_truthy(&(rw_p)) { cons(ins, acc) } else { acc }))
        } else if ((op == "l.select") && (xa_list_len(args) == 3) && (!dst.is_none())) {
            let va = xa_air_pwf_var(nth(1, args));
            let vb = xa_air_pwf_var(nth(2, args));
            let mv = if (va.is_none() || vb.is_none()) {
                None
            } else {
                xa_air_ptw_meet_val(st.get(va), st.get(vb))
            };
            let st1 = (if mv.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, mv) });
            xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, cold_ok, st1, env, uses, valtbl, rw_p, nrt, (if al_truthy(&(rw_p)) { cons(ins, acc) } else { acc }))
        } else if ((op == "call.rt") && al_truthy(&(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args))))) {
            let fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
            let v = (if (pairp(args) && pairp(tail(args))) { xa_air_pwf_var(nth(1, args)) } else { None });
            let ve = (if v.is_none() { None } else { st.get(v) });
            let ok = ((!v.is_none()) && al_eq(xa_air_ptw_vk(ve), fk));
            let exp_ok = if al_truthy(&(cold_ok)) {
                if al_truthy(&(ok)) {
                    (!((xa_air_ptw_match_fbip1_at(insts, i, valtbl)).is_none()))
                } else {
                    None
                }
            } else {
                None
            };
            let st1 = if al_truthy(&(ok)) {
                (if dst.is_none() { st } else { map_put(st, dst, ve) })
            } else {
                HashMap::new()
            };
            xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, exp_ok, st1, env, uses, valtbl, rw_p, nrt, (if al_truthy(&(rw_p)) { cons(ins, acc) } else { acc }))
        } else if (al_truthy(&(xa_air_pwf_safe_inst_p(ins))) ||
            al_truthy(&(xa_air_ptw_ovf_alu_p(op))) ||
            ((op == "call.rt") &&
                (al_truthy(&(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args)))) ||
                    al_truthy(&(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args))))))) {
            xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, cold_ok, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl, rw_p, nrt, (if al_truthy(&(rw_p)) { cons(ins, acc) } else { acc }))
        } else if ((op == "call") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof")))))) {
            let cn = xa_air_v_op_arg1(head(args)).to_string();
            let cr = twins.get(cn);
            let ok = (if (!cr.is_none()) { xa_air_ptw_call_args_ok_p(cr[1], tail(args), st, cr[3]) } else { None });
            if al_truthy(&(ok)) {
                let rk = retp.get(cn);
                let st1 = (if ext_tc.contains_key(cn) { HashMap::new() } else { (if dst.is_none() { st } else { (if rk.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, cons(rk, None)) }) }) });
                let nins = if al_truthy(&(rw_p)) {
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        xa_air_inst_op(ins),
                        cons(vec![sym("imm-sym"), concat(cn, "__pwf")], tail(args)),
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                } else {
                    ins
                };
                xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, st1, env, uses, valtbl, rw_p, al_wrap((nrt + 1)), (if al_truthy(&(rw_p)) { cons(nins, acc) } else { acc }))
            } else if ro_fns.contains_key(cn) {
                xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), env, uses, valtbl, rw_p, nrt, (if al_truthy(&(rw_p)) { cons(ins, acc) } else { acc }))
            } else {
                xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, HashMap::new(), env, uses, valtbl, rw_p, nrt, (if al_truthy(&(rw_p)) { cons(ins, acc) } else { acc }))
            }
        } else {
            xa_air_ptw_root_xfer(insts, al_wrap((i + 1)), n, None, HashMap::new(), env, uses, valtbl, rw_p, nrt, (if al_truthy(&(rw_p)) { cons(ins, acc) } else { acc }))
        }
    }
}

/// Single RPO pass for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)`.
// local
fn xa_air_ptw_root_vpass(rpo: Val, blocks: Val, preds: Val, exits: Val, est: Val, strict_p: Val, env: Val, uses: Val, valtbl: Val, nrt: i64) -> Val {
    if rpo.is_none() {
        cons(exits, nrt)
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let es = preds.get(b);
        let bps = xa_air_blk_params(blk);
        let cold_p = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
            bps.is_none()
        } else {
            None
        };
        let st0 = (if ((b == 0) && es.is_none()) { est } else { (if (b == 0) { tail(xa_air_ptw_join_edges(es, exits, bps, est, HashMap::new(), None, strict_p, HashMap::new())) } else { {
            let jr = xa_air_ptw_join_edges(
                es,
                exits,
                bps,
                HashMap::new(),
                HashMap::new(),
                true,
                strict_p,
                HashMap::new()
            );
            xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
        } }) });
        let insts = xa_air_blk_insts(blk);
        let xr = xa_air_ptw_root_xfer(insts, 0, xa_air_v_ninsts(insts), cold_p, st0, env, uses, valtbl, None, 0, None);
        let st1 = head(xr);
        let nrt1 = al_wrap((nrt + head(tail(xr))));
        let twins = nth(0, env);
        let tm = xa_air_blk_term(blk);
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tc_ok = if (!tm.is_none()) {
            if (xa_air_term_op(tm).to_string() == "tailcall") {
                if pairp(ta) {
                    if al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym")) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof"))))) {
                            {
                                let cr = twins.get(xa_air_v_op_arg1(head(ta)).to_string());
                                (if (!cr.is_none()) { xa_air_ptw_call_args_ok_p(cr[1], tail(ta), st1, cr[3]) } else { None })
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
        };
        xa_air_ptw_root_vpass(tail(rpo), blocks, preds, map_put(exits, b, st1), est, strict_p, env, uses, valtbl, (if al_truthy(&(tc_ok)) { al_wrap((nrt1 + 1)) } else { nrt1 }))
    }
}

/// Bounded fixpoint for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)` or nil.
// local
fn xa_air_ptw_root_vfp(rpo: Val, blocks: Val, preds: Val, est: Val, exits: Val, prev: Val, env: Val, uses: Val, valtbl: Val, rounds: i64) -> Val {
    if (rounds <= 0) {
        None
    } else {
        let pr = xa_air_ptw_root_vpass(rpo, blocks, preds, exits, est, (!prev.is_none()), env, uses, valtbl, 0);
        let nex = head(pr);
        if ((!prev.is_none()) && (nex == prev)) {
            pr
        } else {
            xa_air_ptw_root_vfp(rpo, blocks, preds, est, nex, nex, env, uses, valtbl, al_wrap((rounds - 1)))
        }
    }
}

/// Filter `sites` down to only those proven writable of their required kind at block `h` in `exits`.
// local
fn xa_air_ptw_root_proven_sites(sites: Val, exits: Val, acc: Val) -> Val {
    if sites.is_none() {
        reverse(acc)
    } else {
        let s = head(sites);
        let st = exits.get(nth(0, s));
        xa_air_ptw_root_proven_sites(tail(sites), exits, if ((!st.is_none()) && al_eq(xa_air_ptw_vk(st.get(nth(4, s))), nth(5, s))) {
            cons(s, acc)
        } else {
            acc
        })
    }
}

/// Retarget only verified `call`/`tailcall` sites to `twins` in `blocks[b..nb)` using `name-entries` + forward transfer.
// local
fn xa_air_ptw_root_retarget_blks(blocks: Val, b: i64, nb: i64, nent: Val, env: Val, uses: Val, valtbl: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let st0 = nent.get(xa_air_blk_name(blk));
        if (st0.is_none() || (st0.len() == 0)) {
            xa_air_ptw_root_retarget_blks(blocks, al_wrap((b + 1)), nb, nent, env, uses, valtbl, cons(blk, acc))
        } else {
            let insts = xa_air_blk_insts(blk);
            let bps = xa_air_blk_params(blk);
            let cold_p = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
                bps.is_none()
            } else {
                None
            };
            let xr = xa_air_ptw_root_xfer(insts, 0, xa_air_v_ninsts(insts), cold_p, st0, env, uses, valtbl, true, 0, None);
            let st1 = head(xr);
            let nins = xa_air_list_to_vec(reverse(tail(tail(xr))));
            let twins = nth(0, env);
            let tm = xa_air_blk_term(blk);
            let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            let ntm = if ((!tm.is_none()) &&
                    (xa_air_term_op(tm).to_string() == "tailcall") &&
                    pairp(ta) &&
                    al_eq(xa_air_v_op_tag(head(ta)), sym("imm-sym")) &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof")))))) {
                {
                    let cn = xa_air_v_op_arg1(head(ta)).to_string();
                    let cr = twins.get(cn);
                    if ((!cr.is_none()) && al_truthy(&(xa_air_ptw_call_args_ok_p(cr[1], tail(ta), st1, cr[3])))) {
                        xa_air_mk_term(
                            "tailcall",
                            cons(vec![sym("imm-sym"), concat(cn, "__pwf")], tail(ta)),
                            xa_air_term_src(tm),
                            xa_air_term_attrs(tm)
                        )
                    } else {
                        tm
                    }
                }
            } else {
                tm
            };
            let nblk = xa_air_mk_blk(xa_air_blk_id(blk), xa_air_blk_name(blk), bps, nins, ntm, xa_air_blk_attrs(blk));
            xa_air_ptw_root_retarget_blks(blocks, al_wrap((b + 1)), nb, nent, env, uses, valtbl, cons(nblk, acc))
        }
    }
}

/// Fail-closed check: true when any proven cold block in `blocks[b..nb)` still holds an unexpanded matched `fbox`.
// local
fn xa_air_ptw_root_unexp_fbox_p(blocks: Val, b: i64, nb: i64, nent: Val, uses: Val, valtbl: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let st = nent.get(xa_air_blk_name(blk));
        let hit = if ((!st.is_none()) &&
                (st.len() > 0) &&
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) &&
                xa_air_blk_params(blk).is_none()) {
            {
                let ins = xa_air_blk_insts(blk);
                xa_air_ptw_find_cold_split(ins, 0, xa_air_v_ninsts(ins), st, uses, valtbl)
            }
        } else {
            None
        };
        if ((!hit.is_none()) && al_eq(nth(0, nth(1, hit)), sym("fbox"))) {
            true
        } else {
            xa_air_ptw_root_unexp_fbox_p(blocks, al_wrap((b + 1)), nb, nent, uses, valtbl)
        }
    }
}

/// Analyze one non-`twins` function as a root (exit-allocating) PTW candidate; returns `(rec psites exits nent)` or nil.
// local
fn xa_air_ptw_root_analyze(fn_: Val, all_names: Val, env: Val) -> Val {
    let twins = nth(0, env);
    let nm = xa_air_fn_name(fn_);
    let nl = nm.len();
    let at = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let elig = if (nb >= 2) {
        if al_truthy(&(xa_air_v_has_attr_p(at, "loop-opt"))) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "wasm-compact"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-calls"))))) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
                                    if (!al_truthy(&(xa_air_ptw_forbid_attr_p(fn_)))) {
                                        if (!((nl >= 5) && al_truthy(&(string_eq_at(nm, al_wrap((nl - 5)), "__pwf"))))) {
                                            if (!(all_names.contains_key(concat(nm, "__pwf")))) {
                                                if (!al_truthy(&(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_blkidx(fn_)))))) {
                                                    if (!al_truthy(&(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_valtbl(fn_)))))) {
                                                        if al_truthy(&(xa_air_ptw_has_loop_p(blocks, 0, nb))) {
                                                            if (!(al_truthy(&(xa_air_ptw_root_has_handler_p(blocks, 0, nb))))) {
                                                                al_or(
                                                                    xa_air_pwf_any_probe_p(blocks, 0, nb),
                                                                    || xa_air_ptw_root_has_twin_call_p(blocks, 0, nb, twins)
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
    };
    if (!al_truthy(&(elig))) {
        None
    } else {
        let vps = xa_air_ptw_pick_params(xa_air_blk_params(blocks[0]), 0, 8, None);
        if vps.is_none() {
            None
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let preds = head(xa_air_pwf_cfg(blocks, 0, nb, blkidx, HashMap::new(), HashMap::new()));
            let defs = xa_air_pwf_defs(blocks, 0, nb, None, 0, HashMap::new());
            let uses = xa_air_pwf_uses(blocks, 0, nb, HashMap::new());
            let sites = xa_air_pwf_sites(blocks, 0, nb, preds, defs, uses, blkidx, None);
            if ((!al_truthy(&(xa_air_ptw_sites_kind_ok_p(sites)))) ||
                ((xa_list_len(sites) < 2) &&
                    (!(al_truthy(&(xa_air_ptw_root_has_twin_call_p(blocks, 0, nb, twins))))))) {
                None
            } else {
                let rr = xa_air_opt_blks_rpo(blocks, blkidx);
                let rpo = head(rr);
                let vt = xa_air_ptw_fixword_vt(blocks, 0, nb, xa_air_fn_valtbl(fn_));
                let pest = xa_air_ptw_seed_prov(vps, HashMap::new());
                let ex1 = xa_air_ptw_root_prov_pass(rpo, blocks, preds, HashMap::new(), pest, env, uses, vt);
                let pm = xa_air_ptw_flat_exits(map_keys(ex1), ex1, xa_air_ptw_flat_st(map_keys(pest), pest, HashMap::new()));
                let kr = if sites.is_none() {
                    cons(HashMap::new(), None)
                } else {
                    xa_air_ptw_sites_kmap(sites, ex1, HashMap::new(), None)
                };
                let km0 = if al_eq(kr, sym("conflict")) {
                    sym("conflict")
                } else {
                    xa_air_ptw_root_call_kmap(blocks, 0, nb, twins, pm, head(kr))
                };
                if (al_eq(km0, sym("conflict")) || (km0.len() == 0)) {
                    None
                } else {
                    let pl = xa_air_ptw_filter_vps(vps, km0, None);
                    let est = if ((!pl.is_none()) && (xa_list_len(pl) <= 4)) {
                        xa_air_ptw_seed_est(pl, km0, HashMap::new())
                    } else {
                        None
                    };
                    let vp = if est.is_none() {
                        None
                    } else {
                        xa_air_ptw_root_vfp(rpo, blocks, preds, est, HashMap::new(), None, env, uses, vt, 16)
                    };
                    if vp.is_none() {
                        None
                    } else {
                        let psites = xa_air_ptw_root_proven_sites(sites, head(vp), None);
                        if ((xa_list_len(psites) < 2) && (tail(vp) < 1)) {
                            None
                        } else {
                            let nent = xa_air_ptw_name_entries(blocks, 0, nb, preds, head(vp), est, HashMap::new(), HashMap::new());
                            let rec = vec![fn_, pl, vps, km0, psites, None, blkidx, rr, preds, HashMap::new(), pm];
                            vec![rec, psites, head(vp), nent]
                        }
                    }
                }
            }
        }
    }
}

/// Build a root (exit-allocating) `<fn>__pwf` twin from verified `rinfo`, returning nil fail-closed if any proven `fbox` stays unexpanded.
// local
fn xa_air_ptw_build_root_twin(rinfo: Val, env: Val) -> Val {
    let rec = nth(0, rinfo);
    let psites = nth(1, rinfo);
    let exits = nth(2, rinfo);
    let nent = nth(3, rinfo);
    let fn_ = rec[0];
    let sk = rec[3];
    let blocks0 = xa_air_fn_blocks(fn_);
    let nb = blocks0.len();
    let uses0 = xa_air_pwf_uses(blocks0, 0, nb, HashMap::new());
    let bv1 = if psites.is_none() {
        blocks0
    } else {
        {
            let decs = xa_air_ptw_all_decs(psites, None);
            let sr = xa_air_pwf_rw_sites(
                decs,
                blocks0,
                uses0,
                vec![0, None, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), HashMap::new()],
                HashMap::new(),
                None,
                nb
            );
            xa_air_pwf_assemble(blocks0, 0, nb, nth(1, sr), nth(2, sr), None)
        }
    };
    let uses1 = xa_air_pwf_uses(bv1, 0, bv1.len(), HashMap::new());
    let vt1 = xa_air_ptw_fixword_vt(bv1, 0, bv1.len(), xa_air_fn_valtbl(fn_));
    let bv2 = xa_air_ptw_root_retarget_blks(bv1, 0, bv1.len(), nent, env, uses1, vt1, None);
    let tr = xa_air_ptw_tag_plist(rec[1], rec, exits, sk, bv2, xa_air_fn_params(fn_));
    let bv3 = head(tr);
    let nparams = tail(tr);
    let tfn0 = xa_air_mk_fn(
        concat(xa_air_fn_name(fn_), "__pwf"),
        nparams,
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        bv3,
        HashMap::new(),
        None,
        HashMap::new(),
        xa_air_ptw_twin_attrs(xa_air_fn_attrs(fn_), None)
    );
    let tfn1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(tfn0, bv3));
    let b1 = xa_air_fn_blocks(tfn1);
    let b1b = xa_air_ptw_elide_lv_wdisp(b1, 0, b1.len(), nent, None);
    let uses2 = xa_air_pwf_uses(b1b, 0, b1b.len(), HashMap::new());
    let vt2 = xa_air_ptw_fixword_vt(b1b, 0, b1b.len(), xa_air_fn_valtbl(tfn1));
    let b2 = xa_air_ptw_inline_cold_blks_ex(b1b, 0, b1b.len(), nent, uses2, vt2, "ptw_", None, None);
    let uses3 = xa_air_pwf_uses(b2, 0, b2.len(), HashMap::new());
    if al_truthy(&(xa_air_ptw_root_unexp_fbox_p(b2, 0, b2.len(), nent, uses3, vt2))) {
        None
    } else {
        let tfn2 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(tfn1, b2));
        xa_air_opt_l_cfg_dce(xa_air_opt_bw_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(tfn2)))))
    }
}

/// Collect root (exit-allocating) PTW candidates across `fns` not already in `twins` (`env = (twins ro-fns retp ext-tc)`).
pub fn xa_air_ptw_root_collect(fns: Val, all_names: Val, env: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let ri = if (nth(0, env)).contains_key(nm) {
            None
        } else {
            xa_air_ptw_root_analyze(fn_, all_names, env)
        };
        xa_air_ptw_root_collect(tail(fns), all_names, env, (if ri.is_none() { acc } else { map_put(acc, nm, ri) }))
    }
}

/// Apply root PTW wrappers + twins across `fns`, appending newly built root twins onto `extra` (fail-closed if twin returns nil).
pub fn xa_air_ptw_root_apply(fns: Val, roots: Val, env: Val, acc: Val, extra: Val) -> Val {
    if fns.is_none() {
        xa_append_fast(reverse(acc), reverse(extra))
    } else {
        let fn_ = head(fns);
        let ri = roots.get(xa_air_fn_name(fn_));
        let tw = (if ri.is_none() { None } else { xa_air_ptw_build_root_twin(ri, env) });
        if tw.is_none() {
            xa_air_ptw_root_apply(tail(fns), roots, env, cons(fn_, acc), extra)
        } else {
            xa_air_ptw_root_apply(tail(fns), roots, env, cons(xa_air_ptw_wrap_orig(nth(0, ri)), acc), cons(tw, extra))
        }
    }
}

