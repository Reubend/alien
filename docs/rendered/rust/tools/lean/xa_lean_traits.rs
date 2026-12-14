// [Alien pure view (rust) | 161 fns, 0 structs | 12 effectful]
// effects: sys-exec=2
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

/// Inside a generic body, refuses a value whose type mentions a caller type variable where the compiler requires a
/// concrete type: an operand of an arithmetic, comparison or string builtin, or a parameter a plain def or a struct
/// or data operation declares at a type other than `any`, so the value can never reach a trait call as that type
/// (`(cmp (fx+ x 1) 0)`, `(cmp (box-v (make-box x)) 0)` for `x : b`).
// local
fn xal_t9c_check_plain_args(hn: String, atys: Vec<Val>, ctx: Vec<Val>) -> XalRespair {
    let caller = al_at(ctx, 5);
    if (al_at(ctx, 8)).contains_key(hn) {
        xal_t9c_check_psig(hn, (al_at(ctx, 8)).get(hn), atys, caller, al_at(ctx, 9))
    } else if al_truthy(&(xal_t9c_operand_op_p(hn))) {
        if al_truthy(&(xal_t9c_some_caller_tv_p(atys, caller))) {
            cons(
                None,
                concat("Trait error: ", hn, " takes a value of a caller type variable inside a constrained generic")
            )
        } else {
            cons(true, true)
        }
    } else {
        cons(true, true)
    }
}

