// [Alien pure view (rust) | 163 fns, 0 structs | 0 effectful]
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

/// Scans all module functions to detect whether any raw unboxed struct is constructed.
pub fn xa_o2_has_raw_struct_defuns(names: Val, funs: Val) -> Val {
    if names.is_none() {
        None
    } else {
        let frec = tail(xa_sb_get(head(names), funs));
        if al_truthy(&(xa_o2_has_raw_struct_loop(nth(3, frec)))) {
            true
        } else {
            xa_o2_has_raw_struct_defuns(tail(names), funs)
        }
    }
}

/// Reports whether the module (or separate `.xao` build) may hold raw unboxed structs, guarding generic
/// `vec-ref` assumptions.
pub fn xa_o2_mod_has_raw_struct_p(mod_: Val) -> Val {
    if (xa_cmod_xcmobjpfx(mod_).len() > 0) {
        true
    } else {
        al_or(
            xa_o2_has_raw_struct_defuns(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_)),
            || xa_o2_has_raw_struct_loop(xa_cmod_xcmtops(mod_))
        )
    }
}

/// Unary builtins guaranteed never to allocate heap memory or trigger GC.
pub fn xa_o2_noalloc_builtin1_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "vecp",
        "__xa_plain_vec_p",
        "mapp",
        "slicep",
        "pidp",
        "f64p",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "functionp",
        "futurep",
        "fx-",
        "string-length",
        "vec-len",
        "map-len",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "u8-vec-sum",
        "len",
        "length",
        "char-code"
    )
}

/// Binary builtins guaranteed never to allocate heap memory (limiting `vec-ref` to slot 0 tag reads where
/// boxing cannot occur).
pub fn xa_o2_noalloc_builtin2_p(hn: Val, args: Val, hasraw: Val) -> Val {
    if (hn == "vec-ref") {
        (nth(1, args) == 0)
    } else {
        al_or(
            xa_word_pure2_p(hn),
            || xa_str_in(
                hn,
                "eq",
                "fx+",
                "fx-",
                "fx*",
                "fx/",
                "fxmod",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "fx=",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "char-code-at",
                "byte",
                "bytes-skip-ws",
                "bytes-scan-atom",
                "bytes-find-html-special",
                "i32-vec-ref",
                "u8-vec-ref"
            )
        )
    }
}

/// Dispatches non-allocating builtin checks by arity (1-arg, 2-arg, and 3-arg byte/u8-vec find).
pub fn xa_o2_noalloc_builtin_p(hn: Val, args: Val, hasraw: Val) -> Val {
    let argc = xa_list_len(args);
    if (argc == 1) {
        xa_o2_noalloc_builtin1_p(hn)
    } else if (argc == 2) {
        xa_o2_noalloc_builtin2_p(hn, args, hasraw)
    } else if ((argc == 5) && (hn == "u8-vec-eq-range")) {
        true
    } else {
        if (argc == 3) {
            xa_str_in(hn, "bytes-find-byte", "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")
        } else {
            None
        }
    }
}

/// Validates and pushes all `cond` test and body expressions onto the `-O2` non-allocating checker stack.
pub fn xa_o2_noalloc_push_cond(cls: Val, shad: Val, stk: Val) -> Val {
    if cls.is_none() {
        cons(true, stk)
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            None
        } else {
            xa_o2_noalloc_push_cond(tail(cls), shad, xa_push_exprs_with(shad, stk, cl))
        }
    }
}

/// Validates and pushes all `case` clause bodies onto the `-O2` non-allocating checker stack.
pub fn xa_o2_noalloc_push_case(cls: Val, shad: Val, stk: Val) -> Val {
    if cls.is_none() {
        cons(true, stk)
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            None
        } else {
            xa_o2_noalloc_push_case(tail(cls), shad, xa_push_exprs_with(shad, stk, tail(cl)))
        }
    }
}

/// Sequentially pushes `let*` RHSs and extends `shad` for `-O2` non-allocating body analysis.
pub fn xa_o2_noalloc_letstar_step(bnds: Val, lbody: Val, shad: Val, rem: Val) -> Val {
    if bnds.is_none() {
        cons(true, xa_push_exprs_with(shad, rem, lbody))
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || symbolp(head(b0)).is_none() || pairp(tail(b0)).is_none()) {
            None
        } else {
            let nshad = xa_avl_put(head(b0).to_string(), true, shad);
            xa_o2_noalloc_letstar_step(tail(bnds), lbody, nshad, cons(cons(nth(1, b0), shad), rem))
        }
    }
}

/// Explicit-stack verifier checking that every call in a function body is a non-allocating builtin or in `curset`.
pub fn xa_o2_noalloc_body_loop(stk: Val, funs: Val, curset: Val, hasraw: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let shad = tail(top);
        if pairp(expr).is_none() {
            xa_o2_noalloc_body_loop(rem, funs, curset, hasraw)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                None
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_o2_noalloc_body_loop(rem, funs, curset, hasraw)
                } else if ((hn == "if") ||
                    (hn == "progn") ||
                    (hn == "and") ||
                    (hn == "or") ||
                    (hn == "values") ||
                    (hn == "__xa_while")) {
                    xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                } else if (hn == "cond") {
                    let cr = xa_o2_noalloc_push_cond(args, shad, rem);
                    if cr.is_none() {
                        None
                    } else {
                        xa_o2_noalloc_body_loop(tail(cr), funs, curset, hasraw)
                    }
                } else if (hn == "case") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        None
                    } else {
                        let cr = xa_o2_noalloc_push_case(tail(args), shad, cons(cons(head(args), shad), rem));
                        if cr.is_none() {
                            None
                        } else {
                            xa_o2_noalloc_body_loop(tail(cr), funs, curset, hasraw)
                        }
                    }
                } else if (hn == "let") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        xa_o2_vlin_let_bnds_ok_p(head(args)).is_none()) {
                        None
                    } else {
                        let bnds = head(args);
                        let s1 = xa_push_let_rhss(bnds, shad, rem);
                        let nshad = xa_sym_set_add_list(xa_cap_let_names(bnds, None), shad);
                        xa_o2_noalloc_body_loop(xa_push_exprs_with(nshad, s1, tail(args)), funs, curset, hasraw)
                    }
                } else if (hn == "let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        None
                    } else {
                        let lr = xa_o2_noalloc_letstar_step(head(args), tail(args), shad, rem);
                        if lr.is_none() {
                            None
                        } else {
                            xa_o2_noalloc_body_loop(tail(lr), funs, curset, hasraw)
                        }
                    }
                } else if (hn == "mv-let") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        pairp(tail(tail(args))).is_none() ||
                        xa_o2_sc_all_syms_p(head(args)).is_none()) {
                        None
                    } else {
                        let nshad = xa_sym_set_add_list(head(args), shad);
                        let s1 = xa_push_exprs_with(nshad, cons(cons(nth(1, args), shad), rem), tail(tail(args)));
                        xa_o2_noalloc_body_loop(s1, funs, curset, hasraw)
                    }
                } else if (hn == "__xa_setq") {
                    if (pairp(args).is_none() ||
                        symbolp(head(args)).is_none() ||
                        pairp(tail(args)).is_none() ||
                        (!tail(tail(args)).is_none())) {
                        None
                    } else {
                        xa_o2_noalloc_body_loop(cons(cons(nth(1, args), shad), rem), funs, curset, hasraw)
                    }
                } else if ((hn == "lambda") ||
                    (hn == "catch-return") ||
                    (hn == "return-val") ||
                    (hn == "funcall") ||
                    (hn == "apply")) {
                    None
                } else if (!((xa_sb_has_p(hn, shad)).is_none())) {
                    None
                } else {
                    let frec = xa_sb_get_val(hn, funs);
                    if (!frec.is_none()) {
                        if (!(xa_list_len(args) == nth(1, frec))) {
                            None
                        } else if curset.is_none() {
                            if ((!(head(frec) == 0)) && (!((nth(3, frec)).is_none()))) {
                                xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                            } else {
                                None
                            }
                        } else if al_truthy(&(xa_sb_has_p(hn, curset))) {
                            xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                        } else {
                            None
                        }
                    } else if al_truthy(&(xa_o2_noalloc_builtin_p(hn, args, hasraw))) {
                        xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Checks whether a function body performs zero heap allocations under the current candidate `noalloc` set.
pub fn xa_o2_noalloc_body_ok_p(params: Val, body: Val, funs: Val, curset: Val, hasraw: Val) -> Val {
    let shad0 = xa_sym_set_add_list(params, None);
    xa_o2_noalloc_body_loop(xa_push_exprs_with(shad0, None, body), funs, curset, hasraw)
}

/// Builds a per-function `(boxed cset mset)` cache table once for all non-empty function bodies in the module.
pub fn xa_o2_mres_build(names: Val, funs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let body = (if frec.is_none() { None } else { nth(3, frec) });
        if body.is_none() {
            xa_o2_mres_build(tail(names), funs, acc)
        } else {
            xa_o2_mres_build(tail(names), funs, xa_sb_put(fn_, xa_analyze_fn_body_with(nth(2, frec), body), acc))
        }
    }
}

/// Optimistically seeds unmutated, uncaptured functions whose bodies use only non-allocating builtins and
/// direct user calls, reusing precomputed `mres-tbl` entries when available.
pub fn xa_o2_noalloc_seed_with(names: Val, funs: Val, hasraw: Val, mres_tbl: Val, cands: Val, candlist: Val) -> Val {
    if names.is_none() {
        cons(cands, candlist)
    } else {
        let fn_ = head(names);
        if (fn_.len() == 0) {
            xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, cands, candlist)
        } else {
            let frec = xa_sb_get_val(fn_, funs);
            if ((head(frec) == 0) || (nth(3, frec)).is_none()) {
                xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, cands, candlist)
            } else {
                let params = nth(2, frec);
                let body = nth(3, frec);
                let mhit = xa_sb_get_val(fn_, mres_tbl);
                let mres = (if (!mhit.is_none()) { mhit } else { xa_analyze_fn_body_with(params, body) });
                if (head(mres).is_none() &&
                    (nth(1, mres)).is_none() &&
                    al_truthy(&(xa_o2_noalloc_body_ok_p(params, body, funs, None, hasraw)))) {
                    xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, xa_sb_put(fn_, true, cands), cons(fn_, candlist))
                } else {
                    xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, cands, candlist)
                }
            }
        }
    }
}

/// Prunes any candidate function that calls a callee no longer in the `noalloc` set, tracking whether the set shrank.
pub fn xa_o2_noalloc_fixpt_step(todo: Val, funs: Val, curset: Val, hasraw: Val, nextset: Val, nextlist: Val, changed: Val) -> Val {
    if todo.is_none() {
        if al_truthy(&(changed)) {
            xa_o2_noalloc_fixpt(nextlist, funs, nextset, hasraw)
        } else {
            curset
        }
    } else {
        let fn_ = head(todo);
        let frec = xa_sb_get_val(fn_, funs);
        if al_truthy(&(xa_o2_noalloc_body_ok_p(nth(2, frec), nth(3, frec), funs, curset, hasraw))) {
            xa_o2_noalloc_fixpt_step(tail(todo), funs, curset, hasraw, xa_sb_put(fn_, true, nextset), cons(fn_, nextlist), changed)
        } else {
            xa_o2_noalloc_fixpt_step(tail(todo), funs, curset, hasraw, nextset, nextlist, true)
        }
    }
}

/// Greatest-fixpoint loop converging on the exact set of inter-procedurally non-allocating functions.
pub fn xa_o2_noalloc_fixpt(candlist: Val, funs: Val, curset: Val, hasraw: Val) -> Val {
    if candlist.is_none() {
        None
    } else {
        xa_o2_noalloc_fixpt_step(candlist, funs, curset, hasraw, None, None, None)
    }
}

/// Top-level `-O2` non-allocating function analysis (`noalloc`) reusing precomputed `mres-tbl` entries.
pub fn xa_o2_compute_noalloc_with(mod_: Val, hasraw: Val, mres_tbl: Val) -> Val {
    let sr = xa_o2_noalloc_seed_with(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), hasraw, mres_tbl, None, None);
    xa_o2_noalloc_fixpt(tail(sr), xa_cmod_xcmfuns(mod_), head(sr), hasraw)
}

/// Seeds pure, unmutated, uncaptured functions whose return types match their bodies into the totality worklist,
/// reusing precomputed `mres-tbl` entries when available.
pub fn xa_o2_total_seed_cands_with(names: Val, funs: Val, fncaps: Val, globs: Val, tfn: Val, ftypes: Val, stypes: Val, mres_tbl: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(names);
        if (xa_o2_funs_pure_raw_p(fn_, funs, fncaps, globs, tfn)).is_none() {
            xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
        } else {
            let frec = xa_sb_get_val(fn_, funs);
            let params = nth(2, frec);
            let body = nth(3, frec);
            if xa_asm_proper_list_p(body).is_none() {
                xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
            } else {
                let mhit = xa_sb_get_val(fn_, mres_tbl);
                let mres = (if (!mhit.is_none()) { mhit } else { xa_analyze_fn_body_with(params, body) });
                if ((!head(mres).is_none()) || (!((nth(1, mres)).is_none())) || (!((nth(2, mres)).is_none()))) {
                    xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
                } else {
                    let fhit = xa_sb_get_val(fn_, ftypes);
                    let ptypes = (if fhit.is_none() { None } else { head(fhit) });
                    let rtype = (if fhit.is_none() { 0 } else { tail(fhit) });
                    let tenv0 = xa_typ_env_bind_params(params, ptypes, None);
                    let retok = if (rtype.is_none() || (rtype == 0) || (rtype == "bool")) {
                        true
                    } else {
                        (xa_typ_infer_val(
                            xa_typ_last_expr(body),
                            tenv0,
                            vec![fn_, ftypes, stypes, nth(2, mres), sym("sound"), funs]
                        ) == rtype)
                    };
                    if retok.is_none() {
                        xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
                    } else {
                        let lex0 = xa_sym_set_add_list(params, None);
                        let allowbig = xa_o2_raw_i64_ctor_body_p(fn_, body, vec![ftypes, stypes]);
                        let sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, None, None);
                        xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, cons(vec![fn_, body, lex0, tenv0, sfenv0, rtype], acc))
                    }
                }
            }
        }
    }
}

/// Build a lookup set of all candidate function names for monotonic upper-bound filtering before least-fixpoint iteration.
pub fn xa_o2_total_candset_loop(cands: Val, acc: Val) -> Val {
    if cands.is_none() {
        acc
    } else {
        xa_o2_total_candset_loop(tail(cands), xa_sb_put(nth(0, head(cands)), true, acc))
    }
}

/// Test whether one totality candidate is trap-free (and strict-fixnum if returning `i64`) under `tset`.
pub fn xa_o2_total_cand_ok_p(it: Val, tset: Val, funs: Val, ftypes: Val, stypes: Val, globs: Val) -> Val {
    let fn_ = nth(0, it);
    let body = nth(1, it);
    let lex0 = nth(2, it);
    let tenv0 = nth(3, it);
    let sfenv0 = nth(4, it);
    let rtype = nth(5, it);
    let tstate = vec![fn_, ftypes, stypes, None, sym("sound"), funs];
    if al_truthy(&(xa_o2_tf_loop(
            xa_o2_tf_push_xs(body, lex0, tenv0, sfenv0, None),
            tset,
            tstate,
            funs,
            ftypes,
            stypes,
            globs,
            None
        ))) {
        if (!(rtype == 1)) {
            true
        } else {
            xa_o2_strict_fixnum_p(xa_typ_last_expr(body), sfenv0, lex0, tenv0, tstate, tset, globs)
        }
    } else {
        None
    }
}

/// Single-pass monotonic upper-bound pre-filter: excludes self-calls (via `tstate` `curfn`) and drops every
/// permanently-trapping or self-recursive candidate in one walk instead of up to 8 fixpoint rounds.
pub fn xa_o2_total_prefilter(cands: Val, candset: Val, funs: Val, ftypes: Val, stypes: Val, globs: Val, acc: Val) -> Val {
    if cands.is_none() {
        reverse(acc)
    } else {
        let it = head(cands);
        if al_truthy(&(xa_o2_total_cand_ok_p(it, candset, funs, ftypes, stypes, globs))) {
            xa_o2_total_prefilter(tail(cands), candset, funs, ftypes, stypes, globs, cons(it, acc))
        } else {
            xa_o2_total_prefilter(tail(cands), candset, funs, ftypes, stypes, globs, acc)
        }
    }
}

/// Promotes candidate functions whose bodies are provably trap-free (and strict-fixnum if returning `i64`)
/// into `totaltbl`.
pub fn xa_o2_total_round_step(todo: Val, curset: Val, funs: Val, ftypes: Val, stypes: Val, globs: Val, nextset: Val, remcands: Val, changed: Val) -> Val {
    if todo.is_none() {
        vec![changed, nextset, reverse(remcands)]
    } else {
        let it = head(todo);
        let fn_ = nth(0, it);
        if al_truthy(&(xa_o2_total_cand_ok_p(it, curset, funs, ftypes, stypes, globs))) {
            xa_o2_total_round_step(tail(todo), curset, funs, ftypes, stypes, globs, xa_sb_put(fn_, true, nextset), remcands, true)
        } else {
            xa_o2_total_round_step(tail(todo), curset, funs, ftypes, stypes, globs, nextset, cons(it, remcands), changed)
        }
    }
}

/// Least-fixpoint loop (up to 8 rounds) growing the set of inter-procedurally total, trap-free pure functions.
pub fn xa_o2_total_rounds(todo: Val, curset: Val, round: Val, funs: Val, ftypes: Val, stypes: Val, globs: Val) -> Val {
    if (todo.is_none() || (round >= 8)) {
        curset
    } else {
        let sr = xa_o2_total_round_step(todo, curset, funs, ftypes, stypes, globs, curset, None, None);
        if (nth(0, sr)).is_none() {
            nth(1, sr)
        } else {
            xa_o2_total_rounds(nth(2, sr), nth(1, sr), (round + 1), funs, ftypes, stypes, globs)
        }
    }
}

/// Top-level `-O2` totality analysis (`totaltbl`) using two-pass self-excluding monotonic upper-bound pre-filtering
/// before least-fixpoint rounds.
pub fn xa_o2_compute_totaltbl_with(mod_: Val, mres_tbl: Val) -> Val {
    let names = xa_cmod_xcmfunord(mod_);
    let funs = xa_cmod_xcmfuns(mod_);
    let globs = xa_cmod_xcmglobs(mod_);
    let tt = xa_cmod_typtbl(mod_);
    let ftypes = (if tt.is_none() { None } else { head(tt) });
    let stypes = (if tt.is_none() { None } else { head(tail(tt)) });
    let cands = xa_o2_total_seed_cands_with(names, funs, xa_cmod_fncaps(mod_), globs, xa_cmod_trace_fn(mod_), ftypes, stypes, mres_tbl, None);
    if cands.is_none() {
        None
    } else {
        let candset = xa_o2_total_candset_loop(cands, None);
        let viable1 = xa_o2_total_prefilter(cands, candset, funs, ftypes, stypes, globs, None);
        if viable1.is_none() {
            None
        } else {
            let candset2 = xa_o2_total_candset_loop(viable1, None);
            let viable2 = xa_o2_total_prefilter(viable1, candset2, funs, ftypes, stypes, globs, None);
            if viable2.is_none() {
                None
            } else {
                xa_o2_total_rounds(viable2, None, 0, funs, ftypes, stypes, globs)
            }
        }
    }
}

/// True iff no declared parameter type in `ptypes` carries a runtime guard: absent or `0` is `any`, and `bool`
/// accepts every value, so the compiled entry checks nothing.
pub fn xa_o2_ptypes_guard_free_p(ptypes: Val) -> Val {
    if ptypes.is_none() {
        true
    } else if (head(ptypes).is_none() || (head(ptypes) == 0) || (head(ptypes) == "bool")) {
        xa_o2_ptypes_guard_free_p(tail(ptypes))
    } else {
        None
    }
}

/// Restricts `totaltbl` to callees whose declared parameters carry no runtime guard. A `--no-typecheck` rewriter
/// runs without a type table, so it cannot match call arguments against parameter guards that every compiled
/// build still emits; a call to a guarded total function stays (its guard may trap) instead of being dropped.
pub fn xa_o2_total_guard_free(names: Val, totaltbl: Val, ftypes: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        let fhit = xa_sb_get_val(fn_, ftypes);
        let keep = if al_truthy(&(xa_sb_has_p(fn_, totaltbl))) {
            xa_o2_ptypes_guard_free_p((if fhit.is_none() { None } else { head(fhit) }))
        } else {
            None
        };
        xa_o2_total_guard_free(tail(names), totaltbl, ftypes, (if al_truthy(&(keep)) { xa_sb_put(fn_, true, acc) } else { acc }))
    }
}

/// Recognizes indexed container types (`str`, `vec`, typed numeric vecs, `slice`) tracked by `-O2`
/// bounds-check elimination.
pub fn xa_o2_bce_ctr_typ_p(tp: Val) -> Val {
    (
        (tp == "str") ||
        (
            (tp == "vec") ||
            (
                (tp == "i64-vec") ||
                (
                    (tp == "f64-vec") ||
                    ((tp == "f32-vec") || ((tp == "i32-vec") || ((tp == "u8-vec") || (tp == "slice"))))
                )
            )
        )
    )
}