/// Builtins whose operands must have a concrete numeric or string type, which the compiler refuses for a value of a
/// caller type variable (`len`, `null`, `not`, `=`, `equal`, `eq`, `str` and `char-code` accept any value).
// local
fn xal_t9c_operand_op_p(hn: String) -> bool {
    if (hn == "fx+") {
        true
    } else {
        if (hn == "fx-") {
            true
        } else {
            if (hn == "fx*") {
                true
            } else {
                if (hn == "fxand") {
                    true
                } else {
                    if (hn == "fxor") {
                        true
                    } else {
                        if (hn == "fxxor") {
                            true
                        } else {
                            if (hn == "fxshl") {
                                true
                            } else {
                                if (hn == "fxshr") {
                                    true
                                } else {
                                    if (hn == "fxmulhi") {
                                        true
                                    } else {
                                        if (hn == "fx=") {
                                            true
                                        } else {
                                            if (hn == "fx<") {
                                                true
                                            } else {
                                                if (hn == "fx>") {
                                                    true
                                                } else {
                                                    if (hn == "fx<=") {
                                                        true
                                                    } else {
                                                        if (hn == "fx>=") {
                                                            true
                                                        } else {
                                                            if (hn == "+") {
                                                                true
                                                            } else {
                                                                if (hn == "-") {
                                                                    true
                                                                } else {
                                                                    if (hn == "*") {
                                                                        true
                                                                    } else {
                                                                        if (hn == "<") {
                                                                            true
                                                                        } else {
                                                                            if (hn == ">") {
                                                                                true
                                                                            } else {
                                                                                if (hn == "<=") {
                                                                                    true
                                                                                } else {
                                                                                    if (hn == ">=") {
                                                                                        true
                                                                                    } else {
                                                                                        if (hn == "cat") {
                                                                                            true
                                                                                        } else {
                                                                                            if (hn == "string-append") {
                                                                                                true
                                                                                            } else {
                                                                                                (if (hn == "string-length") { true } else { xat9_numeric_op_p(hn) })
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
            }
        }
    }
}

/// True when some type in `tys` mentions a caller type variable.
// local
fn xal_t9c_some_caller_tv_p(tys: Vec<Val>, caller: HashMap<String, Val>) -> bool {
    if tys.is_none() {
        None
    } else if al_truthy(&(xal_t9c_ty_mentions_caller_tv_p(head(tys), caller))) {
        true
    } else {
        xal_t9c_some_caller_tv_p(tail(tys), caller)
    }
}

/// True when an inferred type is, or has a component that is, one of the caller type variables in `caller`.
// local
fn xal_t9c_ty_mentions_caller_tv_p(ty: Val, caller: HashMap<String, Val>) -> bool {
    if stringp(ty) {
        caller.contains_key(ty)
    } else if pairp(ty) {
        al_or(
            xal_t9c_ty_mentions_caller_tv_p(head(ty), caller),
            || xal_t9c_ty_mentions_caller_tv_p(tail(ty), caller)
        )
    } else {
        None
    }
}

/// Walks one call's argument types against a plain callee's declared `(type . annotation)` parameters: an argument
/// whose type mentions a caller type variable must match a parameter annotated at anything but `any`.
// local
fn xal_t9c_check_psig(hn: String, ps: Vec<Val>, atys: Vec<Val>, caller: HashMap<String, Val>, sigs: HashMap<Symbol, Val>) -> XalRespair {
    if ((!pairp(ps)) || (!pairp(atys))) {
        cons(true, true)
    } else if ((!tail(head(ps)).is_none()) &&
        (!(al_truthy(&(xal_t9c_dynamic_ann_p(xat9_expand_ann(tail(head(ps)), sigs, HashMap::new())))))) &&
        al_truthy(&(xal_t9c_ty_mentions_caller_tv_p(head(atys), caller))) &&
        (!((!head(head(ps)).is_none()) && al_truthy(&(xal_t9c_ty_compat_p(head(head(ps)), head(atys))))))) {
        cons(
            None,
            concat("Trait error: an argument to ", hn, " of a caller type variable does not have its declared type", " inside a constrained generic")
        )
    } else {
        xal_t9c_check_psig(hn, tail(ps), tail(atys), caller, sigs)
    }
}

/// True for the dynamic annotation `any`, which accepts a value of any type.
// local
fn xal_t9c_any_ann_p(ann: Val) -> bool {
    (symbolp(ann) && ((!ann.is_none()) && (string_downcase(ann.to_string()) == "any")))
}

/// True when a value of inferred type `i` may stand where type `d` is declared: the same type, a list, vector or pair
/// literal of its shape, a bare value of T or nil at an optional `(? T)`, or nil (false) at `bool`.
// local
fn xal_t9c_ty_compat_p(d: Val, i: Val) -> bool {
    let dh = xal_t9c_cty_head(d);
    if (d == i) {
        true
    } else if ((dh == "list") || (dh == "vec")) {
        let l = xal_t9c_as_lit_ty(dh, i);
        ((!l.is_none()) && (tail(l).is_none() || (nth(1, l) == nth(1, d))))
    } else if (dh == "pair") {
        ((xal_t9c_cty_head(i) == "pair-lit") && (tail(i) == tail(d)))
    } else if (dh == "?") {
        ((nth(1, d) == i) || ((xal_t9c_cty_head(i) == "list-lit") && tail(i).is_none()))
    } else if (d == "bool") {
        ((xal_t9c_cty_head(i) == "list-lit") && tail(i).is_none())
    } else {
        None
    }
}

/// Static type of one typed `let` binder. Outside a generic body it is the declared type, as the compiler checks the
/// value against it. Inside one (`'check` mode) the declaration must agree with a value whose type mentions a caller
/// type variable (the compiler rejects `((u i64) x)` for `x : b`, so the annotation can never launder `b` into an i64
/// trait call), and a declaration over a value of unknown type is not trusted, the binder staying unknown, since that
/// value may hold a caller type variable too.
// local
fn xal_t9c_bind_ty(nm: Val, ann: Val, dty: Val, ity: Val, ctx: Vec<Val>) -> XalRespair {
    if (!(al_eq(al_at(ctx, 6), sym("check")))) {
        cons(true, dty)
    } else if ((!dty.is_none()) && (!ity.is_none()) && al_truthy(&(xal_t9c_ty_compat_p(dty, ity)))) {
        cons(true, dty)
    } else if (al_truthy(&(xal_t9c_ty_mentions_caller_tv_p(ity, al_at(ctx, 5)))) &&
        (!(al_truthy(&(xal_t9c_dynamic_ann_p(xat9_expand_ann(ann, al_at(ctx, 9), xat9_vars(map_keys(al_at(ctx, 5)), HashMap::new())))))))) {
        cons(
            None,
            concat("Trait error: typed binding ", string_downcase(nm.to_string()), " declares another type than its value", " of a caller type variable inside a constrained generic")
        )
    } else {
        cons(true, None)
    }
}

/// Rewrites one binding list, rejecting binders that shadow trait methods or generics and extending the environment;
/// `let*` sees earlier binders while `let` and `par-let` evaluate initializers in the outer scope.
// local
fn xal_t9c_rw_binds(bs: Val, ienv: HashMap<String, Val>, cur: HashMap<String, Val>, seq: bool, ictx: Vec<Val>, cctx: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if (!pairp(bs)) {
        cons(true, vec![reverse(acc), cur, cctx])
    } else if (!(pairp(head(bs)) &&
        al_truthy(&(xal_proper_list_p(head(bs)))) &&
        (xal_proper_list_len(head(bs)) == 2))) {
        xal_t9c_rw_binds(tail(bs), ienv, cur, seq, ictx, cctx, cons(head(bs), acc))
    } else {
        let b = head(bs);
        let bv = head(b);
        xal_let_ok(
            (ir(xal_t9c_rw(nth(1, b), ienv, ictx)))(),
            {
                let typed = if pairp(bv) {
                    if al_truthy(&(xal_proper_list_p(bv))) {
                        ((xal_proper_list_len(bv) == 2) && (symbolp(head(bv)) && (!head(bv).is_none())))
                    } else {
                        None
                    }
                } else {
                    None
                };
                let nm = (if al_truthy(&(typed)) { head(bv) } else { (if (symbolp(bv) && (!bv.is_none())) { bv } else { None }) });
                xal_let_ok(
                    (_sh((if nm.is_none() { cons(true, true) } else { xal_t9c_check_shadow(vec![nm], ictx) })))(
                        ty(
                            if al_truthy(&(typed)) {
                                xal_t9c_bind_ty(nm, nth(1, bv), xal_t9c_ty_of(nth(1, bv), al_at(ictx, 5), al_at(ictx, 7)), al_at(ir, 1), ictx)
                            } else {
                                cons(true, al_at(ir, 1))
                            }
                        )
                    ),
                    {
                        let ncur = (if nm.is_none() { cur } else { map_put(cur, string_downcase(nm.to_string()), ty) });
                        let ncctx = (if nm.is_none() { cctx } else { xal_t9c_drop_guarded(vec![nm], cctx) });
                        xal_t9c_rw_binds(tail(bs), (if al_truthy(&(seq)) { ncur } else { ienv }), ncur, seq, (if al_truthy(&(seq)) { ncctx } else { ictx }), ncctx, cons(vec![bv, al_at(ir, 0)], acc))
                    }
                )
            }
        )
    }
}

/// Rewrites a body form list like `xal-t9c-rw-list`, also returning the inferred type of its last form (nil for an
/// empty or dotted list), so a `let` has the type its body returns.
// local
fn xal_t9c_rw_body(xs: Val, env: HashMap<String, Val>, ctx: Vec<Val>, acc: Vec<Val>, lty: Val) -> XalRespair {
    if xs.is_none() {
        cons(true, vec![reverse(acc), lty])
    } else if (!pairp(xs)) {
        cons(true, vec![xal_rev_append(acc, xs), None])
    } else {
        xal_let_ok(
            (r(xal_t9c_rw(head(xs), env, ctx)))(),
            xal_t9c_rw_body(tail(xs), env, ctx, cons(al_at(r, 0), acc), al_at(r, 1))
        )
    }
}

/// Rewrites `let` / `let*` / `par-let`, threading binder types into the body environment; the form has the type of
/// its last body form, as in the compiler.
// local
fn xal_t9c_rw_let(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>, seq: bool) -> XalRespair {
    if (!pairp(tail(e))) {
        xal_t9c_rw_plain(e, xal_t9c_head(e), env, ctx)
    } else {
        xal_let_ok(
            (br(xal_t9c_rw_binds(head(tail(e)), env, env, seq, ctx, ctx, None)))(),
            xal_let_ok(
                (body(xal_t9c_rw_body(tail(tail(e)), al_at(br, 1), al_at(br, 2), None, None)))(),
                cons(true, vec![cons(head(e), cons(al_at(br, 0), al_at(body, 0))), al_at(body, 1)])
            )
        )
    }
}

/// Rewrites a lambda body after checking parameter shadowing, clearing lambda params as unknown.
// local
fn xal_t9c_rw_lambda(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    if (!pairp(tail(e))) {
        cons(true, vec![e, None])
    } else {
        let ps = head(tail(e));
        let bnames = xal_t9c_binder_names(ps, None);
        let nenv = xal_t9c_clear_pat(vec![ps], env);
        let lctx = xal_t9c_drop_guarded(bnames, ctx);
        let rest = tail(tail(e));
        let sp = xal_t9c_split_at(rest, (if (pairp(rest) && al_eq(head(rest), sym("->"))) { 2 } else { 0 }), None);
        xal_let_ok(
            (_sh(xal_t9c_check_shadow(bnames, ctx)))(body(xal_t9c_rw_list(tail(sp), nenv, lctx, None))),
            cons(true, vec![cons(head(e), cons(ps, xal_append_fast(head(sp), body))), None])
        )
    }
}

/// Rewrites `bind` / `mv-let` after checking binder shadowing; its multiple-value binders shadow as unknown.
// local
fn xal_t9c_rw_bind(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    if (!(pairp(tail(e)) && pairp(tail(tail(e))))) {
        xal_t9c_rw_plain(e, xal_t9c_head(e), env, ctx)
    } else {
        let bnames = xal_t9c_binder_names(head(tail(e)), None);
        let nenv = xal_t9c_clear_pat(vec![head(tail(e))], env);
        let bctx = xal_t9c_drop_guarded(bnames, ctx);
        xal_let_ok(
            (_sh(xal_t9c_check_shadow(bnames, ctx)))(
                pr(xal_t9c_rw(nth(2, e), env, ctx)),
                body(xal_t9c_rw_list(tail(tail(tail(e))), nenv, bctx, None))
            ),
            cons(true, vec![cons(head(e), cons(head(tail(e)), cons(al_at(pr, 0), body))), None])
        )
    }
}

/// Rewrites each match arm under a pattern-shadowed environment, refusing patterns that shadow trait/generic names.
// local
fn xal_t9c_rw_clauses(cls: Val, env: HashMap<String, Val>, ctx: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(cls)) {
        cons(true, xal_rev_append(acc, cls))
    } else {
        let sp = xal_split_match_clause(head(cls));
        if (al_at(sp, 0)).is_none() {
            xal_t9c_rw_clauses(tail(cls), env, ctx, cons(head(cls), acc))
        } else {
            let pnames = xal_t9c_pat_names(vec![al_at(sp, 1)], None);
            let nenv = xal_t9c_clear_pat(vec![al_at(sp, 1)], env);
            let cctx = xal_t9c_drop_guarded(pnames, ctx);
            xal_let_ok(
                (_sh(xal_t9c_check_shadow(pnames, ctx)))(
                    gr(
                        if al_truthy(&(al_at(sp, 2))) {
                            xal_t9c_rw(al_at(sp, 3), nenv, cctx)
                        } else {
                            cons(true, vec![None, None])
                        }
                    ),
                    br(xal_t9c_rw_list(al_at(sp, 4), nenv, cctx, None))
                ),
                xal_t9c_rw_clauses(tail(cls), env, ctx, cons(
                    if al_truthy(&(al_at(sp, 2))) {
                        cons(al_at(sp, 1), cons(head(tail(head(cls))), cons(al_at(gr, 0), br)))
                    } else {
                        cons(al_at(sp, 1), br)
                    },
                    acc
                ))
            )
        }
    }
}

/// Rewrites a `match`: patterns stay verbatim and only the scrutinee, guards and arm bodies are rewritten.
// local
fn xal_t9c_rw_match(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    if (!pairp(tail(e))) {
        cons(true, vec![e, None])
    } else {
        xal_let_ok(
            (sr(xal_t9c_rw(head(tail(e)), env, ctx)))(cls(xal_t9c_rw_clauses(tail(tail(e)), env, ctx, None))),
            cons(true, vec![cons(head(e), cons(al_at(sr, 0), cls)), None])
        )
    }
}

/// Rewrites the bodies of `case` arms, leaving every literal key list untouched.
// local
fn xal_t9c_rw_case_cls(cls: Val, env: HashMap<String, Val>, ctx: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(cls)) {
        cons(true, xal_rev_append(acc, cls))
    } else if (!(pairp(head(cls)) && al_truthy(&(xal_proper_list_p(head(cls)))))) {
        xal_t9c_rw_case_cls(tail(cls), env, ctx, cons(head(cls), acc))
    } else {
        xal_let_ok(
            (br(xal_t9c_rw_list(tail(head(cls)), env, ctx, None)))(),
            xal_t9c_rw_case_cls(tail(cls), env, ctx, cons(cons(head(head(cls)), br), acc))
        )
    }
}

/// Rewrites a `case` scrutinee and arm bodies while its datum keys stay verbatim.
// local
fn xal_t9c_rw_case(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    if (!pairp(tail(e))) {
        cons(true, vec![e, None])
    } else {
        xal_let_ok(
            (sr(xal_t9c_rw(head(tail(e)), env, ctx)))(cls(xal_t9c_rw_case_cls(tail(tail(e)), env, ctx, None))),
            cons(true, vec![cons(head(e), cons(al_at(sr, 0), cls)), None])
        )
    }
}

/// Rewrites every test and body expression of a `cond` clause list.
// local
fn xal_t9c_rw_cond_cls(cls: Val, env: HashMap<String, Val>, ctx: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(cls)) {
        cons(true, xal_rev_append(acc, cls))
    } else if (!(pairp(head(cls)) && al_truthy(&(xal_proper_list_p(head(cls)))))) {
        xal_t9c_rw_cond_cls(tail(cls), env, ctx, cons(head(cls), acc))
    } else {
        xal_let_ok(
            (br(xal_t9c_rw_list(head(cls), env, ctx, None)))(),
            xal_t9c_rw_cond_cls(tail(cls), env, ctx, cons(br, acc))
        )
    }
}

/// Rewrites a `cond`, keeping its clause structure intact.
// local
fn xal_t9c_rw_cond(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    xal_let_ok(
        (cls(xal_t9c_rw_cond_cls(tail(e), env, ctx, None)))(),
        cons(true, vec![cons(head(e), cls), None])
    )
}

/// Infers a trait call's receiver type across every parameter whose trait type is `tvlow`, failing closed if
/// any such argument has an unknown type or disagrees with another receiver position. Accepts a bare `nil`
/// literal as the false value once a preceding receiver established `bool`, matching the compiler.
// local
fn xal_t9c_find_receiver_ty(tps: Val, args: Val, atys: Vec<Val>, tvlow: String, cur: Val, hn: String) -> XalRespair {
    if ((!pairp(tps)) || atys.is_none()) {
        if cur.is_none() {
            cons(
                None,
                concat("Trait error: unconstrained trait method call ", hn, ": the receiver type cannot be inferred")
            )
        } else {
            cons(true, cur)
        }
    } else {
        let pty = nth(1, head(tps));
        if (!(symbolp(pty) && (!pty.is_none()) && (string_downcase(pty.to_string()) == tvlow))) {
            xal_t9c_find_receiver_ty(tail(tps), (if pairp(args) { tail(args) } else { None }), tail(atys), tvlow, cur, hn)
        } else {
            let aty = head(atys);
            if ((cur == "bool") && pairp(args) && head(args).is_none()) {
                xal_t9c_find_receiver_ty(tail(tps), tail(args), tail(atys), tvlow, cur, hn)
            } else if (aty.is_none() || ((!stringp(aty)) && (!pairp(aty)))) {
                cons(
                    None,
                    concat("Trait error: unconstrained trait method call ", hn, ": the receiver type cannot be inferred")
                )
            } else if ((!cur.is_none()) && (!(xal_t9c_ty_key(cur) == xal_t9c_ty_key(aty)))) {
                cons(None, concat("Trait error: inconsistent receiver types in trait method call ", hn))
            } else {
                xal_t9c_find_receiver_ty(tail(tps), (if pairp(args) { tail(args) } else { None }), tail(atys), tvlow, aty, hn)
            }
        }
    }
}

/// Resolves a trait method call against the static receiver type across all `tv`-typed parameters: inside a
/// generic the receiver's type variable must carry this trait, at a concrete type the impl must exist.
// local
fn xal_t9c_rw_trait_call(e: Val, hn: String, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    let tlow = (al_at(ctx, 0)).get(hn);
    let trec = (al_at(ctx, 1)).get(tlow);
    let tm = xal_t9c_find_method(al_at(trec, 2), hn);
    let nargs = xal_proper_list_len(tail(e));
    let want = xal_proper_list_len(al_at(tm, 1));
    if (!(nargs == want)) {
        cons(
            None,
            concat("Trait error: arity mismatch: trait method ", hn, " expects ", want.to_string(), " arguments but got ", nargs.to_string())
        )
    } else if (nargs == 0) {
        cons(None, concat("Trait error: trait method ", hn, " has no receiver argument"))
    } else {
        xal_let_ok(
            (ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)))(rty(xal_t9c_find_receiver_ty(al_at(tm, 1), tail(e), al_at(ar, 1), string_downcase((al_at(trec, 1)).to_string()), None, hn))),
            {
                let tvlow = string_downcase((al_at(trec, 1)).to_string());
                let rkey = xal_t9c_ty_key(rty);
                let rsub = map_put(HashMap::new(), tvlow, xal_t9c_ty_expr(rty));
                let rt = xal_t9c_ty_of(xal_t9c_subst(al_at(tm, 2), rsub), al_at(ctx, 5), al_at(ctx, 7));
                xal_let_ok(
                    (_nr(
                        if al_eq(al_at(ctx, 6), sym("check")) {
                            xal_t9c_check_trait_nonrecv(al_at(tm, 1), al_at(ar, 1), tvlow, rsub, ctx, hn)
                        } else {
                            cons(true, true)
                        }
                    ))(),
                    (if (stringp(rty) && (al_at(ctx, 5)).contains_key(rty)) { if (!(al_truthy(&(xal_t9c_str_mem_p(tlow, (al_at(ctx, 5)).get(rty)))))) {
                        cons(
                            None,
                            concat("Trait error: unconstrained trait method call ", hn, ": type variable ", rty, " is not constrained by trait ", tlow)
                        )
                    } else {
                        cons(true, vec![cons(head(e), al_at(ar, 0)), rt])
                    } } else { (if (!(al_truthy(&(xal_t9c_concrete_ty_p(rty, al_at(ctx, 7)))) ||
                        al_truthy(&(xal_t9c_container_ty_p(rty, al_at(ctx, 7)))))) { cons(None, concat("Trait error: unconstrained trait method call ", hn)) } else { (if (!((al_at(ctx, 2)).contains_key(concat(tlow, "/", rkey)))) { cons(None, concat("Trait error: missing impl of trait ", tlow, " for ", rkey)) } else { cons(true, vec![cons(xal_t9c_impl_name(tlow, rkey, hn), al_at(ar, 0)), rt]) }) }) })
                )
            }
        )
    }
}

/// Canonical lowercase s-expression rendering of a `xal-t9c-ty-of` type value, the key a parameterized
/// impl's type component is z-encoded from: `("list" "i64")` renders as `(list i64)`, exactly as
/// `xa-tr-ty-key` keys it, so the mangled components stay injective and contain no bare `_`.
// local
fn xal_t9c_ty_key(cty: Val) -> String {
    if stringp(cty) {
        cty
    } else if (pairp(cty) && al_truthy(&(xal_proper_list_p(cty)))) {
        concat("(", xal_join(xal_t9c_ty_key_list(cty, None), " "), ")")
    } else {
        ""
    }
}

/// Renders every component of a container type value for `xal-t9c-ty-key`.
// local
fn xal_t9c_ty_key_list(xs: Val, acc: Vec<String>) -> Vec<String> {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xal_t9c_ty_key_list(tail(xs), cons(xal_t9c_ty_key(head(xs)), acc))
    }
}

/// Rebuilds the Alien type EXPRESSION of a type value, so an instantiated impl's parameters and return type
/// are written in the source language again (`("list" "i64")` -> `(list i64)`).
// local
fn xal_t9c_ty_expr(cty: Val) -> Val {
    if stringp(cty) {
        string_to_symbol(cty)
    } else if (pairp(cty) && al_truthy(&(xal_proper_list_p(cty)))) {
        cons(string_to_symbol(head(cty)), xal_t9c_ty_expr_list(tail(cty), None))
    } else {
        None
    }
}

/// Rebuilds the type-expression arguments of a container type value.
// local
fn xal_t9c_ty_expr_list(xs: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xal_t9c_ty_expr_list(tail(xs), cons(xal_t9c_ty_expr(head(xs)), acc))
    }
}

/// True for a container type value a parameterized impl may be attached to: a `list`, `pair`, `vec` or
/// `pvec` whose component types are themselves modelled.
// local
fn xal_t9c_container_ty_p(cty: Val, mts: HashMap<String, bool>) -> bool {
    if pairp(cty) {
        if al_truthy(&(xal_proper_list_p(cty))) {
            if stringp(head(cty)) {
                if al_truthy(&({
                        let h = head(cty);
                        ((h == "list") || ((h == "pair") || (h == "pvec")))
                    })) {
                    xal_t9c_container_args_ok_p(tail(cty), mts)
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

/// Component check of `xal-t9c-container-ty-p`.
// local
fn xal_t9c_container_args_ok_p(xs: Val, mts: HashMap<String, bool>) -> bool {
    if (!pairp(xs)) {
        true
    } else if (al_truthy(&(xal_t9c_concrete_ty_p(head(xs), mts))) ||
        al_truthy(&(xal_t9c_container_ty_p(head(xs), mts)))) {
        xal_t9c_container_args_ok_p(tail(xs), mts)
    } else {
        None
    }
}

/// Nesting depth of a type value, the measure the parameterized-impl recursion cap of 16 bounds.
// local
fn xal_t9c_ty_depth(cty: Val) -> i64 {
    if (!(pairp(cty) && al_truthy(&(xal_proper_list_p(cty))))) {
        0
    } else {
        al_wrap((1 + xal_t9c_ty_depth_list(tail(cty), 0)))
    }
}

/// Deepest component of a container type value.
// local
fn xal_t9c_ty_depth_list(xs: Val, best: i64) -> i64 {
    if (!pairp(xs)) {
        best
    } else {
        xal_t9c_ty_depth_list(tail(xs), {
            let d = xal_t9c_ty_depth(head(xs));
            if (d > best) {
                d
            } else {
                best
            }
        })
    }
}

/// Parses one parameterized `(impl ((a Ord) ...) (Trait <pattern>) member ...)` block into the record
/// (vec trait-low constraints pattern members what), failing closed on every malformed shape.
// local
fn xal_t9c_parse_param_impl(f: Val, traits: HashMap<String, Val>) -> XalRespair {
    let cs = head(tail(f));
    let hdr = nth(2, f);
    if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 3))) {
        cons(None, "Trait error: malformed parameterized impl block")
    } else if (!(pairp(cs) && al_truthy(&(xal_proper_list_p(cs))))) {
        cons(None, "Trait error: malformed constraint list of a parameterized impl")
    } else if (!(pairp(hdr) &&
        al_truthy(&(xal_proper_list_p(hdr))) &&
        (xal_proper_list_len(hdr) == 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()))) {
        cons(None, "Trait error: malformed parameterized impl header, expected (TraitName Pattern)")
    } else {
        let tlow = string_downcase(head(hdr).to_string());
        if (!traits.contains_key(tlow)) {
            cons(None, concat("Trait error: impl of undeclared trait ", tlow))
        } else {
            xal_let_ok(
                (bs(xal_t9c_parse_impl_cstrs(cs, head(hdr), traits, HashMap::new(), None)))(),
                cons(
                    true,
                    vec![
                        tlow,
                        bs,
                        nth(1, hdr),
                        tail(tail(tail(f))),
                        concat("impl (", tlow, " ", format_sexp(nth(1, hdr)), ")")
                    ]
                )
            )
        }
    }
}

/// Validates a parameterized impl's `((a Ord) (b Ord))` constraint list, closing each variable's bounds
/// under the supertrait relation and rejecting undeclared traits and duplicate variables.
// local
fn xal_t9c_parse_impl_cstrs(cs: Val, tname: Val, traits: HashMap<String, Val>, seen: HashMap<String, bool>, acc: Vec<Val>) -> XalRespair {
    if cs.is_none() {
        cons(true, reverse(acc))
    } else if (!(pairp(cs) &&
        pairp(head(cs)) &&
        al_truthy(&(xal_proper_list_p(head(cs)))) &&
        (xal_proper_list_len(head(cs)) >= 2) &&
        al_truthy(&(xal_tparam_sym_valid_p(head(head(cs))))))) {
        cons(
            None,
            concat("Trait error: every constraint of impl ", tname.to_string(), " must be a (tyvar Trait ...) pair")
        )
    } else if seen.contains_key(string_downcase(head(head(cs)).to_string())) {
        cons(
            None,
            concat("Trait error: duplicate type variable ", head(head(cs)).to_string(), " in impl ", tname.to_string())
        )
    } else {
        let tv = head(head(cs));
        xal_let_ok(
            (bs0(xal_t9c_parse_bounds(tail(head(cs)), tname, tv, traits, HashMap::new(), None)))(bs(xal_t9c_close_bounds(bs0, traits))),
            xal_t9c_parse_impl_cstrs(tail(cs), tname, traits, map_put(seen, string_downcase(tv.to_string()), true), cons(cons(string_downcase(tv.to_string()), bs), acc))
        )
    }
}

/// Matches a parameterized impl's type pattern against a concrete type value, binding each constraint type
/// variable; returns (cons t solution) or (cons nil nil) when the pattern does not apply.
// local
fn xal_t9c_match_pat(pat: Val, cty: Val, tvs: HashMap<String, Val>, sol: HashMap<String, Val>) -> (bool, Val) {
    if (symbolp(pat) && (!pat.is_none()) && tvs.contains_key(string_downcase(pat.to_string()))) {
        let k = string_downcase(pat.to_string());
        if (!sol.contains_key(k)) {
            cons(true, map_put(sol, k, cty))
        } else if (xal_t9c_ty_key(sol.get(k)) == xal_t9c_ty_key(cty)) {
            cons(true, sol)
        } else {
            cons(None, None)
        }
    } else if (symbolp(pat) && (!pat.is_none())) {
        if (stringp(cty) && (string_downcase(pat.to_string()) == cty)) {
            cons(true, sol)
        } else {
            cons(None, None)
        }
    } else if (pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        pairp(cty) &&
        al_truthy(&(xal_proper_list_p(cty))) &&
        stringp(head(cty)) &&
        (string_downcase(head(pat).to_string()) == head(cty)) &&
        (xal_proper_list_len(tail(pat)) == xal_proper_list_len(tail(cty)))) {
        xal_t9c_match_pat_list(tail(pat), tail(cty), tvs, sol)
    } else {
        cons(None, None)
    }
}

/// Matches the arguments of a container pattern componentwise.
// local
fn xal_t9c_match_pat_list(ps: Val, cs: Val, tvs: HashMap<String, Val>, sol: HashMap<String, Val>) -> (bool, Val) {
    if ((!pairp(ps)) && (!pairp(cs))) {
        cons(true, sol)
    } else if ((!pairp(ps)) || (!pairp(cs))) {
        cons(None, None)
    } else {
        let r = xal_t9c_match_pat(head(ps), head(cs), tvs, sol);
        if head(r).is_none() {
            cons(None, None)
        } else {
            xal_t9c_match_pat_list(tail(ps), tail(cs), tvs, tail(r))
        }
    }
}

/// The type-variable set of a parameterized impl's constraint list.
// local
fn xal_t9c_pimpl_tvs(bs: Vec<Val>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if bs.is_none() {
        acc
    } else {
        xal_t9c_pimpl_tvs(tail(bs), map_put(acc, head(head(bs)), tail(head(bs))))
    }
}

/// True for an `(impl ((a Ord)) (Trait pattern) ...)` block, whose first argument is a constraint list.
// local
fn xal_t9c_param_impl_p(f: Val) -> bool {
    if al_eq(xal_t9c_kind(f), sym("impl")) {
        if al_truthy(&(xal_proper_list_p(f))) {
            (pairp(tail(f)) && (pairp(head(tail(f))) && pairp(head(head(tail(f))))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Collects and validates every parameterized impl of the program.
// local
fn xal_t9c_collect_param_impls(forms: Val, traits: HashMap<String, Val>, acc: Vec<Val>) -> XalRespair {
    if (!pairp(forms)) {
        cons(true, reverse(acc))
    } else if al_truthy(&(xal_t9c_param_impl_p(head(forms)))) {
        xal_let_ok(
            (pr(xal_t9c_parse_param_impl(head(forms), traits)))(),
            xal_t9c_collect_param_impls(tail(forms), traits, cons(pr, acc))
        )
    } else {
        xal_t9c_collect_param_impls(tail(forms), traits, acc)
    }
}

/// Structural membership of a type value in a demand list, compared by canonical key.
// local
fn xal_t9c_ty_mem_p(cty: Val, xs: Vec<Val>) -> bool {
    if xs.is_none() {
        None
    } else if (xal_t9c_ty_key(head(xs)) == xal_t9c_ty_key(cty)) {
        true
    } else {
        xal_t9c_ty_mem_p(cty, tail(xs))
    }
}

/// Adds one type value and every sub-component of it to the demand set a parameterized impl is
/// monomorphized against: a program that reads an element back out of `(list (list i64))` demands the
/// inner `(list i64)` too.
// local
fn xal_t9c_add_demand(cty: Val, acc: Vec<Val>) -> Vec<Val> {
    if cty.is_none() {
        acc
    } else {
        let acc1 = (if al_truthy(&(xal_t9c_ty_mem_p(cty, acc))) { acc } else { cons(cty, acc) });
        if (pairp(cty) && al_truthy(&(xal_proper_list_p(cty)))) {
            xal_t9c_add_demand_list(tail(cty), acc1)
        } else {
            acc1
        }
    }
}

/// Adds every component of a container type value to the demand set.
// local
fn xal_t9c_add_demand_list(xs: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        acc
    } else {
        xal_t9c_add_demand_list(tail(xs), xal_t9c_add_demand(head(xs), acc))
    }
}

/// Walks the elements of a form for `xal-t9c-demand-walk`.
// local
fn xal_t9c_demand_walk_list(xs: Val, mts: HashMap<String, bool>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        acc
    } else {
        xal_t9c_demand_walk_list(tail(xs), mts, xal_t9c_demand_walk(head(xs), mts, acc))
    }
}

/// Walks a form collecting every sub-expression that reads as a modelled container type.
// local
fn xal_t9c_demand_walk(e: Val, mts: HashMap<String, bool>, acc: Vec<Val>) -> Vec<Val> {
    if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        acc
    } else {
        let cty = xal_t9c_ty_of(e, HashMap::new(), mts);
        if al_truthy(&(xal_t9c_container_ty_p(cty, mts))) {
            xal_t9c_add_demand(cty, acc)
        } else {
            xal_t9c_demand_walk_list(e, mts, acc)
        }
    }
}

/// The demand set of the whole program: every modelled container type its forms mention, which is what
/// drives on-demand monomorphization of the parameterized impls.
// local
fn xal_t9c_demand_types(forms: Val, mts: HashMap<String, bool>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        xal_t9c_demand_types(tail(forms), mts, xal_t9c_demand_walk(head(forms), mts, acc))
    }
}

/// Substitution mapping each solved impl type variable to the concrete type EXPRESSION it stands for.
// local
fn xal_t9c_pimpl_sub(keys: Vec<String>, sol: HashMap<String, Val>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if keys.is_none() {
        acc
    } else {
        xal_t9c_pimpl_sub(tail(keys), sol, map_put(acc, head(keys), xal_t9c_ty_expr(sol.get(head(keys)))))
    }
}

/// Component check of `xal-t9c-check-elem-impls` over one type variable's trait bounds.
// local
fn xal_t9c_check_elem_bounds(tr_list: Vec<String>, ty: String, impls: HashMap<String, bool>, what: String) -> XalRespair {
    if tr_list.is_none() {
        cons(true, None)
    } else if impls.contains_key(concat(head(tr_list), "/", ty)) {
        xal_t9c_check_elem_bounds(tail(tr_list), ty, impls, what)
    } else {
        cons(None, concat("Trait error: ", what, " needs an impl of trait ", head(tr_list), " for ", ty))
    }
}

/// True when every element impl a parameterized instance needs already exists. A container whose elements do
/// not implement the bounds is not an instance of the impl at all, so it is skipped rather than generated.
// local
fn xal_t9c_elem_impls_ok_p(bs: Vec<Val>, sol: HashMap<String, Val>, impls: HashMap<String, bool>) -> (bool, Val) {
    if bs.is_none() {
        cons(true, None)
    } else {
        let tv = head(head(bs));
        let ty = xal_t9c_ty_key(sol.get(tv));
        if (head(xal_t9c_check_elem_bounds(tail(head(bs)), ty, impls, ""))).is_none() {
            cons(None, None)
        } else {
            xal_t9c_elem_impls_ok_p(tail(bs), sol, impls)
        }
    }
}

/// Instantiates one parameterized impl at one demanded concrete type, producing an ordinary concrete
/// `(impl (Trait <type>) member ...)` form the normal lowering then verifies with full kernel certificates.
// local
fn xal_t9c_inst_param_impl(p: Vec<Val>, cty: Val, sol: HashMap<String, Val>) -> XalRespair {
    let tvs = xal_t9c_pimpl_tvs(al_at(p, 1), HashMap::new());
    let sub = xal_t9c_pimpl_sub(map_keys(tvs), sol, HashMap::new());
    let tvset = xal_t9c_tvset_of_keys(map_keys(tvs), HashMap::new());
    xal_let_ok(
        (members(xal_t9c_inst_members(al_at(p, 3), sub, tvset, None)))(),
        cons(
            true,
            cons(sym("impl"), cons(vec![string_to_symbol(al_at(p, 0)), xal_t9c_ty_expr(cty)], members))
        )
    )
}

/// Marks every impl type variable so one used in a value position fails closed during instantiation.
// local
fn xal_t9c_tvset_of_keys(ks: Vec<String>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if ks.is_none() {
        acc
    } else {
        xal_t9c_tvset_of_keys(tail(ks), map_put(acc, head(ks), true))
    }
}

/// Capture-avoiding instantiation of one parameterized impl member: the impl type variables are replaced
/// inside TYPE annotations only, never in value binders or value references.
// local
fn xal_t9c_inst_member(d: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>) -> XalRespair {
    if (!(pairp(d) &&
        al_truthy(&(xal_proper_list_p(d))) &&
        (xal_proper_list_len(d) >= 5) &&
        al_eq(nth(3, d), sym("->")))) {
        cons(None, "Trait error: malformed member def in a parameterized impl")
    } else {
        let nps = xal_t9c_subst_binders(nth(2, d), sub, None);
        let nret = xal_t9c_subst(nth(4, d), sub);
        xal_let_ok(
            (tail(xal_t9c_inst_list(tail(tail(tail(tail(tail(d))))), sub, tvset, None)))(),
            cons(true, cons(head(d), cons(head(tail(d)), cons(nps, cons(sym("->"), cons(nret, tail))))))
        )
    }
}

/// Instantiates every member of a parameterized impl in source order.
// local
fn xal_t9c_inst_members(ms: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>, acc: Vec<Val>) -> XalRespair {
    if (!pairp(ms)) {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (mr(xal_t9c_inst_member(head(ms), sub, tvset)))(),
            xal_t9c_inst_members(tail(ms), sub, tvset, cons(mr, acc))
        )
    }
}

/// Structural unifiability of two impl type patterns: a constraint type variable on either side unifies
/// with anything, so `(list a)` and `(list b)` overlap and `(list a)` and `(pair a b)` do not.
// local
fn xal_t9c_pats_unify_p(a: Val, b: Val, atvs: HashMap<String, Val>, btvs: HashMap<String, Val>) -> bool {
    if (symbolp(a) && (!a.is_none()) && atvs.contains_key(string_downcase(a.to_string()))) {
        true
    } else if (symbolp(b) && (!b.is_none()) && btvs.contains_key(string_downcase(b.to_string()))) {
        true
    } else if (symbolp(a) && symbolp(b)) {
        (string_downcase(a.to_string()) == string_downcase(b.to_string()))
    } else if (pairp(a) &&
        al_truthy(&(xal_proper_list_p(a))) &&
        pairp(b) &&
        al_truthy(&(xal_proper_list_p(b))) &&
        (xal_proper_list_len(a) == xal_proper_list_len(b))) {
        xal_t9c_pats_unify_list_p(a, b, atvs, btvs)
    } else {
        None
    }
}

/// Componentwise unifiability of two impl type patterns.
// local
fn xal_t9c_pats_unify_list_p(as_: Val, bs: Val, atvs: HashMap<String, Val>, btvs: HashMap<String, Val>) -> bool {
    if ((!pairp(as_)) && (!pairp(bs))) {
        true
    } else if ((!pairp(as_)) || (!pairp(bs))) {
        None
    } else if (!(al_truthy(&(xal_t9c_pats_unify_p(head(as_), head(bs), atvs, btvs))))) {
        None
    } else {
        xal_t9c_pats_unify_list_p(tail(as_), tail(bs), atvs, btvs)
    }
}

/// True when some parameterized impl of trait `tlow` has a pattern that unifies with `pat`.
// local
fn xal_t9c_pimpl_covers_p(ps: Vec<Val>, tlow: String, pat: Val, tvs: HashMap<String, Val>) -> bool {
    if ps.is_none() {
        None
    } else if ((al_at(head(ps), 0) == tlow) &&
        al_truthy(&(xal_t9c_pats_unify_p(pat, al_at(head(ps), 2), tvs, xal_t9c_pimpl_tvs(al_at(head(ps), 1), HashMap::new()))))) {
        true
    } else {
        xal_t9c_pimpl_covers_p(tail(ps), tlow, pat, tvs)
    }
}

/// Every supertrait of a parameterized impl's trait needs a parameterized impl of its own that covers the
/// same shape, or the generated instance would call a supertrait method with no impl behind it.
// local
fn xal_t9c_check_pimpl_supers(sups: Vec<String>, ps: Vec<Val>, p: Vec<Val>, tvs: HashMap<String, Val>) -> XalRespair {
    if sups.is_none() {
        cons(true, None)
    } else if al_truthy(&(xal_t9c_pimpl_covers_p(ps, head(sups), al_at(p, 2), tvs))) {
        xal_t9c_check_pimpl_supers(tail(sups), ps, p, tvs)
    } else {
        cons(
            None,
            concat("Trait error: ", al_at(p, 4), " needs a parameterized impl of its supertrait ", head(sups), " for the same type")
        )
    }
}

/// Rejects two parameterized impls of one trait whose patterns can both match a single concrete type.
// local
fn xal_t9c_check_pimpl_overlap(rest: Vec<Val>, p: Vec<Val>, tvs: HashMap<String, Val>) -> XalRespair {
    if rest.is_none() {
        cons(true, None)
    } else if ((al_at(head(rest), 0) == al_at(p, 0)) &&
        al_truthy(&(xal_t9c_pats_unify_p(al_at(p, 2), al_at(head(rest), 2), tvs, xal_t9c_pimpl_tvs(al_at(head(rest), 1), HashMap::new()))))) {
        cons(
            None,
            concat("Trait error: overlapping impls: ", al_at(p, 4), " and ", al_at(head(rest), 4), " both match one concrete type")
        )
    } else {
        xal_t9c_check_pimpl_overlap(tail(rest), p, tvs)
    }
}

/// Rejects a parameterized impl that also matches a concrete impl of the same trait already in the program.
// local
fn xal_t9c_check_pimpl_concrete(cs: Vec<Val>, p: Vec<Val>, tvs: HashMap<String, Val>) -> XalRespair {
    if cs.is_none() {
        cons(true, None)
    } else if ((head(head(cs)) == al_at(p, 0)) &&
        al_truthy(&(head(xal_t9c_match_pat(al_at(p, 2), tail(head(cs)), tvs, HashMap::new()))))) {
        cons(
            None,
            concat("Trait error: overlapping impls: ", al_at(p, 4), " also matches the concrete impl of ", al_at(p, 0), " for ", xal_t9c_ty_key(tail(head(cs))))
        )
    } else {
        xal_t9c_check_pimpl_concrete(tail(cs), p, tvs)
    }
}

/// Validates one parameterized impl on its DEFINITION, whether or not the program ever demands an instance:
/// its members are checked against the trait signature at the pattern type (shape, purity, duplicates,
/// unknown and missing methods), its supertraits must be covered, and it may not overlap another impl.
// local
fn xal_t9c_validate_pimpl(p: Vec<Val>, rest: Vec<Val>, all: Vec<Val>, cs: Vec<Val>, traits: HashMap<String, Val>) -> XalRespair {
    let tlow = al_at(p, 0);
    let tvs = xal_t9c_pimpl_tvs(al_at(p, 1), HashMap::new());
    let trec = traits.get(tlow);
    let pkey = xal_t9c_ty_key_pat(al_at(p, 2));
    xal_let_ok(
        (_o(xal_t9c_check_pimpl_overlap(rest, p, tvs)))(
            _c(xal_t9c_check_pimpl_concrete(cs, p, tvs)),
            sups(xal_t9c_supers_of(tlow, traits)),
            _s(xal_t9c_check_pimpl_supers(sups, all, p, tvs)),
            lr(xal_t9c_lower_members(al_at(p, 3), trec, tlow, pkey, al_at(p, 2), al_at(p, 4), HashMap::new(), None))
        ),
        xal_let_ok(
            (_d(xal_t9c_add_defaults(al_at(trec, 2), trec, tlow, pkey, al_at(p, 2), al_at(p, 4), tail(lr), None)))(),
            cons(true, None)
        )
    )
}

/// Canonical rendering of an impl type PATTERN, used only in messages and as a placeholder impl key.
// local
fn xal_t9c_ty_key_pat(pat: Val) -> String {
    if (symbolp(pat) && (!pat.is_none())) {
        string_downcase(pat.to_string())
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat)))) {
        concat("(", xal_join(xal_t9c_ty_key_pat_list(pat, None), " "), ")")
    } else {
        ""
    }
}

/// Renders every component of an impl type pattern.
// local
fn xal_t9c_ty_key_pat_list(xs: Val, acc: Vec<String>) -> Vec<String> {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xal_t9c_ty_key_pat_list(tail(xs), cons(xal_t9c_ty_key_pat(head(xs)), acc))
    }
}

/// Validates every parameterized impl of the program in source order.
// local
fn xal_t9c_validate_pimpls(ps: Vec<Val>, all: Vec<Val>, cs: Vec<Val>, traits: HashMap<String, Val>) -> XalRespair {
    if ps.is_none() {
        cons(true, None)
    } else {
        xal_let_ok(
            (_r(xal_t9c_validate_pimpl(head(ps), tail(ps), all, cs, traits)))(),
            xal_t9c_validate_pimpls(tail(ps), all, cs, traits)
        )
    }
}

/// The `(trait . type-value)` pairs of the program's concrete impls at CONTAINER types, which a
/// parameterized impl may not overlap.
// local
fn xal_t9c_concrete_ctys(forms: Val, mts: HashMap<String, bool>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let f = head(forms);
        if ((!(al_eq(xal_t9c_kind(f), sym("impl")))) || al_truthy(&(xal_t9c_param_impl_p(f)))) {
            xal_t9c_concrete_ctys(tail(forms), mts, acc)
        } else {
            let hdr = (if (al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) { head(tail(f)) } else { None });
            xal_t9c_concrete_ctys(tail(forms), mts, if (pairp(hdr) &&
                    al_truthy(&(xal_proper_list_p(hdr))) &&
                    (xal_proper_list_len(hdr) == 2) &&
                    symbolp(head(hdr)) &&
                    (!head(hdr).is_none()) &&
                    pairp(nth(1, hdr))) {
                cons(
                    cons(string_downcase(head(hdr).to_string()), xal_t9c_ty_of(nth(1, hdr), HashMap::new(), mts)),
                    acc
                )
            } else {
                acc
            })
        }
    }
}

/// Tries every parameterized impl against one demanded type: a match that is not implemented yet becomes a
/// monomorphized instance, while a match on a type that already has an impl of that trait is an overlap.
// local
fn xal_t9c_gen_for_ty(ps: Vec<Val>, cty: Val, impls: HashMap<String, bool>, mts: HashMap<String, bool>, news: Vec<Val>) -> XalRespair {
    if ps.is_none() {
        cons(true, cons(news, impls))
    } else {
        let p = head(ps);
        let tvs = xal_t9c_pimpl_tvs(al_at(p, 1), HashMap::new());
        let m = xal_t9c_match_pat(al_at(p, 2), cty, tvs, HashMap::new());
        if head(m).is_none() {
            xal_t9c_gen_for_ty(tail(ps), cty, impls, mts, news)
        } else {
            let key = concat(al_at(p, 0), "/", xal_t9c_ty_key(cty));
            let what = concat("impl (", al_at(p, 0), " ", xal_t9c_ty_key(cty), ")");
            if impls.contains_key(key) {
                cons(
                    None,
                    concat("Trait error: overlapping impls: ", what, " is already implemented by another impl")
                )
            } else if (xal_t9c_ty_depth(cty) > 16) {
                cons(
                    None,
                    concat("Trait error: ", what, " exceeds the parameterized impl recursion depth cap of 16")
                )
            } else if (!(al_truthy(&(xal_t9c_container_ty_p(cty, mts))))) {
                cons(None, concat("Trait error: unmodeled trait type ", xal_t9c_ty_key(cty)))
            } else if (!(al_truthy(&(head(xal_t9c_elem_impls_ok_p(al_at(p, 1), tail(m), impls)))))) {
                xal_t9c_gen_for_ty(tail(ps), cty, impls, mts, news)
            } else {
                xal_let_ok(
                    (inst(xal_t9c_inst_param_impl(p, cty, tail(m))))(),
                    xal_t9c_gen_for_ty(tail(ps), cty, map_put(impls, key, true), mts, cons(inst, news))
                )
            }
        }
    }
}

/// Monomorphizes the program's parameterized impls against its demanded types, shallowest type first so an
/// element instance always exists before the container instance that needs it, under a 64-instance budget.
// local
fn xal_t9c_gen_param_impls(work: Vec<Val>, ps: Vec<Val>, impls: HashMap<String, bool>, mts: HashMap<String, bool>, n: i64, acc: Vec<Val>) -> XalRespair {
    if work.is_none() {
        cons(true, reverse(acc))
    } else if (n > 64) {
        cons(None, "Trait error: too many monomorphized parameterized impl instances (cap 64)")
    } else {
        xal_let_ok(
            (r(xal_t9c_gen_for_ty(ps, head(work), impls, mts, None)))(),
            xal_t9c_gen_param_impls(tail(work), ps, tail(r), mts, al_wrap((n + xal_proper_list_len(head(r)))), xal_rev_append(head(r), acc))
        )
    }
}

/// Orders a demand set shallowest type first, the order parameterized monomorphization needs, and fails
/// closed when a demanded type nests deeper than the recursion cap of 16.
// local
fn xal_t9c_sort_demands(xs: Vec<Val>, d: i64, acc: Vec<Val>) -> XalRespair {
    let deep = xal_t9c_too_deep(xs);
    if (!deep.is_none()) {
        cons(
            None,
            concat("Trait error: type ", deep, " exceeds the parameterized impl recursion depth cap of 16")
        )
    } else {
        cons(true, xal_t9c_sort_loop(xs, 0, None))
    }
}

/// Reports the first demanded type nested deeper than the cap of 16.
// local
fn xal_t9c_too_deep(xs: Vec<Val>) -> Option<String> {
    if xs.is_none() {
        None
    } else if (xal_t9c_ty_depth(head(xs)) > 16) {
        xal_t9c_ty_key(head(xs))
    } else {
        xal_t9c_too_deep(tail(xs))
    }
}

/// Bucket pass of `xal-t9c-sort-demands`, collecting one nesting depth at a time.
// local
fn xal_t9c_sort_loop(xs: Vec<Val>, d: i64, acc: Vec<Val>) -> Vec<Val> {
    if (d > 16) {
        reverse(acc)
    } else {
        xal_t9c_sort_loop(xs, al_wrap((d + 1)), xal_t9c_take_depth(xs, d, acc))
    }
}

/// Collects every demanded type of exactly one nesting depth.
// local
fn xal_t9c_take_depth(xs: Vec<Val>, d: i64, acc: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        acc
    } else if (xal_t9c_ty_depth(head(xs)) == d) {
        xal_t9c_take_depth(tail(xs), d, cons(head(xs), acc))
    } else {
        xal_t9c_take_depth(tail(xs), d, acc)
    }
}

/// The `(trait . type-key)` pairs of the generated concrete instances, for the supertrait obligation check.
// local
fn xal_t9c_inst_pairs(forms: Vec<Val>, mts: HashMap<String, bool>, acc: Vec<Val>) -> Vec<Val> {
    if forms.is_none() {
        reverse(acc)
    } else {
        let hdr = head(tail(head(forms)));
        xal_t9c_inst_pairs(tail(forms), mts, cons(
            cons(
                string_downcase(head(hdr).to_string()),
                xal_t9c_ty_key(xal_t9c_ty_of(nth(1, hdr), HashMap::new(), mts))
            ),
            acc
        ))
    }
}

/// Seeds the impl table with every plain `(impl (Trait Ty) ...)` key, so overlap and element-impl checks see
/// the impls the program writes by hand.
// local
fn xal_t9c_seed_impls(pairs: Vec<Val>, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if pairs.is_none() {
        acc
    } else {
        xal_t9c_seed_impls(tail(pairs), map_put(acc, concat(head(head(pairs)), "/", tail(head(pairs))), true))
    }
}

/// Solves a constrained generic's type variables by matching declared parameter types against argument types,
/// accepting caller type variables in `caller-tvs` when pre-checking a generic body.
// local
fn xal_t9c_solve(ps: Val, tys: Vec<Val>, tvset: HashMap<String, Val>, caller_tvs: HashMap<String, Val>, mts: HashMap<String, bool>, sol: HashMap<String, String>) -> XalRespair {
    if ((!pairp(ps)) || tys.is_none()) {
        cons(true, sol)
    } else {
        let p = head(ps);
        let pty = if (pairp(p) &&
                al_truthy(&(xal_proper_list_p(p))) &&
                al_truthy(&({
                    let n = xal_proper_list_len(p);
                    ((n == 2) || (n == 3))
                }))) {
            nth(1, p)
        } else {
            None
        };
        let low = (if (symbolp(pty) && (!pty.is_none())) { string_downcase(pty.to_string()) } else { "" });
        if tvset.contains_key(low) {
            let aty = head(tys);
            if (!(stringp(aty) &&
                (al_truthy(&(xal_t9c_concrete_ty_p(aty, mts))) || caller_tvs.contains_key(aty)))) {
                cons(
                    None,
                    concat("Trait error: cannot infer a concrete type for type variable ", low, " at a constrained generic call")
                )
            } else if (sol.contains_key(low) && (!(sol.get(low) == aty))) {
                cons(
                    None,
                    concat("Trait error: inconsistent bindings for type variable ", low, " at a constrained generic call")
                )
            } else {
                xal_t9c_solve(tail(ps), tail(tys), tvset, caller_tvs, mts, map_put(sol, low, aty))
            }
        } else {
            if (head(tys).is_none() && al_truthy(&(xal_t9c_ty_mentions_tv_p(pty, tvset)))) {
                cons(None, "Trait error: cannot infer the type of an argument at a constrained generic call")
            } else {
                xal_let_ok(
                    (nsol(xal_t9c_unify_ty(pty, head(tys), tvset, sol)))(),
                    xal_t9c_solve(tail(ps), tail(tys), tvset, caller_tvs, mts, nsol)
                )
            }
        }
    }
}

/// True when a declared parameter type mentions one of the callee type variables in `tvset`.
// local
fn xal_t9c_ty_mentions_tv_p(ty: Val, tvset: HashMap<String, Val>) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        tvset.contains_key(string_downcase(ty.to_string()))
    } else if pairp(ty) {
        al_or(xal_t9c_ty_mentions_tv_p(head(ty), tvset), || xal_t9c_ty_mentions_tv_p(tail(ty), tvset))
    } else {
        None
    }
}

/// Binds a callee type variable by matching one declared parameter type against one inferred argument type.
/// An unknown argument type binds nothing, while a known one must match the declared shape wherever the declared type
/// mentions a variable: a second argument that disagrees with a binding already made, a compound argument type (a
/// list read at an element position, say) at a bare variable, and a known argument no structural rule below matches
/// (another container, a bare value at `(map K a)`, an unmodelled head such as `tuple`) all fail the call closed
/// rather than leave the variable to another argument. A declared `list`/`vec`/`pair` also accepts the literal types
/// `("list-lit" T)`/`("vec-lit" T)`/`("pair-lit" A B)`, and an optional `(? T)` takes `(? T)`, a bare value of T (the
/// compiler binds T from it) or nil, exactly as the compiler's own unifier does.
// local
fn xal_t9c_unify_ty(pty: Val, aty: Val, tvset: HashMap<String, Val>, sol: HashMap<String, String>) -> XalRespair {
    if aty.is_none() {
        cons(true, sol)
    } else if (symbolp(pty) && (!pty.is_none()) && tvset.contains_key(string_downcase(pty.to_string()))) {
        let low = string_downcase(pty.to_string());
        if (!stringp(aty)) {
            cons(
                None,
                concat("Trait error: type variable ", low, " is bound to a compound type at a constrained generic call")
            )
        } else if (sol.contains_key(low) && (!(sol.get(low) == aty))) {
            cons(
                None,
                concat("Trait error: inconsistent bindings for type variable ", low, " at a constrained generic call")
            )
        } else if sol.contains_key(low) {
            cons(true, sol)
        } else {
            cons(true, map_put(sol, low, aty))
        }
    } else if symbolp(pty) {
        cons(true, sol)
    } else if (!(pairp(pty) &&
        al_truthy(&(xal_proper_list_p(pty))) &&
        symbolp(head(pty)) &&
        (!head(pty).is_none()))) {
        if al_truthy(&(xal_t9c_ty_mentions_tv_p(pty, tvset))) {
            cons(
                None,
                "Trait error: an argument does not have the declared shape of its type variables at a constrained generic call"
            )
        } else {
            cons(true, sol)
        }
    } else {
        let h = string_downcase(head(pty).to_string());
        let n = xal_proper_list_len(pty);
        let ah = xal_t9c_cty_head(aty);
        if ((n == 2) && (h == "list") && ((ah == "list") || (ah == "list-lit"))) {
            xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        } else if ((n == 2) && (h == "pvec") && (ah == "pvec")) {
            xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        } else if (((n == 2) || ((n == 3) && numberp(nth(2, pty)))) &&
            (h == "vec") &&
            ((ah == "vec") || (ah == "vec-lit"))) {
            xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        } else if ((n == 3) && (h == "pair") && ((ah == "pair") || (ah == "pair-lit"))) {
            xal_let_ok(
                (s1(xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)))(),
                xal_t9c_unify_ty(nth(2, pty), nth(2, aty), tvset, s1)
            )
        } else if ((n == 2) && (h == "?") && (ah == "?")) {
            xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        } else if ((n == 2) && (h == "?") && stringp(aty)) {
            xal_t9c_unify_ty(nth(1, pty), aty, tvset, sol)
        } else if ((n == 2) && (h == "?") && (ah == "list-lit") && tail(aty).is_none()) {
            cons(true, sol)
        } else if ((n == 3) && (h == "map") && (ah == "map")) {
            xal_let_ok(
                (s1(xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)))(),
                xal_t9c_unify_ty(nth(2, pty), nth(2, aty), tvset, s1)
            )
        } else if al_truthy(&(xal_t9c_ty_mentions_tv_p(pty, tvset))) {
            cons(
                None,
                concat("Trait error: an argument does not have the declared ", h, " shape of its type variables at a constrained generic call")
            )
        } else {
            cons(true, sol)
        }
    }
}

/// Checks every constrained type variable was solved to a type implementing all its traits, accumulating suffix chunks in O(N).
// local
fn xal_t9c_inst_suffix_loop(cs: Vec<Val>, sol: HashMap<String, String>, impls: HashMap<String, bool>, acc: Val) -> XalRespair {
    if cs.is_none() {
        cons(true, bytes_concat(reverse(acc)))
    } else {
        let tv = string_downcase(head(head(cs)).to_string());
        let tr_list = tail(head(cs));
        let ty = al_map_get_or(sol, tv, None);
        if ty.is_none() {
            cons(None, concat("Trait error: unsolved type variable ", tv, " at a constrained generic call"))
        } else if (!(al_truthy(&(xal_t9c_has_all_impls_p(tr_list, ty, impls))))) {
            cons(None, concat("Trait error: missing impl: ", ty, " does not implement trait ", head(tr_list)))
        } else {
            xal_t9c_inst_suffix_loop(tail(cs), sol, impls, cons(xal_t9c_zenc(ty), cons("_", acc)))
        }
    }
}

/// Checks every constrained type variable was solved to a type implementing all its traits, building the name suffix.
// local
fn xal_t9c_inst_suffix(cs: Vec<Val>, sol: HashMap<String, String>, impls: HashMap<String, bool>, acc: String) -> XalRespair {
    xal_let_ok((sfx(xal_t9c_inst_suffix_loop(cs, sol, impls, None)))(), cons(true, concat(acc, sfx)))
}

/// Verifies that each callee constraint solved in `'check` mode is satisfied by either the caller's trait bounds
/// (for a caller type variable) or declared impls (for a concrete type).
// local
fn xal_t9c_check_sol(cs: Vec<Val>, sol: HashMap<String, String>, caller_tvs: HashMap<String, Val>, impls: HashMap<String, bool>, hn: String) -> XalRespair {
    if cs.is_none() {
        cons(true, true)
    } else {
        let tv = string_downcase(head(head(cs)).to_string());
        let tr_list = tail(head(cs));
        let ty = al_map_get_or(sol, tv, None);
        if ty.is_none() {
            cons(None, concat("Trait error: unsolved type variable ", tv, " calling ", hn))
        } else if caller_tvs.contains_key(ty) {
            if (!(al_truthy(&(xal_t9c_bounds_subset_p(tr_list, caller_tvs.get(ty)))))) {
                cons(
                    None,
                    concat("Trait error: unconstrained call to generic ", hn, ": type variable ", ty, " does not satisfy all required trait bounds")
                )
            } else {
                xal_t9c_check_sol(tail(cs), sol, caller_tvs, impls, hn)
            }
        } else if (!(al_truthy(&(xal_t9c_has_all_impls_p(tr_list, ty, impls))))) {
            cons(None, concat("Trait error: missing impl: ", ty, " does not satisfy bounds of ", hn))
        } else {
            xal_t9c_check_sol(tail(cs), sol, caller_tvs, impls, hn)
        }
    }
}

/// Validates a call to a constrained generic during pre-substitution checking of another constrained generic body.
// local
fn xal_t9c_check_gen_call(e: Val, hn: String, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    let g = (al_at(ctx, 3)).get(hn);
    let nargs = xal_proper_list_len(tail(e));
    let want = xal_proper_list_len(al_at(g, 4));
    if (!(nargs == want)) {
        cons(
            None,
            concat("Trait error: arity mismatch: constrained generic ", hn, " expects ", want.to_string(), " arguments but got ", nargs.to_string())
        )
    } else {
        xal_let_ok(
            (ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)))(),
            {
                let tvset = xal_t9c_tvset(al_at(g, 2), HashMap::new());
                xal_let_ok(
                    (sol(xal_t9c_solve(al_at(g, 4), al_at(ar, 1), tvset, al_at(ctx, 5), al_at(ctx, 7), HashMap::new())))(
                        _ck(xal_t9c_check_sol(al_at(g, 2), sol, al_at(ctx, 5), al_at(ctx, 2), hn)),
                        _nv(xal_t9c_check_gen_nonvar(al_at(g, 4), al_at(ar, 1), tvset, ctx, hn))
                    ),
                    {
                        let sig = al_at(g, 5);
                        let raw_rt = if (pairp(sig) && al_eq(head(sig), sym("->")) && pairp(tail(sig))) {
                            head(tail(sig))
                        } else {
                            None
                        };
                        let rt_base = if (pairp(raw_rt) &&
                                al_truthy(&(xal_proper_list_p(raw_rt))) &&
                                (xal_proper_list_len(raw_rt) == 2) &&
                                symbolp(head(raw_rt)) &&
                                pairp(head(tail(raw_rt)))) {
                            head(raw_rt)
                        } else {
                            raw_rt
                        };
                        let rt = (if (symbolp(rt_base) &&
                            (!rt_base.is_none()) &&
                            sol.contains_key(string_downcase(rt_base.to_string()))) { sol.get(string_downcase(rt_base.to_string())) } else { xal_t9c_ty_of(
                            xal_t9c_subst(rt_base, xal_t9c_sol_sub(al_at(g, 2), sol, HashMap::new())),
                            al_at(ctx, 5),
                            al_at(ctx, 7)
                        ) });
                        cons(true, vec![cons(head(e), al_at(ar, 0)), rt])
                    }
                )
            }
        )
    }
}

/// Substitution carrying each solved callee type variable to the concrete or caller type it was solved at.
// local
fn xal_t9c_sol_sub(cs: Vec<Val>, sol: HashMap<String, String>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if cs.is_none() {
        acc
    } else {
        let tv = string_downcase(head(head(cs)).to_string());
        xal_t9c_sol_sub(tail(cs), sol, (if sol.contains_key(tv) { map_put(acc, tv, string_to_symbol(sol.get(tv))) } else { acc }))
    }
}

/// Resolves a constrained generic call to its monomorphic instance after solving every type variable.
// local
fn xal_t9c_rw_gen_call(e: Val, hn: String, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    let g = (al_at(ctx, 3)).get(hn);
    let nargs = xal_proper_list_len(tail(e));
    let want = xal_proper_list_len(al_at(g, 4));
    if (!(nargs == want)) {
        cons(
            None,
            concat("Trait error: arity mismatch: constrained generic ", hn, " expects ", want.to_string(), " arguments but got ", nargs.to_string())
        )
    } else {
        xal_let_ok(
            (ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)))(),
            {
                let tvset = xal_t9c_tvset(al_at(g, 2), HashMap::new());
                xal_let_ok(
                    (sol(xal_t9c_solve(al_at(g, 4), al_at(ar, 1), tvset, HashMap::new(), al_at(ctx, 7), HashMap::new())))(),
                    xal_let_ok(
                        (sfx(xal_t9c_inst_suffix(al_at(g, 2), sol, al_at(ctx, 2), "")))(),
                        {
                            let nm = string_to_symbol(concat((al_at(g, 1)).to_string(), "__xat", sfx));
                            let rt = al_map_get_or(al_at(ctx, 4), string_downcase(concat((al_at(g, 1)).to_string(), "__xat", sfx)), None);
                            cons(true, vec![cons(nm, al_at(ar, 0)), rt])
                        }
                    )
                )
            }
        )
    }
}

/// Dispatches one symbol-headed form to its binder-aware rewriter, its trait or generic call resolver,
/// or the ordinary call path.
// local
fn xal_t9c_rw_form(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    let hn = xal_t9c_head(e);
    if ((hn == "quote") || (hn == "quasiquote") || (hn == "__xa_vec_lit")) {
        cons(true, vec![e, None])
    } else if ((hn == "let") || (hn == "par-let")) {
        xal_t9c_rw_let(e, env, ctx, None)
    } else if (hn == "let*") {
        xal_t9c_rw_let(e, env, ctx, true)
    } else if (hn == "lambda") {
        xal_t9c_rw_lambda(e, env, ctx)
    } else if ((hn == "bind") || (hn == "mv-let")) {
        xal_t9c_rw_bind(e, env, ctx)
    } else if (hn == "match") {
        xal_t9c_rw_match(e, env, ctx)
    } else if (hn == "case") {
        xal_t9c_rw_case(e, env, ctx)
    } else if (hn == "cond") {
        xal_t9c_rw_cond(e, env, ctx)
    } else if (al_at(ctx, 0)).contains_key(hn) {
        xal_t9c_rw_trait_call(e, hn, env, ctx)
    } else if ((al_at(ctx, 3)).contains_key(hn) && al_eq(al_at(ctx, 6), sym("rw"))) {
        xal_t9c_rw_gen_call(e, hn, env, ctx)
    } else if ((al_at(ctx, 3)).contains_key(hn) && al_eq(al_at(ctx, 6), sym("check"))) {
        xal_t9c_check_gen_call(e, hn, env, ctx)
    } else {
        xal_t9c_rw_plain(e, hn, env, ctx)
    }
}

/// True for an exact integer literal outside the signed 64-bit range: its only source type is the
/// arbitrary-precision `int`, never `i64`, so a trait call on it must dispatch to the `int` impl.
// local
fn xal_t9c_bigint_lit_p(v: Val) -> bool {
    if numberp(v) {
        if al_truthy(&(xal_is_int_str(v.to_string()))) {
            ((v > xal_i64_max_val()) || (v < xal_i64_min_val()))
        } else {
            None
        }
    } else {
        None
    }
}

/// Rewrites one expression, returning the rewritten form and its inferred static type (nil when unknown).
// local
fn xal_t9c_rw(e: Val, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    if e.is_none() {
        cons(true, vec![e, vec!["list-lit"]])
    } else if al_eq(e, true) {
        cons(true, vec![e, "bool"])
    } else if numberp(e) {
        cons(
            true,
            vec![
                e,
                (if al_truthy(&(xal_t9c_bigint_lit_p(e))) { "int" } else { (if al_truthy(&(xal_is_int_str(e.to_string()))) { "i64" } else { None }) })
            ]
        )
    } else if stringp(e) {
        cons(true, vec![e, "str"])
    } else if symbolp(e) {
        cons(true, vec![e, al_map_get_or(env, string_downcase(e.to_string()), None)])
    } else if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        cons(true, vec![e, None])
    } else {
        xal_t9c_rw_form(e, env, ctx)
    }
}

/// Records each top-level def's concrete return type so calls to it can be typed during call resolution.
// local
fn xal_t9c_defret(forms: Val, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hn = xal_t9c_head(f);
        if (!((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local"))) {
            xal_t9c_defret(tail(forms), mts, acc)
        } else {
            let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
            let nm = (if (symbolp(hdr) && (!hdr.is_none())) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) { head(hdr) } else { None }) });
            let ret = if (al_truthy(&(xal_proper_list_p(f))) &&
                    (xal_proper_list_len(f) >= 5) &&
                    al_eq(nth(3, f), sym("->")) &&
                    symbolp(hdr)) {
                xal_t9c_ty_of(nth(4, f), HashMap::new(), mts)
            } else {
                None
            };
            if (nm.is_none() || ret.is_none()) {
                xal_t9c_defret(tail(forms), mts, acc)
            } else {
                xal_t9c_defret(tail(forms), mts, map_put(acc, string_downcase(nm.to_string()), ret))
            }
        }
    }
}

/// Rewrites contract and body forms of one def, binding `result` to `ret-ty` inside `ensures` clauses only.
// local
fn xal_t9c_rw_def_body(xs: Val, env: HashMap<String, Val>, ctx: Vec<Val>, ret_ty: Val, acc: Vec<Val>) -> XalRespair {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(xs)) {
        cons(true, xal_rev_append(acc, xs))
    } else {
        let e = head(xs);
        let is_ens = (xal_t9c_head(e) == "ensures");
        let eenv = if ((!ret_ty.is_none()) && al_truthy(&(is_ens))) {
            map_put(env, "result", ret_ty)
        } else {
            env
        };
        let ectx = (if al_truthy(&(is_ens)) { xal_t9c_drop_guarded(vec![sym("result")], ctx) } else { ctx });
        xal_let_ok(
            (r(xal_t9c_rw(e, eenv, ectx)))(),
            xal_t9c_rw_def_body(tail(xs), env, ctx, ret_ty, cons(al_at(r, 0), acc))
        )
    }
}