/// Maps each length builtin to the container type whose length it returns (`"any"` for polymorphic `len`).
pub fn xa_o2_bce_len_op_typ(hn: Val) -> Val {
    if (hn == "len") {
        "any"
    } else if (hn == "string-length") {
        "str"
    } else if (hn == "vec-len") {
        "vec"
    } else if (hn == "i64-vec-len") {
        "i64-vec"
    } else if (hn == "f64-vec-len") {
        "f64-vec"
    } else if (hn == "f32-vec-len") {
        "f32-vec"
    } else if (hn == "i32-vec-len") {
        "i32-vec"
    } else if (hn == "u8-vec-len") {
        "u8-vec"
    } else if (hn == "slice-len") {
        "slice"
    } else {
        None
    }
}

/// Identifies length builtins (`*-len`, `string-length`, `map-len`) whose result is guaranteed `>= 0`.
pub fn xa_o2_bce_ge0_len_op_p(hn: Val) -> Val {
    ((!xa_o2_bce_len_op_typ(hn).is_none()) || (hn == "map-len"))
}

/// Verifies a builtin name is shadowed by neither local binders nor user function definitions during BCE.
pub fn xa_o2_bce_unshad_bi_p(hn: Val, shad: Val, funs: Val) -> Val {
    ((xa_sb_has_p(hn, shad)).is_none() && (xa_sb_has_p(hn, funs)).is_none())
}

/// Tests whether an AVL map entry exists and stores a non-nil boolean fact.
pub fn xa_o2_bce_avl_true(nm: Val, set_2: Val) -> Val {
    (!((xa_sb_get_val(nm, set_2)).is_none()))
}

/// Removes a key from a BCE fact map if present and collapses an empty result back to `nil` to keep empty tables canonical.
pub fn xa_o2_bce_del_key(m: Val, nm: Val) -> Val {
    if m.is_none() {
        None
    } else if m.contains_key(nm) {
        let m2 = map_del(m, nm);
        if (m2.len() == 0) {
            None
        } else {
            m2
        }
    } else {
        m
    }
}

/// Extracts the shadowed-names AVL set from slot 0 of a BCE refinement environment (`benv`).
pub fn xa_o2_bce_env_shad(benv: Val) -> Val {
    nth(0, benv)
}

/// Extracts the local gradual type environment from slot 1 of a BCE environment (`benv`).
pub fn xa_o2_bce_env_tenv(benv: Val) -> Val {
    nth(1, benv)
}

/// Extracts the proven non-negative (`>= 0`) variable set from slot 2 of a BCE environment (`benv`).
pub fn xa_o2_bce_env_ge0(benv: Val) -> Val {
    nth(2, benv)
}

/// Extracts the `var <= (len ctr)` relation map from slot 3 of a BCE environment (`benv`).
pub fn xa_o2_bce_env_lelen(benv: Val) -> Val {
    nth(3, benv)
}

/// Extracts the strict upper-bound (`var < bnd`) map from slot 4 of a BCE environment (`benv`).
pub fn xa_o2_bce_env_ltbnd(benv: Val) -> Val {
    nth(4, benv)
}

/// Extracts the proven constant upper-bound (`var <= k`) map from slot 5 of a BCE environment (`benv`).
pub fn xa_o2_bce_env_maxk(benv: Val) -> Val {
    nth(5, benv)
}

/// Constructs a 6-slot BCE path-refinement environment `(shad tenv ge0 lelen ltbnd maxk)`.
pub fn xa_o2_bce_env_mk(shad: Val, tenv: Val, ge0: Val, lelen: Val, ltbnd: Val, maxk: Val) -> Val {
    vec![shad, tenv, ge0, lelen, ltbnd, maxk]
}

/// Maps container type predicates (`stringp`, `vecp`, `*-vecp`, `slicep`) to the container type they refine
/// on true paths.
pub fn xa_o2_bce_pred_typ(hn: Val) -> Val {
    if (hn == "stringp") {
        "str"
    } else if (hn == "vecp") {
        "vec"
    } else if (hn == "i64-vecp") {
        "i64-vec"
    } else if (hn == "f64p") {
        "f64"
    } else if (hn == "f64-vecp") {
        "f64-vec"
    } else if (hn == "f32-vecp") {
        "f32-vec"
    } else if (hn == "i32-vecp") {
        "i32-vec"
    } else if (hn == "u8-vecp") {
        "u8-vec"
    } else if (hn == "slicep") {
        "slice"
    } else {
        None
    }
}

/// Records a strict upper-bound relation `nm < bnd` (`('var . v)` or `('len . ctr)`) in `ltbnd`.
pub fn xa_o2_bce_add_ltbnd(nm: Val, bnd: Val, ltbnd: Val) -> Val {
    let cur = xa_sb_get_val(nm, ltbnd);
    xa_avl_put(nm, cons(bnd, cur), ltbnd)
}

/// Records that integer variable `nm <= (len vk)` in `lelen`, deduplicating container names.
pub fn xa_o2_bce_add_lelen(nm: Val, vk: Val, lelen: Val) -> Val {
    let cur = xa_sb_get_val(nm, lelen);
    if al_truthy(&(xa_str_in_list_p(vk, cur))) {
        lelen
    } else {
        xa_avl_put(nm, cons(vk, cur), lelen)
    }
}

/// Tightens a variable's proven constant upper bound `nm <= k` in `maxk` when `k` is within safe fixnum limits.
pub fn xa_o2_bce_add_maxk(nm: Val, k: Val, maxk: Val) -> Val {
    if (numberp(k).is_none() || (k < -1048576) || (k > 1000000000)) {
        maxk
    } else {
        let v = xa_sb_get_val(nm, maxk);
        if ((!v.is_none()) && numberp(v) && (v <= k)) {
            maxk
        } else {
            xa_avl_put(nm, k, maxk)
        }
    }
}

/// Normalizes comparison ops (`<`, `<=`, `>`, `>=`, `=`, and `fx*` variants) under branch truth polarity `wt`.
pub fn xa_o2_bce_cmp_op(hn: Val, wt: Val) -> Val {
    if ((hn == "fx<") || (hn == "<")) {
        if al_truthy(&(wt)) {
            sym("lt")
        } else {
            sym("ge")
        }
    } else if ((hn == "fx<=") || (hn == "<=")) {
        if al_truthy(&(wt)) {
            sym("le")
        } else {
            sym("gt")
        }
    } else if ((hn == "fx>") || (hn == ">")) {
        if al_truthy(&(wt)) {
            sym("gt")
        } else {
            sym("le")
        }
    } else if ((hn == "fx>=") || (hn == ">=")) {
        if al_truthy(&(wt)) {
            sym("ge")
        } else {
            sym("lt")
        }
    } else if (al_truthy(&(wt)) && ((hn == "fx=") || (hn == "="))) {
        sym("eq")
    } else {
        None
    }
}

/// Tests whether a comparison builtin is a fixnum-only `fx*` comparison (which also refines operands to `i64`).
pub fn xa_o2_bce_fx_cmp_op_p(hn: Val) -> Val {
    ((hn == "fx<") || ((hn == "fx<=") || ((hn == "fx>") || ((hn == "fx>=") || (hn == "fx=")))))
}

/// Checks whether a variable is already proven to be a fixnum (via `tenv=1` or membership in `ge0`).
pub fn xa_o2_bce_known_fix_p(nm: Val, benv: Val) -> Val {
    if (xa_typ_env_get(nm, xa_o2_bce_env_tenv(benv)) == 1) {
        true
    } else {
        xa_o2_bce_avl_true(nm, xa_o2_bce_env_ge0(benv))
    }
}

/// Recognizes an unshadowed `(<len-op> ctr)` call on an unmutated variable and returns `(ctr-type . var-name)`.
pub fn xa_o2_bce_len_call_var(expr: Val, shad: Val, funs: Val, mset: Val) -> Val {
    if (pairp(expr) && symbolp(head(expr)) && pairp(tail(expr)) && tail(tail(expr)).is_none()) {
        let hn = head(expr).to_string();
        let a0 = nth(1, expr);
        let ltp = xa_o2_bce_len_op_typ(hn);
        if ((!ltp.is_none()) &&
            al_truthy(&(xa_o2_bce_unshad_bi_p(hn, shad, funs))) &&
            symbolp(a0) &&
            (!(a0.to_string() == "t")) &&
            (!(a0.to_string() == "nil")) &&
            (xa_sb_has_p(a0.to_string(), mset)).is_none()) {
            cons(ltp, a0.to_string())
        } else {
            None
        }
    } else {
        None
    }
}

/// Path-refines `benv` from an `e1 < e2` or `e1 <= e2` fact (deriving `ge0`, `maxk`, `lelen`, and `ltbnd`
/// including `len - k`).
pub fn xa_o2_bce_narrow_cmp_lt(cop: Val, isfx: Val, e1: Val, e2: Val, benv: Val, funs: Val, mset: Val) -> Val {
    let shad = xa_o2_bce_env_shad(benv);
    let tenv = xa_o2_bce_env_tenv(benv);
    let ge0 = xa_o2_bce_env_ge0(benv);
    let lelen = xa_o2_bce_env_lelen(benv);
    let ltbnd = xa_o2_bce_env_ltbnd(benv);
    let maxk = xa_o2_bce_env_maxk(benv);
    if (numberp(e1) && al_truthy(&(xa_fixnum_fits(e1)))) {
        if (symbolp(e2) && (xa_sb_has_p(e2.to_string(), mset)).is_none()) {
            let nm2 = e2.to_string();
            let ntenv2 = (if al_truthy(&(isfx)) { xa_avl_put(nm2, 1, tenv) } else { tenv });
            let nge2 = if ((al_truthy(&(isfx)) || al_truthy(&(xa_o2_bce_known_fix_p(nm2, benv)))) &&
                    ((al_eq(cop, sym("lt")) && (e1 >= -1)) || (al_eq(cop, sym("le")) && (e1 >= 0)))) {
                xa_avl_put(nm2, true, ge0)
            } else {
                ge0
            };
            xa_o2_bce_env_mk(shad, ntenv2, nge2, lelen, ltbnd, maxk)
        } else {
            benv
        }
    } else if (symbolp(e1).is_none() || (!((xa_sb_has_p(e1.to_string(), mset)).is_none()))) {
        benv
    } else {
        let nm = e1.to_string();
        let ntenv = (if al_truthy(&(isfx)) { xa_avl_put(nm, 1, tenv) } else { tenv });
        let isfix = (if al_truthy(&(isfx)) { isfx } else { xa_o2_bce_known_fix_p(nm, benv) });
        if (numberp(e2) && al_truthy(&(xa_fixnum_fits(e2)))) {
            let ub = (if al_eq(cop, sym("lt")) { (e2 - 1) } else { e2 });
            xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, (if al_truthy(&(isfix)) { xa_o2_bce_add_maxk(nm, ub, maxk) } else { maxk }))
        } else if symbolp(e2) {
            let nltb = if (xa_sb_has_p(e2.to_string(), mset)).is_none() {
                xa_o2_bce_add_ltbnd(nm, cons(sym("var"), e2.to_string()), ltbnd)
            } else {
                ltbnd
            };
            xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, nltb, maxk)
        } else {
            let lc = xa_o2_bce_len_call_var(e2, shad, funs, mset);
            if (!lc.is_none()) {
                let nlel = (if al_truthy(&(isfix)) { xa_o2_bce_add_lelen(nm, tail(lc), lelen) } else { lelen });
                xa_o2_bce_env_mk(shad, ntenv, ge0, nlel, xa_o2_bce_add_ltbnd(nm, cons(sym("len"), tail(lc)), ltbnd), maxk)
            } else if (pairp(e2) && symbolp(head(e2)) && (xa_list_len(tail(e2)) == 2)) {
                let rhn = head(e2).to_string();
                if (((rhn == "fx-") || (rhn == "-")) && al_truthy(&(xa_o2_bce_unshad_bi_p(rhn, shad, funs)))) {
                    let ra0 = nth(1, e2);
                    let rk = nth(2, e2);
                    if (numberp(rk) && (rk >= 0) && al_truthy(&(xa_fixnum_fits(rk)))) {
                        let rlc = xa_o2_bce_len_call_var(ra0, shad, funs, mset);
                        if (!rlc.is_none()) {
                            let nlel = (if al_truthy(&(isfix)) { xa_o2_bce_add_lelen(nm, tail(rlc), lelen) } else { lelen });
                            xa_o2_bce_env_mk(shad, ntenv, ge0, nlel, xa_o2_bce_add_ltbnd(nm, cons(sym("len"), tail(rlc)), ltbnd), maxk)
                        } else if (symbolp(ra0) &&
                            (xa_sb_has_p(ra0.to_string(), mset)).is_none() &&
                            al_truthy(&(xa_o2_bce_avl_true(ra0.to_string(), ge0)))) {
                            xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, xa_o2_bce_add_ltbnd(nm, cons(sym("var"), ra0.to_string()), ltbnd), maxk)
                        } else {
                            xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)
                        }
                    } else {
                        xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)
                    }
                } else {
                    xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)
                }
            } else {
                xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)
            }
        }
    }
}

/// Path-refines `benv` from an `e1 = e2` equality against a non-negative constant or container `(len ctr)`.
pub fn xa_o2_bce_narrow_cmp_eq(isfx: Val, e1: Val, e2: Val, benv: Val, funs: Val, mset: Val) -> Val {
    let shad = xa_o2_bce_env_shad(benv);
    let tenv = xa_o2_bce_env_tenv(benv);
    let ge0 = xa_o2_bce_env_ge0(benv);
    let lelen = xa_o2_bce_env_lelen(benv);
    let maxk = xa_o2_bce_env_maxk(benv);
    if (symbolp(e1) &&
        (xa_sb_has_p(e1.to_string(), mset)).is_none() &&
        numberp(e2) &&
        (e2 >= 0) &&
        al_truthy(&(xa_fixnum_fits(e2)))) {
        let nm = e1.to_string();
        let ntenv = (if al_truthy(&(isfx)) { xa_avl_put(nm, 1, tenv) } else { tenv });
        if (al_truthy(&(isfx)) || al_truthy(&(xa_o2_bce_known_fix_p(nm, benv)))) {
            xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, true, ge0), lelen, xa_o2_bce_env_ltbnd(benv), xa_o2_bce_add_maxk(nm, e2, maxk))
        } else {
            benv
        }
    } else if (symbolp(e2) &&
        (xa_sb_has_p(e2.to_string(), mset)).is_none() &&
        numberp(e1) &&
        (e1 >= 0) &&
        al_truthy(&(xa_fixnum_fits(e1)))) {
        let nm = e2.to_string();
        let ntenv = (if al_truthy(&(isfx)) { xa_avl_put(nm, 1, tenv) } else { tenv });
        if (al_truthy(&(isfx)) || al_truthy(&(xa_o2_bce_known_fix_p(nm, benv)))) {
            xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, true, ge0), lelen, xa_o2_bce_env_ltbnd(benv), xa_o2_bce_add_maxk(nm, e1, maxk))
        } else {
            benv
        }
    } else {
        let lc2 = if (symbolp(e1) && (xa_sb_has_p(e1.to_string(), mset)).is_none()) {
            xa_o2_bce_len_call_var(e2, shad, funs, mset)
        } else {
            None
        };
        if (!lc2.is_none()) {
            let nm = e1.to_string();
            let ntenv = (if al_truthy(&(isfx)) { xa_avl_put(nm, 1, tenv) } else { tenv });
            if (al_truthy(&(isfx)) || al_truthy(&(xa_o2_bce_known_fix_p(nm, benv)))) {
                xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, true, ge0), xa_o2_bce_add_lelen(nm, tail(lc2), lelen), xa_o2_bce_env_ltbnd(benv), maxk)
            } else {
                benv
            }
        } else {
            let lc1 = if (symbolp(e2) && (xa_sb_has_p(e2.to_string(), mset)).is_none()) {
                xa_o2_bce_len_call_var(e1, shad, funs, mset)
            } else {
                None
            };
            if (!lc1.is_none()) {
                let nm = e2.to_string();
                let ntenv = (if al_truthy(&(isfx)) { xa_avl_put(nm, 1, tenv) } else { tenv });
                if (al_truthy(&(isfx)) || al_truthy(&(xa_o2_bce_known_fix_p(nm, benv)))) {
                    xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, true, ge0), xa_o2_bce_add_lelen(nm, tail(lc1), lelen), xa_o2_bce_env_ltbnd(benv), maxk)
                } else {
                    benv
                }
            } else {
                benv
            }
        }
    }
}

/// Explicit-stack path-refiner propagating `and`/`or`/`not`, container predicates, and integer comparisons into `benv`.
pub fn xa_o2_bce_narrow_loop(wl: Val, benv: Val, funs: Val, mset: Val) -> Val {
    if wl.is_none() {
        benv
    } else {
        let it = head(wl);
        let rem = tail(wl);
        let e = head(it);
        let wt = tail(it);
        if (pairp(e).is_none() || symbolp(head(e)).is_none()) {
            xa_o2_bce_narrow_loop(rem, benv, funs, mset)
        } else {
            let hn = head(e).to_string();
            let args = tail(e);
            let shad = xa_o2_bce_env_shad(benv);
            if (al_truthy(&(wt)) && (hn == "and")) {
                xa_o2_bce_narrow_loop(xa_air_opt_kd_add_ref_aliases(reverse(args), true, rem), benv, funs, mset)
            } else if (wt.is_none() && (hn == "or")) {
                xa_o2_bce_narrow_loop(xa_air_opt_kd_add_ref_aliases(reverse(args), None, rem), benv, funs, mset)
            } else if (((hn == "not") || (hn == "null")) &&
                pairp(args) &&
                tail(args).is_none() &&
                al_truthy(&(xa_o2_bce_unshad_bi_p(hn, shad, funs)))) {
                xa_o2_bce_narrow_loop(cons(cons(head(args), wt.is_none()), rem), benv, funs, mset)
            } else if (xa_o2_bce_unshad_bi_p(hn, shad, funs)).is_none() {
                xa_o2_bce_narrow_loop(rem, benv, funs, mset)
            } else {
                let pt = if (al_truthy(&(wt)) && pairp(args) && tail(args).is_none()) {
                    xa_o2_bce_pred_typ(hn)
                } else {
                    None
                };
                if ((!pt.is_none()) &&
                    symbolp(head(args)) &&
                    (xa_sb_has_p(head(args).to_string(), mset)).is_none()) {
                    let nbenv = xa_o2_bce_env_mk(shad, xa_avl_put(head(args).to_string(), pt, xa_o2_bce_env_tenv(benv)), xa_o2_bce_env_ge0(benv), xa_o2_bce_env_lelen(benv), xa_o2_bce_env_ltbnd(benv), xa_o2_bce_env_maxk(benv));
                    xa_o2_bce_narrow_loop(rem, nbenv, funs, mset)
                } else if (xa_list_len(args) == 2) {
                    let cop = xa_o2_bce_cmp_op(hn, wt);
                    if cop.is_none() {
                        xa_o2_bce_narrow_loop(rem, benv, funs, mset)
                    } else {
                        let isfx = xa_o2_bce_fx_cmp_op_p(hn);
                        let nbenv = (if (al_eq(cop, sym("lt")) || al_eq(cop, sym("le"))) { xa_o2_bce_narrow_cmp_lt(cop, isfx, head(args), nth(1, args), benv, funs, mset) } else { (if al_eq(cop, sym("gt")) { xa_o2_bce_narrow_cmp_lt(sym("lt"), isfx, nth(1, args), head(args), benv, funs, mset) } else { (if al_eq(cop, sym("ge")) { xa_o2_bce_narrow_cmp_lt(sym("le"), isfx, nth(1, args), head(args), benv, funs, mset) } else { xa_o2_bce_narrow_cmp_eq(isfx, head(args), nth(1, args), benv, funs, mset) }) }) });
                        xa_o2_bce_narrow_loop(rem, nbenv, funs, mset)
                    }
                } else {
                    xa_o2_bce_narrow_loop(rem, benv, funs, mset)
                }
            }
        }
    }
}

/// Refines `benv` along the true (`wt=t`) or false (`wt=nil`) branch of a condition expression `tst`.
pub fn xa_o2_bce_narrow(tst: Val, wt: Val, benv: Val, funs: Val, mset: Val) -> Val {
    xa_o2_bce_narrow_loop(vec![cons(tst, wt)], benv, funs, mset)
}

/// Checks whether a variable has an upper bound (`lelen`, `maxk`, or `ltbnd`) preventing `i + k` fixnum overflow.
pub fn xa_o2_bce_var_bounded_p(nm: Val, benv: Val) -> Val {
    if (al_truthy(&(xa_o2_bce_avl_true(nm, xa_o2_bce_env_lelen(benv)))) ||
        al_truthy(&(xa_o2_bce_avl_true(nm, xa_o2_bce_env_maxk(benv))))) {
        true
    } else {
        let hit = xa_avl_get(nm, xa_o2_bce_env_ltbnd(benv));
        if (hit.is_none() || tail(hit).is_none()) {
            None
        } else {
            xa_o2_bce_ltbnd_bounded_p(tail(hit), benv)
        }
    }
}