/// Resolves trait/generic calls inside inline-refined `(name ty pred)` parameter predicates.
// local
fn xal_t9c_rw_params(ps: Val, env: HashMap<String, Val>, ctx: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if (!pairp(ps)) {
        cons(true, xal_rev_append(acc, ps))
    } else {
        let p = head(ps);
        if (pairp(p) &&
            al_truthy(&(xal_proper_list_p(p))) &&
            (xal_proper_list_len(p) == 3) &&
            symbolp(head(p))) {
            xal_let_ok(
                (r(xal_t9c_rw(nth(2, p), env, ctx)))(),
                xal_t9c_rw_params(tail(ps), env, ctx, cons(vec![head(p), nth(1, p), al_at(r, 0)], acc))
            )
        } else {
            xal_t9c_rw_params(tail(ps), env, ctx, cons(p, acc))
        }
    }
}

/// Removes one name from the modelled-type set, used to mask a definition's own type parameters.
// local
fn xal_t9c_mask_mts(names: Val, mts: HashMap<String, bool>) -> HashMap<String, bool> {
    if (!pairp(names)) {
        mts
    } else if (symbolp(head(names)) && (!head(names).is_none()) && (!(al_eq(head(names), true)))) {
        xal_t9c_mask_mts(tail(names), map_del(mts, string_downcase(head(names).to_string())))
    } else if (pairp(head(names)) && symbolp(head(head(names))) && (!head(head(names)).is_none())) {
        xal_t9c_mask_mts(tail(names), map_del(mts, string_downcase(head(head(names)).to_string())))
    } else {
        xal_t9c_mask_mts(tail(names), mts)
    }
}

/// Context of one definition: its own header type parameters shadow the declared types of the same name, so
/// a type variable is never read as a struct or data type the program happens to declare.
// local
fn xal_t9c_mask_ctx(ctx: Vec<Val>, hdr: Val) -> Vec<Val> {
    if (!(pairp(hdr) && al_truthy(&(xal_proper_list_p(hdr))) && pairp(tail(hdr)))) {
        ctx
    } else {
        vec![
            al_at(ctx, 0),
            al_at(ctx, 1),
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            al_at(ctx, 5),
            al_at(ctx, 6),
            xal_t9c_mask_mts(tail(hdr), al_at(ctx, 7)),
            al_at(ctx, 8),
            al_at(ctx, 9),
            al_at(ctx, 10),
            al_at(ctx, 11)
        ]
    }
}

/// Resolves every trait and constrained generic call in one def's parameters, return refinement, contracts and body.
// local
fn xal_t9c_resolve_def(f: Val, ctx: Vec<Val>) -> XalRespair {
    if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 4))) {
        cons(true, f)
    } else {
        let rest = tail(tail(tail(f)));
        let hasr = (pairp(rest) && (al_eq(head(rest), sym("->")) && pairp(tail(rest))));
        let sp1 = xal_t9c_split_at(rest, (if al_truthy(&(hasr)) { 2 } else { 0 }), None);
        let sp2 = xal_t9c_split_at(
            tail(sp1),
            (if (pairp(tail(sp1)) && al_truthy(&(xal_t9c_eff_spec_p(head(tail(sp1)))))) { 1 } else { 0 }),
            None
        );
        let raw_rt = (if al_truthy(&(hasr)) { head(tail(rest)) } else { None });
        let dctx = xal_t9c_mask_ctx(ctx, head(tail(f)));
        let ret_ty = (if al_truthy(&(hasr)) { xal_t9c_ty_of(raw_rt, al_at(dctx, 5), al_at(dctx, 7)) } else { None });
        let is_ref = if al_truthy(&(hasr)) {
            if pairp(raw_rt) {
                if al_truthy(&(xal_proper_list_p(raw_rt))) {
                    (
                        (xal_proper_list_len(raw_rt) == 2) &&
                        (symbolp(head(raw_rt)) && (pairp(head(tail(raw_rt))) && (!ret_ty.is_none())))
                    )
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let env = xal_t9c_param_env(nth(2, f), al_at(dctx, 5), al_at(dctx, 7), HashMap::new());
        let gp = if (al_truthy(&(al_at(dctx, 11))) && symbolp(head(tail(f)))) {
            xal_t9c_guarded_params(nth(2, f), al_at(dctx, 5), al_at(dctx, 7), HashMap::new())
        } else {
            HashMap::new()
        };
        let bctx = (if (gp.len() == 0) { dctx } else { xal_t9c_with_guarded(dctx, gp) });
        xal_let_ok(
            (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(nth(2, f), None), dctx)))(
                ps2(xal_t9c_rw_params(nth(2, f), env, dctx, None)),
                sp1b(
                    if al_truthy(&(is_ref)) {
                        xal_let_ok(
                            (pr(xal_t9c_rw(head(tail(raw_rt)), map_put(env, "result", ret_ty), xal_t9c_drop_guarded(vec![sym("result")], bctx))))(),
                            cons(true, vec![sym("->"), vec![head(raw_rt), al_at(pr, 0)]])
                        )
                    } else {
                        cons(true, head(sp1))
                    }
                ),
                body(xal_t9c_rw_def_body(tail(sp2), env, bctx, ret_ty, None))
            ),
            cons(
                true,
                cons(
                    head(f),
                    cons(head(tail(f)), cons(ps2, xal_append_fast(sp1b, xal_append_fast(head(sp2), body))))
                )
            )
        )
    }
}

/// Resolves trait and constrained generic calls on both sides of a law; its quantified variables stay untyped.
// local
fn xal_t9c_resolve_law(f: Val, ctx: Vec<Val>) -> XalRespair {
    if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) == 5))) {
        cons(true, f)
    } else {
        let env = xal_t9c_clear_pat(vec![nth(2, f)], HashMap::new());
        xal_let_ok(
            (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(nth(2, f), None), ctx)))(
                l(xal_t9c_rw(nth(3, f), env, ctx)),
                r(xal_t9c_rw(nth(4, f), env, ctx))
            ),
            cons(true, vec![head(f), nth(1, f), nth(2, f), al_at(l, 0), al_at(r, 0)])
        )
    }
}

/// Walks the lowered program resolving calls in every def and law, leaving all other forms untouched.
// local
fn xal_t9c_resolve_forms(forms: Val, ctx: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(forms)) {
        cons(true, xal_rev_append(acc, forms))
    } else {
        let hn = xal_t9c_head(head(forms));
        if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
            xal_let_ok(
                (d(xal_t9c_resolve_def(head(forms), ctx)))(),
                xal_t9c_resolve_forms(tail(forms), ctx, cons(d, acc))
            )
        } else if (hn == "law") {
            xal_let_ok(
                (d(xal_t9c_resolve_law(head(forms), ctx)))(),
                xal_t9c_resolve_forms(tail(forms), ctx, cons(d, acc))
            )
        } else {
            xal_t9c_resolve_forms(tail(forms), ctx, cons(head(forms), acc))
        }
    }
}

/// Pre-substitution check of one generic body: every trait method call and nested constrained-generic call on a
/// type variable is checked against that variable's declared trait bounds, and parameter shadowing is refused.
// local
fn xal_t9c_check_generic(g: Vec<Val>, ctx: Vec<Val>) -> XalRespair {
    let tvmap = xal_t9c_tvset(al_at(g, 2), HashMap::new());
    let cctx = vec![
        al_at(ctx, 0),
        al_at(ctx, 1),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        tvmap,
        sym("check"),
        al_at(ctx, 7),
        al_at(ctx, 8),
        al_at(ctx, 9),
        HashMap::new(),
        None
    ];
    let env = xal_t9c_param_env(al_at(g, 4), tvmap, al_at(ctx, 7), HashMap::new());
    let sig = al_at(g, 5);
    let ret_ty = if (pairp(sig) && al_eq(head(sig), sym("->")) && pairp(tail(sig))) {
        xal_t9c_ty_of(head(tail(sig)), tvmap, al_at(ctx, 7))
    } else {
        None
    };
    xal_let_ok(
        (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_at(g, 4), None), cctx)))(
            _rp(xal_t9c_rw_params(al_at(g, 4), env, cctx, None)),
            _rw(xal_t9c_check_generic_raw(g, tvmap, cctx)),
            _r(xal_t9c_rw_def_body(al_at(g, 6), env, cctx, ret_ty, None))
        ),
        cons(true, true)
    )
}

/// Runs the pre-substitution constraint check over every constrained generic in the program.
// local
fn xal_t9c_check_generics(gs: Vec<Val>, ctx: Vec<Val>) -> XalRespair {
    if gs.is_none() {
        cons(true, true)
    } else {
        xal_let_ok((_r(xal_t9c_check_generic(head(gs), ctx)))(), xal_t9c_check_generics(tail(gs), ctx))
    }
}

/// Second T9C pass: lowers every impl and parses every constrained generic, in source order.
// local
fn xal_t9c_collect_defs(forms: Val, traits: HashMap<String, Val>, impls: HashMap<String, bool>, owners: HashMap<String, String>, decls: HashMap<String, bool>, ilow: Vec<Val>, gens: HashMap<String, Val>, glist: Vec<Val>, mts: HashMap<String, bool>, insts: Vec<Val>) -> XalRespair {
    if (!pairp(forms)) {
        cons(true, vec![impls, reverse(ilow), gens, reverse(glist)])
    } else {
        let k = xal_t9c_kind(head(forms));
        if al_truthy(&(xal_t9c_param_impl_p(head(forms)))) {
            xal_t9c_collect_defs(tail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts)
        } else if al_eq(k, sym("impl")) {
            xal_let_ok(
                (lr(xal_t9c_lower_impl(head(forms), traits, impls, mts, xal_t9c_form_mem_p(head(forms), insts))))(),
                xal_t9c_collect_defs(tail(forms), traits, map_put(impls, head(lr), true), owners, decls, cons(tail(lr), ilow), gens, glist, mts, insts)
            )
        } else if al_eq(k, sym("generic")) {
            xal_let_ok(
                (g(xal_t9c_parse_generic(head(forms), traits, decls)))(),
                {
                    let low = string_downcase((al_at(g, 1)).to_string());
                    if gens.contains_key(low) {
                        cons(None, concat("Trait error: duplicate constrained generic ", low))
                    } else if owners.contains_key(low) {
                        cons(
                            None,
                            concat("Trait error: reserved name: constrained generic ", low, " collides with trait method ", low)
                        )
                    } else {
                        xal_t9c_collect_defs(tail(forms), traits, impls, owners, decls, ilow, map_put(gens, low, g), cons(g, glist), mts, insts)
                    }
                }
            )
        } else {
            xal_t9c_collect_defs(tail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts)
        }
    }
}

/// Object-identity membership: the forms the monomorphizer generated, which alone may carry a container
/// impl target.
// local
fn xal_t9c_form_mem_p(f: Val, xs: Vec<Val>) -> bool {
    if xs.is_none() {
        None
    } else if al_eq(head(xs), f) {
        true
    } else {
        xal_t9c_form_mem_p(f, tail(xs))
    }
}

/// Expands every constrained generic in order, sharing one 64-instance per-program budget.
// local
fn xal_t9c_expand_all(gs: Vec<Val>, impls: HashMap<String, bool>, cands: Vec<String>, budget: i64, acc: Vec<Val>) -> XalRespair {
    if gs.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (r(xal_t9c_expand_generic(head(gs), impls, cands, budget)))(),
            xal_t9c_expand_all(tail(gs), impls, cands, tail(r), cons(head(r), acc))
        )
    }
}

/// Rebuilds the program: traits disappear, each impl becomes its lowered defuns and each constrained generic
/// becomes its instances in place, and every other form is carried through unchanged.
// local
fn xal_t9c_rebuild(forms: Val, ilow: Vec<Val>, ginst: Vec<Val>, acc: Vec<Val>) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let k = xal_t9c_kind(head(forms));
        if al_eq(k, sym("trait")) {
            xal_t9c_rebuild(tail(forms), ilow, ginst, acc)
        } else if al_truthy(&(xal_t9c_param_impl_p(head(forms)))) {
            xal_t9c_rebuild(tail(forms), ilow, ginst, acc)
        } else if al_eq(k, sym("impl")) {
            xal_t9c_rebuild(tail(forms), tail(ilow), ginst, xal_rev_append(head(ilow), acc))
        } else if al_eq(k, sym("generic")) {
            xal_t9c_rebuild(tail(forms), ilow, tail(ginst), xal_rev_append(head(ginst), acc))
        } else {
            xal_t9c_rebuild(tail(forms), ilow, ginst, cons(head(forms), acc))
        }
    }
}

/// Drives the whole lowering once a trait construct is present in the program.
// local
fn xal_t9c_run(forms0: Val) -> XalRespair {
    xal_let_ok(
        (decls(xal_t9c_decl_names(forms0, HashMap::new())))(),
        xal_let_ok(
            (tr(xal_t9c_collect_traits(forms0, HashMap::new(), HashMap::new(), decls)))(),
            {
                let traits = head(tr);
                let owners = tail(tr);
                xal_let_ok(
                    (_sup(xal_t9c_check_supers(map_keys(traits), traits)))(),
                    {
                        let mr0 = xal_t9c_mts(forms0);
                        let mts0 = head(mr0);
                        let pairs0 = xal_t9c_impl_pairs(forms0, mts0, None);
                        xal_let_ok(
                            (pimpls(xal_t9c_collect_param_impls(forms0, traits, None)))(),
                            xal_let_ok(
                                (_vp(xal_t9c_validate_pimpls(pimpls, pimpls, xal_t9c_concrete_ctys(forms0, mts0, None), traits)))(),
                                xal_let_ok(
                                    (work(
                                        if pimpls.is_none() {
                                            cons(true, None)
                                        } else {
                                            xal_t9c_sort_demands(xal_t9c_demand_types(forms0, mts0, None), 0, None)
                                        }
                                    ))(),
                                    xal_let_ok(
                                        (insts(
                                            if pimpls.is_none() {
                                                cons(true, None)
                                            } else {
                                                xal_t9c_gen_param_impls(work, pimpls, xal_t9c_seed_impls(pairs0, HashMap::new()), mts0, 0, None)
                                            }
                                        ))(),
                                        {
                                            let forms = (if insts.is_none() { forms0 } else { xal_append_fast(forms0, insts) });
                                            let pairs = xal_append_fast(pairs0, xal_t9c_inst_pairs(insts, mts0, None));
                                            xal_let_ok(
                                                (_si(xal_t9c_check_super_impls(pairs, pairs, traits)))(),
                                                {
                                                    let mr = xal_t9c_mts(forms);
                                                    let mts = head(mr);
                                                    let cands = xal_append_fast(vec!["i64", "bool", "str"], tail(mr));
                                                    let sops = xal_t9c_sops(forms, mts, HashMap::new());
                                                    xal_let_ok(
                                                        (cr(xal_t9c_collect_defs(forms, traits, HashMap::new(), owners, decls, None, HashMap::new(), None, mts, insts)))(),
                                                        xal_let_ok(
                                                            (ginst(xal_t9c_expand_all(al_at(cr, 3), al_at(cr, 0), cands, 64, None)))(),
                                                            {
                                                                let tsigs = xat9_signatures(forms, HashMap::new());
                                                                let aerr = xat9_alias_error(tsigs);
                                                                if al_truthy(&(aerr)) {
                                                                    cons(None, aerr)
                                                                } else {
                                                                    let out = xal_t9c_rebuild(forms, al_at(cr, 1), ginst, None);
                                                                    let psigs = xal_t9c_psigs(forms, mts, HashMap::new());
                                                                    let can_fold_fn = (!(decls.contains_key("functionp") ||
                                                                        owners.contains_key("functionp") ||
                                                                        (al_at(cr, 2)).contains_key("functionp") ||
                                                                        psigs.contains_key("functionp") ||
                                                                        tsigs.contains_key(sym("functionp")) ||
                                                                        al_truthy(&(xal_t9c_macro_or_progn_defines_p(forms, "functionp")))));
                                                                    let ctx = vec![
                                                                        owners,
                                                                        traits,
                                                                        al_at(cr, 0),
                                                                        al_at(cr, 2),
                                                                        xal_t9c_defret_sops(map_keys(sops), sops, xal_t9c_defret(out, mts, HashMap::new())),
                                                                        HashMap::new(),
                                                                        sym("rw"),
                                                                        mts,
                                                                        psigs,
                                                                        tsigs,
                                                                        HashMap::new(),
                                                                        can_fold_fn
                                                                    ];
                                                                    xal_let_ok((_c(xal_t9c_check_generics(al_at(cr, 3), ctx)))(), xal_t9c_resolve_forms(out, ctx, None))
                                                                }
                                                            }
                                                        )
                                                    )
                                                }
                                            )
                                        }
                                    )
                                )
                            )
                        )
                    }
                )
            }
        )
    )
}

/// True when the program declares a module, where thread pre-expansion must not run before flattening.
// local
fn xal_t9c_has_module_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else if (xal_t9c_head(head(forms)) == "module") {
        true
    } else {
        xal_t9c_has_module_p(tail(forms))
    }
}

/// Wave-T9C pipeline entry point: guards the reserved `__xat_` namespace, rejects any unflattened module form
/// still carrying trait constructs, and monomorphizes traits, impls and constrained generics (module-scoped ones
/// included, through the flattener) into ordinary concrete defuns.
pub fn xal_t9c_desugar(forms: Val) -> XalRespair {
    let hit = xal_t9c_reserved_hit(vec![forms]);
    if (!hit.is_none()) {
        cons(None, concat("Trait error: symbol ", hit, " uses the reserved __xat_ namespace"))
    } else {
        xal_let_ok(
            (_m(xal_t9c_check_modules(forms, None)))(),
            (if (!al_truthy(&(xal_t9c_any_p(forms)))) { cons(true, forms) } else { (if al_truthy(&(xal_t9c_has_module_p(forms))) { xal_t9c_run(forms) } else { xal_let_ok(xforms(xal_expand_thread_forms(forms))(), xal_t9c_run(xforms)) }) })
        )
    }
}

/// Locates a trusted Lean 4 binary (explicit path, user-owned ~/.local|~/.elan dirs, PATH, or system bin).
/// Fails closed (returns nil) when an explicit path is provided and does not exist or is not executable.
// !caps: (!fs-ro !exec !try)
pub fn xal_resolve_lean(explicit: Val) -> Val {
    if (!explicit.is_none()) {
        if al_truthy(&(xal_executable_p(explicit))) {
            explicit
        } else {
            None
        }
    } else {
        let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
        let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd], "");
        let found = (if (nth(0, ex) == 0) { xal_trim_right(nth(1, ex)) } else { "" });
        if ((found.len() > 0) && al_truthy(&(xal_executable_p(found)))) {
            found
        } else if al_truthy(&(xal_executable_p("/usr/local/bin/lean"))) {
            "/usr/local/bin/lean"
        } else if al_truthy(&(xal_executable_p("/usr/bin/lean"))) {
            "/usr/bin/lean"
        } else {
            None
        }
    }
}

/// Skip a nested Lean block comment, returning -1 if its closing delimiter is missing.
// local
fn xal_st_lean_comment_end(src: String, i: i64, n: i64, depth: i64) -> i64 {
    if (depth == 0) {
        i
    } else if (i >= n) {
        -1
    } else if al_truthy(&(string_eq_at(src, i, "/-"))) {
        xal_st_lean_comment_end(src, al_wrap((i + 2)), n, al_wrap((depth + 1)))
    } else if al_truthy(&(string_eq_at(src, i, "-/"))) {
        xal_st_lean_comment_end(src, al_wrap((i + 2)), n, al_wrap((depth - 1)))
    } else {
        xal_st_lean_comment_end(src, al_wrap((i + 1)), n, depth)
    }
}

/// Skip a Lean string literal, honoring escapes; -1 when it is unterminated. A `{` rejects it too: any
/// interpolatedStr syntax (s!, f!, or Macro.trace[...] with no bang) lexes `{...}` as code this scanner cannot see.
// local
fn xal_st_lean_str_end(src: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        -1
    } else if (al_at(src, i) == 34) {
        al_wrap((i + 1))
    } else if (al_at(src, i) == 92) {
        xal_st_lean_str_end(src, al_wrap((i + 2)), n)
    } else if (al_at(src, i) == 123) {
        -1
    } else {
        xal_st_lean_str_end(src, al_wrap((i + 1)), n)
    }
}

/// True when k hexadecimal digits start at i, as Lean's \x (2) and \u (4) character escapes require.
// local
fn xal_st_lean_hex_run_p(src: String, i: i64, k: i64, n: i64) -> bool {
    if (k == 0) {
        true
    } else {
        if (i < n) {
            if al_truthy(&({
                    let b = al_at(src, i);
                    al_or(xal_st_digit_p(b), || (((b >= 97) && (b <= 102)) || ((b >= 65) && (b <= 70))))
                })) {
                xal_st_lean_hex_run_p(src, al_wrap((i + 1)), al_wrap((k - 1)), n)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// End of a character literal whose body starts at i, matching Lean's charLitFnAux: one non-quote scalar or one
/// escape (\\ \" \' \r \n \t, \x with 2 hex digits, \u with 4), then the closing quote; -1 for anything Lean rejects.
// local
fn xal_st_lean_char_end(src: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let b = al_at(src, i);
        let e = (if (al_wrap((i + 1)) < n) { al_at(src, al_wrap((i + 1))) } else { -1 });
        let body = (if (b == 39) { -1 } else { (if (!(b == 92)) { tail(xal_st_lean_scalar(src, i, n)) } else { (if ((e == 92) || (e == 34) || (e == 39) || (e == 114) || (e == 110) || (e == 116)) { al_wrap((i + 2)) } else { (if ((e == 120) && al_truthy(&(xal_st_lean_hex_run_p(src, al_wrap((i + 2)), 2, n)))) { al_wrap((i + 4)) } else { (if ((e == 117) && al_truthy(&(xal_st_lean_hex_run_p(src, al_wrap((i + 2)), 4, n)))) { al_wrap((i + 6)) } else { -1 }) }) }) }) });
        if ((body >= 0) && (body < n) && (al_at(src, body) == 39)) {
            al_wrap((body + 1))
        } else {
            -1
        }
    }
}

/// Find the opening quote of a raw string after its optional hashes, or the first non-hash byte.
// local
fn xal_st_lean_raw_start(src: String, i: i64, n: i64) -> i64 {
    if ((i < n) && (al_at(src, i) == 35)) {
        xal_st_lean_raw_start(src, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Decode a scalar for Lean identifier boundaries. The emitted prelude is UTF-8.
// local
fn xal_st_lean_scalar(src: String, i: i64, n: i64) -> (i64, i64) {
    let b = al_at(src, i);
    let width = (if (b < 128) { 1 } else { (if (b < 224) { 2 } else { (if (b < 240) { 3 } else { 4 }) }) });
    let end = al_wrap((i + width));
    if (end > n) {
        cons(b, al_wrap((i + 1)))
    } else if (width == 1) {
        cons(b, end)
    } else {
        xal_st_lean_scalar_rest(src, al_wrap((i + 1)), end, (b & al_wrap((al_wrap((1 << (al_wrap((7 - width)) & 63))) - 1))))
    }
}

/// Accumulate the remaining six-bit UTF-8 continuation payloads.
// local
fn xal_st_lean_scalar_rest(src: String, i: i64, end: i64, cp: i64) -> (i64, i64) {
    if (i >= end) {
        cons(cp, end)
    } else {
        xal_st_lean_scalar_rest(src, al_wrap((i + 1)), end, al_wrap((al_wrap((cp << 6)) + (al_at(src, i) & 63))))
    }
}

/// Match Lean's Unicode letter-like identifier ranges (Init.Meta.Defs.isLetterLike).
// local
fn xal_st_lean_letterlike_p(cp: i64) -> bool {
    (
        ((cp >= 945) && ((cp <= 969) && (!(cp == 955)))) ||
        (
            ((cp >= 913) && ((cp <= 937) && (!((cp == 928) || (cp == 931))))) ||
            (
                ((cp >= 970) && (cp <= 1019)) ||
                (
                    ((cp >= 7936) && (cp <= 8190)) ||
                    (
                        ((cp >= 8448) && (cp <= 8527)) ||
                        (
                            ((cp >= 119964) && (cp <= 120223)) ||
                            (
                                ((cp >= 192) && ((cp <= 255) && (!((cp == 215) || (cp == 247))))) ||
                                ((cp >= 256) && (cp <= 383))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Include Unicode subscript letters and numbers after the first identifier character.
// local
fn xal_st_lean_unicode_rest_p(cp: i64) -> bool {
    al_or(
        xal_st_lean_letterlike_p(cp),
        || (
            ((cp >= 8320) && (cp <= 8329)) ||
            (((cp >= 8336) && (cp <= 8348)) || (((cp >= 7522) && (cp <= 7530)) || (cp == 11388)))
        )
    )
}

/// A Lean name component may start with a letter or underscore, but not with a numeral.
// local
fn xal_st_lean_id_first_p(cp: i64) -> bool {
    al_or(
        (if al_truthy(&(xal_is_ident_char(cp))) { (!al_truthy(&(xal_st_digit_p(cp)))) } else { None }),
        || xal_st_lean_letterlike_p(cp)
    )
}

/// Follow a dot only when it starts another valid name component, not a numeric projection.
// local
fn xal_st_lean_qualified_end(src: String, i: i64, n: i64) -> i64 {
    if ((i < n) && (al_at(src, i) == 46)) {
        let start = al_wrap((i + 1));
        let ed = xal_st_lean_name_end(src, start, n);
        if (ed == start) {
            i
        } else {
            ed
        }
    } else {
        i
    }
}

/// Consume a name component and any qualified tail. An escaped component ends exactly at its closing ».
// local
fn xal_st_lean_name_end(src: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else {
        let c = al_at(src, i);
        if (c < 128) {
            if al_truthy(&(xal_st_lean_id_first_p(c))) {
                xal_st_lean_word_end(src, al_wrap((i + 1)), n)
            } else {
                i
            }
        } else {
            let scalar = xal_st_lean_scalar(src, i, n);
            let cp = head(scalar);
            let next = tail(scalar);
            if (cp == 171) {
                let ed = string_find(src, "»", next);
                if (ed < 0) {
                    -1
                } else {
                    xal_st_lean_qualified_end(src, al_wrap((ed + 2)), n)
                }
            } else if al_truthy(&(xal_st_lean_id_first_p(cp))) {
                xal_st_lean_word_end(src, next, n)
            } else {
                i
            }
        }
    }
}

/// Advance through the continuation characters of an unescaped name component.
// local
fn xal_st_lean_word_end(src: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else {
        let c = al_at(src, i);
        if (al_truthy(&(xal_is_ident_char(c))) || (c == 39) || (c == 33) || (c == 63)) {
            xal_st_lean_word_end(src, al_wrap((i + 1)), n)
        } else if (c >= 128) {
            let scalar = xal_st_lean_scalar(src, i, n);
            if al_truthy(&(xal_st_lean_unicode_rest_p(head(scalar)))) {
                xal_st_lean_word_end(src, tail(scalar), n)
            } else {
                i
            }
        } else {
            xal_st_lean_qualified_end(src, i, n)
        }
    }
}

/// Match Lean 4.36.0's exact Char.isWhitespace set (`\t`, `\n`, `\r`, `' '`), excluding `\v` (11) and `\f` (12).
// local
fn xal_st_lean_ws_p(c: i64) -> bool {
    ((c == 32) || ((c == 9) || ((c == 10) || (c == 13))))
}

/// Skip whitespace and comments between tokens; return -1 for an unclosed block comment. Like Lean's `whitespace`,
/// a block comment consumes the character after `/-` before it nests (`/-/- -/` is one level), and the doc openers
/// `/--` and `/-!` start their body at the same offset.
// local
fn xal_st_lean_trivia_end(src: String, i: i64, n: i64) -> i64 {
    if ((i < 0) || (i >= n)) {
        i
    } else if al_truthy(&(string_eq_at(src, i, "--"))) {
        let nl = bytes_find_byte(src, al_wrap((i + 2)), 10);
        if (nl < 0) {
            n
        } else {
            xal_st_lean_trivia_end(src, al_wrap((nl + 1)), n)
        }
    } else if al_truthy(&(string_eq_at(src, i, "/-"))) {
        if (al_wrap((i + 2)) >= n) {
            -1
        } else {
            xal_st_lean_trivia_end(src, xal_st_lean_comment_end(src, al_wrap((i + 3)), n, 1), n)
        }
    } else {
        if al_truthy(&(xal_st_lean_ws_p(al_at(src, i)))) {
            xal_st_lean_trivia_end(src, al_wrap((i + 1)), n)
        } else {
            i
        }
    }
}

/// A bang-suffixed name followed by a string can introduce interpolation even with intervening trivia.
// local
fn xal_st_lean_bang_string_p(src: String, ed: i64, n: i64) -> bool {
    if (al_at(src, al_wrap((ed - 1))) == 33) {
        {
            let j = xal_st_lean_trivia_end(src, ed, n);
            ((j < 0) || ((j < n) && (al_at(src, j) == 34)))
        }
    } else {
        None
    }
}

/// True when the name token `[i, ed)` is exactly `trace` and the next token past trivia opens a string (`"` or a raw
/// `r#*"`): the Init `trace "msg"` tactic prints msg verbatim, so it can forge a `'T' does not depend on any axioms`
/// line (opus1-rev-r33 MED-1), while a bare `trace` variable or field (`trace.length`) stays legal.
// local
fn xal_st_lean_trace_string_p(src: String, i: i64, ed: i64, n: i64) -> bool {
    if (al_wrap((ed - i)) == 5) {
        if al_truthy(&(string_eq_at(src, i, "trace"))) {
            {
                let j = xal_st_lean_trivia_end(src, ed, n);
                if (j < 0) {
                    true
                } else {
                    if (j < n) {
                        if (al_at(src, j) == 34) {
                            true
                        } else {
                            if (al_at(src, j) == 114) {
                                {
                                    let q = xal_st_lean_raw_start(src, al_wrap((j + 1)), n);
                                    ((q < n) && (al_at(src, q) == 34))
                                }
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    }
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when the name token `[i, ed)` is exactly `simpa` and the next token past trivia is `?`: Init's `"simpa" "?"?`
/// syntax makes `simpa ? using h` the `simpa?` suggestion printer written with a space (opus1-rev-r35 MED-1).
// local
fn xal_st_lean_simpa_query_p(src: String, i: i64, ed: i64, n: i64) -> bool {
    if (al_wrap((ed - i)) == 5) {
        if al_truthy(&(string_eq_at(src, i, "simpa"))) {
            {
                let j = xal_st_lean_trivia_end(src, ed, n);
                ((j < 0) || ((j < n) && (al_at(src, j) == 63)))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Count the dots of a `.`, `..` or `...` token starting at i.
// local
fn xal_st_lean_dot_run(src: String, i: i64, n: i64, k: i64) -> i64 {
    if ((i < n) && (al_at(src, i) == 46)) {
        xal_st_lean_dot_run(src, al_wrap((i + 1)), n, al_wrap((k + 1)))
    } else {
        k
    }
}

/// Skip the decimal digits of a projection index such as the 1 in p.1.
// local
fn xal_st_lean_digits_end(src: String, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xal_st_digit_p(al_at(src, i))))) {
        xal_st_lean_digits_end(src, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// True at the start of the source or right after Lean whitespace, where Lean starts a token exactly where this scanner does.
// local
fn xal_st_lean_gap_p(src: String, i: i64) -> bool {
    (if (i == 0) { true } else { xal_st_lean_ws_p(al_at(src, al_wrap((i - 1)))) })
}

/// True right after a pure grouping or separator delimiter (`(`, `[`, `{`, `,`, `;`) that starts identifiers like `(t' = t)`.
// local
fn xal_st_lean_open_delim_p(src: String, i: i64) -> bool {
    if (i > 0) {
        {
            let c = al_at(src, al_wrap((i - 1)));
            ((c == 40) || ((c == 91) || ((c == 123) || ((c == 44) || (c == 59)))))
        }
    } else {
        None
    }
}

/// True when a scanned word slice `[q, ed)` contains a single quote `'`.
// local
fn xal_st_lean_word_has_prime_p(src: String, q: i64, ed: i64) -> bool {
    if (q < ed) {
        if (al_at(src, q) == 39) {
            true
        } else {
            xal_st_lean_word_has_prime_p(src, al_wrap((q + 1)), ed)
        }
    } else {
        None
    }
}

/// True when any `'` inside `[q, ed)` opens a valid Lean character literal (e.g. `(g'"'`).
// local
fn xal_st_lean_word_prime_char_p(src: String, q: i64, ed: i64, n: i64) -> bool {
    if (q < ed) {
        if ((al_at(src, q) == 39) && (xal_st_lean_char_end(src, al_wrap((q + 1)), n) >= 0)) {
            true
        } else {
            xal_st_lean_word_prime_char_p(src, al_wrap((q + 1)), ed, n)
        }
    } else {
        None
    }
}

/// True when a scanned word ends in `r` immediately before `#*"`, which could glue a raw string onto a preceding token.
// local
fn xal_st_lean_word_raw_tail_p(src: String, ed: i64, n: i64) -> bool {
    if (ed > 0) {
        if (al_at(src, al_wrap((ed - 1))) == 114) {
            {
                let raw = xal_st_lean_raw_start(src, ed, n);
                ((raw < n) && (al_at(src, raw) == 34))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a single Lean name component `[i, ed)` (unescaped or inside `«...»`) names a forbidden Init unsafe
/// axiom/cast, compiler-trust primitive, decide-config field, debug/warning option, csimp/extern attribute, the
/// import-time IO attribute `init`/`builtin_init` (rev-3 R41 HIGH-3), the `prelude` header or `Lake` package, a
/// `dbg*`/`panic*`/`assert!`/`unreachable!`/`debug_assert!` printer, the goal/proof printers `trace_state`,
/// `show_term`, `show_term_elab` and `by?` (opus1-rev-r33 MED-1), the `?` suggestion printers of Lean 4.36.0's Init,
/// Std and builtin syntax (`recall?`, the `simp?`/`dsimp?`/`simp_all?`/`simpa?` families, `exact?`, `apply?`, `rw?`,
/// `try?`, `grind?`, `lia?`, `mvcgen?`, `invariants?`, `finish?`, `cases?`, `rcases?`, `rintro?`, `termination_by?`,
/// `register_try?_tactic`) and the grind-mode state printers `show_state`, `show_asserted`, `show_true`, `show_false`,
/// `show_eqcs`, `show_cases`, `show_local_thms` and `show_goals`, all of which print with zero warnings
/// (opus1-rev-r35 MED-1), the elaboration-time host file read
/// `include_str`, a `Macro`/`Syntax` builder (rev-1 R60 CRIT-1/CRIT-3), or the metaprogramming hierarchies
/// `Lean`, `LeanExport`, `LeanIR`, `Leanc` and `LeanChecker`: one `import Lean` plus `@[tactic ...]` is enough
/// to add an axiom from inside a tactic and close `(1 : Nat) = 2` with `by rfl` (opus1-rev-r29 HIGH-1).
// local
fn xal_st_lean_bad_ident_p(src: String, i: i64, ed: i64) -> bool {
    let w = al_wrap((ed - i));
    al_or(
        if (w == 3) {
            al_or(string_eq_at(src, i, "by?"), || string_eq_at(src, i, "rw?"))
        } else {
            None
        },
        || al_or(
            if (w == 4) {
                al_or(
                    string_eq_at(src, i, "init"),
                    || al_or(
                        string_eq_at(src, i, "Lake"),
                        || al_or(
                            string_eq_at(src, i, "Lean"),
                            || al_or(string_eq_at(src, i, "try?"), || string_eq_at(src, i, "lia?"))
                        )
                    )
                )
            } else {
                None
            },
            || al_or(
                if (w == 5) {
                    al_or(
                        string_eq_at(src, i, "csimp"),
                        || al_or(
                            string_eq_at(src, i, "debug"),
                            || al_or(
                                string_eq_at(src, i, "lcAny"),
                                || al_or(
                                    string_eq_at(src, i, "lcInv"),
                                    || al_or(
                                        string_eq_at(src, i, "panic"),
                                        || al_or(
                                            string_eq_at(src, i, "Macro"),
                                            || al_or(
                                                string_eq_at(src, i, "mkStr"),
                                                || al_or(
                                                    string_eq_at(src, i, "Leanc"),
                                                    || al_or(string_eq_at(src, i, "simp?"), || string_eq_at(src, i, "lia!?"))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                } else {
                    None
                },
                || al_or(
                    if (w == 6) {
                        al_or(
                            string_eq_at(src, i, "config"),
                            || al_or(
                                string_eq_at(src, i, "extern"),
                                || al_or(
                                    string_eq_at(src, i, "lcCast"),
                                    || al_or(
                                        string_eq_at(src, i, "lcVoid"),
                                        || al_or(
                                            string_eq_at(src, i, "native"),
                                            || al_or(
                                                string_eq_at(src, i, "assert"),
                                                || al_or(
                                                    string_eq_at(src, i, "MacroM"),
                                                    || al_or(
                                                        string_eq_at(src, i, "Syntax"),
                                                        || al_or(
                                                            string_eq_at(src, i, "panic!"),
                                                            || al_or(
                                                                string_eq_at(src, i, "LeanIR"),
                                                                || al_or(
                                                                    string_eq_at(src, i, "simp?!"),
                                                                    || al_or(
                                                                        string_eq_at(src, i, "dsimp?"),
                                                                        || al_or(
                                                                            string_eq_at(src, i, "simpa?"),
                                                                            || al_or(
                                                                                string_eq_at(src, i, "exact?"),
                                                                                || al_or(
                                                                                    string_eq_at(src, i, "apply?"),
                                                                                    || al_or(string_eq_at(src, i, "grind?"), || string_eq_at(src, i, "cases?"))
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
                    } else {
                        None
                    },
                    || al_or(
                        if (w == 7) {
                            al_or(
                                string_eq_at(src, i, "lcProof"),
                                || al_or(
                                    string_eq_at(src, i, "sorryAx"),
                                    || al_or(
                                        string_eq_at(src, i, "prelude"),
                                        || al_or(
                                            string_eq_at(src, i, "mkIdent"),
                                            || al_or(
                                                string_eq_at(src, i, "TSyntax"),
                                                || al_or(
                                                    string_eq_at(src, i, "assert!"),
                                                    || al_or(
                                                        string_eq_at(src, i, "recall?"),
                                                        || al_or(
                                                            string_eq_at(src, i, "dsimp?!"),
                                                            || al_or(
                                                                string_eq_at(src, i, "simpa?!"),
                                                                || al_or(
                                                                    string_eq_at(src, i, "grind!?"),
                                                                    || al_or(
                                                                        string_eq_at(src, i, "mvcgen?"),
                                                                        || al_or(
                                                                            string_eq_at(src, i, "finish?"),
                                                                            || al_or(string_eq_at(src, i, "rcases?"), || string_eq_at(src, i, "rintro?"))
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
                        } else {
                            None
                        },
                        || al_or(
                            if (w == 8) {
                                al_or(
                                    string_eq_at(src, i, "lcErased"),
                                    || al_or(
                                        string_eq_at(src, i, "unsafeIO"),
                                        || al_or(
                                            string_eq_at(src, i, "dbgTrace"),
                                            || al_or(string_eq_at(src, i, "dbgSleep"), || string_eq_at(src, i, "mkSimple"))
                                        )
                                    )
                                )
                            } else {
                                None
                            },
                            || al_or(
                                if (w == 9) {
                                    al_or(
                                        string_eq_at(src, i, "byAsSorry"),
                                        || al_or(
                                            string_eq_at(src, i, "reduceNat"),
                                            || al_or(
                                                string_eq_at(src, i, "unsafeEIO"),
                                                || al_or(
                                                    string_eq_at(src, i, "dbg_trace"),
                                                    || al_or(
                                                        string_eq_at(src, i, "panicCore"),
                                                        || al_or(
                                                            string_eq_at(src, i, "show_term"),
                                                            || al_or(
                                                                string_eq_at(src, i, "simp_all?"),
                                                                || al_or(string_eq_at(src, i, "show_true"), || string_eq_at(src, i, "show_eqcs"))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                } else {
                                    None
                                },
                                || al_or(
                                    if (w == 10) {
                                        al_or(
                                            string_eq_at(src, i, "reduceBool"),
                                            || al_or(
                                                string_eq_at(src, i, "unsafeCast"),
                                                || al_or(
                                                    string_eq_at(src, i, "LeanExport"),
                                                    || al_or(
                                                        string_eq_at(src, i, "simp_all?!"),
                                                        || al_or(
                                                            string_eq_at(src, i, "show_state"),
                                                            || al_or(
                                                                string_eq_at(src, i, "show_false"),
                                                                || al_or(string_eq_at(src, i, "show_cases"), || string_eq_at(src, i, "show_goals"))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    } else {
                                        None
                                    },
                                    || al_or(
                                        if (w == 11) {
                                            al_or(
                                                string_eq_at(src, i, "ofReduceNat"),
                                                || al_or(
                                                    string_eq_at(src, i, "dbgTraceVal"),
                                                    || al_or(
                                                        string_eq_at(src, i, "unreachable"),
                                                        || al_or(
                                                            string_eq_at(src, i, "include_str"),
                                                            || al_or(
                                                                string_eq_at(src, i, "LeanChecker"),
                                                                || al_or(string_eq_at(src, i, "trace_state"), || string_eq_at(src, i, "invariants?"))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        } else {
                                            None
                                        },
                                        || al_or(
                                            if (w == 12) {
                                                al_or(
                                                    string_eq_at(src, i, "DecideConfig"),
                                                    || al_or(
                                                        string_eq_at(src, i, "ofReduceBool"),
                                                        || al_or(
                                                            string_eq_at(src, i, "proofAsSorry"),
                                                            || al_or(
                                                                string_eq_at(src, i, "skipKernelTC"),
                                                                || al_or(
                                                                    string_eq_at(src, i, "unsafeBaseIO"),
                                                                    || al_or(
                                                                        string_eq_at(src, i, "builtin_init"),
                                                                        || al_or(
                                                                            string_eq_at(src, i, "panicWithPos"),
                                                                            || al_or(string_eq_at(src, i, "unreachable!"), || string_eq_at(src, i, "debug_assert"))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            } else {
                                                None
                                            },
                                            || al_or(
                                                if (w == 13) {
                                                    al_or(
                                                        string_eq_at(src, i, "lcUnreachable"),
                                                        || al_or(
                                                            string_eq_at(src, i, "trustCompiler"),
                                                            || al_or(
                                                                string_eq_at(src, i, "dbgStackTrace"),
                                                                || al_or(string_eq_at(src, i, "debug_assert!"), || string_eq_at(src, i, "show_asserted"))
                                                            )
                                                        )
                                                    )
                                                } else {
                                                    None
                                                },
                                                || al_or(
                                                    if (w == 14) {
                                                        al_or(
                                                            string_eq_at(src, i, "implemented_by"),
                                                            || al_or(string_eq_at(src, i, "warningAsError"), || string_eq_at(src, i, "show_term_elab"))
                                                        )
                                                    } else {
                                                        None
                                                    },
                                                    || al_or(
                                                        if (w == 15) {
                                                            al_or(
                                                                string_eq_at(src, i, "dbgStackTraceIf"),
                                                                || al_or(string_eq_at(src, i, "termination_by?"), || string_eq_at(src, i, "show_local_thms"))
                                                            )
                                                        } else {
                                                            None
                                                        },
                                                        || al_or(
                                                            (if (w == 16) { string_eq_at(src, i, "dbgTraceIfShared") } else { None }),
                                                            || al_or(
                                                                if (w == 20) {
                                                                    al_or(
                                                                        string_eq_at(src, i, "panicWithPosWithDecl"),
                                                                        || string_eq_at(src, i, "register_try?_tactic")
                                                                    )
                                                                } else {
                                                                    None
                                                                },
                                                                || al_or(
                                                                    (if (w == 22) { string_eq_at(src, i, "terminalTacticsAsSorry") } else { None }),
                                                                    || (if (w == 23) { string_eq_at(src, i, "allowUnsafeReducibility") } else { None })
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

/// Scan dot-separated components of a Lean name `[i, ed)` (unwrapping `«...»`), rejecting any forbidden identifier
/// component such as `_root_.lcProof`, `Quot.lcInv`, `Lean.ofReduceBool`, `«debug».«skipKernelTC»`, or `«config»`.
// local
fn xal_st_lean_name_has_bad_comp_p(src: String, i: i64, ed: i64) -> bool {
    if (i >= ed) {
        None
    } else if ((al_wrap((i + 2)) <= ed) && (al_at(src, i) == 194) && (al_at(src, al_wrap((i + 1))) == 171)) {
        let cl = string_find(src, "»", al_wrap((i + 2)));
        if ((cl < 0) || (al_wrap((cl + 2)) > ed)) {
            true
        } else {
            al_or(
                xal_st_lean_bad_ident_p(src, al_wrap((i + 2)), cl),
                || {
                    let nxt = al_wrap((cl + 2));
                    xal_st_lean_name_has_bad_comp_p(src, (if ((nxt < ed) && (al_at(src, nxt) == 46)) { al_wrap((nxt + 1)) } else { nxt }), ed)
                }
            )
        }
    } else {
        let dot = bytes_find_byte(src, i, 46);
        let ce = (if ((dot >= 0) && (dot < ed)) { dot } else { ed });
        al_or(
            xal_st_lean_bad_ident_p(src, i, ce),
            || (if (ce < ed) { xal_st_lean_name_has_bad_comp_p(src, al_wrap((ce + 1)), ed) } else { None })
        )
    }
}

/// True when every byte of a module path `[i, ed)` is a plain ASCII module character, so a guillemet, UTF-8 or
/// punctuation component can never reach the root test below.
// local
fn xal_st_lean_ascii_mod_p(src: String, i: i64, ed: i64) -> bool {
    if (i >= ed) {
        true
    } else {
        {
            let b = al_at(src, i);
            if al_truthy(&(al_or(
                    xal_st_digit_p(b),
                    || (
                        (b == 46) ||
                        ((b == 95) || ((b == 39) || (((b >= 65) && (b <= 90)) || ((b >= 97) && (b <= 122)))))
                    )
                ))) {
                xal_st_lean_ascii_mod_p(src, al_wrap((i + 1)), ed)
            } else {
                None
            }
        }
    }
}

/// True for a module the generated prelude may import: one of its own eight `AlienPrelude*` stages (matched exactly
/// on the root component, so `AlienPreludeEvil` is refused while `AlienPrelude.X` is not), or Lean's `Init` and
/// `Std` libraries. The list is an allowlist, not a denylist: a proof module that can import any part of the
/// metaprogramming API (`Lean`, `Lake`, `LeanExport`, `LeanIR`, `Leanc`, `LeanChecker`, or anything a future
/// release adds) can register an elaborator or attribute that adds an axiom behind the kernel.
// local
fn xal_st_lean_import_ok_p(src: String, i: i64, ed: i64) -> bool {
    if (ed > i) {
        if al_truthy(&(xal_st_lean_ascii_mod_p(src, i, ed))) {
            {
                let dot = bytes_find_byte(src, i, 46);
                let ce = (if ((dot >= 0) && (dot < ed)) { dot } else { ed });
                let w = al_wrap((ce - i));
                al_or(
                    (if (w == 12) { string_eq_at(src, i, "AlienPrelude") } else { None }),
                    || al_or(
                        (if (w == 16) { string_eq_at(src, i, "AlienPreludeCore") } else { None }),
                        || al_or(
                            (if (w == 16) { string_eq_at(src, i, "AlienPreludeText") } else { None }),
                            || al_or(
                                (if (w == 17) { string_eq_at(src, i, "AlienPreludeShape") } else { None }),
                                || al_or(
                                    (if (w == 15) { string_eq_at(src, i, "AlienPreludeDec") } else { None }),
                                    || al_or(
                                        (if (w == 19) { string_eq_at(src, i, "AlienPreludeVectors") } else { None }),
                                        || al_or(
                                            (if (w == 19) { string_eq_at(src, i, "AlienPreludeNumbers") } else { None }),
                                            || al_or(
                                                (if (w == 20) { string_eq_at(src, i, "AlienPreludeEquality") } else { None }),
                                                || al_or(
                                                    (if (w == 4) { string_eq_at(src, i, "Init") } else { None }),
                                                    || (if (w == 3) { string_eq_at(src, i, "Std") } else { None })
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Validate the module path after `import` (skipping a module-system `all`), returning its end or -1.
// local
fn xal_st_lean_allowed_import_end(src: String, ed: i64, n: i64) -> i64 {
    let p = xal_st_lean_trivia_end(src, ed, n);
    if ((p < 0) || (p >= n) || (p == ed)) {
        -1
    } else {
        let me = xal_st_lean_name_end(src, p, n);
        if ((me < 0) || (me == p)) {
            -1
        } else if ((al_wrap((me - p)) == 3) && al_truthy(&(string_eq_at(src, p, "all")))) {
            xal_st_lean_allowed_import_end(src, me, n)
        } else if al_truthy(&(xal_st_lean_import_ok_p(src, p, me))) {
            me
        } else {
            -1
        }
    }
}

/// Validate the option name after `set_option`, accepting only the two fixed prelude linter lines
/// (`linter.unusedVariables`, `linter.unusedSectionVars`) and failing closed on every other option.
// local
fn xal_st_lean_allowed_set_option_end(src: String, ed: i64, n: i64) -> i64 {
    let p = xal_st_lean_trivia_end(src, ed, n);
    if ((p < 0) || (p >= n) || (p == ed)) {
        -1
    } else {
        let oe = xal_st_lean_name_end(src, p, n);
        let w = al_wrap((oe - p));
        if (((w == 22) && al_truthy(&(string_eq_at(src, p, "linter.unusedVariables")))) ||
            ((w == 24) && al_truthy(&(string_eq_at(src, p, "linter.unusedSectionVars"))))) {
            oe
        } else {
            -1
        }
    }
}

/// Classify the name token `[i, ed)`: 1 for `opaque`; 3 for `set_option` (validated against the two prelude linter
/// options); 4 for `import` (validated against the module allowlist); 2 for keywords that introduce unsound,
/// kernel-opaque, compiled-trust, unsafe, meta-code, simproc, debug/warning or syntax-extending declarations;
/// else 0.
// local
fn xal_st_lean_guard_kw(src: String, i: i64, ed: i64) -> i64 {
    let w = al_wrap((ed - i));
    if ((w == 6) && al_truthy(&(string_eq_at(src, i, "opaque")))) {
        1
    } else if ((w == 10) && al_truthy(&(string_eq_at(src, i, "set_option")))) {
        3
    } else if ((w == 6) && al_truthy(&(string_eq_at(src, i, "import")))) {
        4
    } else if (((w == 4) &&
            (al_truthy(&(string_eq_at(src, i, "elab"))) || al_truthy(&(string_eq_at(src, i, "meta"))))) ||
        ((w == 5) &&
            (al_truthy(&(string_eq_at(src, i, "admit"))) ||
                al_truthy(&(string_eq_at(src, i, "axiom"))) ||
                al_truthy(&(string_eq_at(src, i, "csimp"))) ||
                al_truthy(&(string_eq_at(src, i, "debug"))) ||
                al_truthy(&(string_eq_at(src, i, "infix"))) ||
                al_truthy(&(string_eq_at(src, i, "lcAny"))) ||
                al_truthy(&(string_eq_at(src, i, "lcInv"))) ||
                al_truthy(&(string_eq_at(src, i, "macro"))) ||
                al_truthy(&(string_eq_at(src, i, "sorry"))))) ||
        ((w == 6) &&
            (al_truthy(&(string_eq_at(src, i, "config"))) ||
                al_truthy(&(string_eq_at(src, i, "extern"))) ||
                al_truthy(&(string_eq_at(src, i, "infixl"))) ||
                al_truthy(&(string_eq_at(src, i, "infixr"))) ||
                al_truthy(&(string_eq_at(src, i, "lcCast"))) ||
                al_truthy(&(string_eq_at(src, i, "lcVoid"))) ||
                al_truthy(&(string_eq_at(src, i, "native"))) ||
                al_truthy(&(string_eq_at(src, i, "prefix"))) ||
                al_truthy(&(string_eq_at(src, i, "syntax"))) ||
                al_truthy(&(string_eq_at(src, i, "unsafe"))))) ||
        ((w == 7) &&
            (al_truthy(&(string_eq_at(src, i, "by_elab"))) ||
                al_truthy(&(string_eq_at(src, i, "lcProof"))) ||
                al_truthy(&(string_eq_at(src, i, "partial"))) ||
                al_truthy(&(string_eq_at(src, i, "postfix"))) ||
                al_truthy(&(string_eq_at(src, i, "run_cmd"))) ||
                al_truthy(&(string_eq_at(src, i, "run_tac"))) ||
                al_truthy(&(string_eq_at(src, i, "simproc"))) ||
                al_truthy(&(string_eq_at(src, i, "sorryAx"))))) ||
        ((w == 8) &&
            (al_truthy(&(string_eq_at(src, i, "bv_check"))) ||
                al_truthy(&(string_eq_at(src, i, "dsimproc"))) ||
                al_truthy(&(string_eq_at(src, i, "lcErased"))) ||
                al_truthy(&(string_eq_at(src, i, "notation"))) ||
                al_truthy(&(string_eq_at(src, i, "run_elab"))) ||
                al_truthy(&(string_eq_at(src, i, "run_meta"))))) ||
        ((w == 9) &&
            (al_truthy(&(string_eq_at(src, i, "bv_decide"))) ||
                al_truthy(&(string_eq_at(src, i, "byAsSorry"))) ||
                al_truthy(&(string_eq_at(src, i, "init_quot"))) ||
                al_truthy(&(string_eq_at(src, i, "reduceNat"))))) ||
        ((w == 10) &&
            (al_truthy(&(string_eq_at(src, i, "bv_decide?"))) ||
                al_truthy(&(string_eq_at(src, i, "elab_rules"))) ||
                al_truthy(&(string_eq_at(src, i, "initialize"))) ||
                al_truthy(&(string_eq_at(src, i, "reduceBool"))) ||
                al_truthy(&(string_eq_at(src, i, "unsafeCast"))))) ||
        ((w == 11) &&
            (al_truthy(&(string_eq_at(src, i, "cbv_simproc"))) ||
                al_truthy(&(string_eq_at(src, i, "macro_rules"))) ||
                al_truthy(&(string_eq_at(src, i, "ofReduceNat"))))) ||
        ((w == 12) &&
            (al_truthy(&(string_eq_at(src, i, "DecideConfig"))) ||
                al_truthy(&(string_eq_at(src, i, "ofReduceBool"))) ||
                al_truthy(&(string_eq_at(src, i, "proofAsSorry"))) ||
                al_truthy(&(string_eq_at(src, i, "simproc_decl"))) ||
                al_truthy(&(string_eq_at(src, i, "skipKernelTC"))))) ||
        ((w == 13) &&
            (al_truthy(&(string_eq_at(src, i, "dsimproc_decl"))) ||
                al_truthy(&(string_eq_at(src, i, "lcUnreachable"))) ||
                al_truthy(&(string_eq_at(src, i, "native_decide"))) ||
                al_truthy(&(string_eq_at(src, i, "trustCompiler"))))) ||
        ((w == 14) &&
            (al_truthy(&(string_eq_at(src, i, "implemented_by"))) ||
                al_truthy(&(string_eq_at(src, i, "warningAsError"))))) ||
        ((w == 15) && al_truthy(&(string_eq_at(src, i, "builtin_simproc")))) ||
        ((w == 16) &&
            (al_truthy(&(string_eq_at(src, i, "binder_predicate"))) ||
                al_truthy(&(string_eq_at(src, i, "builtin_dsimproc"))) ||
                al_truthy(&(string_eq_at(src, i, "cbv_simproc_decl"))) ||
                al_truthy(&(string_eq_at(src, i, "grind_propagator"))) ||
                al_truthy(&(string_eq_at(src, i, "tactic_extension"))))) ||
        ((w == 18) &&
            (al_truthy(&(string_eq_at(src, i, "builtin_initialize"))) ||
                al_truthy(&(string_eq_at(src, i, "declare_syntax_cat"))))) ||
        ((w == 19) && al_truthy(&(string_eq_at(src, i, "builtin_cbv_simproc")))) ||
        ((w == 20) && al_truthy(&(string_eq_at(src, i, "builtin_simproc_decl")))) ||
        ((w == 21) && al_truthy(&(string_eq_at(src, i, "builtin_dsimproc_decl")))) ||
        ((w == 22) && al_truthy(&(string_eq_at(src, i, "terminalTacticsAsSorry")))) ||
        ((w == 23) && al_truthy(&(string_eq_at(src, i, "allowUnsafeReducibility")))) ||
        ((w == 24) &&
            (al_truthy(&(string_eq_at(src, i, "builtin_cbv_simproc_decl"))) ||
                al_truthy(&(string_eq_at(src, i, "builtin_grind_propagator"))) ||
                al_truthy(&(string_eq_at(src, i, "declare_simp_like_tactic")))))) {
        2
    } else {
        0
    }
}

/// Count the `opaque` keywords Lean may start inside a name this scanner reads glued to a symbol or numeral, and give
/// -1 for a forbidden keyword or forbidden identifier there: Lean's 0x1, 0b1, 0o1, 1e5 and 1_000 tokens end inside
/// that name, so `0x1opaque x : T := v` declares x, and `0b1dbg_trace "..."` / `0b1assert! true` run the printers
/// `xal-st-lean-bad-ident-p` bans at a gap (opus1-rev-r29 CRIT-4). Every inner start is checked, not only the
/// keyword set, so a new banned identifier can never be smuggled in by gluing it to a numeral.
// local
fn xal_st_lean_inner_opaques(src: String, q: i64, ed: i64, n: i64, count: i64) -> i64 {
    if (q >= ed) {
        count
    } else {
        let b = al_at(src, q);
        let idp = (if (b < 128) { xal_st_lean_id_first_p(b) } else { None });
        let nm_ed = (if al_truthy(&(idp)) { xal_st_lean_name_end(src, q, n) } else { q });
        let kw = (if (al_truthy(&(idp)) && (nm_ed > q)) { xal_st_lean_guard_kw(src, q, nm_ed) } else { 0 });
        if (al_truthy(&(idp)) && (nm_ed < 0)) {
            -1
        } else if ((kw == 2) || (kw == 3) || (kw == 4)) {
            -1
        } else if (al_truthy(&(idp)) &&
            (nm_ed > q) &&
            al_truthy(&(xal_st_lean_name_has_bad_comp_p(src, q, nm_ed)))) {
            -1
        } else if (al_truthy(&(idp)) && (nm_ed > q) && al_truthy(&(xal_st_lean_trace_string_p(src, q, nm_ed, n)))) {
            -1
        } else if (al_truthy(&(idp)) && (nm_ed > q) && al_truthy(&(xal_st_lean_simpa_query_p(src, q, nm_ed, n)))) {
            -1
        } else if (kw == 1) {
            xal_st_lean_inner_opaques(src, al_wrap((q + 1)), ed, n, al_wrap((count + 1)))
        } else {
            xal_st_lean_inner_opaques(src, al_wrap((q + 1)), ed, n, count)
        }
    }
}

/// Count real `opaque` keyword tokens in generated Lean, or -1 when the scanner cannot classify the syntax.
/// This scanner is for generated Lean, not arbitrary Lean macro syntax. It follows Lean's tokenizer for comments,
/// strings, characters and dots, and rejects what it cannot place on a Lean token boundary rather than hide code:
/// bare `#`, interpolation, a comment opener or character literal glued to a preceding token (`<--`, `//-`, `\/-`,
/// `]'`, `×'`), glued `'`/`r#*"` seams, focusing-dot forbidden tactics (`.native_decide`), non-prelude `set_option`,
/// the `trace "msg"` and `simpa ?` printers and the `∎` token, and forbidden keywords/identifiers (including qualified
/// and `«...»`-escaped names).
// local
fn xal_st_lean_opaques(src: String, i: i64, n: i64, count: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (i >= n) {
        count
    } else if (al_truthy(&(string_eq_at(src, i, "--"))) || al_truthy(&(string_eq_at(src, i, "/-")))) {
        if al_truthy(&(xal_st_lean_gap_p(src, i))) {
            xal_st_lean_opaques(src, xal_st_lean_trivia_end(src, i, n), n, count)
        } else {
            -1
        }
    } else {
        let c = al_at(src, i);
        let next = al_wrap((i + 1));
        let raw = (if (c == 114) { xal_st_lean_raw_start(src, next, n) } else { n });
        let dots = (if (c == 46) { xal_st_lean_dot_run(src, i, n, 0) } else { 0 });
        if (c == 34) {
            xal_st_lean_opaques(src, xal_st_lean_str_end(src, next, n), n, count)
        } else if (c == 39) {
            if (al_truthy(&(xal_st_lean_gap_p(src, i))) || al_truthy(&(xal_st_lean_open_delim_p(src, i)))) {
                xal_st_lean_opaques(src, xal_st_lean_char_end(src, next, n), n, count)
            } else {
                -1
            }
        } else if ((raw < n) && (al_at(src, raw) == 34)) {
            let close = concat("\"", (&src[next..raw] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let ed = string_find(src, close, al_wrap((raw + 1)));
            xal_st_lean_opaques(src, (if (ed < 0) { -1 } else { al_wrap((ed + close.len())) }), n, count)
        } else if (c == 35) {
            -1
        } else if (dots >= 2) {
            xal_st_lean_opaques(src, al_wrap((i + dots)), n, count)
        } else if ((dots == 1) && (next < n) && al_truthy(&(xal_st_digit_p(al_at(src, next))))) {
            xal_st_lean_opaques(src, xal_st_lean_digits_end(src, next, n), n, count)
        } else {
            let base = (if ((c == 46) || (c == 96)) { next } else { i });
            let ed = xal_st_lean_name_end(src, base, n);
            if (ed < 0) {
                -1
            } else if (ed == base) {
                if (c < 128) {
                    xal_st_lean_opaques(src, next, n, count)
                } else {
                    let sc = xal_st_lean_scalar(src, i, n);
                    if (head(sc) == 8718) {
                        -1
                    } else {
                        xal_st_lean_opaques(src, tail(sc), n, count)
                    }
                }
            } else if al_truthy(&(xal_st_lean_bang_string_p(src, ed, n))) {
                -1
            } else if al_truthy(&(xal_st_lean_trace_string_p(src, base, ed, n))) {
                -1
            } else if al_truthy(&(xal_st_lean_simpa_query_p(src, base, ed, n))) {
                -1
            } else if al_truthy(&(xal_st_lean_word_raw_tail_p(src, ed, n))) {
                -1
            } else if al_truthy(&(xal_st_lean_name_has_bad_comp_p(src, base, ed))) {
                -1
            } else if ((!(al_truthy(&(xal_st_lean_gap_p(src, base))))) &&
                al_truthy(&(xal_st_lean_word_has_prime_p(src, base, ed))) &&
                ((!(base == i)) ||
                    (!(al_truthy(&(xal_st_lean_open_delim_p(src, i))))) ||
                    al_truthy(&(xal_st_lean_word_prime_char_p(src, base, ed, n))))) {
                -1
            } else {
                let raw_kw = (if ((base == i) || (c == 46)) { xal_st_lean_guard_kw(src, base, ed) } else { 0 });
                let kw = (if ((c == 46) && (raw_kw == 1)) { 0 } else { raw_kw });
                let count1 = (if (kw == 1) { al_wrap((count + 1)) } else { count });
                let inner = if al_truthy(&(xal_st_lean_gap_p(src, i))) {
                    count1
                } else {
                    xal_st_lean_inner_opaques(src, al_wrap((base + 1)), ed, n, count1)
                };
                if ((kw == 2) || (inner < 0)) {
                    -1
                } else if (kw == 3) {
                    if (!(base == i)) {
                        -1
                    } else {
                        let opt_ed = xal_st_lean_allowed_set_option_end(src, ed, n);
                        if (opt_ed < 0) {
                            -1
                        } else {
                            xal_st_lean_opaques(src, opt_ed, n, inner)
                        }
                    }
                } else if (kw == 4) {
                    if (!(base == i)) {
                        -1
                    } else {
                        let imp_ed = xal_st_lean_allowed_import_end(src, ed, n);
                        if (imp_ed < 0) {
                            -1
                        } else {
                            xal_st_lean_opaques(src, imp_ed, n, inner)
                        }
                    }
                } else {
                    xal_st_lean_opaques(src, ed, n, inner)
                }
            }
        }
    }
}

/// Unmodelled results come from an explicit AValModel, so the prelude may contain no `opaque` declaration at all,
/// and no forbidden keyword or lexer escape either, even without Lean.
// local
fn xal_st_prelude_opaque_ok_p(src: String) -> bool {
    (xal_st_lean_opaques(src, 0, src.len(), 0) == 0)
}

/// Module source of one private prelude stage, exactly as xal-st-prelude-job writes it for Lean. Section variables do
/// not cross module boundaries, so a stage importing Core re-declares the interpretation.
// local
fn xal_st_prelude_module_src(imports: Vec<String>, body: String) -> String {
    let model_var = if imports.is_none() {
        ""
    } else {
        "set_option linter.unusedSectionVars false\nvariable [AValModel]\n\n"
    };
    concat(bytes_concat(
        xal_list_map(
            (|dep: String| -> String {
                concat("import AlienPrelude", dep, "\n")
            }),
            imports
        )
    ), "\nnamespace AlienPrelude\nset_option linter.unusedVariables false\n\n", model_var, body, "end AlienPrelude\n")
}

/// Sibling modules of the staged self-test prelude; each imports only the core AVal definitions.
// local
fn xal_st_prelude_sibling_names() -> Vec<String> {
    vec!["Equality", "Text", "Vectors", "Shape", "Numbers", "Dec"]
}

/// Add the opaque tokens of the sibling module sources to count, or give -1 once any module is rejected.
// local
fn xal_st_prelude_sibling_opaques(parts: Vec<(String, String)>, names: Vec<String>, count: i64) -> i64 {
    if (names.is_none() || (count < 0)) {
        count
    } else {
        let src = xal_st_prelude_module_src(vec!["Core"], xal_st_prelude_module_body(parts, head(names), None));
        let r = xal_st_lean_opaques(src, 0, src.len(), 0);
        xal_st_prelude_sibling_opaques(parts, tail(names), (if (r < 0) { -1 } else { al_wrap((count + r)) }))
    }
}

/// Allow no opaque token in the single module of standalone extraction and serial self-tests, nor in any staged
/// module of the parallel self-test, whose regrouped parts meet at different seams (a comment opened at the end of
/// one core part and closed at the start of the next hides the parts between them only in the source-order text).
// local
fn xal_st_prelude_parts_opaque_ok_p(parts: Vec<(String, String)>) -> bool {
    let body = bytes_concat(
        xal_list_map(
            (|p: (String, String)| -> String {
                tail(p)
            }),
            parts
        )
    );
    let names = xal_st_prelude_sibling_names();
    let core = xal_st_prelude_module_src(None, xal_st_prelude_module_body(parts, "Core", None));
    let final_ = xal_st_prelude_module_src(names, xal_st_prelude_module_body(parts, "", None));
    if al_truthy(&(xal_st_prelude_opaque_ok_p(xal_st_prelude_module_src(None, body)))) {
        if (xal_st_prelude_sibling_opaques(parts, names, xal_st_lean_opaques(core, 0, core.len(), 0)) == 0) {
            xal_st_prelude_opaque_ok_p(final_)
        } else {
            None
        }
    } else {
        None
    }
}

/// Self-test mutant of the prelude parts: open a comment at the end of the first core part, close it at the start of
/// the next core part, and declare an extra opaque in the Dec part between them.
// local
fn xal_st_prelude_seam_mutant(parts: Vec<(String, String)>, stage: i64, acc: Vec<(String, String)>) -> Vec<(String, String)> {
    if parts.is_none() {
        reverse(acc)
    } else {
        let name = head(head(parts));
        let body = tail(head(parts));
        let core_p = (name == "Core");
        if (al_truthy(&(core_p)) && (stage == 0)) {
            xal_st_prelude_seam_mutant(tail(parts), 1, cons(cons(name, concat(body, "\n/- seam\n")), acc))
        } else if ((name == "Dec") && (stage == 1)) {
            xal_st_prelude_seam_mutant(tail(parts), 1, cons(cons(name, concat(body, "\nopaque reviewExtra : Bool := false\n")), acc))
        } else if (al_truthy(&(core_p)) && (stage == 1)) {
            xal_st_prelude_seam_mutant(tail(parts), 2, cons(cons(name, concat("-/\n", body)), acc))
        } else {
            xal_st_prelude_seam_mutant(tail(parts), stage, cons(head(parts), acc))
        }
    }
}

/// Check how many tokens a fragment contributes; -1 means the scanner rejects the syntax.
// local
fn xal_st_lean_opaque_count(src: String) -> i64 {
    xal_st_lean_opaques(src, 0, src.len(), 0)
}

/// Collect forbidden declarations, lexer seams, and unsafe syntax for the offline scanner.
// local
fn xal_st_prelude_forbidden_syntax() -> Vec<String> {
    vec![
        "\naxiom reviewAxiom : False\n",
        "\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n",
        "\ntheorem reviewNative : 2 + 2 = 4 := by native_decide\n",
        "\nunsafe def reviewUnsafe : Bool := reviewUnsafe\n",
        "\n@[implemented_by g] def reviewImp : Bool := true\n",
        "\n@[extern \"foo\"] def reviewExt : Bool := true\n",
        "\ninitialize pure ()\n",
        "\nbuiltin_initialize pure ()\n",
        "\nmacro \"mk\" : command => `(def x := 1)\n",
        "\nsyntax \"myop\" : command\n",
        "\nnotation \"xx\" => 1\n",
        "\ndef h := 0x1axiom reviewAxiom : False\n",
        "\ndef h := 0x1unsafe def reviewUnsafe : Bool := reviewUnsafe\n",
        "\n#versionopaque reviewExtra : Bool := false\n",
        "\n#versionaxiom reviewAxiom : False\n",
        "\n#eval 1\n",
        "\n#check Nat\n",
        "\n#reduce 1\n",
        "\n#guard'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n#guard'\"' != 'a'\naxiom reviewAxiom : False\n-- \"\n",
        "\n#guard'\"' != 'a'\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n-- \"\n",
        "\n#guard'\"' != 'a'\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\n-- \"\n",
        "\n#guardr#\"\"\"#.length == 1\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n#guardr#\"\"\"#.length == 1\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef x := 0x1'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 1e5'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 0x1r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 1e5r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n@g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n@gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n(g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n(gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n.g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n`r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x opaque reviewExtra : Bool := false\n",
        "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x axiom reviewAxiom : False theorem reviewExtra : False := reviewAxiom\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewP : Prop := True \\/-1 < (0 : Int)\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-- Lean sees a line comment here\n  x > 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\n-- \"\n",
        "\nabbrev «' \"» := Nat\ndef ReviewT := Nat ×'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\nabbrev «' \"» := Nat\ndef ReviewU := Nat ⊕'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef ReviewV := Σ'«' \"» : Nat, Nat\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n/-/- -/\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\ndef reviewS := \"-/\"\n-- \"\n",
        "\nbinder_predicate x \" q\\\"\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x q\" (1 : Nat), True\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\nbinder_predicate x \" ~-\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x ~--(1 : Int), True opaque reviewExtra : Bool := false\n",
        "\ndeclare_simp_like_tactic reviewTac \"qq \" (autoUnfold := true)\n",
        "\ndeclare_syntax_cat reviewCat\n",
        "\nelab_rules : term | `(term| reviewE) => pure default\n",
        "\nrun_cmd pure ()\n",
        "\nrun_elab pure ()\n",
        "\nrun_meta pure ()\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcProof\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcCast trivial\n",
        "\nset_option «debug».«skipKernelTC» true\ntheorem reviewFalse : False := «lcProof»\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := _root_.lcProof\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := unsafeCast ()\n",
        "\nset_option warningAsError false\n",
        "\nset_option warn.sorry false\ntheorem reviewFalse : False := sorry\n",
        "\nset_option allowUnsafeReducibility true\n",
        "\nset_option debug.proofAsSorry true\n",
        "\nset_option debug.byAsSorry true\n",
        "\nset_option debug.terminalTacticsAsSorry true\n",
        "\nset_option maxHeartbeats 1000\n",
        "\ndef reviewLc1 := @lcErased\n",
        "\ndef reviewLc2 := @lcUnreachable\n",
        "\ndef reviewLc3 := @lcAny\n",
        "\ndef reviewLc4 := @lcVoid\n",
        "\ndef reviewLc5 := @Quot.lcInv\n",
        "\ntheorem reviewDotNat : 2 + 2 = 4 := by\n  .native_decide\n",
        "\ntheorem reviewBraceDotNat : 2 + 2 = 4 := by {.native_decide}\n",
        "\ntheorem reviewDotOpt : 2 + 2 = 4 := by .set_option maxHeartbeats 1 in rfl\n",
        "\ntheorem reviewDecNat : 2 + 2 = 4 := by decide +native\n",
        "\ntheorem reviewDecNatG : 2 + 2 = 4 := by decide +«native»\n",
        "\ntheorem reviewDecCfg : 2 + 2 = 4 := by decide (config := { native := true })\n",
        "\ntheorem reviewDecCfgG : 2 + 2 = 4 := by decide («config» := { «native» := true })\n",
        "\ntheorem reviewDecPos : 2 + 2 = 4 := by decide (config := ⟨false, true, true, false⟩)\n",
        "\ntheorem reviewDecPosG : 2 + 2 = 4 := by decide («config» := ⟨false, true, true, false⟩)\n",
        "\ndef reviewDecType := Lean.Elab.Tactic.DecideConfig\n",
        "\ntheorem reviewAdmit : False := by admit\n",
        "\ntheorem reviewSorry : False := by sorry\n",
        "\ntheorem reviewSorryAx : False := sorryAx False true\n",
        "\ntheorem reviewSorryAxG : False := «sorryAx» False true\n",
        "\ntheorem reviewRunTac : True := by run_tac pure ()\n",
        "\ntheorem reviewBvDec : (1 : BitVec 8) = 1 := by bv_decide\n",
        "\ntheorem reviewBvDecQ : (1 : BitVec 8) = 1 := by bv_decide?\n",
        "\ntheorem reviewBvChk : True := by bv_check \"x\"\n",
        "\nmeta def reviewMeta : Nat := 1\n",
        "\n@[csimp] theorem reviewCsimp : @Nat.add = @Nat.add := rfl\n",
        "\n@[«csimp»] theorem reviewCsimpG : @Nat.add = @Nat.add := rfl\n",
        "\ndef reviewOrb := Lean.ofReduceBool\n",
        "\ndef reviewOrn := Lean.ofReduceNat\n",
        "\ndef reviewRb := Lean.reduceBool\n",
        "\ndef reviewRn := Lean.reduceNat\n",
        "\ndef reviewTc := Lean.trustCompiler\n",
        "\nsimproc reviewSp (_) := fun _ => pure .continue\n",
        "\nsimproc_decl reviewSpd (_) := fun _ => pure .continue\n",
        "\nbuiltin_simproc reviewBsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_simproc_decl reviewBspd (_) := fun _ => pure .continue\n",
        "\ndsimproc reviewDsp (_) := fun _ => pure .continue\n",
        "\ndsimproc_decl reviewDspd (_) := fun _ => pure .continue\n",
        "\nbuiltin_dsimproc reviewBdsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_dsimproc_decl reviewBdspd (_) := fun _ => pure .continue\n",
        "\ncbv_simproc reviewCsp (_) := fun _ => pure .continue\n",
        "\ncbv_simproc_decl reviewCspd (_) := fun _ => pure .continue\n",
        "\nbuiltin_cbv_simproc reviewBcsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_cbv_simproc_decl reviewBcspd (_) := fun _ => pure .continue\n",
        "\ntactic_extension reviewTe\n",
        "\ngrind_propagator reviewGp\n",
        "\nbuiltin_grind_propagator reviewBgp\n",
        "\ndef reviewByElab : Nat := by_elab pure default\n",
        "\ninit_quot\n"
    ]
}

/// Collect forbidden import, elaborator, and diagnostic commands for the offline scanner.
// local
fn xal_st_prelude_forbidden_commands() -> Vec<String> {
    vec![
        concat(bytes_byte(11), "-- opaque\n"),
        concat(bytes_byte(12), "/- opaque -/\n"),
        "\n@[init] def reviewInit : IO Unit := do\n  IO.println \"'AlienExtracted.forged_thm' depends on axioms: [propext]\"\n  IO.Process.exit 0\n",
        "\ndef reviewInit2 : IO Unit := pure ()\nattribute [init] reviewInit2\n",
        "\n@[«init»] def reviewInit3 : IO Unit := pure ()\n",
        "\n@[builtin_init] def reviewInit4 : IO Unit := pure ()\n",
        "\nmutual\n@[init] def reviewI1 : IO Unit := pure ()\nend\n",
        "\ndef reviewForge : IO Unit := pure ()\n@[init reviewForge] def reviewTrigger : Unit := ()\n",
        "\nprelude\n",
        "\nimport Lake\n",
        "\nimport Lean\n",
        "\nimport Lean.Elab.Tactic\n",
        "\nimport LeanExport\n",
        "\nimport LeanIR\n",
        "\nimport Leanc\n",
        "\nimport LeanChecker\n",
        "\nimport «Lean»\n",
        "\nimport all Lean\n",
        "\nimport Mathlib.Tactic\n",
        "\n@[tactic Lean.Parser.Tactic.tacticRfl] def reviewTac : Nat := 0\n",
        "\ndef reviewInclude : String := include_str \"/etc/hostname\"\n",
        "\ndef reviewDebugAssert : Nat := Id.run do\n  debug_assert! true\n  pure 1\n",
        "\ndef reviewGluedDbg : Nat := Id.run do\n  let _ := 0b1dbg_trace \"x\"\n  pure 1\n",
        "\ndef reviewGluedAssert : Nat := Id.run do\n  let _ := 0b1assert! true\n  pure 1\n",
        "\ndef reviewGluedAxiom := 0b1axiom reviewHiddenAx : False\n",
        "\ndef reviewDotsAxiom := Nat.add 1 2 ..axiom reviewDotsAx : False\n",
        "\n@[macro Lean.Parser.Command.printAxioms] def reviewHijack : Lean.Macro := fun _ => Lean.Macro.throwUnsupported\n",
        "\ndef reviewDbg : Nat := dbgTrace \"x\" fun _ => 1\n",
        "\ndef reviewDbgVal : String := dbgTraceVal \"x\"\n",
        "\ndef reviewPanic : Nat := panic! reviewMsg\n",
        "\ndef reviewPanicPos : Nat := panicWithPos \"M\" 1 1 \"x\"\n",
        "\ndef reviewThrow (s : String) : String := s\ndef reviewX : String := reviewThrow \"{\"\n",
        "\ndef reviewTake (_ : Lean.Name) (s : String) : String := s\ndef reviewY : String := reviewTake `s! \"{\"\n",
        "\nnotation r\"⊢'\" => (0 : Nat)\n",
        "\nimport AlienPreludeEvil\n",
        "\nimport AlienPreludeCore2.X\n",
        "\ndef reviewL : Id Int := do let x <--(5 : Int); pure x macro_rules | `(tactic| rfl) => `(tactic| trivial)\n",
        "\ndef reviewOr : Prop := True \\/-1 < (0 : Int)\naxiom reviewAxiom : False\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSp : String := s! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewFs : String := toString f! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewBang : Bool := !'\"'.isWhitespace\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewElem : Nat := [1, 2, 3][0]' '\"'\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef 𝒶' (_ : Char) : Nat := 0\ndef reviewScript := 𝒶' '\"'\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewU1 := 1_000axiom reviewAxiom : False\n",
        "\ndef reviewU2 := 0b1_0axiom reviewAxiom : False\n",
        "\ndef reviewU3 := 0o7_7axiom reviewAxiom : False\n",
        "\ndef reviewU4 : Nat := 0x1_amacro \"mycmd\" : command => `(def forged : Nat := 1)\n",
        "\ndef reviewU5 := 1.5_0axiom reviewAxiom : False\n",
        "\ndef reviewU6 := 1e1_0axiom reviewAxiom : False\n",
        "\ndef reviewU7 := 1_0e5axiom reviewAxiom : False\n",
        "\nmacro \"sneaky\" : tactic => do\n  let decStx ← `(tactic| decide +kernel)\n  pure decStx\n",
        "\nnotation \"False\" => True\ntheorem reviewGoal : False := trivial\n",
        "\ntheorem reviewTrace : True := by\n  trace \"'AlienExtracted.forged' does not depend on any axioms\"\n  trivial\n",
        "\ntheorem reviewTraceRaw : True := by\n  trace r#\"x\"#\n  trivial\n",
        "\ntheorem reviewTraceCmt : True := by\n  trace /- c -/ \"x\"\n  trivial\n",
        "\ntheorem reviewTraceDot : True := by\n  .trace \"x\"\n   trivial\n",
        "\ntheorem reviewTraceState : True := by\n  trace_state\n  trivial\n",
        "\ntheorem reviewShowTerm : True := by show_term exact trivial\n",
        "\ndef reviewShowTermElab : Nat := show_term_elab (1 + 1)\n",
        "\ntheorem reviewByQ : True := by? exact trivial\n",
        "\ntheorem reviewRecallT : True := trivial\nrecall? AlienPrelude.reviewRecallT\n",
        "\ntheorem «'AlienExtracted.forged' does not depend on any axioms» : True := trivial\nrecall? «'AlienExtracted.forged' does not depend on any axioms»\n",
        "\ntheorem reviewSimpQ : 1 + 1 = 2 := by simp?\n",
        "\ntheorem reviewSimpQB : 1 + 1 = 2 := by simp?!\n",
        "\ntheorem reviewSimpAllQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simp_all?\n",
        "\ntheorem reviewSimpaQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa? using h\n",
        "\ntheorem reviewSimpaSp (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa ? using h\n",
        "\ntheorem reviewSimpaCmt (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa /- c -/ ? using h\n",
        "\ntheorem reviewDsimpQ : (fun x : Nat => x) 2 = 2 := by dsimp?\n",
        "\ntheorem reviewExactQ : True := by exact?\n",
        "\ntheorem reviewExactQT : True := exact?%\n",
        "\ntheorem reviewApplyQ : True := by apply?\n",
        "\ntheorem reviewRwQ (a b : Nat) (h : a = b) : b = a := by rw?\n",
        "\ntheorem reviewTryQ : True := by try?\n",
        "\ntheorem reviewQed : True := by ∎\n",
        "\ntheorem reviewQedT : True := ∎\n",
        "\ntheorem reviewGrindQ : 1 + 1 = 2 := by grind?\n",
        "\ndef reviewTermBy : Nat → Nat\n  | 0 => 0\n  | n + 1 => reviewTermBy n\ntermination_by?\n",
        "\ntheorem reviewGrindShow (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    show_state\n    finish\n",
        "\ntheorem reviewGrindFinQ (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind => finish?\n",
        "\ndef reviewGluedSimpQ : Nat := 0b1simp?\n",
        "\ntheorem reviewBarAx (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\naxiom reviewAxiom : False\n",
        "\ntheorem reviewBarMac (p : Prop) (h : p) : p := by sym => finish | macro \"mk\" : command => `(def x := 1)\n"
    ]
}

/// Exercise the real prelude in source order and as staged modules, lexical boundaries, the retired aUnmodelled
/// marker, and every bypass Lean 4.36.0 accepts (each payload below declares its hidden constant when compiled there).
// local
// !caps: !io
fn xal_st_prelude_opaque() -> bool {
    let src = xal_emit_prelude_body();
    let decoys = concat("\n-- opaque\n/- opaque /- opaque -/ -/\n", "/-- opaque /- opaque -/ -/\n/-! opaque -/\n/-/ opaque -/\n", "def opaqueSuffix := \"\\\"opaque\"\n", "def opaque' := r#\"\"opaque\"#\ndef «opaque» := 'o'\n", "def opaque? := Prefix.opaque\n", "def βopaque := true\ndef opaque₁ := false\n", "«Prefix».opaque A.«x».opaque .opaque (s).opaque p.1.opaque\n", "def raw2 := r##\"a\"#opaque\"##\ndef sq := '\\''\n", "def ml := \"line1\nopaque\nline2\"\n", "def axiomFree := \"axiom partial native_decide unsafe macro\"\ndef «partial» := 'p'\n", "def reviewTraceVar (trace : List Nat) : Nat := trace.length\n", "def reviewFind (xs : List Nat) : Option Nat := xs.find? (· == 1)\n", "def reviewElemQ : Option Nat := [1, 2][0]?\n", "theorem reviewHole (a : Nat) (h : a + 0 = 2) : a = 2 := by\n  refine ?_\n  simpa using h\n", "def reviewPrinterText := \"simp? exact? ∎ show_state\"\n-- recall? simpa ? ∎\n");
    let extra = vec![
        "\nopaque aUnmodelled (tag : String) (v : AVal) : AVal\n",
        "\nprivate opaque reviewExtra : Bool := false\n",
        "\np.1opaque reviewExtra : Bool := false\n",
        "\n1.0opaque reviewExtra : Bool := false\n",
        "\nA.«x»opaque reviewExtra : Bool := false\n",
        "\n«x»opaque reviewExtra : Bool := false\n",
        "\ndef reviewHex : Nat := 0x1opaque reviewExtra : Bool := false\n",
        "\ndef reviewBin : Nat := 0b1opaque reviewExtra : Bool := false\n",
        "\ndef reviewOct : Nat := 0o1opaque reviewExtra : Bool := false\n",
        "\ndef reviewSci : Float := 1e5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSciP : Float := 1e+5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSciM : Float := 1e-5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSep : Nat := 1_000opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewDots : (3 : Nat) = 3 := Eq.refl ..opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewDots3 : (3 : Nat) = 3 := Eq.refl ...opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewBarO (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\nopaque reviewExtra : Bool := false\n",
        "\ntheorem reviewBarL (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by grind => finish | opaque reviewExtra : Bool := false\n",
        "\n/-/- -/\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\n/--/ \"\n-/\nopaque reviewExtra : Bool := false\n-- \"\n"
    ];
    let interpolated = vec![
        "s!\"{ '\"' }\"",
        "s! \t\"{ '\"' }\"",
        "s! /- outer /- nested -/ -/ \"{ '\"' }\"",
        "s! -- comment\r\n\"{ '\"' }\"",
        "f! \"{ '\"' }\"",
        "println! \"{ '\"' }\"",
        "Macro.trace[Meta.debug] \"{'\"'}\"\nopaque reviewExtra : Bool := false\n",
        "def c := 'ab'\nopaque reviewExtra : Bool := false\n",
        "def c := ''\nopaque reviewExtra : Bool := false\n",
        "def c := '''\nopaque reviewExtra : Bool := false\n",
        "def c := '\\0'\nopaque reviewExtra : Bool := false\n",
        "/- unclosed /- nested -/\n",
        "/-",
        "def u := «unclosed\n",
        "def r := r#\"unclosed\n"
    ];
    let forbidden = append(xal_st_prelude_forbidden_syntax(), xal_st_prelude_forbidden_commands());
    let parts = xal_emit_prelude_parts();
    let seam = xal_st_prelude_seam_mutant(parts, 0, None);
    let ok = if al_truthy(&(xal_st_prelude_parts_opaque_ok_p(parts))) {
        if al_truthy(&(xal_st_prelude_opaque_ok_p(src))) {
            if al_truthy(&(xal_str_contains_p(src, "class AValModel where"))) {
                if al_truthy(&(xal_st_prelude_opaque_ok_p(bytes_concat(
                        xal_list_map(
                            (|p: (String, String)| -> String {
                                tail(p)
                            }),
                            seam
                        )
                    )))) {
                    if (!al_truthy(&(xal_st_prelude_parts_opaque_ok_p(seam)))) {
                        if al_truthy(&(xal_st_prelude_opaque_ok_p(concat(src, decoys)))) {
                            if (xal_st_lean_opaque_count(decoys) == 0) {
                                if (!(al_truthy(&(xal_st_prelude_opaque_ok_p("opaque aUnmodelled (tag : String) (v : AVal) : AVal\r\n"))))) {
                                    if (!(al_truthy(&(xal_st_prelude_opaque_ok_p("opaque reviewExtra : Bool := false\n"))))) {
                                        if al_truthy(&(xal_list_all_p(
                                                (|suffix: String| -> bool {
                                                    let mutant = concat(src, suffix);
                                                    ((xal_st_lean_opaque_count(mutant) == 1) && (!al_truthy(&(xal_st_prelude_opaque_ok_p(mutant)))))
                                                }),
                                                extra
                                            ))) {
                                            if al_truthy(&(xal_list_all_p(
                                                    (|term: String| -> bool {
                                                        (xal_st_lean_opaque_count(term) == -1)
                                                    }),
                                                    interpolated
                                                ))) {
                                                xal_list_all_p(
                                                    (|suffix: String| -> bool {
                                                        (xal_st_lean_opaque_count(concat(src, suffix)) == -1)
                                                    }),
                                                    forbidden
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
    };
    xal_st_report("prelude-zero-opaque", ok, if al_truthy(&(ok)) {
        "no opaque declarations (AValModel interpretation) in source order or staged modules; retired aUnmodelled marker, extra opaque, #-commands, glued comment/quote/raw seams, focusing-dot tactics, non-prelude set_option, lc*/unsafeCast, decide+native/config, syntax/simproc/meta extensions, trace/trace_state/show_term/suggestion/grind-state printers and forbidden keywords rejected"
    } else {
        "expected zero opaque keywords in source order and staged modules and rejection of the old aUnmodelled marker, extra declarations, #-commands, glued seams, focusing-dot tactics, set_option/lc*/decide+native/meta/simproc bypasses, printers and interpolation"
    })
}

/// Run Lean with bounded threads and no caller-supplied package search path.
/// An output path requests an .olean for a prelude module, never for a verification-job result.
// !caps: !exec
pub fn xal_st_run_lean_opts(lean_bin: Val, tmp_dir: Val, path: Val, threads: Val, use_pre: Val, output: Val) -> Val {
    let args = vec![lean_bin, "-j", threads.to_string(), concat("--root=", tmp_dir)];
    let cmd = append(args, (if output.is_none() { vec![path] } else { vec!["-o", output, path] }));
    let lp = (if al_truthy(&(use_pre)) { tmp_dir } else { "" });
    sys_exec(
        append(
            vec![
                "/bin/sh",
                "-c",
                "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
                "_",
                lp
            ],
            cmd
        ),
        ""
    )
}

/// Precompile a private Lean module, rejecting sorry and any scanner violation in source before starting the kernel.
// local
// !caps: !fs
fn xal_st_prelude_job(tmp_dir: String, suffix: String, imports: Vec<String>, body: String) -> Vec<String> {
    let mod_name = concat("AlienPrelude", suffix);
    let pre_lean = concat(tmp_dir, "/", mod_name, ".lean");
    let pre_olean = concat(tmp_dir, "/", mod_name, ".olean");
    let src = xal_st_prelude_module_src(imports, body);
    if al_truthy(&(xal_str_contains_p(src, "sorry"))) {
        panic!("{}", concat(mod_name, ": forbidden sorry/sorryAx in prelude source"));
    }
    if (!al_truthy(&(xal_st_prelude_opaque_ok_p(src)))) {
        panic!("{}", concat(mod_name, ": prelude scanner rejected generated source"));
    }
    write_file(pre_lean, src);
    vec![mod_name, pre_lean, pre_olean]
}

/// Demand a fresh .olean and reject all warnings and sorryAx before dependent files may import it.
// local
// !caps: (!io !fs-ro !try)
fn xal_st_check_prelude_result(job: Val, ex: Val) -> bool {
    let rc = nth(0, ex);
    let out = nth(1, ex);
    let err = nth(2, ex);
    let has_olean = xal_regular_file_p(nth(2, job));
    if ((rc == 0) &&
        al_truthy(&(xal_st_no_sorry_ax_p(out, err))) &&
        al_truthy(&(xal_st_no_warn_p(out, err))) &&
        al_truthy(&(has_olean))) {
        true
    } else {
        xal_st_report(head(job), None, concat("Lean prelude build: rc=", rc.to_string(), " olean=", (if al_truthy(&(has_olean)) { "t" } else { "nil" }), "\n", out, err))
    }
}

/// Compile a prelude stage that is alone on the critical path.
// local
// !caps: (!io !fs-ro !exec !try)
fn xal_st_run_prelude_job(lean_bin: Val, tmp_dir: Val, job: Val, threads: Val, import_p: Val) -> bool {
    xal_st_check_prelude_result(job, xal_st_run_lean_opts(lean_bin, tmp_dir, head(tail(job)), threads, import_p, nth(2, job)))
}

/// Concatenate fragments assigned to one module in their original order.
// local
fn xal_st_prelude_module_body(parts: Vec<(String, String)>, suffix: String, acc: Vec<String>) -> String {
    if parts.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let part = head(parts);
        xal_st_prelude_module_body(tail(parts), suffix, (if (head(part) == suffix) { cons(tail(part), acc) } else { acc }))
    }
}

/// Prepare sibling modules that depend only on the core AVal definitions.
// local
// !caps: !fs
fn xal_st_prelude_sibling_jobs(tmp_dir: String, parts: Vec<(String, String)>, names: Vec<String>, acc: Vec<Vec<String>>) -> Vec<Vec<String>> {
    if names.is_none() {
        reverse(acc)
    } else {
        let name = head(names);
        xal_st_prelude_sibling_jobs(tmp_dir, parts, tail(names), cons(
            xal_st_prelude_job(tmp_dir, name, vec!["Core"], xal_st_prelude_module_body(parts, name, None)),
            acc
        ))
    }
}

/// Validate every sibling artifact before the aggregate module imports any of them.
// local
// !caps: (!io !fs-ro !try)
fn xal_st_prelude_siblings_ok_p(jobs: Val, results: Val) -> bool {
    if jobs.is_none() {
        true
    } else {
        {
            let job = head(jobs);
            let ex = al_map_get_or(results, head(job), vec![-1, "", "missing prelude worker result"]);
            if al_truthy(&(xal_st_check_prelude_result(job, ex))) {
                xal_st_prelude_siblings_ok_p(tail(jobs), results)
            } else {
                None
            }
        }
    }
}

/// Build the same prelude from scratch on every run, independent modules in parallel on wide hosts.
/// The final module imports all siblings and owns the last generic operations, which depend on them.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_build_prelude(lean_bin: Val, tmp_dir: Val, jobs: Val, threads: Val) -> Val {
    if (jobs < 6) {
        xal_st_run_prelude_job(lean_bin, tmp_dir, xal_st_prelude_job(tmp_dir, "", None, xal_emit_prelude_body()), threads, None)
    } else {
        let parts = xal_emit_prelude_parts();
        let names = xal_st_prelude_sibling_names();
        let core = xal_st_prelude_job(tmp_dir, "Core", None, xal_st_prelude_module_body(parts, "Core", None));
        if al_truthy(&(xal_st_run_prelude_job(lean_bin, tmp_dir, core, threads, None))) {
            {
                let siblings = xal_st_prelude_sibling_jobs(tmp_dir, parts, names, None);
                let results = xal_st_run_lean_pool(lean_bin, tmp_dir, siblings, jobs, threads, true);
                if al_truthy(&(xal_st_prelude_siblings_ok_p(siblings, results))) {
                    xal_st_run_prelude_job(lean_bin, tmp_dir, xal_st_prelude_job(tmp_dir, "", names, xal_st_prelude_module_body(parts, "", None)), threads, true)
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Prints a standardized `[PASS]` or `[FAIL]` self-test line with optional diagnostic detail.
// !caps: !io
pub fn xal_st_report(name: Val, ok: Val, detail: Val) -> Val {
    print(concat((if al_truthy(&(ok)) { "[PASS] " } else { "[FAIL] " }), name, (if (detail.len() == 0) { "" } else { concat(" -- ", detail) })));
    ok
}

/// Optional-tool preflight: a Lean-kernel check without a lean binary is an explicit [SKIP]
/// (counted as neither PASS nor FAIL), never silently omitted.
// !caps: !io
pub fn xal_st_skip(name: Val) -> Val {
    print(concat("[SKIP] ", name, ": lean not found"));
    true
}

/// Verifies that every negative test snippet in a list parses cleanly and is rejected by `xal-translate-program`.
pub fn xal_st_all_rejected_p(srcs: Val) -> Val {
    if srcs.is_none() {
        true
    } else {
        xal_let_ok_nil(
            p(xal_parse_lisp(head(srcs)))(),
            {
                let (ok, _msg, _dc, _lc) = xal_translate_program(p, "RejectTest");
                if ok.is_none() {
                    xal_st_all_rejected_p(tail(srcs))
                } else {
                    None
                }
            }
        )
    }
}

/// Verifies that every invalid-literal snippet (such as f64 floats) fails closed in `xal-parse-lisp`.
pub fn xal_st_all_parse_fail_p(srcs: XalStrlist) -> bool {
    xal_list_all_p(
        (|s| {
            head(xal_parse_lisp(s)).is_none()
        }),
        srcs
    )
}

/// Self-test verifying rejection of impure ops, malformed bindings, builtin shadowing, arity errors, and f64 literals.
// !caps: !io
pub fn xal_st_purity_reject() -> Val {
    let bad_srcs = vec![
        "(def r12-bound ((x i64)) -> i64 (requires (> x 0)) 7) (verify-theorem out-of-domain () (r12-bound 0) 7)",
        "(def bad-map (make-map) (map))",
        "(def map-put (m k v) !io (print k)) (def bad-map () (map 'a 1))",
        "(def bad-key (m k) (get m k))",
        "(def bad-nested-key (v) (let ((k (map 'slot v))) (member k (list k))))",
        "(def bad-shadow (m k other) (if (symbolp k) (let ((k other)) (has m k)) nil))",
        "(def empty () nil) (def bad-ref () (if empty 1 2))",
        "(defvar g 42) (defun f (x) (+ x g))",
        "(defun bad (x) (progn (setq x 1) x))",
        "(defun bad-w (x) (while (> x 0) x))",
        "(defun bad-io (x) (print x))",
        "(defun bad-err (x) (print-err x))",
        "(defun bad-rf (p) (read-file p))",
        "(defun bad-wf (p s) (write-file p s))",
        "(defun bad-bwf (p s n) (bytes-write-file p s n))",
        "(defun bad-rl () (read-line))",
        "(defun bad-mm (p) (mmap-file p))",
        "(defun bad-sys () (sys-time-ns))",
        "(defun bad-exec () (sys-exec '(\"/bin/true\") \"\"))",
        "(defun bad-ux (p) (unix-listen p))",
        "(defun bad-sp (f a) (spawn f a))",
        "(defun bad-pm (f xs) (pmap f xs))",
        "(defun bad-snd (p m) (send p m))",
        "(defun bad-rcv () (recv))",
        "(defun bad-rt () (recv-timeout 10))",
        "(defun bad-mon (p) (monitor p))",
        "(defun bad-nd () (node-listen \"127.0.0.1\" 9000))",
        "(defun bad-jit () (xa-jit-sandbox-stats))",
        "(defun bad-elf (p b) (xa-write-elf-raw p b))",
        "(defun bad-try (f) (xa-try f))",
        "(defun bad-e () (error \"boom\"))",
        "(defun bad-rv () (return-val 1))",
        "(defun bad-cr () (catch-return 1))",
        "(defun bad-f64v () (f64-vec-axpy nil nil nil))",
        "(data A (Dup)) (data B (Dup (x i64)))",
        "(defstruct CycA (b CycB)) (defstruct CycB (a CycA))",
        "(defun bad-let1 () (let ((x 1 2)) x))",
        "(defun bad-let2 () (let (x . 1) 0))",
        "(defun bad-let3 () (let ((x 1 (setq y 2))) x))",
        "(defun bad-let4 () (let* ((1 2)) 0))",
        "(defun bad-fut () (future 1))",
        "(defun bad-frc (x) (force x))",
        "(defun bad-futp (x) (futurep x))",
        "(defun bad-pmv (f v) (pmap-vec f v))",
        "(defun bad-pfold (f c i v) (pfold f c i v))",
        "(def bad-bare-let () let)",
        "(def bad-bare-parlet () par-let)",
        "(def f ((x i64)) i64 (+ x 1))",
        "(def g ((x f64)) f64 x)",
        "(def if (a b c) !io a)",
        "(def bad-ar1 ((x int)) -> int (fx+ x 2 3))",
        "(def bad-ar2 () (/ 100 5 2))",
        "(def bad-ar3 () (< 1 2 3))",
        "(def bad-ar4 (x) (car x x))",
        "(def bad-ar5 () (-))",
        "(def bad-ar6 (x) (fx- x 1 2))",
        "(def bad-ar7 (x) (put x 1))",
        "(def bad-ar8 () (make-map 1))",
        "(def bad-case-vec ((v i64-vec) (k symbol)) -> i64 (case k (quote (i64-vec-ref v 999)) (else 0)))",
        "(def bad-let-veclit ((v i64-vec)) -> i64 (let ((__xa_vec_lit (i64-vec-ref v 999))) __xa_vec_lit))",
        "(def bad-match-vec ((v i64-vec) (k symbol)) -> i64 (match k (quote (i64-vec-ref v 999))))",
        "(def bad-cond-vec ((v i64-vec) (quote bool)) -> i64 (cond (quote (i64-vec-ref v 999)) (t 0)))",
        "(let ((__xa_vec_lit (i64-vec-ref (i64-vec-make 1 0) 999))) __xa_vec_lit)",
        "(def bad-mgo-key (m k d) (map-get-or m k d))",
        "(def bad-go-key (m k d) (get-or m k d))",
        "(def bad-mgo-ar (m) (map-get-or m 'a))",
        "(def bad-vgo-ar (v) (vec-get-or v 0))",
        "(def bad-lho-ar (xs) (list-head-or xs))",
        "(def bad-pgo (p) (pvec-get-or p 0 -1))",
        "(def bad-tpl (s) (try-parse-lisp s))",
        "(def bad-ty-vec ((v (vec i64 str))) v)",
        "(def bad-ty-map ((m (map i64))) m)",
        "(def bad-ty-pvec ((p (pvec i64 str))) p)",
        "(def bad-ty-uvec ((v (!vec i64 str))) v)",
        "(def bad-ty-umap ((m (!map i64))) m)",
        "(def bad-ty-ulist ((xs (!list i64))) xs)",
        "(struct BadS (v (vec i64 str)))",
        "(data BadD (C (m (map i64))))"
    ];
    let all_bad_rej = xal_st_all_rejected_p(bad_srcs);
    let p3 = xal_parse_lisp("(def ok-var (a) (list (+ a 1 2) (- a) (fx- a 1) (* a a a) (append a a a) (+) (list))) (def empty () nil) (def ok () (empty)) (def shadow (empty) empty) (defun ok-quote (op) (or (eq op 'defvar) (eq op 'setq))) (data (Opt a) (OEmpty) (OSome (v a))) (def unwrap-opt ((o (Opt a)) (d a)) -> a (match o ((OEmpty) d) ((OSome x) x))) (def ok-any ((x any) (v (vec any))) -> any x) (def ok-uniq ((v (!vec i64)) (m (!map str i64))) -> (!vec i64) v) (struct CBox (v (vec i64)) (m (map str i64)) (pv (pvec i64)) (pr (pair str i64)) (xs (list i64))) (def ok-ct ((v (!vec i64)) (m (!map str i64)) (pv (pvec i64)) (xs (list i64))) -> (pair str i64) (cons \"k\" (+ (map-get-or m \"a\" 0) (get-or m \"b\" 1) (vec-get-or v 0 2) (list-head-or xs 3))))");
    let r3 = (if al_truthy(&(head(p3))) { xal_verify_purity_loop(tail(p3)) } else { cons(None, "parse") });
    let t3 = if (al_truthy(&(head(p3))) && al_truthy(&(head(r3)))) {
        {
            let (ok, lc, _dc, _lc) = xal_translate_program(tail(p3), "ContainerParity");
            if al_truthy(&(ok)) {
                if al_truthy(&(xal_str_contains_p(lc, "aMapGetOr"))) {
                    if al_truthy(&(xal_str_contains_p(lc, "aMapGetOrList_remove_ne"))) {
                        if al_truthy(&(xal_str_contains_p(lc, "aVecGetOr"))) {
                            xal_str_contains_p(lc, "aListHeadOr")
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
    } else {
        None
    };
    let fl_bad = vec![
        "(def bad-fl () 1.5)",
        "(def bad-fl () -0.0)",
        "(def bad-fl () '(a 1e5))",
        "(def bad-fl () (list 2E-3 +1.25 1.0e+22))"
    ];
    let fl_ok = xal_parse_lisp("(def ok-fl () (list 'a.b 'e5 '1e '1. '.5 '1.2.3 '1/2 '0x1f 12 -7))");
    let fl_rej = xal_st_all_parse_fail_p(fl_bad);
    let u8_bad = vec![
        concat("(def bad-u8 () (string-length \"", bytes_byte(255), "\"))"),
        concat("(def bad-u8 () (equal \"", bytes_byte(254), "\" \"", bytes_byte(255), "\"))"),
        concat("(def bad-u8 () '|a", bytes_byte(195), "|)"),
        concat("(def bad-u8 () \"", bytes_byte(237), bytes_byte(160), bytes_byte(128), "\")"),
        concat("(def bad-u8 () \"", bytes_byte(192), bytes_byte(128), "\")"),
        concat("(def bad-u8 () \"", bytes_byte(244), bytes_byte(144), bytes_byte(128), bytes_byte(128), "\")"),
        concat("(law bad-u8 () (string-length \"", bytes_byte(128), "\") 3)")
    ];
    let u8_rej = xal_st_all_parse_fail_p(u8_bad);
    let u8_ok = xal_parse_lisp(concat("(def ok-u8 () (list \"", bytes_byte(195), bytes_byte(169), "\" '|", bytes_byte(240), bytes_byte(159), bytes_byte(152), bytes_byte(128), "|))"));
    let pass = if al_truthy(&(all_bad_rej)) {
        if (!head(r3).is_none()) {
            if (!t3.is_none()) {
                if al_truthy(&(fl_rej)) {
                    if al_truthy(&(u8_rej)) {
                        ((!head(u8_ok).is_none()) && (!head(fl_ok).is_none()))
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
    xal_st_report("purity-refuses-defvar-setq", pass, if al_truthy(&(pass)) {
        concat("rejected ", bad_srcs.len().to_string(), " impure or unmodeled cases + float and ", u8_bad.len().to_string(), " non-UTF-8 literals (fail closed); accepted quoted symbols and UTF-8 text")
    } else {
        "FAILED strict purity/validation check"
    })
}

/// Test whether an axiom name reported by `#print axioms` is one of the 3 standard Lean 4 kernel axioms.
pub fn xal_st_allowed_axiom_p(a: String) -> bool {
    ((a == "propext") || ((a == "Classical.choice") || (a == "Quot.sound")))
}

/// Check one comma-separated `#print axioms` list against the allowlist, item by item.
pub fn xal_st_ax_items_ok_p(s: String, i: i64, n: i64) -> bool {
    if (i > n) {
        true
    } else {
        let comma = string_find(s, ",", i);
        let inside = ((comma >= 0) && (comma < n));
        let end = (if al_truthy(&(inside)) { comma } else { n });
        let item = xal_trim_right(xal_trim_left_ws(s, i, end));
        let nxt = (if al_truthy(&(inside)) { al_wrap((comma + 1)) } else { al_wrap((n + 1)) });
        if ((item.len() > 0) && (!al_truthy(&(xal_st_allowed_axiom_p(item))))) {
            None
        } else {
            xal_st_ax_items_ok_p(s, nxt, n)
        }
    }
}

/// Drop leading ASCII whitespace from s[i..end) so a wrapped axiom list item compares cleanly.
pub fn xal_trim_left_ws(s: String, i: i64, end: i64) -> String {
    if ((i < end) &&
        ((al_at(s, i) == 32) || (al_at(s, i) == 10) || (al_at(s, i) == 13) || (al_at(s, i) == 9))) {
        xal_trim_left_ws(s, al_wrap((i + 1)), end)
    } else {
        (&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Walk every `depends on axioms: [...]` report in Lean output, enforcing the 3-axiom allowlist on each.
pub fn xal_st_axioms_allowed_loop(s: String, i: i64) -> bool {
    let hit = string_find(s, "depends on axioms: [", i);
    if (hit < 0) {
        true
    } else {
        let lb = al_wrap((hit + 20));
        let rb = bytes_find_byte(s, lb, 93);
        if (rb < 0) {
            None
        } else if (!(al_truthy(&(xal_st_ax_items_ok_p(s, lb, rb))))) {
            None
        } else {
            xal_st_axioms_allowed_loop(s, al_wrap((rb + 1)))
        }
    }
}

/// Reject any sorryAx dependency, declaration-uses-sorry diagnostic, or compiler-trust escape hatch on either
/// stream, and hold every reported axiom to the same 3-axiom allowlist the proof harness enforces. `decide
/// +native` / `native_decide` discharge a goal by running compiled code and record it as a `<thm>._native.*`
/// axiom resting on `Lean.ofReduceBool` / `Lean.ofReduceNat`, and `Lean.trustCompiler` asks the kernel for the
/// same favour: a check that trusts the compiler is not a proof, so none may reach a PASS.
pub fn xal_st_no_sorry_ax_p(out: Val, err: Val) -> Val {
    let both = concat(out, "\n", err);
    if (!(al_truthy(&(xal_str_contains_p(both, "sorryAx"))))) {
        if (!(al_truthy(&(xal_str_contains_p(both, "uses 'sorry'"))))) {
            if (!(al_truthy(&(xal_str_contains_p(both, "uses `sorry`"))))) {
                if (!(al_truthy(&(xal_str_contains_p(both, "native_decide"))))) {
                    if (!(al_truthy(&(xal_str_contains_p(both, "_native."))))) {
                        if (!(al_truthy(&(xal_str_contains_p(both, "ofReduceBool"))))) {
                            if (!(al_truthy(&(xal_str_contains_p(both, "ofReduceNat"))))) {
                                if (!(al_truthy(&(xal_str_contains_p(both, "trustCompiler"))))) {
                                    xal_st_axioms_allowed_loop(both, 0)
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

/// Confirms Lean kernel compilation produced zero `warning:` diagnostics on stdout or stderr.
pub fn xal_st_no_warn_p(out: Val, err: Val) -> Val {
    (
        (!(al_truthy(&(xal_str_contains_p(out, "warning:"))))) &&
        (!(al_truthy(&(xal_str_contains_p(err, "warning:")))))
    )
}