/// Checks whether any `ltbnd` target of a variable is a container length or itself upper-bounded in `lelen`/`maxk`.
pub fn xa_o2_bce_ltbnd_bounded_p(bnds: Val, benv: Val) -> Val {
    if bnds.is_none() {
        None
    } else {
        let b = head(bnds);
        if al_eq(head(b), sym("len")) {
            true
        } else {
            let bnm = tail(b);
            if (al_truthy(&(xa_o2_bce_avl_true(bnm, xa_o2_bce_env_lelen(benv)))) ||
                al_truthy(&(xa_o2_bce_avl_true(bnm, xa_o2_bce_env_maxk(benv))))) {
                true
            } else {
                xa_o2_bce_ltbnd_bounded_p(tail(bnds), benv)
            }
        }
    }
}

/// Checks whether an operand is bounded above (safe fixnum constant, bounded variable, or length call) so `+
/// k` cannot overflow.
pub fn xa_o2_bce_expr_bounded_p(expr: Val, benv: Val, funs: Val, mset: Val) -> Val {
    if numberp(expr) {
        (if al_truthy(&(xa_fixnum_fits(expr))) { (expr <= 1000000000000) } else { None })
    } else if symbolp(expr) {
        xa_o2_bce_var_bounded_p(expr.to_string(), benv)
    } else if (pairp(expr) && symbolp(head(expr)) && pairp(tail(expr)) && tail(tail(expr)).is_none()) {
        let hn = head(expr).to_string();
        if al_truthy(&(xa_o2_bce_ge0_len_op_p(hn))) {
            xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs)
        } else {
            None
        }
    } else {
        None
    }
}

/// Proves `(+ a k) >= 0` without fixnum overflow when `a` is non-negative/bounded and `0 <= k <= 1024`.
pub fn xa_o2_bce_add_ge0_pair_p(a: Val, k: Val, benv: Val, funs: Val, mset: Val) -> Val {
    if (numberp(k).is_none() || (k < 0) || xa_fixnum_fits(k).is_none()) {
        None
    } else if numberp(a) {
        if (a >= 0) {
            if al_truthy(&(xa_fixnum_fits(a))) {
                {
                    let s = (a + k);
                    (if (s >= 0) { xa_fixnum_fits(s) } else { None })
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        if (k <= 1024) {
            if al_truthy(&(xa_o2_bce_expr_bounded_p(a, benv, funs, mset))) {
                (if symbolp(a) { xa_o2_bce_avl_true(a.to_string(), xa_o2_bce_env_ge0(benv)) } else { pairp(a) })
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Proves an argument expression is statically `>= 0` (non-negative constant, `ge0` var, length call, or
/// bounded `a + k`).
pub fn xa_o2_bce_arg_ge0_p(expr: Val, benv: Val, funs: Val, mset: Val) -> Val {
    if numberp(expr) {
        (if (expr >= 0) { xa_fixnum_fits(expr) } else { None })
    } else if symbolp(expr) {
        xa_o2_bce_avl_true(expr.to_string(), xa_o2_bce_env_ge0(benv))
    } else if (pairp(expr).is_none() || symbolp(head(expr)).is_none()) {
        None
    } else {
        let hn = head(expr).to_string();
        let args = tail(expr);
        let argc = xa_list_len(args);
        if (xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs)).is_none() {
            None
        } else if (argc == 1) {
            xa_o2_bce_ge0_len_op_p(hn)
        } else if ((argc == 2) && ((hn == "fx+") || (hn == "+"))) {
            al_or(
                xa_o2_bce_add_ge0_pair_p(head(args), nth(1, args), benv, funs, mset),
                || xa_o2_bce_add_ge0_pair_p(nth(1, args), head(args), benv, funs, mset)
            )
        } else {
            None
        }
    }
}

/// Collects `(ctr-type . ctr-var)` pairs proving `expr <= (len ctr)` (handling `(len v)`, `lelen` vars, and `x - c`).
pub fn xa_o2_bce_expr_lelen_pairs(expr: Val, benv: Val, funs: Val, mset: Val) -> Val {
    let lc = xa_o2_bce_len_call_var(expr, xa_o2_bce_env_shad(benv), funs, mset);
    if (!lc.is_none()) {
        vec![lc]
    } else if symbolp(expr) {
        let hit = xa_avl_get(expr.to_string(), xa_o2_bce_env_lelen(benv));
        if hit.is_none() {
            None
        } else {
            xa_o2_bce_wrap_any_vars(tail(hit), None)
        }
    } else if (pairp(expr) && symbolp(head(expr)) && (xa_list_len(tail(expr)) == 2)) {
        let hn = head(expr).to_string();
        if (((hn == "fx-") || (hn == "-")) &&
            al_truthy(&(xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs)))) {
            let c = nth(2, expr);
            if (numberp(c) && (c >= 0) && (c <= 1024)) {
                let a0 = nth(1, expr);
                let lc0 = xa_o2_bce_len_call_var(a0, xa_o2_bce_env_shad(benv), funs, mset);
                if (!lc0.is_none()) {
                    vec![lc0]
                } else if symbolp(a0) {
                    let hit = xa_avl_get(a0.to_string(), xa_o2_bce_env_lelen(benv));
                    if ((!hit.is_none()) && al_truthy(&(xa_o2_bce_avl_true(a0.to_string(), xa_o2_bce_env_ge0(benv))))) {
                        xa_o2_bce_wrap_any_vars(tail(hit), None)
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

/// Wraps bare container variable names as `("any" . var)` pairs for uniform `lelen` matching.
pub fn xa_o2_bce_wrap_any_vars(vs: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        xa_o2_bce_wrap_any_vars(tail(vs), cons(cons("any", head(vs)), acc))
    }
}

/// Verifies an argument's `lelen` proof matches container argument `vnm` and confirms `vnm` has a valid
/// indexed container type.
pub fn xa_o2_bce_lelen_match_vk_p(pairs: Val, vnm: Val, pt_k: Val, tenv: Val) -> Val {
    if pairs.is_none() {
        None
    } else {
        let p = head(pairs);
        let ltp = head(p);
        let lvn = tail(p);
        if (lvn == vnm) {
            if al_truthy(&(xa_o2_bce_ctr_typ_p(pt_k))) {
                true
            } else if ((!(ltp == "any")) && al_truthy(&(xa_o2_bce_ctr_typ_p(ltp)))) {
                true
            } else {
                let thit = xa_avl_get(vnm, tenv);
                (if (!thit.is_none()) { xa_o2_bce_ctr_typ_p(tail(thit)) } else { None })
            }
        } else {
            xa_o2_bce_lelen_match_vk_p(tail(pairs), vnm, pt_k, tenv)
        }
    }
}

/// Builds an AVL set of shadowed variable names to purge stale relational BCE facts.
pub fn xa_o2_bce_names_to_set(names: Val, acc: Val) -> Val {
    if (names.is_none() || pairp(names).is_none()) {
        acc
    } else {
        let x = head(names);
        let nacc = (if symbolp(x) { xa_avl_put(x.to_string(), true, acc) } else { (if stringp(x) { xa_avl_put(x, true, acc) } else { acc }) });
        xa_o2_bce_names_to_set(tail(names), nacc)
    }
}

/// Removes shadowed container variable names from one variable's `lelen` target list.
pub fn xa_o2_bce_filter_lelen_vals(vs: Val, badset: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else {
        let v = head(vs);
        xa_o2_bce_filter_lelen_vals(tail(vs), badset, (if (xa_sb_has_p(v, badset)).is_none() { cons(v, acc) } else { acc }))
    }
}

/// Removes bounds referencing shadowed variables from one variable's `ltbnd` target list.
pub fn xa_o2_bce_filter_ltbnd_vals(bs: Val, badset: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let b = head(bs);
        xa_o2_bce_filter_ltbnd_vals(tail(bs), badset, (if (xa_sb_has_p(tail(b), badset)).is_none() { cons(b, acc) } else { acc }))
    }
}

/// Prunes invalidated variables from each key's `ltbnd` or `lelen` fact list in a BCE map, dropping keys whose entries empty out.
pub fn xa_o2_bce_purge_keys(ks: Val, tr: Val, islt: Val, badset: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let val = tr.get(k);
        if val.is_none() {
            xa_o2_bce_purge_keys(tail(ks), tr, islt, badset, acc)
        } else {
            let fval = if al_truthy(&(islt)) {
                xa_o2_bce_filter_ltbnd_vals(val, badset, None)
            } else {
                xa_o2_bce_filter_lelen_vals(val, badset, None)
            };
            let nacc = (if (fval == val) { acc } else { (if fval.is_none() { xa_o2_bce_del_key(acc, k) } else { xa_avl_put(k, fval, acc) }) });
            xa_o2_bce_purge_keys(tail(ks), tr, islt, badset, nacc)
        }
    }
}

/// Purges all relational `lelen`/`ltbnd` facts targeting any variable in `names` when those names are rebound.
pub fn xa_o2_bce_purge_targets_benv(names: Val, benv: Val) -> Val {
    let olel = xa_o2_bce_env_lelen(benv);
    let oltb = xa_o2_bce_env_ltbnd(benv);
    if (olel.is_none() && oltb.is_none()) {
        benv
    } else {
        let badset = xa_o2_bce_names_to_set(names, None);
        if badset.is_none() {
            benv
        } else {
            let nlel = if olel.is_none() {
                None
            } else {
                xa_o2_bce_purge_keys(map_keys(olel), olel, None, badset, olel)
            };
            let nltb = if oltb.is_none() {
                None
            } else {
                xa_o2_bce_purge_keys(map_keys(oltb), oltb, true, badset, oltb)
            };
            if (al_eq(nlel, olel) && al_eq(nltb, oltb)) {
                benv
            } else {
                xa_o2_bce_env_mk(xa_o2_bce_env_shad(benv), xa_o2_bce_env_tenv(benv), xa_o2_bce_env_ge0(benv), nlel, nltb, xa_o2_bce_env_maxk(benv))
            }
        }
    }
}

/// Clears all direct `tenv`/`ge0`/`lelen`/`ltbnd`/`maxk` facts for newly bound/shadowed variable names in `benv`.
pub fn xa_o2_bce_clear_names_benv(names: Val, benv: Val) -> Val {
    if (names.is_none() || pairp(names).is_none()) {
        benv
    } else {
        let x = head(names);
        let nm = (if symbolp(x) { x.to_string() } else { (if stringp(x) { x } else { None }) });
        if nm.is_none() {
            xa_o2_bce_clear_names_benv(tail(names), benv)
        } else {
            let nshad = xa_avl_put(nm, true, xa_o2_bce_env_shad(benv));
            let ntenv = xa_avl_put(nm, 0, xa_o2_bce_env_tenv(benv));
            let nge0 = xa_o2_bce_del_key(xa_o2_bce_env_ge0(benv), nm);
            let nlel = xa_o2_bce_del_key(xa_o2_bce_env_lelen(benv), nm);
            let nltb = xa_o2_bce_del_key(xa_o2_bce_env_ltbnd(benv), nm);
            let nmx = xa_o2_bce_del_key(xa_o2_bce_env_maxk(benv), nm);
            xa_o2_bce_clear_names_benv(tail(names), xa_o2_bce_env_mk(nshad, ntenv, nge0, nlel, nltb, nmx))
        }
    }
}

/// Soundly updates `benv` on lexical rebinding by clearing direct facts and purging relational bounds on shadowed names.
pub fn xa_o2_bce_shadow_names_benv(names: Val, mset: Val, benv: Val) -> Val {
    xa_o2_bce_purge_targets_benv(names, xa_o2_bce_clear_names_benv(names, benv))
}

/// Propagates gradual type, `ge0`, `lelen`, `ltbnd`, and `maxk` facts from an unmutated `let`/`let*` RHS
/// into `cur-benv`.
pub fn xa_o2_bce_bind_one_fact(vn: Val, rhs: Val, outer_benv: Val, cur_benv: Val, tstate: Val, funs: Val, mset: Val) -> Val {
    if (!((xa_sb_has_p(vn, mset)).is_none())) {
        cur_benv
    } else {
        let rt = xa_typ_infer_val(rhs, xa_o2_bce_env_tenv(outer_benv), tstate);
        let ntenv = xa_avl_put(vn, rt, xa_o2_bce_env_tenv(cur_benv));
        let nge0 = if al_truthy(&(xa_o2_bce_arg_ge0_p(rhs, outer_benv, funs, mset))) {
            xa_avl_put(vn, true, xa_o2_bce_env_ge0(cur_benv))
        } else {
            xa_o2_bce_env_ge0(cur_benv)
        };
        let ps = xa_o2_bce_expr_lelen_pairs(rhs, outer_benv, funs, mset);
        let nlel = xa_o2_bce_add_lelen_list(vn, ps, xa_o2_bce_env_lelen(cur_benv));
        let nltb = if (symbolp(rhs) && (xa_sb_has_p(rhs.to_string(), mset)).is_none()) {
            {
                let rhit = xa_avl_get(rhs.to_string(), xa_o2_bce_env_ltbnd(outer_benv));
                if (rhit.is_none() || tail(rhit).is_none()) {
                    xa_o2_bce_env_ltbnd(cur_benv)
                } else {
                    xa_avl_put(vn, tail(rhit), xa_o2_bce_env_ltbnd(cur_benv))
                }
            }
        } else {
            xa_o2_bce_env_ltbnd(cur_benv)
        };
        let nmx = (if (numberp(rhs) && al_truthy(&(xa_fixnum_fits(rhs)))) { xa_o2_bce_add_maxk(vn, rhs, xa_o2_bce_env_maxk(cur_benv)) } else { (if (symbolp(rhs) && (xa_sb_has_p(rhs.to_string(), mset)).is_none()) { {
            let mhit = xa_avl_get(rhs.to_string(), xa_o2_bce_env_maxk(outer_benv));
            if ((!mhit.is_none()) && numberp(tail(mhit))) {
                xa_o2_bce_add_maxk(vn, tail(mhit), xa_o2_bce_env_maxk(cur_benv))
            } else {
                xa_o2_bce_env_maxk(cur_benv)
            }
        } } else { xa_o2_bce_env_maxk(cur_benv) }) });
        xa_o2_bce_env_mk(xa_o2_bce_env_shad(cur_benv), ntenv, nge0, nlel, nltb, nmx)
    }
}

/// Inserts every container variable from a list of `lelen` pairs into `vn`'s `lelen` entry.
pub fn xa_o2_bce_add_lelen_list(vn: Val, ps: Val, lelen: Val) -> Val {
    if ps.is_none() {
        lelen
    } else {
        xa_o2_bce_add_lelen_list(vn, tail(ps), xa_o2_bce_add_lelen(vn, tail(head(ps)), lelen))
    }
}

/// Counts occurrences of variable `nm` in a `let` binding list to guard against duplicate-binder unsoundness.
pub fn xa_o2_bce_count_bnd(bnds: Val, nm: Val, cnt: Val) -> Val {
    if bnds.is_none() {
        cnt
    } else if (xa_mac_bnd_var(head(bnds)).to_string() == nm) {
        xa_o2_bce_count_bnd(tail(bnds), nm, (cnt + 1))
    } else {
        xa_o2_bce_count_bnd(tail(bnds), nm, cnt)
    }
}

/// Propagates BCE facts across all non-duplicate parallel `let` bindings.
pub fn xa_o2_bce_bind_let_facts(bnds: Val, allb: Val, outer_benv: Val, cur_benv: Val, tstate: Val, funs: Val, mset: Val) -> Val {
    if bnds.is_none() {
        cur_benv
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || pairp(tail(b0)).is_none()) {
            xa_o2_bce_bind_let_facts(tail(bnds), allb, outer_benv, cur_benv, tstate, funs, mset)
        } else {
            let vn = xa_mac_bnd_var(b0).to_string();
            let nb = if (xa_o2_bce_count_bnd(allb, vn, 0) > 1) {
                cur_benv
            } else {
                xa_o2_bce_bind_one_fact(vn, nth(1, b0), outer_benv, cur_benv, tstate, funs, mset)
            };
            xa_o2_bce_bind_let_facts(tail(bnds), allb, outer_benv, nb, tstate, funs, mset)
        }
    }
}

/// Checks that a self-recursive call passes both bound parameter `j` and container parameter `k` unchanged
/// and unshadowed.
pub fn xa_o2_bce_self_pair_ok_p(args: Val, pnames: Val, j: Val, k: Val, pshad: Val) -> Val {
    let pnj = nth(j, pnames);
    let pnk = nth(k, pnames);
    let aj = nth(j, args);
    let ak = nth(k, args);
    (
        symbolp(aj) &&
        (
            (aj.to_string() == pnj) &&
            (
                (xa_sb_has_p(pnj, pshad)).is_none() &&
                (symbolp(ak) && ((ak.to_string() == pnk) && (xa_sb_has_p(pnk, pshad)).is_none()))
            )
        )
    )
}

/// Retains only `(j . k)` `lelen` candidate pairs that a self-recursive call preserves unchanged.
pub fn xa_o2_bce_self_filter_lelen(pairs: Val, args: Val, pnames: Val, pshad: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let pr = head(pairs);
        if al_truthy(&(xa_o2_bce_self_pair_ok_p(args, pnames, head(pr), tail(pr), pshad))) {
            xa_o2_bce_self_filter_lelen(tail(pairs), args, pnames, pshad, cons(pr, acc))
        } else {
            xa_o2_bce_self_filter_lelen(tail(pairs), args, pnames, pshad, acc)
        }
    }
}

/// Filters `(j . k)` `lelen` candidate pairs against an external call site's proven `arg_j <= (len arg_k)` facts.
pub fn xa_o2_bce_filter_ext_lelen(pairs: Val, args: Val, ptypes: Val, benv: Val, funs: Val, mset: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let pr = head(pairs);
        let j = head(pr);
        let k = tail(pr);
        let ak = nth(k, args);
        let ok = if symbolp(ak) {
            {
                let vnm = ak.to_string();
                if (!(vnm == "t")) {
                    if (!(vnm == "nil")) {
                        if (xa_sb_has_p(vnm, mset)).is_none() {
                            {
                                let ps = xa_o2_bce_expr_lelen_pairs(nth(j, args), benv, funs, mset);
                                let pt_k = (if ptypes.is_none() { 0 } else { nth(k, ptypes) });
                                xa_o2_bce_lelen_match_vk_p(ps, vnm, pt_k, xa_o2_bce_env_tenv(benv))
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
        if al_truthy(&(ok)) {
            xa_o2_bce_filter_ext_lelen(tail(pairs), args, ptypes, benv, funs, mset, cons(pr, acc))
        } else {
            xa_o2_bce_filter_ext_lelen(tail(pairs), args, ptypes, benv, funs, mset, acc)
        }
    }
}

/// Verifies an incremented loop index `i + k` is guarded by `i < (len ctr)` or `i < bound_j` for a proven `lelen` pair.
pub fn xa_o2_bce_self_lelen_ub_p(ltb: Val, pshad: Val, ge0: Val, lepairs: Val, pnames: Val) -> Val {
    if ltb.is_none() {
        None
    } else {
        let b = head(ltb);
        if al_eq(head(b), sym("len")) {
            if (al_truthy(&(xa_str_in_list_p(tail(b), pnames))) && (xa_sb_has_p(tail(b), pshad)).is_none()) {
                true
            } else {
                xa_o2_bce_self_lelen_ub_p(tail(ltb), pshad, ge0, lepairs, pnames)
            }
        } else {
            let bj = tail(b);
            if ((xa_sb_has_p(bj, pshad)).is_none() &&
                al_truthy(&(xa_o2_bce_avl_true(bj, ge0))) &&
                al_truthy(&(xa_o2_bce_has_pj_in_pairs_p(bj, pnames, lepairs)))) {
                true
            } else {
                xa_o2_bce_self_lelen_ub_p(tail(ltb), pshad, ge0, lepairs, pnames)
            }
        }
    }
}

/// Checks whether parameter name `pj` is the upper-bound variable of any active `(j . k)` `lelen` pair.
pub fn xa_o2_bce_has_pj_in_pairs_p(pj: Val, pnames: Val, lepairs: Val) -> Val {
    if lepairs.is_none() {
        None
    } else {
        let pr = head(lepairs);
        if (nth(head(pr), pnames) == pj) {
            true
        } else {
            xa_o2_bce_has_pj_in_pairs_p(pj, pnames, tail(lepairs))
        }
    }
}

/// Proves a self-recursive step `(fx+ i k)` (`1 <= k <= 1024`) stays `>= 0` without overflow because `i` is
/// `ge0` and upper-bounded (by a parameter's length, a bounded parameter, or a constant `maxk`).
pub fn xa_o2_bce_self_step_ge0_p(arg: Val, pn: Val, pshad: Val, benv: Val, lepairs: Val, funs: Val, pnames: Val) -> Val {
    if (pairp(arg).is_none() || symbolp(head(arg)).is_none()) {
        None
    } else {
        let hn = head(arg).to_string();
        let args = tail(arg);
        if ((!(xa_list_len(args) == 2)) ||
            (xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs)).is_none()) {
            None
        } else if ((hn == "fx+") || (hn == "+")) {
            let a0 = head(args);
            let a1 = nth(1, args);
            let k = (if (symbolp(a0) && (a0.to_string() == pn) && (xa_sb_has_p(pn, pshad)).is_none()) { a1 } else { (if (symbolp(a1) && (a1.to_string() == pn) && (xa_sb_has_p(pn, pshad)).is_none()) { a0 } else { None }) });
            if (numberp(k) && (k >= 1) && (k <= 1024)) {
                let lhit = xa_avl_get(pn, xa_o2_bce_env_ltbnd(benv));
                let ge0 = xa_o2_bce_env_ge0(benv);
                if al_truthy(&(xa_o2_bce_avl_true(pn, ge0))) {
                    al_or(
                        xa_o2_bce_avl_true(pn, xa_o2_bce_env_maxk(benv)),
                        || if (!lhit.is_none()) {
                            xa_o2_bce_self_lelen_ub_p(tail(lhit), pshad, ge0, lepairs, pnames)
                        } else {
                            None
                        }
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
    }
}

/// Intersects `ge0` parameter flags on a self-recursive call, allowing unchanged pass-through, `>= 0` const,
/// or guarded `i + k` steps. `ps` walks the parameter names in step with `flags` and `args`; `pnames` stays the
/// whole list, which the step bound check searches.
pub fn xa_o2_bce_merge_self_ge0(flags: Val, args: Val, ps: Val, pnames: Val, pshad: Val, benv: Val, lepairs: Val, funs: Val, acc: Val) -> Val {
    if flags.is_none() {
        reverse(acc)
    } else {
        let flg = head(flags);
        if (flg == 0) {
            xa_o2_bce_merge_self_ge0(tail(flags), tail(args), tail(ps), pnames, pshad, benv, lepairs, funs, cons(0, acc))
        } else {
            let a0 = head(args);
            let pn = head(ps);
            let ok = if (symbolp(a0) && (a0.to_string() == pn) && (xa_sb_has_p(pn, pshad)).is_none()) {
                true
            } else {
                al_or(
                    (if numberp(a0) { (if (a0 >= 0) { xa_fixnum_fits(a0) } else { None }) } else { None }),
                    || xa_o2_bce_self_step_ge0_p(a0, pn, pshad, benv, lepairs, funs, pnames)
                )
            };
            xa_o2_bce_merge_self_ge0(tail(flags), tail(args), tail(ps), pnames, pshad, benv, lepairs, funs, cons((if al_truthy(&(ok)) { 1 } else { 0 }), acc))
        }
    }
}

/// Intersects `ge0` parameter flags on an external call site using `xa-o2-bce-arg-ge0-p`.
pub fn xa_o2_bce_merge_ext_ge0(flags: Val, args: Val, benv: Val, funs: Val, mset: Val, acc: Val) -> Val {
    if flags.is_none() {
        reverse(acc)
    } else {
        let flg = head(flags);
        if (flg == 0) {
            xa_o2_bce_merge_ext_ge0(tail(flags), tail(args), benv, funs, mset, cons(0, acc))
        } else {
            let ok = xa_o2_bce_arg_ge0_p(head(args), benv, funs, mset);
            xa_o2_bce_merge_ext_ge0(tail(flags), tail(args), benv, funs, mset, cons((if al_truthy(&(ok)) { 1 } else { 0 }), acc))
        }
    }
}

/// Marks a function as escaped (first-class value or arity mismatch) in the BCE table, clearing all its
/// range invariants.
pub fn xa_o2_bce_mark_esc(nm: Val, tbl: Val) -> Val {
    let ent = xa_sb_get_val(nm, tbl);
    if ent.is_none() {
        tbl
    } else if al_truthy(&(nth(0, ent))) {
        tbl
    } else {
        xa_sb_put(nm, vec![true, nth(1, ent), None, None, None, None], tbl)
    }
}

/// Return true if every flag in a BCE `ge0` flag list is already `0`.
pub fn xa_o2_bce_flags_all_zero_p(fs: Val) -> Val {
    if fs.is_none() {
        true
    } else if (head(fs) == 1) {
        None
    } else {
        xa_o2_bce_flags_all_zero_p(tail(fs))
    }
}

/// Records a direct call site against the BCE table in `lelen`, `ge0`, or `both` mode for fixpoint convergence.
pub fn xa_o2_bce_record_call(hn: Val, args: Val, curfn: Val, mode: Val, benv: Val, pshad: Val, mset: Val, funs: Val, finfo: Val, tstate: Val, tbl: Val) -> Val {
    let ent = xa_sb_get_val(hn, tbl);
    if ent.is_none() {
        tbl
    } else if al_truthy(&(nth(0, ent))) {
        tbl
    } else {
        let frec = xa_sb_get_val(hn, funs);
        if (!(xa_list_len(args) == nth(1, frec))) {
            xa_o2_bce_mark_esc(hn, tbl)
        } else {
            let olel = nth(2, ent);
            let oge0 = nth(3, ent);
            let oseen = nth(1, ent);
            if (al_truthy(&(oseen)) &&
                olel.is_none() &&
                al_truthy(&(xa_o2_bce_flags_all_zero_p(oge0))) &&
                (nth(4, ent)).is_none() &&
                (nth(5, ent)).is_none()) {
                tbl
            } else {
                let fi = xa_sb_get_val(hn, finfo);
                let pnames = nth(0, fi);
                let ptypes = nth(1, fi);
                let rel = xa_o2_bce_rel_merge(hn, args, curfn, ent, pshad, mset, funs, finfo, tstate);
                if al_eq(mode, sym("both")) {
                    let nlel = (if olel.is_none() { None } else { (if (hn == curfn) { xa_o2_bce_self_filter_lelen(olel, args, pnames, pshad, None) } else { xa_o2_bce_filter_ext_lelen(olel, args, ptypes, benv, funs, mset, None) }) });
                    let nge0 = if (hn == curfn) {
                        xa_o2_bce_merge_self_ge0(oge0, args, pnames, pnames, pshad, benv, nlel, funs, None)
                    } else {
                        xa_o2_bce_merge_ext_ge0(oge0, args, benv, funs, mset, None)
                    };
                    let nseen = (if al_truthy(&(oseen)) { oseen } else { (!(hn == curfn)) });
                    xa_sb_put(hn, xa_append_fast(vec![None, nseen, nlel, nge0], rel), tbl)
                } else if al_eq(mode, sym("lelen")) {
                    let nlel = (if olel.is_none() { None } else { (if (hn == curfn) { xa_o2_bce_self_filter_lelen(olel, args, pnames, pshad, None) } else { xa_o2_bce_filter_ext_lelen(olel, args, ptypes, benv, funs, mset, None) }) });
                    let nseen = (if al_truthy(&(oseen)) { oseen } else { (!(hn == curfn)) });
                    xa_sb_put(hn, xa_append_fast(vec![None, nseen, nlel, oge0], rel), tbl)
                } else {
                    let nge0 = if (hn == curfn) {
                        xa_o2_bce_merge_self_ge0(oge0, args, pnames, pnames, pshad, benv, olel, funs, None)
                    } else {
                        xa_o2_bce_merge_ext_ge0(oge0, args, benv, funs, mset, None)
                    };
                    let nseen = (if al_truthy(&(oseen)) { oseen } else { (!(hn == curfn)) });
                    xa_sb_put(hn, xa_append_fast(vec![None, nseen, olel, nge0], rel), tbl)
                }
            }
        }
    }
}

/// Pushes `and`/`or` operands onto the BCE stack, refining `benv` across short-circuiting left-to-right conditions.
pub fn xa_o2_bce_push_andor(args: Val, isand: Val, benv: Val, pshad: Val, funs: Val, mset: Val, stk: Val) -> Val {
    if args.is_none() {
        stk
    } else if tail(args).is_none() {
        cons(vec![head(args), benv, pshad], stk)
    } else {
        let a0 = head(args);
        let nb = xa_o2_bce_narrow(a0, isand, benv, funs, mset);
        xa_o2_bce_push_andor(tail(args), isand, nb, pshad, funs, mset, cons(vec![a0, benv, pshad], stk))
    }
}

/// Pushes `cond` clauses onto the BCE stack, refining each body with its test true and later clauses with
/// earlier tests false.
pub fn xa_o2_bce_push_cond(cls: Val, benv: Val, pshad: Val, funs: Val, globs: Val, mset: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_o2_bce_push_cond(tail(cls), benv, pshad, funs, globs, mset, stk)
        } else {
            let tst = head(cl);
            let cbody = tail(cl);
            let isdef = xa_o2_tf_cond_kw_p(tst, xa_o2_bce_env_shad(benv), funs, globs);
            let tbenv = (if al_truthy(&(isdef)) { benv } else { xa_o2_bce_narrow(tst, true, benv, funs, mset) });
            let nbenv = if (al_truthy(&(isdef)) ||
                    al_truthy(&(xa_cond_is_default_p(tst, xa_avl_get("t", xa_o2_bce_env_shad(benv)))))) {
                benv
            } else {
                xa_o2_bce_narrow(tst, None, benv, funs, mset)
            };
            let s1 = xa_pure_push_items(cbody, tbenv, pshad, stk);
            let s2 = (if al_truthy(&(isdef)) { s1 } else { cons(vec![tst, benv, pshad], s1) });
            xa_o2_bce_push_cond(tail(cls), nbenv, pshad, funs, globs, mset, s2)
        }
    }
}

/// Pushes `case` clause bodies onto the BCE call-site scanner stack.
pub fn xa_o2_bce_push_case(cls: Val, benv: Val, pshad: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let s1 = (if pairp(cl) { xa_pure_push_items(tail(cl), benv, pshad, stk) } else { stk });
        xa_o2_bce_push_case(tail(cls), benv, pshad, s1)
    }
}

/// Sequentially pushes `let*` RHSs, shadowing and propagating BCE facts into each subsequent binding and body.
pub fn xa_o2_bce_push_letstar(bnds: Val, lbody: Val, benv: Val, pshad: Val, tstate: Val, funs: Val, mset: Val, stk: Val) -> Val {
    if bnds.is_none() {
        xa_pure_push_items(lbody, benv, pshad, stk)
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || pairp(tail(b0)).is_none() || symbolp(xa_mac_bnd_var(b0)).is_none()) {
            xa_o2_bce_push_letstar(tail(bnds), lbody, benv, pshad, tstate, funs, mset, stk)
        } else {
            let vsym = xa_mac_bnd_var(b0);
            let vn = vsym.to_string();
            let rhs = nth(1, b0);
            let s1 = cons(vec![rhs, benv, pshad], stk);
            let b1 = xa_o2_bce_shadow_names_benv(vec![vsym], mset, benv);
            let nb0 = xa_o2_bce_bind_one_fact(vn, rhs, benv, b1, tstate, funs, mset);
            let nb = xa_o2_bce_purge_targets_benv(vec![vn], nb0);
            xa_o2_bce_push_letstar(tail(bnds), lbody, nb, xa_avl_put(vn, true, pshad), tstate, funs, mset, s1)
        }
    }
}

/// Pushes only compound expressions and symbols present in `tbl` onto the BCE call-site scanner stack.
pub fn xa_o2_bce_push_list_tbl(xs: Val, benv: Val, pshad: Val, tbl: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        let x = head(xs);
        xa_o2_bce_push_list_tbl(tail(xs), benv, pshad, tbl, if (pairp(x) || (symbolp(x) && al_truthy(&(xa_sb_has_p(x.to_string(), tbl))))) {
            cons(vec![x, benv, pshad], stk)
        } else {
            stk
        })
    }
}

/// Explicit-stack BCE call-site scanner tracking flow-sensitive `>= 0` and `< (len c)` facts across `if`, `cond`,
/// `and`/`or`, `let`/`let*`, and `while`.
pub fn xa_o2_bce_scan_loop(stk: Val, curfn: Val, mode: Val, tstate: Val, funs: Val, globs: Val, mset: Val, finfo: Val, tbl: Val) -> Val {
    if stk.is_none() {
        tbl
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = nth(0, top);
        let benv = nth(1, top);
        let pshad = nth(2, top);
        let shad = xa_o2_bce_env_shad(benv);
        if symbolp(expr) {
            let nm = expr.to_string();
            if (al_truthy(&(xa_sb_has_p(nm, tbl))) && (xa_sb_has_p(nm, shad)).is_none()) {
                xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, xa_o2_bce_mark_esc(nm, tbl))
            } else {
                xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
            }
        } else if pairp(expr).is_none() {
            xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(expr, benv, pshad, tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                } else if __xar_case_k == sym("if") {
                    let argc = xa_list_len(args);
                    if ((argc < 2) || (argc > 3)) {
                        xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(args, benv, pshad, tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    } else {
                        let tst = head(args);
                        let s1 = if (argc == 3) {
                            {
                                let e2 = nth(2, args);
                                if (pairp(e2) || (symbolp(e2) && al_truthy(&(xa_sb_has_p(e2.to_string(), tbl))))) {
                                    cons(vec![e2, xa_o2_bce_narrow(tst, None, benv, funs, mset), pshad], rem)
                                } else {
                                    rem
                                }
                            }
                        } else {
                            rem
                        };
                        let e1 = nth(1, args);
                        let s2 = if (pairp(e1) || (symbolp(e1) && al_truthy(&(xa_sb_has_p(e1.to_string(), tbl))))) {
                            cons(vec![e1, xa_o2_bce_narrow(tst, true, benv, funs, mset), pshad], s1)
                        } else {
                            s1
                        };
                        xa_o2_bce_scan_loop(if (pairp(tst) || (symbolp(tst) && al_truthy(&(xa_sb_has_p(tst.to_string(), tbl))))) {
                            cons(vec![tst, benv, pshad], s2)
                        } else {
                            s2
                        }, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    }
                } else if __xar_case_k == sym("and") {
                    xa_o2_bce_scan_loop(xa_o2_bce_push_andor(args, true, benv, pshad, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                } else if __xar_case_k == sym("or") {
                    xa_o2_bce_scan_loop(xa_o2_bce_push_andor(args, None, benv, pshad, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                } else if __xar_case_k == sym("cond") {
                    xa_o2_bce_scan_loop(xa_o2_bce_push_cond(args, benv, pshad, funs, globs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                } else if __xar_case_k == sym("case") {
                    let s1 = if pairp(args) {
                        cons(vec![head(args), benv, pshad], xa_o2_bce_push_case(tail(args), benv, pshad, rem))
                    } else {
                        rem
                    };
                    xa_o2_bce_scan_loop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                } else if __xar_case_k == sym("let") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        xa_o2_sc_let_bnds_ok_p(head(args)).is_none()) {
                        xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    } else {
                        let bnds = head(args);
                        let bnames = xa_cap_let_names(bnds, None);
                        let b1 = xa_o2_bce_shadow_names_benv(bnames, mset, benv);
                        let nb0 = xa_o2_bce_bind_let_facts(bnds, bnds, benv, b1, tstate, funs, mset);
                        let nb = xa_o2_bce_purge_targets_benv(bnames, nb0);
                        let s1 = xa_o2_bce_push_list_tbl(tail(args), nb, xa_sym_set_add_list(bnames, pshad), tbl, rem);
                        xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(xa_o2_collect_rhss(bnds, None), benv, pshad, tbl, s1), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    }
                } else if __xar_case_k == sym("let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    } else {
                        xa_o2_bce_scan_loop(xa_o2_bce_push_letstar(head(args), tail(args), benv, pshad, tstate, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    }
                } else if __xar_case_k == sym("mv-let") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        xa_asm_proper_list_p(head(args)).is_none() ||
                        xa_o2_sc_all_syms_p(head(args)).is_none()) {
                        xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    } else {
                        let vars = head(args);
                        let nb = xa_o2_bce_shadow_names_benv(vars, mset, benv);
                        let s1 = cons(
                            vec![nth(1, args), benv, pshad],
                            xa_o2_bce_push_list_tbl(tail(tail(args)), nb, xa_sym_set_add_list(vars, pshad), tbl, rem)
                        );
                        xa_o2_bce_scan_loop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    }
                } else if __xar_case_k == sym("lambda") {
                    if (pairp(args).is_none() ||
                        xa_asm_proper_list_p(head(args)).is_none() ||
                        xa_o2_sc_all_syms_p(head(args)).is_none()) {
                        xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    } else {
                        let ps = head(args);
                        let nb = xa_o2_bce_shadow_names_benv(ps, mset, benv);
                        xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(tail(args), nb, xa_sym_set_add_list(ps, pshad), tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    }
                } else {
                    let hn = hd.to_string();
                    if ((hn.len() > 0) && (al_at(hn, 0) == 95)) {
                        if (hn == "__xa_vec_lit") {
                            xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                        } else if (hn == "__xa_while") {
                            if pairp(args).is_none() {
                                xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                            } else {
                                let s1 = xa_o2_bce_push_list_tbl(tail(args), xa_o2_bce_narrow(head(args), true, benv, funs, mset), pshad, tbl, rem);
                                xa_o2_bce_scan_loop(cons(vec![head(args), benv, pshad], s1), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                            }
                        } else if ((hn == "__xa_setq") || (hn == "__xa_uniq")) {
                            xa_o2_bce_scan_loop((if pairp(tail(args)) { cons(vec![nth(1, args), benv, pshad], rem) } else { rem }), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                        } else {
                            let tbl2 = if (al_truthy(&(xa_sb_has_p(hn, tbl))) && (xa_sb_has_p(hn, shad)).is_none()) {
                                xa_o2_bce_record_call(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl)
                            } else {
                                tbl
                            };
                            xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(args, benv, pshad, tbl2, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl2)
                        }
                    } else {
                        let tbl2 = if (al_truthy(&(xa_sb_has_p(hn, tbl))) && (xa_sb_has_p(hn, shad)).is_none()) {
                            xa_o2_bce_record_call(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl)
                        } else {
                            tbl
                        };
                        xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(args, benv, pshad, tbl2, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl2)
                    }
                }
            }
        }
    }
}

/// Generates all candidate `(bound-param-idx . ctr-param-idx)` `lelen` pairs for unmutated parameters of a
/// `def-` function.
pub fn xa_o2_bce_seed_lelen(pnames: Val, ptypes: Val, idx: Val, allnames: Val, alltypes: Val, mset: Val, seen: Val, acc: Val) -> Val {
    if pnames.is_none() {
        reverse(acc)
    } else {
        let pn = head(pnames);
        let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
        let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
        let okj = (
            (!(pn == "nil")) &&
            (
                (!(pn == "t")) &&
                (
                    (xa_sb_has_p(pn, seen)).is_none() &&
                    ((xa_sb_has_p(pn, mset)).is_none() && ((pt == 0) || (pt == 1)))
                )
            )
        );
        let nacc = if al_truthy(&(okj)) {
            xa_o2_bce_seed_lelen_k(idx, pn, allnames, alltypes, 0, mset, acc)
        } else {
            acc
        };
        xa_o2_bce_seed_lelen(tail(pnames), rpt, (idx + 1), allnames, alltypes, mset, xa_avl_put(pn, true, seen), nacc)
    }
}

/// Pairs candidate bound parameter `j` with every distinct unmutated container-compatible parameter `k`.
pub fn xa_o2_bce_seed_lelen_k(j: Val, pnj: Val, klist: Val, ktypes: Val, k: Val, mset: Val, acc: Val) -> Val {
    if klist.is_none() {
        acc
    } else {
        let pnk = head(klist);
        let ptk = (if ktypes.is_none() { 0 } else { head(ktypes) });
        let rptk = (if ktypes.is_none() { None } else { tail(ktypes) });
        let okk = if (!(j == k)) {
            if (!(pnk == "nil")) {
                if (!(pnk == "t")) {
                    if (xa_sb_has_p(pnk, mset)).is_none() {
                        (if (ptk == 0) { true } else { xa_o2_bce_ctr_typ_p(ptk) })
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
        xa_o2_bce_seed_lelen_k(j, pnj, tail(klist), rptk, (k + 1), mset, (if al_truthy(&(okk)) { cons(cons(j, k), acc) } else { acc }))
    }
}

/// Initializes per-parameter `ge0` candidate flags (`1` for unique unmutated `any`/`i64` params, `0` otherwise).
pub fn xa_o2_bce_seed_ge0(pnames: Val, ptypes: Val, mset: Val, seen: Val, acc: Val) -> Val {
    if pnames.is_none() {
        reverse(acc)
    } else {
        let pn = head(pnames);
        let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
        let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
        let ok = (
            (!(pn == "nil")) &&
            (
                (!(pn == "t")) &&
                (
                    (xa_sb_has_p(pn, seen)).is_none() &&
                    ((xa_sb_has_p(pn, mset)).is_none() && ((pt == 0) || (pt == 1)))
                )
            )
        );
        xa_o2_bce_seed_ge0(tail(pnames), rpt, mset, xa_avl_put(pn, true, seen), cons((if al_truthy(&(ok)) { 1 } else { 0 }), acc))
    }
}

/// True for a parameter type that may hold a vector (untyped, an indexed container, or a length-indexed vector).
pub fn xa_o2_bce_vec_typ_p(pt: Val) -> Val {
    if (pt == 0) {
        true
    } else {
        al_or(xa_o2_bce_ctr_typ_p(pt), || (if stringp(pt) { xa_typ_is_vecn_p(pt) } else { None }))
    }
}

/// Candidate `eql` pairs over the unique, unmutated vector-typed parameters (none past 8 parameters).
pub fn xa_o2_bce_seed_eql(pnames: Val, ptypes: Val, mset: Val) -> Val {
    if (xa_list_len(pnames) > 8) {
        None
    } else {
        xa_o2_bce_seed_eql_j(pnames, ptypes, 0, pnames, ptypes, mset, None)
    }
}

/// Pairs parameter `j` (and each later one) with every later vector-typed parameter.
pub fn xa_o2_bce_seed_eql_j(ps: Val, pts: Val, j: Val, allnames: Val, alltypes: Val, mset: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_o2_bce_seed_eql_j(tail(ps), (if pairp(pts) { tail(pts) } else { None }), al_wrap((j + 1)), allnames, alltypes, mset, if al_truthy(&(xa_o2_bce_rel_param_ok_p(head(ps), (if pairp(pts) { head(pts) } else { 0 }), allnames, mset))) {
            xa_o2_bce_seed_eql_k(tail(ps), (if pairp(pts) { tail(pts) } else { None }), j, al_wrap((j + 1)), allnames, mset, acc)
        } else {
            acc
        })
    }
}

/// Adds the pairs `(j . k)` for every eligible parameter `k` of `ps`.
pub fn xa_o2_bce_seed_eql_k(ps: Val, pts: Val, j: Val, k: Val, allnames: Val, mset: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_o2_bce_seed_eql_k(tail(ps), (if pairp(pts) { tail(pts) } else { None }), j, al_wrap((k + 1)), allnames, mset, if al_truthy(&(xa_o2_bce_rel_param_ok_p(head(ps), (if pairp(pts) { head(pts) } else { 0 }), allnames, mset))) {
            cons(cons(j, k), acc)
        } else {
            acc
        })
    }
}

/// A parameter may carry a length relation: a vector-typed name occurring once and never mutated.
pub fn xa_o2_bce_rel_param_ok_p(pn: Val, pt: Val, allnames: Val, mset: Val) -> Val {
    if (!(pn == "nil")) {
        if (!(pn == "t")) {
            if (xa_sb_has_p(pn, mset)).is_none() {
                (if (xa_o2_bce_name_count(pn, allnames, 0) == 1) { xa_o2_bce_vec_typ_p(pt) } else { None })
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

/// Occurrences of name `nm` in a parameter name list.
pub fn xa_o2_bce_name_count(nm: Val, names: Val, n: Val) -> Val {
    if names.is_none() {
        n
    } else if (head(names) == nm) {
        xa_o2_bce_name_count(nm, tail(names), al_wrap((n + 1)))
    } else {
        xa_o2_bce_name_count(nm, tail(names), n)
    }
}

/// Candidate `lenk` entries `(j . nil)` over the eligible vector-typed parameters.
pub fn xa_o2_bce_seed_lenk(ps: Val, pts: Val, j: Val, allnames: Val, mset: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_o2_bce_seed_lenk(tail(ps), (if pairp(pts) { tail(pts) } else { None }), al_wrap((j + 1)), allnames, mset, if al_truthy(&(xa_o2_bce_rel_param_ok_p(head(ps), (if pairp(pts) { head(pts) } else { 0 }), allnames, mset))) {
            cons(cons(j, None), acc)
        } else {
            acc
        })
    }
}

/// `(pnames . ptypes)` of the calling definition `curfn` (nil at top level or without a type table).
pub fn xa_o2_bce_caller_info(curfn: Val, tstate: Val, funs: Val) -> Val {
    let frec = (if (curfn == "") { None } else { xa_sb_get_val(curfn, funs) });
    let fth = (if frec.is_none() { None } else { xa_sb_get_val(curfn, nth(1, tstate)) });
    if (frec.is_none() || fth.is_none()) {
        None
    } else {
        cons(xa_be_leaf_sp_ty_list(nth(2, frec), None), head(fth))
    }
}

/// Declared type of the caller parameter that argument `arg` names, when the name is a unique caller parameter that
/// no inner binder (`pshad`) or assignment (`mset`) rebinds; else nil.
pub fn xa_o2_bce_arg_ptype(arg: Val, pshad: Val, mset: Val, cinfo: Val) -> Val {
    if (cinfo.is_none() || symbolp(arg).is_none()) {
        None
    } else {
        let nm = arg.to_string();
        if (al_truthy(&(xa_sb_has_p(nm, pshad))) ||
            al_truthy(&(xa_sb_has_p(nm, mset))) ||
            (!(xa_o2_bce_name_count(nm, head(cinfo), 0) == 1))) {
            None
        } else {
            xa_o2_bce_ptype_of(nm, head(cinfo), tail(cinfo))
        }
    }
}

/// Type paired with name `nm` in parallel name/type lists.
pub fn xa_o2_bce_ptype_of(nm: Val, pnames: Val, ptypes: Val) -> Val {
    if (pnames.is_none() || (!pairp(ptypes))) {
        None
    } else if (head(pnames) == nm) {
        head(ptypes)
    } else {
        xa_o2_bce_ptype_of(nm, tail(pnames), tail(ptypes))
    }
}

/// True when two call arguments are the same unmutated variable.
pub fn xa_o2_bce_same_var_p(a1: Val, a2: Val, mset: Val) -> Val {
    (
        symbolp(a1) &&
        (
            symbolp(a2) &&
            (
                (a1.to_string() == a2.to_string()) &&
                (
                    (!(a1.to_string() == "nil")) &&
                    ((!(a1.to_string() == "t")) && (xa_sb_has_p(a1.to_string(), mset)).is_none())
                )
            )
        )
    )
}

/// True when an outside call's arguments `a1`, `a2` are provably equally long (see the section comment).
pub fn xa_o2_bce_ext_eql_p(a1: Val, a2: Val, pshad: Val, mset: Val, cinfo: Val) -> Val {
    al_or(
        xa_o2_bce_same_var_p(a1, a2, mset),
        || {
            let t1 = xa_o2_bce_arg_ptype(a1, pshad, mset, cinfo);
            let t2 = xa_o2_bce_arg_ptype(a2, pshad, mset, cinfo);
            if stringp(t1) {
                if stringp(t2) {
                    {
                        let s1 = xa_vecn_desc_sym_name(t1);
                        let s2 = xa_vecn_desc_sym_name(t2);
                        let l1 = xa_typ_vecn_len(t1);
                        let l2 = xa_typ_vecn_len(t2);
                        ((stringp(s1) && (s1 == s2)) || (numberp(l1) && (numberp(l2) && (l1 == l2))))
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    )
}

/// True when a self call passes parameter `j` through unchanged (its own unrebound name).
pub fn xa_o2_bce_self_pass_p(args: Val, pnames: Val, j: Val, pshad: Val) -> Val {
    let a = nth(j, args);
    let pn = nth(j, pnames);
    (symbolp(a) && ((a.to_string() == pn) && (xa_sb_has_p(pn, pshad)).is_none()))
}

/// `eql` pairs one call keeps.
pub fn xa_o2_bce_eql_filter(prs: Val, args: Val, pnames: Val, self_: Val, pshad: Val, mset: Val, cinfo: Val, acc: Val) -> Val {
    if prs.is_none() {
        reverse(acc)
    } else {
        let j = head(head(prs));
        let k = tail(head(prs));
        let ok = if al_truthy(&(self_)) {
            al_or(
                if al_truthy(&(xa_o2_bce_self_pass_p(args, pnames, j, pshad))) {
                    xa_o2_bce_self_pass_p(args, pnames, k, pshad)
                } else {
                    None
                },
                || xa_o2_bce_same_var_p(nth(j, args), nth(k, args), mset)
            )
        } else {
            xa_o2_bce_ext_eql_p(nth(j, args), nth(k, args), pshad, mset, cinfo)
        };
        xa_o2_bce_eql_filter(tail(prs), args, pnames, self_, pshad, mset, cinfo, (if al_truthy(&(ok)) { cons(head(prs), acc) } else { acc }))
    }
}

/// `lenk` entries one call keeps: a self call must pass the parameter through, and an outside call must pass a caller
/// parameter of literal length `L`, which fixes an unset `K` and must equal a set one.
pub fn xa_o2_bce_lenk_filter(ens: Val, args: Val, pnames: Val, self_: Val, pshad: Val, mset: Val, cinfo: Val, acc: Val) -> Val {
    if ens.is_none() {
        reverse(acc)
    } else {
        let j = head(head(ens));
        let k = tail(head(ens));
        let l = if al_truthy(&(self_)) {
            None
        } else {
            {
                let pt = xa_o2_bce_arg_ptype(nth(j, args), pshad, mset, cinfo);
                if stringp(pt) {
                    xa_typ_vecn_len(pt)
                } else {
                    None
                }
            }
        };
        let nk = (if al_truthy(&(self_)) { if al_truthy(&(xa_o2_bce_self_pass_p(args, pnames, j, pshad))) {
            cons(sym("keep"), k)
        } else {
            None
        } } else { (if (!numberp(l)) { None } else { (if k.is_none() { cons(sym("keep"), l) } else { (if (k == l) { cons(sym("keep"), k) } else { None }) }) }) });
        xa_o2_bce_lenk_filter(tail(ens), args, pnames, self_, pshad, mset, cinfo, (if nk.is_none() { acc } else { cons(cons(j, tail(nk)), acc) }))
    }
}

/// New `(eql lenk)` slots of callee entry `ent` after one direct call `(hn args...)` from `curfn`.
pub fn xa_o2_bce_rel_merge(hn: Val, args: Val, curfn: Val, ent: Val, pshad: Val, mset: Val, funs: Val, finfo: Val, tstate: Val) -> Val {
    let oeq = nth(4, ent);
    let olk = nth(5, ent);
    if (oeq.is_none() && olk.is_none()) {
        vec![None, None]
    } else {
        let pnames = nth(0, xa_sb_get_val(hn, finfo));
        let self_ = (hn == curfn);
        let cinfo = (if al_truthy(&(self_)) { None } else { xa_o2_bce_caller_info(curfn, tstate, funs) });
        vec![
            xa_o2_bce_eql_filter(oeq, args, pnames, self_, pshad, mset, cinfo, None),
            xa_o2_bce_lenk_filter(olk, args, pnames, self_, pshad, mset, cinfo, None)
        ]
    }
}

/// Maps finalized `eql` index pairs to parameter-name pairs.
pub fn xa_o2_bce_collect_eql(pnames: Val, prs: Val, acc: Val) -> Val {
    if prs.is_none() {
        reverse(acc)
    } else {
        xa_o2_bce_collect_eql(pnames, tail(prs), cons(cons(nth(head(head(prs)), pnames), nth(tail(head(prs)), pnames)), acc))
    }
}

/// Maps finalized `lenk` entries with a fixed length to `(param-name . K)`.
pub fn xa_o2_bce_collect_lenk(pnames: Val, ens: Val, acc: Val) -> Val {
    if ens.is_none() {
        reverse(acc)
    } else if numberp(tail(head(ens))) {
        xa_o2_bce_collect_lenk(pnames, tail(ens), cons(cons(nth(head(head(ens)), pnames), tail(head(ens))), acc))
    } else {
        xa_o2_bce_collect_lenk(pnames, tail(ens), acc)
    }
}

/// Seeds untraced, non-exported `defun-local` functions with initial `lelen` and `ge0` candidate invariants for BCE,
/// skipping functions with no candidate facts and reusing precomputed `mres-tbl` entries when available.
pub fn xa_o2_bce_init_cands_with(names: Val, mod_: Val, hasexps: Val, expset: Val, tfn: Val, funs: Val, ftypes: Val, mres_tbl: Val, finfo: Val, tbl: Val) -> Val {
    if names.is_none() {
        cons(finfo, tbl)
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if frec.is_none() {
            xa_o2_bce_init_cands_with(tail(names), mod_, hasexps, expset, tfn, funs, ftypes, mres_tbl, finfo, tbl)
        } else {
            let fid = head(frec);
            let arity = nth(1, frec);
            let params = nth(2, frec);
            let body = nth(3, frec);
            let lhit = xa_sb_get(fn_, xa_cmod_xcmlocals(mod_));
            let isloc = (if (!lhit.is_none()) { tail(lhit) } else { None });
            let isexp = (!((xa_sb_has_p(fn_, expset)).is_none()));
            if (isloc.is_none() ||
                al_truthy(&(isexp)) ||
                (fid <= 0) ||
                (arity <= 0) ||
                body.is_none() ||
                al_truthy(&(xa_trace_matches_p(tfn, fn_))) ||
                (fn_ == "xa-std-lparen") ||
                (fn_ == "xa-std-rparen") ||
                al_truthy(&(xa_air_l_cw_hook_name_p(fn_)))) {
                xa_o2_bce_init_cands_with(tail(names), mod_, hasexps, expset, tfn, funs, ftypes, mres_tbl, finfo, tbl)
            } else {
                let mhit = xa_sb_get_val(fn_, mres_tbl);
                let mres = (if (!mhit.is_none()) { mhit } else { xa_analyze_fn_body_with(params, body) });
                let mset = nth(2, mres);
                let pnames = xa_be_leaf_sp_ty_list(params, None);
                let fthit = xa_sb_get_val(fn_, ftypes);
                let ptypes = (if fthit.is_none() { None } else { head(fthit) });
                let le0 = xa_o2_bce_seed_lelen(pnames, ptypes, 0, pnames, ptypes, mset, None, None);
                let ge0 = xa_o2_bce_seed_ge0(pnames, ptypes, mset, None, None);
                let eq0 = xa_o2_bce_seed_eql(pnames, ptypes, mset);
                let lk0 = xa_o2_bce_seed_lenk(pnames, ptypes, 0, pnames, mset, None);
                if (le0.is_none() && xa_typ_has_one_p(ge0).is_none() && eq0.is_none() && lk0.is_none()) {
                    xa_o2_bce_init_cands_with(tail(names), mod_, hasexps, expset, tfn, funs, ftypes, mres_tbl, finfo, tbl)
                } else {
                    let shad0 = xa_sym_set_add_list(params, None);
                    let tenv0 = xa_typ_env_bind_params(params, ptypes, None);
                    let nfinfo = xa_sb_put(fn_, vec![pnames, ptypes, mset, shad0, tenv0], finfo);
                    let ntbl = xa_sb_put(fn_, vec![None, None, le0, ge0, eq0, lk0], tbl);
                    xa_o2_bce_init_cands_with(tail(names), mod_, hasexps, expset, tfn, funs, ftypes, mres_tbl, nfinfo, ntbl)
                }
            }
        }
    }
}

/// Populates a function's entry `benv` `lelen` map from its currently proven `(j . k)` parameter pairs.
pub fn xa_o2_bce_seed_fn_lelen(pairs: Val, pnames: Val, lelen: Val) -> Val {
    if pairs.is_none() {
        lelen
    } else {
        let pr = head(pairs);
        xa_o2_bce_seed_fn_lelen(tail(pairs), pnames, xa_o2_bce_add_lelen(nth(head(pr), pnames), nth(tail(pr), pnames), lelen))
    }
}

/// Populates a function's entry `benv` `ge0` set from its currently proven `ge0` parameter flags.
pub fn xa_o2_bce_seed_fn_ge0(pnames: Val, flags: Val, ge0: Val) -> Val {
    if (pnames.is_none() || flags.is_none()) {
        ge0
    } else if (head(flags) == 1) {
        xa_o2_bce_seed_fn_ge0(tail(pnames), tail(flags), xa_avl_put(head(pnames), true, ge0))
    } else {
        xa_o2_bce_seed_fn_ge0(tail(pnames), tail(flags), ge0)
    }
}

/// Constructs a function's entry BCE environment (`benv`) combining parameter types with current
/// inter-procedural `ge0`/`lelen` proofs.
pub fn xa_o2_bce_fn_benv0(fn_: Val, funs: Val, ftypes: Val, tbl: Val, finfo: Val) -> Val {
    let fi = xa_sb_get_val(fn_, finfo);
    if (!fi.is_none()) {
        let pnames = nth(0, fi);
        let shad0 = nth(3, fi);
        let tenv0 = nth(4, fi);
        let ent = xa_sb_get_val(fn_, tbl);
        if (ent.is_none() || al_truthy(&(nth(0, ent)))) {
            xa_o2_bce_env_mk(shad0, tenv0, None, None, None, None)
        } else {
            let ge0 = xa_o2_bce_seed_fn_ge0(pnames, nth(3, ent), None);
            let lelen = xa_o2_bce_seed_fn_lelen(nth(2, ent), pnames, None);
            xa_o2_bce_env_mk(shad0, tenv0, ge0, lelen, None, None)
        }
    } else {
        let frec = xa_sb_get_val(fn_, funs);
        let params = nth(2, frec);
        let fthit = xa_sb_get_val(fn_, ftypes);
        let ptypes = (if fthit.is_none() { None } else { head(fthit) });
        let shad0 = xa_sym_set_add_list(params, None);
        let tenv0 = xa_typ_env_bind_params(params, ptypes, None);
        xa_o2_bce_env_mk(shad0, tenv0, None, None, None, None)
    }
}

/// Runs one BCE call-site/escape scan sweep across function bodies mentioning any BCE candidate, reusing `mres-tbl`.
pub fn xa_o2_bce_scan_defuns_with(names: Val, mode: Val, funs: Val, globs: Val, ftypes: Val, stypes: Val, finfo: Val, mres_tbl: Val, tbl: Val) -> Val {
    if names.is_none() {
        tbl
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let body = nth(3, frec);
        if (body.is_none() || (xa_o2_body_mentions_tbl_loop(body, tbl)).is_none()) {
            xa_o2_bce_scan_defuns_with(tail(names), mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl)
        } else {
            let params = nth(2, frec);
            let fi = xa_sb_get_val(fn_, finfo);
            let mset = (if (!fi.is_none()) { nth(2, fi) } else { (if (!((xa_sb_get_val(fn_, mres_tbl)).is_none())) { nth(2, xa_sb_get_val(fn_, mres_tbl)) } else { nth(2, xa_analyze_fn_body_with(params, body)) }) });
            let benv0 = xa_o2_bce_fn_benv0(fn_, funs, ftypes, tbl, finfo);
            let tstate = vec![fn_, ftypes, stypes, mset, sym("sound"), funs];
            let ntbl = xa_o2_bce_scan_loop(xa_pure_push_items(body, benv0, None, None), fn_, mode, tstate, funs, globs, mset, finfo, tbl);
            xa_o2_bce_scan_defuns_with(tail(names), mode, funs, globs, ftypes, stypes, finfo, mres_tbl, ntbl)
        }
    }
}

/// Executes one full BCE analysis sweep across all module functions and top-level forms with optional `mres-tbl`.
pub fn xa_o2_bce_run_pass_with(names: Val, tops: Val, mode: Val, funs: Val, globs: Val, ftypes: Val, stypes: Val, finfo: Val, mres_tbl: Val, tbl: Val) -> Val {
    let t1 = xa_o2_bce_scan_defuns_with(names, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl);
    if (tops.is_none() || (xa_o2_body_mentions_tbl_loop(tops, t1)).is_none()) {
        t1
    } else {
        let tmset = xa_typ_scan_mset_loop(tops, None);
        let benv0 = xa_o2_bce_env_mk(None, None, None, None, None, None);
        let tstate = vec!["", ftypes, stypes, tmset, sym("sound"), funs];
        xa_o2_bce_scan_loop(xa_pure_push_items(tops, benv0, None, None), "", mode, tstate, funs, globs, tmset, finfo, t1)
    }
}

/// Diffs two BCE summary tables over the function list and returns names whose entry-env facts (`esc`, `lelen`, `ge0`)
/// actually changed (ignoring the `called` bit, which does not affect `xa-o2-bce-fn-benv0`).
pub fn xa_o2_bce_changed_names(names: Val, t1: Val, t2: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(names);
        let h1 = xa_sb_get_val(fn_, t1);
        let h2 = xa_sb_get_val(fn_, t2);
        if ((h1 == h2) ||
            ((!h1.is_none()) &&
                (!h2.is_none()) &&
                (nth(0, h1) == nth(0, h2)) &&
                (nth(2, h1) == nth(2, h2)) &&
                (nth(3, h1) == nth(3, h2)) &&
                (nth(4, h1) == nth(4, h2)) &&
                (nth(5, h1) == nth(5, h2)))) {
            xa_o2_bce_changed_names(tail(names), t1, t2, acc)
        } else {
            xa_o2_bce_changed_names(tail(names), t1, t2, cons(fn_, acc))
        }
    }
}

/// Iterates BCE inter-procedural analysis over only the dirty function subset (up to 64 rounds), reusing `mres-tbl`.
pub fn xa_o2_bce_fixpt_dirty_with(allnames: Val, dirty: Val, mode: Val, round: Val, funs: Val, globs: Val, ftypes: Val, stypes: Val, finfo: Val, mres_tbl: Val, tbl: Val) -> Val {
    if (round >= 64) {
        None
    } else {
        let ntbl = xa_o2_bce_scan_defuns_with(dirty, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl);
        let ndirty = xa_o2_bce_changed_names(allnames, tbl, ntbl, None);
        if ndirty.is_none() {
            ntbl
        } else {
            xa_o2_bce_fixpt_dirty_with(allnames, ndirty, mode, (round + 1), funs, globs, ftypes, stypes, finfo, mres_tbl, ntbl)
        }
    }
}

/// Iterates `xa-o2-bce-run-pass-with` up to 64 rounds until inter-procedural `ge0`/`lelen` invariants stabilize.
pub fn xa_o2_bce_fixpt_with(names: Val, tops: Val, mode: Val, round: Val, funs: Val, globs: Val, ftypes: Val, stypes: Val, finfo: Val, mres_tbl: Val, tbl: Val) -> Val {
    if (round >= 64) {
        None
    } else {
        let ntbl = xa_o2_bce_run_pass_with(names, tops, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl);
        let dirty = xa_o2_bce_changed_names(names, tbl, ntbl, None);
        if dirty.is_none() {
            ntbl
        } else {
            xa_o2_bce_fixpt_dirty_with(names, dirty, mode, (round + 1), funs, globs, ftypes, stypes, finfo, mres_tbl, ntbl)
        }
    }
}

/// Extracts parameter names whose finalized BCE `ge0` flag remained `1`.
pub fn xa_o2_bce_collect_ge0(pnames: Val, flags: Val, acc: Val) -> Val {
    if (pnames.is_none() || flags.is_none()) {
        reverse(acc)
    } else {
        xa_o2_bce_collect_ge0(tail(pnames), tail(flags), (if (head(flags) == 1) { cons(head(pnames), acc) } else { acc }))
    }
}

/// Maps finalized `(bound-idx . ctr-idx)` BCE `lelen` pairs into `(bound-name . ctr-name)` pairs.
pub fn xa_o2_bce_collect_lelen(pnames: Val, pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let pr = head(pairs);
        xa_o2_bce_collect_lelen(pnames, tail(pairs), cons(cons(nth(head(pr), pnames), nth(tail(pr), pnames)), acc))
    }
}

/// Builds the final `bcetbl` mapping called, non-escaped local functions to `(ge0-params lelen-pairs eql-pairs lenk-pairs)`.
pub fn xa_o2_bce_finalize(names: Val, tbl: Val, finfo: Val, out: Val) -> Val {
    if names.is_none() {
        out
    } else {
        let fn_ = head(names);
        let ent = xa_sb_get_val(fn_, tbl);
        if ent.is_none() {
            xa_o2_bce_finalize(tail(names), tbl, finfo, out)
        } else if (al_truthy(&(nth(0, ent))) || (nth(1, ent)).is_none()) {
            xa_o2_bce_finalize(tail(names), tbl, finfo, out)
        } else {
            let pnames = nth(0, xa_sb_get_val(fn_, finfo));
            let ge0s = xa_o2_bce_collect_ge0(pnames, nth(3, ent), None);
            let lelens = xa_o2_bce_collect_lelen(pnames, nth(2, ent), None);
            let eqls = xa_o2_bce_collect_eql(pnames, nth(4, ent), None);
            let lenks = xa_o2_bce_collect_lenk(pnames, nth(5, ent), None);
            if (ge0s.is_none() && lelens.is_none() && eqls.is_none() && lenks.is_none()) {
                xa_o2_bce_finalize(tail(names), tbl, finfo, out)
            } else {
                xa_o2_bce_finalize(tail(names), tbl, finfo, xa_sb_put(fn_, vec![ge0s, lelens, eqls, lenks], out))
            }
        }
    }
}

/// Top-level `-O2` inter-procedural BCE analysis reusing precomputed `expset` and `mres-tbl`.
pub fn xa_o2_compute_bcetbl_with(mod_: Val, hasexps: Val, expset: Val, mres_tbl: Val) -> Val {
    let names = xa_cmod_xcmfunord(mod_);
    let funs = xa_cmod_xcmfuns(mod_);
    let globs = xa_cmod_xcmglobs(mod_);
    let tt = xa_cmod_typtbl(mod_);
    let ftypes = (if tt.is_none() { None } else { head(tt) });
    let stypes = (if tt.is_none() { None } else { head(tail(tt)) });
    let sr = xa_o2_bce_init_cands_with(names, mod_, hasexps, expset, xa_cmod_trace_fn(mod_), funs, ftypes, mres_tbl, None, None);
    let finfo = head(sr);
    let tbl0 = tail(sr);
    if tbl0.is_none() {
        None
    } else {
        let tops = xa_cmod_xcmtops(mod_);
        let tbl1 = xa_o2_bce_fixpt_with(names, tops, sym("both"), 0, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl0);
        if tbl1.is_none() {
            None
        } else {
            xa_o2_bce_finalize(names, tbl1, finfo, None)
        }
    }
}

/// Single-pass bitmask-filtered FBIP candidate seeder populating `cons`, `vec`, `map`, and `rev` candidate tables
/// simultaneously while reusing `fseed` and cached `mres-tbl`.
pub fn xa_o2_fbip_seed_all(names: Val, mod_: Val, funs: Val, hasexps: Val, expset: Val, fseed: Val, do_c: Val, do_r: Val, mres_tbl: Val, c0: Val, v0: Val, m0: Val, r0: Val) -> Val {
    if names.is_none() {
        vec![c0, v0, m0, r0]
    } else {
        let fn_ = head(names);
        if (xa_fp_can_seed_p(fn_, mod_, hasexps, expset)).is_none() {
            xa_o2_fbip_seed_all(tail(names), mod_, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, c0, v0, m0, r0)
        } else {
            let frec = xa_sb_get_val(fn_, funs);
            let arity = nth(1, frec);
            if (arity == 0) {
                xa_o2_fbip_seed_all(tail(names), mod_, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, c0, v0, m0, r0)
            } else {
                let params = nth(2, frec);
                let body = nth(3, frec);
                let mask = xa_o2_fbip_body_mask_loop(body, fn_, 0);
                let need_c = (if al_truthy(&(do_c)) { ((mask & 3) == 3) } else { None });
                let need_v = ((mask & 5) == 5);
                let need_m = ((mask & 9) == 9);
                let need_r = (if al_truthy(&(do_r)) { (!((mask & 16) == 0)) } else { None });
                if (if al_truthy(&(need_c)) {
                    need_c
                } else {
                    if al_truthy(&(need_v)) {
                        need_v
                    } else {
                        (if al_truthy(&(need_m)) { need_m } else { need_r })
                    }
                }).is_none() {
                    xa_o2_fbip_seed_all(tail(names), mod_, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, c0, v0, m0, r0)
                } else {
                    let mhit = xa_sb_get_val(fn_, mres_tbl);
                    let mres = (if (!mhit.is_none()) { mhit } else { xa_analyze_fn_body_with(params, body) });
                    let cset = nth(1, mres);
                    let mset = nth(2, mres);
                    let nc = if al_truthy(&(need_c)) {
                        {
                            let bs = xa_o2_bshad_loop(body, xa_o2_bshad_names(params, fseed));
                            let fres = xa_o2_lin_init_flags(fn_, arity, params, 0, params, body, mset, cset, None, None, bs);
                            if fres.is_none() {
                                c0
                            } else {
                                xa_sb_put(fn_, vec![0, 0, tail(fres)], c0)
                            }
                        }
                    } else {
                        c0
                    };
                    let nv = if al_truthy(&(need_v)) {
                        {
                            let fres = xa_o2_vlin_init_flags(fn_, arity, params, 0, params, body, mset, cset, None, funs, None);
                            if fres.is_none() {
                                v0
                            } else {
                                xa_sb_put(fn_, vec![0, 0, tail(fres)], v0)
                            }
                        }
                    } else {
                        v0
                    };
                    let bmset = if (al_truthy(&(need_m)) || al_truthy(&(need_r))) {
                        xa_o2_borrow_mset(fn_, params, mod_, mset)
                    } else {
                        mset
                    };
                    let nm = if al_truthy(&(need_m)) {
                        {
                            let fres = xa_o2_mlin_init_flags(fn_, arity, params, 0, params, body, bmset, cset, None, funs, None);
                            if fres.is_none() {
                                m0
                            } else {
                                xa_sb_put(fn_, vec![0, 0, tail(fres)], m0)
                            }
                        }
                    } else {
                        m0
                    };
                    let nr = if al_truthy(&(need_r)) {
                        {
                            let fres = xa_o2_rlin_init_flags(fn_, arity, params, 0, params, body, bmset, cset, None, None);
                            if fres.is_none() {
                                r0
                            } else {
                                xa_sb_put(fn_, vec![0, 0, tail(fres)], r0)
                            }
                        }
                    } else {
                        r0
                    };
                    xa_o2_fbip_seed_all(tail(names), mod_, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, nc, nv, nm, nr)
                }
            }
        }
    }
}

/// Build union lookup table of all seeded FBIP candidates (`ccand`, `vcand`, `mcand`, `rcand`) for single-pass caller filtering.
pub fn xa_o2_fbip_union_cands(names: Val, ccand: Val, vcand: Val, mcand: Val, rcand: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        if ((al_truthy(&(ccand)) && al_truthy(&(xa_sb_has_p(fn_, ccand)))) ||
            (al_truthy(&(vcand)) && al_truthy(&(xa_sb_has_p(fn_, vcand)))) ||
            (al_truthy(&(mcand)) && al_truthy(&(xa_sb_has_p(fn_, mcand)))) ||
            (al_truthy(&(rcand)) && al_truthy(&(xa_sb_has_p(fn_, rcand))))) {
            xa_o2_fbip_union_cands(tail(names), ccand, vcand, mcand, rcand, xa_sb_put(fn_, true, acc))
        } else {
            xa_o2_fbip_union_cands(tail(names), ccand, vcand, mcand, rcand, acc)
        }
    }
}

/// Pre-filter module functions once to those whose body mentions any FBIP candidate, avoiding up to 4 full-module AST scans.
pub fn xa_o2_fbip_filter_callers(names: Val, funs: Val, union_tbl: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let body = (if frec.is_none() { None } else { nth(3, frec) });
        if ((!body.is_none()) && al_truthy(&(xa_o2_body_mentions_tbl_loop(body, union_tbl)))) {
            xa_o2_fbip_filter_callers(tail(names), funs, union_tbl, cons(fn_, acc))
        } else {
            xa_o2_fbip_filter_callers(tail(names), funs, union_tbl, acc)
        }
    }
}

/// FBIP linearity tables `(ctbl vtbl mtbl rtbl)` from unified single-pass seeding and caller pre-filtering, reusing the
/// precomputed `fseed`/`mres-tbl`.
pub fn xa_o2_lintbl_fbip(mod_: Val, names: Val, funs: Val, tops: Val, hasexps: Val, expset: Val, fseed: Val, mres_tbl: Val) -> Val {
    let do_c = xa_o2_lin_ops_shadowed_p(funs).is_none();
    let do_r = xa_o2_rlin_ops_shadowed_p(funs).is_none();
    let seeds = xa_o2_fbip_seed_all(names, mod_, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, None, None, None, None);
    let ccand = nth(0, seeds);
    let vcand = nth(1, seeds);
    let mcand = nth(2, seeds);
    let rcand = nth(3, seeds);
    let n_active = al_wrap(((if ccand.is_none() { 0 } else { 1 }) + al_wrap(((if vcand.is_none() { 0 } else { 1 }) + al_wrap(((if mcand.is_none() { 0 } else { 1 }) + (if rcand.is_none() { 0 } else { 1 })))))));
    let scan_names = if (n_active >= 2) {
        xa_o2_fbip_filter_callers(names, funs, xa_o2_fbip_union_cands(names, ccand, vcand, mcand, rcand, None), None)
    } else {
        names
    };
    let ctbl = if ccand.is_none() {
        None
    } else {
        {
            let t1 = xa_o2_lin_scan_defuns(scan_names, mod_, ccand);
            let t2 = if (tops.is_none() || (xa_o2_body_mentions_tbl_loop(tops, t1)).is_none()) {
                t1
            } else {
                xa_o2_lin_scan_loop(xa_push_exprs_with(None, None, tops), "", mod_, t1)
            };
            xa_o2_lin_finalize(names, funs, t2, None)
        }
    };
    let vtbl = if vcand.is_none() {
        None
    } else {
        {
            let t1 = xa_o2_vlin_scan_defuns(scan_names, mod_, vcand);
            let t2 = if (tops.is_none() || (xa_o2_body_mentions_tbl_loop(tops, t1)).is_none()) {
                t1
            } else {
                xa_o2_vlin_scan_loop(xa_pure_push_items(tops, None, None, None), "", mod_, t1)
            };
            xa_o2_lin_finalize(names, funs, t2, None)
        }
    };
    let mtbl = if mcand.is_none() {
        None
    } else {
        {
            let t1 = xa_o2_mlin_scan_defuns(scan_names, mod_, mcand);
            let t2 = if (tops.is_none() || (xa_o2_body_mentions_tbl_loop(tops, t1)).is_none()) {
                t1
            } else {
                xa_o2_mlin_scan_loop(xa_pure_push_items(tops, None, None, None), "", mod_, t1)
            };
            xa_o2_lin_finalize(names, funs, t2, None)
        }
    };
    let rtbl = if rcand.is_none() {
        None
    } else {
        {
            let t1 = xa_o2_rlin_scan_defuns(scan_names, mod_, rcand);
            let t2 = if (tops.is_none() || (xa_o2_body_mentions_tbl_loop(tops, t1)).is_none()) {
                t1
            } else {
                xa_o2_rlin_scan_loop(xa_pure_push_items(tops, None, None, None), "", mod_, t1)
            };
            xa_o2_lin_finalize(names, funs, t2, None)
        }
    };
    vec![ctbl, vtbl, mtbl, rtbl]
}

/// `pmap-vec` worker running one independent `-O2` lintbl analysis: the FBIP tables, `noalloc`, `totaltbl`, the
/// bounds-check table, or a no-op filler (`nil`) that keeps the wave at the pool's 4-task minimum.
pub fn xa_o2_lintbl_task(task: Val) -> Val {
    let tag = head(task);
    let a = tail(task);
    if al_eq(tag, sym("fbip")) {
        xa_o2_lintbl_fbip(nth(0, a), nth(1, a), nth(2, a), nth(3, a), nth(4, a), nth(5, a), nth(6, a), nth(7, a))
    } else if al_eq(tag, sym("na")) {
        xa_o2_compute_noalloc_with(nth(0, a), nth(1, a), nth(2, a))
    } else if al_eq(tag, sym("tt")) {
        xa_o2_compute_totaltbl_with(nth(0, a), nth(1, a))
    } else if al_eq(tag, sym("bce")) {
        xa_o2_compute_bcetbl_with(nth(0, a), nth(1, a), nth(2, a), nth(3, a))
    } else {
        None
    }
}

/// Builds the 7-table `-O2` inter-procedural analysis bundle (FBIP linearity, `noalloc`, `totaltbl`, `bcetbl`),
/// using unified single-pass FBIP seeding and caller pre-filtering, precomputed `fseed`/`hasraw`/`mres-tbl`, and reusing
/// `noalloc`/`totaltbl` when AST rewriting made no changes. The analyses are mutually independent, so non-sandbox
/// modules with >=32 defs run them as one 4-task `pmap-vec` wave (in sequential order, so traps keep their precedence).
pub fn xa_o2_compute_lintbl_mres(mod_: Val, reuse: Val, noalloc0: Val, totaltbl0: Val, fseed: Val, hasraw: Val, mres_tbl: Val) -> Val {
    let names = xa_cmod_xcmfunord(mod_);
    let funs = xa_cmod_xcmfuns(mod_);
    let tops = xa_cmod_xcmtops(mod_);
    let exps = xa_cmod_xcmexports(mod_);
    let hasexps = exps.is_none().is_none();
    let expset = xa_str_list_to_avl(exps, None);
    let par_p = (xa_cmod_sandbox_p(mod_).is_none() && (xa_list_len(names) >= 32));
    let rv = if al_truthy(&(par_p)) {
        pmap_vec(
            xa_o2_lintbl_task,
            vec![
                vec![sym("fbip"), mod_, names, funs, tops, hasexps, expset, fseed, mres_tbl],
                (if al_truthy(&(reuse)) { vec![sym("nop")] } else { vec![sym("na"), mod_, hasraw, mres_tbl] }),
                (if al_truthy(&(reuse)) { vec![sym("nop")] } else { vec![sym("tt"), mod_, mres_tbl] }),
                vec![sym("bce"), mod_, hasexps, expset, mres_tbl]
            ]
        )
    } else {
        None
    };
    let fb = if al_truthy(&(par_p)) {
        al_at(rv, 0)
    } else {
        xa_o2_lintbl_fbip(mod_, names, funs, tops, hasexps, expset, fseed, mres_tbl)
    };
    let ctbl = nth(0, fb);
    let vtbl = nth(1, fb);
    let mtbl = nth(2, fb);
    let rtbl = nth(3, fb);
    let noalloc = (if al_truthy(&(reuse)) { noalloc0 } else { (if al_truthy(&(par_p)) { al_at(rv, 1) } else { xa_o2_compute_noalloc_with(mod_, hasraw, mres_tbl) }) });
    let totaltbl = (if al_truthy(&(reuse)) { totaltbl0 } else { (if al_truthy(&(par_p)) { al_at(rv, 2) } else { xa_o2_compute_totaltbl_with(mod_, mres_tbl) }) });
    let bcetbl = if al_truthy(&(par_p)) {
        al_at(rv, 3)
    } else {
        xa_o2_compute_bcetbl_with(mod_, hasexps, expset, mres_tbl)
    };
    if (ctbl.is_none() &&
        vtbl.is_none() &&
        mtbl.is_none() &&
        rtbl.is_none() &&
        noalloc.is_none() &&
        totaltbl.is_none() &&
        bcetbl.is_none()) {
        None
    } else {
        vec![ctbl, vtbl, mtbl, rtbl, noalloc, totaltbl, bcetbl]
    }
}

/// Push all elements of a vector onto the depth-check worklist at depth `d`.
pub fn xa_ast_depth_push_vec(v: Val, i: Val, d: Val, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xa_ast_depth_push_vec(v, al_wrap((i - 1)), d, cons(cons(al_at(v, i), d), stk))
    }
}

/// Walk a list spine iteratively at depth `d` (matching `rt_msg_encode`/`rt_w2p_enc_val` spine encoding),
/// pushing nested pair/vector elements at depth `d + 1` onto `stk`.
pub fn xa_ast_depth_scan_list(xs: Val, d: Val, lim: Val, stk: Val) -> Val {
    if pairp(xs) {
        let hd = head(xs);
        if (pairp(hd) || vecp(hd)) {
            if (d >= lim) {
                true
            } else {
                xa_ast_depth_scan_list(tail(xs), d, lim, cons(cons(hd, al_wrap((d + 1))), stk))
            }
        } else {
            xa_ast_depth_scan_list(tail(xs), d, lim, stk)
        }
    } else if vecp(xs) {
        if (d >= lim) {
            true
        } else {
            xa_ast_depth_loop(cons(cons(xs, al_wrap((d + 1))), stk), lim)
        }
    } else {
        xa_ast_depth_loop(stk, lim)
    }
}

/// Explicit-stack traversal checking whether an S-expression / vector tree exceeds `lim` IPC nesting depth.
pub fn xa_ast_depth_loop(stk: Val, lim: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let x = head(it);
        let d = tail(it);
        if (d > lim) {
            true
        } else if pairp(x) {
            xa_ast_depth_scan_list(x, d, lim, rem)
        } else if vecp(x) {
            if (d >= lim) {
                true
            } else {
                xa_ast_depth_loop(xa_ast_depth_push_vec(x, al_wrap((x.len() - 1)), al_wrap((d + 1)), rem), lim)
            }
        } else {
            xa_ast_depth_loop(rem, lim)
        }
    }
}

/// Return true if `x` exceeds `lim` nesting depth (matching `pmap-vec` IPC's spine-iterative encoding).
pub fn xa_ast_exceeds_depth_p(x: Val, lim: Val) -> Val {
    if (pairp(x) || vecp(x)) {
        xa_ast_depth_loop(vec![cons(x, 0)], lim)
    } else {
        None
    }
}

/// Explicit-stack structural equality step for arbitrarily deep ASTs, avoiding runtime `equal`'s 512-level cap.
pub fn xa_ast_equal_step(a: Val, b: Val, stk: Val) -> Val {
    if al_eq(a, b) {
        if f64p(a) {
            if (a == b) {
                if stk.is_none() {
                    true
                } else {
                    xa_ast_equal_step(head(head(stk)), tail(head(stk)), tail(stk))
                }
            } else {
                None
            }
        } else if stk.is_none() {
            true
        } else {
            xa_ast_equal_step(head(head(stk)), tail(head(stk)), tail(stk))
        }
    } else if (pairp(a) && pairp(b)) {
        let ha = head(a);
        let hb = head(b);
        let ta = tail(a);
        let tb = tail(b);
        if al_eq(ha, hb) {
            if f64p(ha) {
                if (ha == hb) {
                    xa_ast_equal_step(ta, tb, stk)
                } else {
                    None
                }
            } else {
                xa_ast_equal_step(ta, tb, stk)
            }
        } else if ((pairp(ha) && pairp(hb)) || (vecp(ha) && vecp(hb))) {
            if (ta.is_none() && tb.is_none()) {
                xa_ast_equal_step(ha, hb, stk)
            } else {
                xa_ast_equal_step(ha, hb, cons(cons(ta, tb), stk))
            }
        } else if (pairp(ha) || pairp(hb) || vecp(ha) || vecp(hb)) {
            None
        } else if (ha == hb) {
            xa_ast_equal_step(ta, tb, stk)
        } else {
            None
        }
    } else if (vecp(a) && vecp(b)) {
        let na = a.len();
        if (!(na == b.len())) {
            None
        } else {
            let nstk = xa_std_push_elems(a, b, al_wrap((na - 1)), stk);
            if nstk.is_none() {
                true
            } else {
                xa_ast_equal_step(head(head(nstk)), tail(head(nstk)), tail(nstk))
            }
        }
    } else if (pairp(a) || pairp(b) || vecp(a) || vecp(b)) {
        None
    } else if (a == b) {
        if stk.is_none() {
            true
        } else {
            xa_ast_equal_step(head(head(stk)), tail(head(stk)), tail(stk))
        }
    } else {
        None
    }
}

/// Structural equality for AST expressions and bodies of arbitrary depth without hitting `equal`'s 512-level cap.
pub fn xa_ast_equal_p(a: Val, b: Val) -> Val {
    xa_ast_equal_step(a, b, None)
}

/// Decide whether a function's 1-expression body may be inlined by `xa-o2-try-inline-ctor-acc` or `xa-typ-fn-returns-raw-i64-p`
/// so `stub-funs` retains it verbatim for parallel `-O2` workers while stripping all other function bodies.
pub fn xa_o2_rw_keep_frec_p(frec: Val) -> Val {
    let body = nth(3, frec);
    if (body.is_none() || (!tail(body).is_none())) {
        None
    } else {
        let b0 = head(body);
        if (pairp(b0).is_none() || symbolp(head(b0)).is_none()) {
            None
        } else {
            let bh = head(b0).to_string();
            let arity = nth(1, frec);
            let params = nth(2, frec);
            if ((bh == "vec") ||
                (bh == "__xa_raw_f64_struct") ||
                (bh == "__xa_raw_i64_struct") ||
                (bh == "vec-ref") ||
                (bh == "__xa_raw_f64_ref") ||
                (bh == "__xa_raw_i64_ref")) {
                (xa_ast_exceeds_depth_p(body, 200)).is_none()
            } else if ((arity == 1) &&
                pairp(params) &&
                symbolp(head(params)) &&
                (al_truthy(&(xa_o2_adt_acc_body_p(b0, head(params).to_string(), None))) ||
                    al_truthy(&(xa_o2_pred_body_p(b0, head(params).to_string(), None))))) {
                (xa_ast_exceeds_depth_p(body, 200)).is_none()
            } else {
                None
            }
        }
    }
}

/// Build a compact stub function table for parallel `-O2` rewrite workers (keeping inlineable ctor/acc/pred bodies,
/// stripping all other AST bodies to `(list 0)` so IPC never ships the full module AST to every worker).
pub fn xa_o2_rw_build_stubs(names: Val, funs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if frec.is_none() {
            xa_o2_rw_build_stubs(tail(names), funs, acc)
        } else {
            let stub = if al_truthy(&(xa_o2_rw_keep_frec_p(frec))) {
                frec
            } else {
                vec![head(frec), nth(1, frec), None, (if (nth(3, frec)).is_none() { None } else { vec![0] })]
            };
            xa_o2_rw_build_stubs(tail(names), funs, xa_sb_put(fn_, stub, acc))
        }
    }
}

/// Precompute single-return status (`1` vs `2`) for every `noalloc0` function so parallel CSE never needs callee AST bodies.
pub fn xa_o2_precompute_noalloc_retcnts(names: Val, noalloc0: Val, funs: Val, globs: Val, retcnts: Val) -> Val {
    if names.is_none() {
        retcnts
    } else {
        let fn_ = head(names);
        if (al_truthy(&(xa_sb_has_p(fn_, noalloc0))) && (xa_sb_get_val(fn_, retcnts)).is_none()) {
            let v = (if al_truthy(&(xa_o2_function_single_ret_p(fn_, funs, globs, retcnts))) { 1 } else { 2 });
            xa_o2_precompute_noalloc_retcnts(tail(names), noalloc0, funs, globs, xa_sb_put(fn_, v, retcnts))
        } else {
            xa_o2_precompute_noalloc_retcnts(tail(names), noalloc0, funs, globs, retcnts)
        }
    }
}

/// Partition functions into depth-safe `(fn frec mres)` items (<=200) for parallel `-O2` rewriting and `deep` names for sequential fallback.
pub fn xa_o2_rw_collect_items(names: Val, funs: Val, mres_tbl: Val, safe: Val, deep: Val) -> Val {
    if names.is_none() {
        cons(reverse(safe), reverse(deep))
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let body = (if frec.is_none() { None } else { nth(3, frec) });
        if (frec.is_none() || body.is_none()) {
            xa_o2_rw_collect_items(tail(names), funs, mres_tbl, safe, deep)
        } else if al_truthy(&(xa_ast_exceeds_depth_p(body, 200))) {
            xa_o2_rw_collect_items(tail(names), funs, mres_tbl, safe, cons(fn_, deep))
        } else {
            xa_o2_rw_collect_items(tail(names), funs, mres_tbl, cons(vec![fn_, frec, xa_sb_get_val(fn_, mres_tbl)], safe), deep)
        }
    }
}

/// Worker running `-O2` AST rewrites over one chunk of `(fn frec mres)` items using compact `stub-funs` and computing
/// updated `mres` in parallel; returns `(fn nfrec nmres)` or `(deep . fn)` for >200-deep rewritten bodies.
pub fn xa_o2_rw_chunk_loop(items: Val, stubs: Val, globs: Val, fseed: Val, tfn: Val, typtbl: Val, totaltbl0: Val, noalloc0: Val, fncaps: Val, hasraw: Val, retcnts: Val, utbl: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        let fn_ = nth(0, it);
        let frec = nth(1, it);
        let mhit = nth(2, it);
        let params = nth(2, frec);
        let body = nth(3, frec);
        let ft0 = (if typtbl.is_none() { None } else { head(typtbl) });
        let fhit = xa_sb_get_val(fn_, ft0);
        let ptypes = (if fhit.is_none() { None } else { head(fhit) });
        let mset = nth(2, (if (!mhit.is_none()) { mhit } else { xa_analyze_fn_body_with(params, body) }));
        let allowbig = xa_o2_raw_i64_ctor_body_p(fn_, body, typtbl);
        let tenv0 = xa_typ_env_bind_params(params, ptypes, None);
        let sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, mset, None);
        let ctxinfo = vec![
            fn_,
            stubs,
            tfn,
            typtbl,
            totaltbl0,
            noalloc0,
            fncaps,
            globs,
            hasraw,
            retcnts,
            xa_o2_fn_uniq_names(fn_, params, body, utbl)
        ];
        let pseed = xa_o2_bshad_names(params, xa_sym_set_add_list(params, fseed));
        let rw = xa_o2_rw_fixpt_pseed(body, pseed, stubs, mset, globs, ctxinfo, tenv0, sfenv0, 0, None);
        let nbody = head(rw);
        let fchg = tail(rw);
        let nacc = if al_truthy(&(fchg)) {
            if al_truthy(&(xa_ast_exceeds_depth_p(nbody, 200))) {
                cons(cons(sym("deep"), fn_), acc)
            } else {
                {
                    let nfrec = vec![nth(0, frec), nth(1, frec), params, nbody];
                    let nmres = xa_analyze_fn_body_with(params, nbody);
                    cons(vec![fn_, nfrec, nmres], acc)
                }
            }
        } else {
            acc
        };
        xa_o2_rw_chunk_loop(tail(items), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, nacc)
    }
}

/// `pmap-vec` worker entry rewriting one slice of functions under `-O2`.
pub fn xa_o2_rw_chunk_worker(task: Val) -> Val {
    xa_o2_rw_chunk_loop(nth(0, task), nth(1, task), nth(2, task), nth(3, task), nth(4, task), nth(5, task), nth(6, task), nth(7, task), nth(8, task), nth(9, task), nth(10, task), nth(11, task), None)
}

/// Split a name list into `k` contiguous slices for parallel `-O2` AST rewriting.
pub fn xa_o2_split_names_loop(names: Val, remk: Val, q: Val, r: Val, acc: Val) -> Val {
    if (remk <= 0) {
        reverse(acc)
    } else {
        let sz = al_wrap((q + (if (r > 0) { 1 } else { 0 })));
        let sp = xa_be_a64_par_take_drop(names, sz, None);
        xa_o2_split_names_loop(tail(sp), al_wrap((remk - 1)), q, (if (r > 0) { al_wrap((r - 1)) } else { 0 }), cons(head(sp), acc))
    }
}

/// Build a vector of parallel worker tasks from split `(fn frec mres)` chunks and compact `stub-funs`.
pub fn xa_o2_mk_rw_tasks_loop(chunks: Val, stubs: Val, globs: Val, fseed: Val, tfn: Val, typtbl: Val, totaltbl0: Val, noalloc0: Val, fncaps: Val, hasraw: Val, retcnts: Val, utbl: Val, acc: Val) -> Val {
    if chunks.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_o2_mk_rw_tasks_loop(tail(chunks), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, cons(
            vec![
                head(chunks),
                stubs,
                globs,
                fseed,
                tfn,
                typtbl,
                totaltbl0,
                noalloc0,
                fncaps,
                hasraw,
                retcnts,
                utbl
            ],
            acc
        ))
    }
}

/// Apply one worker's `(fn nfrec nmres)` updates onto `funs` and `mres`, collecting `(deep . fn)` names for sequential fallback.
pub fn xa_o2_apply_rw_updates_mres(upds: Val, funs: Val, mres: Val, chg: Val, deep: Val) -> Val {
    if upds.is_none() {
        vec![funs, chg, deep, mres]
    } else {
        let u = head(upds);
        if al_eq(head(u), sym("deep")) {
            xa_o2_apply_rw_updates_mres(tail(upds), funs, mres, true, cons(tail(u), deep))
        } else {
            let fn_ = nth(0, u);
            let nfrec = nth(1, u);
            let wmr = nth(2, u);
            let nmres = (if mres.is_none() { None } else { xa_sb_put(fn_, wmr, mres) });
            xa_o2_apply_rw_updates_mres(tail(upds), xa_sb_put(fn_, nfrec, funs), nmres, true, deep)
        }
    }
}

/// Merge all parallel `-O2` worker update lists into `funs` and `mres` in deterministic chunk order.
pub fn xa_o2_merge_rw_vec_mres(res_vec: Val, idx: Val, n: Val, funs: Val, mres: Val, chg: Val, deep: Val) -> Val {
    if (idx >= n) {
        vec![funs, chg, reverse(deep), mres]
    } else {
        let pr = xa_o2_apply_rw_updates_mres(al_at(res_vec, idx), funs, mres, chg, deep);
        xa_o2_merge_rw_vec_mres(res_vec, al_wrap((idx + 1)), n, nth(0, pr), nth(3, pr), nth(1, pr), nth(2, pr))
    }
}

/// Run `-O2` AST rewrites across all functions (parallelizing via `pmap-vec` with compact `stub-funs` and 4/8/16 workers
/// for non-sandbox modules with >=160 defs), reusing and updating `mres-tbl` and returning `(list funs chg mres1)`.
/// The two paths are not interchangeable: the sequential loop lets later functions see earlier rewritten bodies (e.g.
/// generated constructors/accessors), while workers see the original stubs, so moving this threshold changes `-O2` code.
pub fn xa_o2_rw_defuns_par_mres(names: Val, funs: Val, globs: Val, fseed: Val, tfn: Val, typtbl: Val, totaltbl0: Val, noalloc0: Val, fncaps: Val, hasraw: Val, retcnts: Val, mres_tbl: Val, sb: Val, utbl: Val) -> Val {
    let n = xa_list_len(names);
    if (sb.is_none() && (n >= 160)) {
        let pr = xa_o2_rw_collect_items(names, funs, mres_tbl, None, None);
        let safe = head(pr);
        let deep0 = tail(pr);
        let ns = xa_list_len(safe);
        if (ns < 80) {
            xa_o2_rw_defuns_loop_mres(
                names,
                funs,
                globs,
                fseed,
                tfn,
                typtbl,
                totaltbl0,
                noalloc0,
                fncaps,
                hasraw,
                retcnts,
                mres_tbl,
                None,
                utbl
            )
        } else {
            let stubs = xa_o2_rw_build_stubs(names, funs, None);
            let retcnts1 = if noalloc0.is_none() {
                retcnts
            } else {
                xa_o2_precompute_noalloc_retcnts(names, noalloc0, funs, globs, retcnts)
            };
            let nw = (if (ns >= 640) { 16 } else { (if (ns >= 320) { 8 } else { 4 }) });
            let chunks = xa_o2_split_names_loop(safe, nw, al_wrap(al_div(ns, nw)), al_mod(ns, nw), None);
            let tasks = xa_o2_mk_rw_tasks_loop(chunks, stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts1, utbl, None);
            let res_vec = pmap_vec(xa_o2_rw_chunk_worker, tasks);
            let mr = xa_o2_merge_rw_vec_mres(res_vec, 0, res_vec.len(), funs, mres_tbl, None, None);
            let funs1 = nth(0, mr);
            let chg1 = nth(1, mr);
            let deep = xa_append_fast(deep0, nth(2, mr));
            let mres1 = nth(3, mr);
            if deep.is_none() {
                vec![funs1, chg1, mres1]
            } else {
                xa_o2_rw_defuns_loop_mres(
                    deep,
                    funs1,
                    globs,
                    fseed,
                    tfn,
                    typtbl,
                    totaltbl0,
                    noalloc0,
                    fncaps,
                    hasraw,
                    retcnts1,
                    mres1,
                    chg1,
                    utbl
                )
            }
        }
    } else {
        xa_o2_rw_defuns_loop_mres(
            names,
            funs,
            globs,
            fseed,
            tfn,
            typtbl,
            totaltbl0,
            noalloc0,
            fncaps,
            hasraw,
            retcnts,
            mres_tbl,
            None,
            utbl
        )
    }
}

/// Top-level `-O2` AST optimization driver reusing precomputed `mres0` (also after a stripping pass that left the function
/// table and order untouched), optionally skipping redundant generic pre-check when callers already ran
/// `xa-o2-precheck-types-with`, and returning `(list mod2 rwchg mres1)`.
pub fn xa_o2_transform_mod_mres_opts(mod0: Val, mres0: Val, skip_gchk: Val) -> Val {
    let tt0 = xa_cmod_typtbl(mod0);
    let st0 = (if tt0.is_none() { None } else { head(tail(tt0)) });
    let notc = (!((xa_nth_safe(6, xa_cmod_cflags(mod0))).is_none()));
    let hasgen0 = al_or(
        xa_cmod_strict_types_p(mod0),
        || if (!st0.is_none()) {
            al_or(
                xa_sb_has_p(" ?has_gen", st0),
                || al_or(
                    if al_truthy(&(xa_sb_has_p(" ?has_ho_strong", st0))) {
                        ((!al_truthy(&(xa_typ_table_empty_p(tt0)))) || xa_cmod_sandbox_p(mod0).is_none())
                    } else {
                        None
                    },
                    || if al_truthy(&(xa_sb_has_p(" ?has_ho", st0))) {
                        (!al_truthy(&(xa_typ_table_empty_p(tt0))))
                    } else {
                        None
                    }
                )
            )
        } else {
            None
        }
    );
    let _gchk = if (skip_gchk.is_none() &&
            notc.is_none() &&
            al_truthy(&(hasgen0)) &&
            (xa_sb_has_p(" ?o2_transformed", st0)).is_none()) {
        xa_infer_types_mod_opts(xa_infer_fixparams_with(mod0, mres0), true, None)
    } else {
        None
    };
    let mod_ = xa_strip_let_ann_mod(mod0);
    let names = xa_cmod_xcmfunord(mod_);
    let funs0 = xa_cmod_xcmfuns(mod_);
    let sb = xa_cmod_sandbox_p(mod_);
    let mr0 = if ((!mres0.is_none()) &&
            (al_eq(mod_, mod0) ||
                (al_eq(funs0, xa_cmod_xcmfuns(mod0)) && al_eq(names, xa_cmod_xcmfunord(mod0))))) {
        mres0
    } else {
        xa_o2_mres_build(names, funs0, None)
    };
    let fseed = xa_o2_bshad_fns(names, None);
    let totaltbl0 = xa_o2_compute_totaltbl_with(mod_, mr0);
    let rw_total = if al_truthy(&(notc)) {
        {
            let tt = xa_cmod_typtbl(mod_);
            xa_o2_total_guard_free(names, totaltbl0, (if tt.is_none() { None } else { head(tt) }), None)
        }
    } else {
        totaltbl0
    };
    let hasraw = xa_o2_mod_has_raw_struct_p(mod_);
    let sr0 = xa_o2_noalloc_seed_with(names, funs0, hasraw, mr0, None, None);
    let noalloc0 = xa_o2_noalloc_fixpt(tail(sr0), funs0, head(sr0), hasraw);
    let rwr = xa_o2_rw_defuns_par_mres(names, funs0, xa_cmod_xcmglobs(mod_), fseed, xa_cmod_trace_fn(mod_), (if al_truthy(&(notc)) { None } else { xa_cmod_typtbl(mod_) }), rw_total, noalloc0, xa_cmod_fncaps(mod_), hasraw, xa_nth_safe(5, xa_cmod_cflags(mod_)), mr0, sb, xa_cmod_utbl(mod_));
    let nfuns = nth(0, rwr);
    let rwchg = nth(1, rwr);
    let mres1 = nth(2, rwr);
    let v = tail(tail(tail(mod_)));
    let mod1a = (if al_truthy(&(rwchg)) { xa_cmod_with_v(mod_, map_put(v, 0, nfuns)) } else { mod_ });
    let tt1 = xa_cmod_typtbl(mod1a);
    let st1 = (if tt1.is_none() { None } else { head(tail(tt1)) });
    let mod1 = if ((!st1.is_none()) && al_truthy(&(hasgen0))) {
        xa_cmod_set_typtbl(mod1a, vec![head(tt1), xa_sb_put(" ?o2_transformed", true, st1)])
    } else {
        mod1a
    };
    let lintbl = xa_o2_compute_lintbl_mres(mod1, rwchg.is_none(), noalloc0, totaltbl0, fseed, hasraw, mres1);
    let mod2 = xa_cmod_set_lintbl(
        xa_cmod_set_o2(
            mod1,
            vec![
                true,
                None,
                xa_cmod_typtbl(mod1),
                xa_cmod_cflags(mod1),
                xa_cmod_retguard(mod1),
                xa_cmod_extra(mod1)
            ]
        ),
        lintbl
    );
    vec![mod2, rwchg, mres1]
}

/// Queries whether a function parameter is certified for FBIP in-place HAMT map updates in `lintbl` (never a `&`
/// borrow parameter, whose caller still owns the map).
pub fn xa_o2_param_mlin_p(fname: Val, pname: Val, mod_: Val) -> Val {
    let mtbl = xa_lintbl_map(xa_cmod_lintbl(mod_));
    if mtbl.is_none() {
        None
    } else {
        let hit = xa_sb_get_val(fname, mtbl);
        if (!hit.is_none()) {
            if al_truthy(&(xa_str_in_list_p(pname, hit))) {
                (xa_o2_param_borrow_p(fname, pname, mod_)).is_none()
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Queries whether a function parameter is certified for FBIP in-place destructive `reverse` in `lintbl` (never a `&`
/// borrow parameter).
pub fn xa_o2_param_rlin_p(fname: Val, pname: Val, mod_: Val) -> Val {
    let rtbl = xa_lintbl_rev(xa_cmod_lintbl(mod_));
    if rtbl.is_none() {
        None
    } else {
        let hit = xa_sb_get_val(fname, rtbl);
        if (!hit.is_none()) {
            if al_truthy(&(xa_str_in_list_p(pname, hit))) {
                (xa_o2_param_borrow_p(fname, pname, mod_)).is_none()
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when a declared raw parameter type is a `&` borrow (Wave-T18): a symbol named exactly one of the borrow
/// container types, or a list headed by one. Whole names only, so `&rest`, `&open` and other markers never match.
pub fn xa_o2_borrow_rawt_p(rawt: Val) -> Val {
    let h = (if pairp(rawt) { head(rawt) } else { rawt });
    if symbolp(h) {
        if (!h.is_none()) {
            xa_str_in(
                string_downcase(h.to_string()),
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Element `i` of a list, or nil past its end (or for a non-list).
pub fn xa_o2_nth_or_nil(xs: Val, i: Val) -> Val {
    if pairp(xs).is_none() {
        None
    } else if (i <= 0) {
        head(xs)
    } else {
        xa_o2_nth_or_nil(tail(xs), (i - 1))
    }
}

/// Index of the parameter named `pname` in `params` from `i`, or -1.
pub fn xa_o2_param_index(params: Val, pname: Val, i: Val) -> Val {
    if pairp(params).is_none() {
        -1
    } else if (head(params).to_string() == pname) {
        i
    } else {
        xa_o2_param_index(tail(params), pname, (i + 1))
    }
}

/// True when parameter `pname` of module function `fname` is a `&` borrow: its uniqueness slot is `(bor . base)`, or
/// its raw type (kept under `" ?gfn:<name>"` in generic modules) is a borrow type (xa-o2-borrow-rawt-p).
pub fn xa_o2_param_borrow_p(fname: Val, pname: Val, mod_: Val) -> Val {
    let frec = xa_sb_get_val(fname, xa_cmod_xcmfuns(mod_));
    let idx = (if pairp(frec) { xa_o2_param_index(nth(2, frec), pname, 0) } else { -1 });
    let uh = xa_uq_utbl_get(fname, xa_cmod_utbl(mod_));
    let slot = (if (pairp(uh) && pairp(tail(uh))) { xa_o2_nth_or_nil(head(tail(uh)), idx) } else { None });
    let tt = xa_cmod_typtbl(mod_);
    let st = (if pairp(tt) { head(tail(tt)) } else { None });
    let gf = (if st.is_none() { None } else { xa_sb_get_val(concat(" ?gfn:", fname), st) });
    if (idx >= 0) {
        if (pairp(slot) && al_eq(head(slot), sym("bor"))) {
            true
        } else {
            (if pairp(gf) { xa_o2_borrow_rawt_p(xa_o2_nth_or_nil(head(gf), idx)) } else { None })
        }
    } else {
        None
    }
}

/// `mset` extended with every `&` borrow parameter of `fname` (xa-o2-param-borrow-p), so the HAMT map and `reverse`
/// linear-ownership seeds (xa-o2-mlin-init-flags, xa-o2-rlin-init-flags) never take a borrowed parameter as a candidate.
pub fn xa_o2_borrow_mset(fname: Val, params: Val, mod_: Val, mset: Val) -> Val {
    if pairp(params).is_none() {
        mset
    } else if al_truthy(&(xa_o2_param_borrow_p(fname, head(params).to_string(), mod_))) {
        xa_o2_borrow_mset(fname, tail(params), mod_, xa_avl_put(head(params).to_string(), true, mset))
    } else {
        xa_o2_borrow_mset(fname, tail(params), mod_, mset)
    }
}

/// Enforces static `--caps` permission for a builtin during `-O2` precheck to match `-O1` codegen rejections.
pub fn xa_o2_pre_cap_guard(hname: Val, cspec: Val) -> Val {
    if cspec.is_none() {
        true
    } else {
        let rc = xa_op_required_cap(hname);
        if ((!rc.is_none()) && (xa_cap_allowed_p(rc, tail(cspec))).is_none()) {
            panic!("{}", concat("Capability error in codegen: ", concat(hname, concat(" requires capability ", rc))));
        } else {
            true
        }
    }
}

/// `xa-o2-pre-cap-guard` for a direct builtin call, using its call-site capability (`xa-op-call-required-cap`).
pub fn xa_o2_pre_call_cap_guard(hname: Val, args: Val, cspec: Val) -> Val {
    if cspec.is_none() {
        true
    } else {
        let rc = xa_op_call_required_cap(hname, args);
        if ((!rc.is_none()) && (xa_cap_allowed_p(rc, tail(cspec))).is_none()) {
            panic!("{}", concat("Capability error in codegen: ", concat(hname, concat(" requires capability ", rc))));
        } else {
            true
        }
    }
}

/// Validates `let`/`let*` binding lists are proper lists of 2-element `(sym expr)` pairs during `-O2` precheck.
pub fn xa_o2_pre_let_bnds_ok_p(bnds: Val) -> Val {
    if bnds.is_none() {
        true
    } else if pairp(bnds).is_none() {
        None
    } else {
        let b = head(bnds);
        if (pairp(b) &&
            al_truthy(&(xa_asm_proper_list_p(b))) &&
            symbolp(head(b)) &&
            pairp(tail(b)) &&
            tail(tail(b)).is_none()) {
            xa_o2_pre_let_bnds_ok_p(tail(bnds))
        } else {
            None
        }
    }
}

/// Queues `let*` RHSs and body with sequentially extended lexical scope for `-O2` precheck.
pub fn xa_o2_pre_push_letstar(bnds: Val, body: Val, lex: Val, stk: Val) -> Val {
    if bnds.is_none() {
        xa_push_exprs_with(lex, stk, body)
    } else {
        let b = head(bnds);
        let s1 = cons(cons(nth(1, b), lex), stk);
        xa_o2_pre_push_letstar(tail(bnds), body, xa_avl_put(head(b).to_string(), true, lex), s1)
    }
}

/// Validates `cond` clauses and queues expressions up to the first unconditional catch-all (`t`/`else`/`otherwise`).
pub fn xa_o2_pre_push_cond(cls: Val, lex: Val, funs: Val, globs: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || xa_asm_proper_list_p(cl).is_none()) {
            panic!("{}", "Malformed cond clause");
        } else {
            let tst = head(cl);
            let iscatch = if ((tst == true) && (xa_sb_has_p("t", lex)).is_none()) {
                true
            } else {
                if ((tst == sym("else")) || (tst == sym("otherwise"))) {
                    xa_o2_tf_cond_kw_p(tst, lex, funs, globs)
                } else {
                    None
                }
            };
            if al_truthy(&(iscatch)) {
                xa_push_exprs_with(lex, stk, tail(cl))
            } else {
                xa_o2_pre_push_cond(tail(cls), lex, funs, globs, xa_push_exprs_with(lex, stk, cl))
            }
        }
    }
}

/// Validates `case` clauses and queues bodies up to the first default arm (`else`/`t`) during `-O2` precheck.
pub fn xa_o2_pre_push_case(cls: Val, lex: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || xa_asm_proper_list_p(cl).is_none()) {
            panic!("{}", "Malformed case clause");
        } else {
            let s1 = xa_push_exprs_with(lex, stk, tail(cl));
            if al_truthy(&(xa_case_is_def_head_p(head(cl)))) {
                s1
            } else {
                xa_o2_pre_push_case(tail(cls), lex, s1)
            }
        }
    }
}

/// Whitelist of compiler-synthesized internal range/paren/subtag helpers accepted by `-O2` precheck at fixed arities.
pub fn xa_o2_pre_special_call_p(hn: Val, argc: Val) -> Val {
    (
        ((hn == "xa-std-lparen") && (argc == 0)) ||
        (
            ((hn == "xa-std-rparen") && (argc == 0)) ||
            (
                ((hn == "__xa_plain_vec_p") && (argc == 1)) ||
                (
                    ((hn == "__xa_raw_f64_struct_p") && (argc == 3)) ||
                    (
                        ((hn == "__xa_raw_i64_struct_p") && (argc == 3)) ||
                        (
                            ((hn == "__xa_str_range_to_sym") && (argc == 3)) ||
                            (
                                ((hn == "__xa_str_range_to_str") && (argc == 3)) ||
                                (
                                    ((hn == "__xa_slice_chk") && (argc == 3)) ||
                                    (
                                        ((hn == "__xa_map_get_str_range") && (argc == 4)) ||
                                        ((hn == "__xa_str_range_eq") && (argc == 4))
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

/// Validates call arity (<=1030 args), capability permission, and binding existence for `-O2` == `-O1` error parity.
pub fn xa_o2_pre_check_call(hn: Val, args: Val, argc: Val, lex: Val, rem: Val, funs: Val, globs: Val, cspec: Val, intop: Val) -> Val {
    if ((hn == "__xa_par_vec") ||
        (hn == "__xa_par_ref") ||
        (hn == "__xa_par_run") ||
        (hn == "__xa_future") ||
        (hn == "__xa_ffi_cb")) {
        let _ac = (if (hn == "__xa_par_vec") { true } else { (if (hn == "__xa_par_ref") { xa_arity_check(hn, cons(2, 2), argc) } else { (if (hn == "__xa_ffi_cb") { {
            xa_o2_pre_cap_guard(hn, cspec);
            xa_arity_check(hn, cons(3, 3), argc)
        } } else { xa_arity_check(hn, cons(1, 1), argc) }) }) });
        xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
    } else if (!((xa_sb_has_p(hn, lex)).is_none())) {
        xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
    } else if (al_truthy(&(xa_nt_cast_head_p(hn))) && (argc == 2)) {
        xa_o2_pre_loop(xa_push_exprs_with(lex, rem, tail(args)), funs, globs, cspec, intop)
    } else if al_truthy(&(xa_o2_pre_special_call_p(hn, argc))) {
        xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
    } else {
        let fhit = xa_sb_get(hn, funs);
        if fhit.is_none().is_none() {
            let frec = tail(fhit);
            let ar = nth(1, frec);
            let _ac = (if (ar < 0) { true } else { xa_arity_check(hn, cons(ar, ar), argc) });
            if (argc > 1030) {
                panic!("{}", "Too many call arguments (max 1030)");
            } else {
                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
            }
        } else {
            let bn = xa_bi_name(hn);
            let binfo = xa_builtin_info(bn);
            if binfo.is_none().is_none() {
                let _cg = xa_o2_pre_call_cap_guard(bn, args, cspec);
                let _ac = xa_arity_check(bn, xa_builtin_arity_range(bn, head(binfo)), argc);
                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
            } else if ((hn == "t") || (hn == "nil")) {
                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
            } else {
                panic!("{}", concat("Unbound variable: ", hn));
            }
        }
    }
}

/// Single-pass explicit-stack validator matching every `-O1` compile-time rejection before `-O2` DCE/folding
/// can erase dead errors.
pub fn xa_o2_pre_loop(stk: Val, funs: Val, globs: Val, cspec: Val, intop: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let lex = tail(top);
        if (expr.is_none() || numberp(expr) || stringp(expr) || al_eq(expr, true)) {
            xa_o2_pre_loop(rem, funs, globs, cspec, intop)
        } else if symbolp(expr) {
            let nm = expr.to_string();
            if (al_truthy(&(xa_sb_has_p(nm, lex))) ||
                (nm == "t") ||
                (nm == "nil") ||
                al_truthy(&(xa_sb_has_p(nm, funs)))) {
                xa_o2_pre_loop(rem, funs, globs, cspec, intop)
            } else {
                let bn = xa_bi_name(nm);
                if (!xa_builtin_info(bn).is_none()) {
                    let _cg = xa_o2_pre_cap_guard(bn, cspec);
                    xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                } else {
                    panic!("{}", concat("Unbound variable: ", nm));
                }
            }
        } else if pairp(expr).is_none() {
            xa_o2_pre_loop(rem, funs, globs, cspec, intop)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            let argc = xa_chk_plen(args, 0);
            if (argc < 0) {
                panic!("{}", "Malformed form: improper list");
            } else if symbolp(hd).is_none() {
                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, expr), funs, globs, cspec, intop)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    if (!(argc == 1)) {
                        panic!("{}", "Malformed quote form");
                    } else {
                        xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                    }
                } else if __xar_case_k == sym("if") {
                    if ((argc < 2) || (argc > 3)) {
                        panic!("{}", "Malformed if form");
                    } else {
                        xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                    }
                } else if __xar_case_k == sym("let") {
                    if ((argc < 1) || xa_o2_pre_let_bnds_ok_p(head(args)).is_none()) {
                        panic!("{}", "Malformed let form");
                    } else {
                        let bnds = head(args);
                        let s1 = xa_push_let_rhss(bnds, lex, rem);
                        let nlex = xa_sym_set_add_list(xa_cap_let_names(bnds, None), lex);
                        xa_o2_pre_loop(xa_push_exprs_with(nlex, s1, tail(args)), funs, globs, cspec, intop)
                    }
                } else if __xar_case_k == sym("let*") {
                    if ((argc < 1) || xa_o2_pre_let_bnds_ok_p(head(args)).is_none()) {
                        panic!("{}", "Malformed let* form");
                    } else {
                        xa_o2_pre_loop(xa_o2_pre_push_letstar(head(args), tail(args), lex, rem), funs, globs, cspec, intop)
                    }
                } else if __xar_case_k == sym("mv-let") {
                    if ((argc < 2) || xa_asm_proper_list_p(head(args)).is_none()) {
                        panic!("{}", "Malformed mv-let form");
                    } else {
                        let _idok = xa_pure_id_chk(head(args));
                        let pns = xa_pure_param_names(head(args), None);
                        let nlex = xa_sym_set_add_list(pns, lex);
                        xa_o2_pre_loop(cons(cons(nth(1, args), lex), xa_push_exprs_with(nlex, rem, tail(tail(args)))), funs, globs, cspec, intop)
                    }
                } else if __xar_case_k == sym("lambda") {
                    if ((argc < 1) || xa_asm_proper_list_p(head(args)).is_none()) {
                        panic!("{}", "Malformed lambda form");
                    } else if (xa_list_len(head(args)) > 1030) {
                        panic!("{}", "Too many function parameters (max 1030)");
                    } else {
                        let _idok = xa_pure_id_chk(head(args));
                        let lh = xa_parse_lambda_hdr(args);
                        let pns = nth(1, lh);
                        let lbody = nth(4, lh);
                        let _lmc = if al_truthy(&(intop)) {
                            xa_analyze_fn_body_with(xa_append_fast(pns, xa_avl_keys_stk(vec![lex], None)), lbody)
                        } else {
                            None
                        };
                        if (al_truthy(&(intop)) && head(_lmc).is_none().is_none()) {
                            panic!("{}", "Pure error: TAG_CELL mutable closure box is not supported");
                        } else {
                            let nlex = xa_sym_set_add_list(pns, lex);
                            xa_o2_pre_loop(xa_push_exprs_with(nlex, rem, lbody), funs, globs, cspec, intop)
                        }
                    }
                } else if __xar_case_k == sym("case") {
                    if (argc < 1) {
                        panic!("{}", "Malformed case form");
                    } else {
                        xa_o2_pre_loop(xa_o2_pre_push_case(tail(args), lex, cons(cons(head(args), lex), rem)), funs, globs, cspec, intop)
                    }
                } else if __xar_case_k == sym("cond") {
                    xa_o2_pre_loop(xa_o2_pre_push_cond(args, lex, funs, globs, rem), funs, globs, cspec, intop)
                } else if __xar_case_k == sym("setq") {
                    panic!("{}", "Pure error: Alien is strictly pure; setq is not supported");
                } else if __xar_case_k == sym("while") {
                    panic!("{}", "Pure error: Alien is strictly pure; while is not supported");
                } else if __xar_case_k == sym("defvar") {
                    panic!("{}", "Pure error: Alien is strictly pure; defvar is not supported");
                } else if __xar_case_k == sym("return-val") {
                    xa_o2_pre_loop((if pairp(args) { cons(cons(head(args), lex), rem) } else { rem }), funs, globs, cspec, intop)
                } else if __xar_case_k == sym("progn") || __xar_case_k == sym("and") || __xar_case_k == sym("or") || __xar_case_k == sym("values") || __xar_case_k == sym("with-arena") || __xar_case_k == sym("catch-return") {
                    xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                } else {
                    let hn = hd.to_string();
                    if ((hn.len() > 0) && (al_at(hn, 0) == 95)) {
                        if (hn == "__xa_vec_lit") {
                            xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                        } else if (hn == "__xa_contract_fail") {
                            xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        } else if (hn == "__xa_contract_nonnegative") {
                            let _ac = xa_arity_check(">=", cons(2, 2), argc);
                            xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        } else if ((hn == "__xa_raw_f64_struct") || (hn == "__xa_raw_i64_struct")) {
                            if (argc < 1) {
                                panic!("{}", concat("Malformed ", hn));
                            } else {
                                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, tail(args)), funs, globs, cspec, intop)
                            }
                        } else if ((hn == "__xa_raw_f64_ref") || (hn == "__xa_raw_i64_ref")) {
                            if (!(argc == 2)) {
                                panic!("{}", concat("Malformed ", hn));
                            } else {
                                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                            }
                        } else if (hn == "__xa_plain_vec_p") {
                            if (!(argc == 1)) {
                                panic!("{}", "Malformed __xa_plain_vec_p");
                            } else {
                                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                            }
                        } else if ((hn == "__xa_raw_f64_struct_p") || (hn == "__xa_raw_i64_struct_p")) {
                            if (!(argc == 3)) {
                                panic!("{}", concat("Malformed ", hn));
                            } else {
                                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                            }
                        } else if (hn == "__xa_lam_ret") {
                            if ((!(argc == 1)) || stringp(head(args)).is_none()) {
                                panic!("{}", "Malformed __xa_lam_ret");
                            } else {
                                xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                            }
                        } else if (hn == "__xa_setq") {
                            if ((!(argc == 2)) || symbolp(head(args)).is_none()) {
                                panic!("{}", "Malformed __xa_setq form");
                            } else {
                                let vnm = head(args).to_string();
                                if (xa_sb_has_p(vnm, lex)).is_none() {
                                    panic!("{}", concat("Pure error: __xa_setq requires unboxed local slot: ", vnm));
                                } else {
                                    xa_o2_pre_loop(cons(cons(nth(1, args), lex), rem), funs, globs, cspec, intop)
                                }
                            }
                        } else if (hn == "__xa_uniq") {
                            if ((argc < 2) || (argc > 4)) {
                                panic!("{}", "Malformed __xa_uniq form");
                            } else {
                                xa_o2_pre_loop(cons(cons(nth(1, args), lex), rem), funs, globs, cspec, intop)
                            }
                        } else if (hn == "__xa_while") {
                            if (argc < 1) {
                                panic!("{}", "Malformed __xa_while form");
                            } else {
                                xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                            }
                        } else {
                            xa_o2_pre_check_call(hn, args, argc, lex, rem, funs, globs, cspec, intop)
                        }
                    } else {
                        xa_o2_pre_check_call(hn, args, argc, lex, rem, funs, globs, cspec, intop)
                    }
                }
            }
        }
    }
}

/// Validates parameter counts (<=1030), form shapes, `TAG_CELL` bans, and bodies for all module functions in
/// `-O2` precheck, reusing precomputed `mres-tbl` entries when available.
pub fn xa_o2_pre_check_defuns_with(names: Val, funs: Val, globs: Val, cspec: Val, mres_tbl: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if frec.is_none() {
            xa_o2_pre_check_defuns_with(tail(names), funs, globs, cspec, mres_tbl)
        } else {
            let params = nth(2, frec);
            let body = nth(3, frec);
            if body.is_none() {
                xa_o2_pre_check_defuns_with(tail(names), funs, globs, cspec, mres_tbl)
            } else if (xa_list_len(params) > 1030) {
                panic!("{}", "Too many function parameters (max 1030)");
            } else if (xa_asm_proper_list_p(params).is_none() ||
                xa_o2_sc_all_syms_p(params).is_none() ||
                xa_asm_proper_list_p(body).is_none()) {
                panic!("{}", concat("Malformed defun form: ", fn_));
            } else {
                let mhit = xa_sb_get_val(fn_, mres_tbl);
                let mc = (if (!mhit.is_none()) { mhit } else { xa_analyze_fn_body_with(params, body) });
                if head(mc).is_none().is_none() {
                    panic!("{}", "Pure error: TAG_CELL mutable closure box is not supported");
                } else {
                    let lex0 = xa_sym_set_add_list(params, None);
                    let _ok = xa_o2_pre_loop(xa_push_exprs_with(lex0, None, body), funs, globs, cspec, None);
                    xa_o2_pre_check_defuns_with(tail(names), funs, globs, cspec, mres_tbl)
                }
            }
        }
    }
}

/// Seed -O2 pre-check function table with (extern-c ...) declarations so FFI calls validate arity cleanly.
pub fn xa_o2_pre_seed_ffi_externs(exts: Val, funs: Val) -> Val {
    if exts.is_none() {
        funs
    } else {
        let d = head(exts);
        let anm = xa_ffi_ext_alien_name(d);
        let ar = xa_ffi_list_len(xa_ffi_ext_params(d));
        xa_o2_pre_seed_ffi_externs(tail(exts), xa_sb_put(anm, vec![None, ar], funs))
    }
}

/// Entry point running `-O1`-equivalent compile-time validation reusing precomputed `mres-tbl`.
pub fn xa_o2_precheck_mod_with(mod_: Val, mres_tbl: Val) -> Val {
    let gord = xa_cmod_xcmglobord(mod_);
    if (!gord.is_none()) {
        panic!("{}", concat("Pure error: mutable globals are not supported: ", tail(head(gord))));
    } else {
        let ffi = xa_cmod_ffi(mod_);
        let exts = (if pairp(ffi) { head(ffi) } else { None });
        let funs = xa_o2_pre_seed_ffi_externs(exts, xa_cmod_xcmfuns(mod_));
        let globs = xa_cmod_xcmglobs(mod_);
        let cspec = xa_cmod_caps(mod_);
        let _ok1 = xa_o2_pre_check_defuns_with(xa_cmod_xcmfunord(mod_), funs, globs, cspec, mres_tbl);
        let _ok2 = xa_o2_pre_loop(xa_push_exprs_with(None, None, xa_cmod_xcmtops(mod_)), funs, globs, cspec, true);
        mod_
    }
}

/// Verifies a function has unique non-reserved parameter names and 1–4 `f64`-typed parameters for `$f64` ABI
/// eligibility.
pub fn xa_o2_f64abi_count_f64(params: Val, ptypes: Val, seen: Val, nf64: Val) -> Val {
    if params.is_none() {
        ((nf64 >= 1) && (nf64 <= 4))
    } else {
        let p = head(params).to_string();
        if ((p == "nil") || (p == "t") || (!((xa_sb_has_p(p, seen)).is_none()))) {
            None
        } else {
            let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
            let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
            if (pt == "f64") {
                if (nf64 >= 4) {
                    None
                } else {
                    xa_o2_f64abi_count_f64(tail(params), rpt, xa_avl_put(p, true, seen), (nf64 + 1))
                }
            } else {
                xa_o2_f64abi_count_f64(tail(params), rpt, xa_avl_put(p, true, seen), nf64)
            }
        }
    }
}

