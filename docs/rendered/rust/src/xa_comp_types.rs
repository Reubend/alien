// [Alien pure view (rust) | 189 fns, 0 structs | 0 effectful]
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

/// Builds a list of `n` `0` (`any`) gradual-type tags.
pub fn xa_typ_mk_zeros(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_typ_mk_zeros((n - 1), cons(0, acc))
    }
}

/// Returns the tail (result-producing) expression of a `progn`/`let`/clause body list.
pub fn xa_typ_last_expr(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        xa_typ_last_expr(tail(xs))
    }
}

/// Lattice join of two gradual types: ignores unreachable `"__err__"` branches and widens mismatches to `0` (`any`).
pub fn xa_typ_join2(acc: Val, val: Val) -> Val {
    if (val == "__err__") {
        acc
    } else if (val == 0) {
        0
    } else if acc.is_none() {
        val
    } else if (acc == val) {
        acc
    } else if (((acc == 1) && (val == "i64b")) || ((acc == "i64b") && (val == 1))) {
        1
    } else if (((acc == "i64b") && (val == "int")) || ((acc == "int") && (val == "i64b"))) {
        "int"
    } else {
        0
    }
}

/// Tests whether a mono-pass descriptor is one of the numeric scalars (`1` is `i64`, `"i64b"` is signed 64-bit literal).
pub fn xa_typ_num_base_mono_p(d: Val) -> Val {
    ((d == 1) || ((d == "i64b") || ((d == "int") || ((d == "num") || (d == "f64")))))
}

/// Mono-pass result type of a 2-argument `+`/`-`/`*`/`/`: keeps the legacy `f64 x f64 -> f64` and
/// `otherwise gradual` rules untouched, and adds the exact lattice once an `int` or `num` operand appears
/// (`i64 x int -> int`, `int x f64 -> num`, `num x anything-numeric -> num`), so an inexact result never
/// reaches an `i64`, `int` or `f64` slot unchecked.
pub fn xa_typ_num_res_mono(a: Val, b: Val) -> Val {
    if ((a == "f64") && (b == "f64")) {
        "f64"
    } else if (if al_truthy(&(xa_typ_num_base_mono_p(a))) { xa_typ_num_base_mono_p(b) } else { None }).is_none() {
        0
    } else if ((xa_str_in(a, "int", "num")).is_none() && (xa_str_in(b, "int", "num")).is_none()) {
        0
    } else if (((a == 1) || (a == "i64b") || (a == "int")) && ((b == 1) || (b == "i64b") || (b == "int"))) {
        "int"
    } else {
        "num"
    }
}

/// Mono descriptor of an integer literal in Pass A: a 61-bit fixnum is `i64` (`1`); a BigInt inside the signed
/// 64-bit range stays gradual (`0`) in Pass A so Pass B (`xa-gtyp-int-lit-type` -> `"i64b"`) enforces flow-sensitive
/// `(? i64)` narrowing, strict-mode non-numeric rejections, and nominal newtype isolation; anything wider is `int`.
pub fn xa_typ_int_lit_type(x: Val) -> Val {
    if al_truthy(&(xa_fixnum_fits(x))) {
        1
    } else if ((x >= -9223372036854775808) && (x <= 9223372036854775807)) {
        0
    } else {
        "int"
    }
}

/// Mono-pass type of a `quote` literal: `nil`/`t`/`f64`/number/string/symbol/vec map to their scalar type, a pair
/// literal is `"pair"` (or `"vec"` when it is a `__xa_vec_lit` wrapper), and anything unexpected stays gradual (`0`).
pub fn xa_typ_quote_type(qv: Val) -> Val {
    if qv.is_none() {
        0
    } else if al_eq(qv, true) {
        "bool"
    } else if f64p(qv) {
        "f64"
    } else if numberp(qv) {
        xa_typ_int_lit_type(qv)
    } else if stringp(qv) {
        "str"
    } else if symbolp(qv) {
        xa_sym_mk(qv.to_string())
    } else if pairp(qv) {
        if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_vec_lit")) {
            "vec"
        } else {
            "pair"
        }
    } else if vecp(qv) {
        "vec"
    } else {
        0
    }
}

/// Queues short-circuit operands that must have the selected truth value.
pub fn xa_typ_f64_push_tests(tests: Val, truth: Val, stk: Val) -> Val {
    if pairp(tests) {
        xa_typ_f64_push_tests(tail(tests), truth, cons(cons(head(tests), truth), stk))
    } else {
        stk
    }
}

/// Names the scalar type a 1-argument numeric predicate proves about its argument, or `nil` for every other
/// builtin: `f64p` proves `f64`, `integerp` proves the exact `int`, and `fixnump` proves the 61-bit `i64`.
pub fn xa_typ_scalar_pred_target(name: Val) -> Val {
    if (name == "f64p") {
        "f64"
    } else if (name == "integerp") {
        "int"
    } else if (name == "fixnump") {
        "i64"
    } else {
        None
    }
}

/// Collects `(local . proved-scalar-type)` facts from unshadowed `f64p` / `integerp` / `fixnump` calls along a test path.
pub fn xa_typ_f64_test_vars(stk: Val, env: Val, funs: Val, mset: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let test = head(head(stk));
        let truth = tail(head(stk));
        let rem = tail(stk);
        if (pairp(test) && symbolp(head(test))) {
            let hn = head(test).to_string();
            let c0 = (if (hn.len() > 0) { al_at(hn, 0) } else { 0 });
            let args = tail(test);
            if ((al_truthy(&(truth)) && (c0 == 97) && (hn == "and")) ||
                (truth.is_none() && (c0 == 111) && (hn == "or"))) {
                xa_typ_f64_test_vars(xa_typ_f64_push_tests(args, truth, rem), env, funs, mset, acc)
            } else if (((c0 == 101) || (c0 == 95)) && pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
                let eqf = xa_sym_mono_eq_fact(hn, args, env, funs, mset, truth);
                xa_typ_f64_test_vars(rem, env, funs, mset, (if eqf.is_none() { acc } else { cons(eqf, acc) }))
            } else if (pairp(args) &&
                tail(args).is_none() &&
                ((c0 == 110) || (c0 == 102) || (c0 == 105) || (c0 == 95))) {
                let is_al = (if (c0 == 95) { xa_bi_alias_p(hn) } else { None });
                let name = (if al_truthy(&(is_al)) { xa_bi_name(hn) } else { hn });
                let isnot = (name == "not");
                let tgt = (if symbolp(head(args)) { xa_typ_scalar_pred_fact(name, truth) } else { None });
                if (!(al_truthy(&(isnot)) || al_truthy(&(tgt)))) {
                    xa_typ_f64_test_vars(rem, env, funs, mset, acc)
                } else if ((!al_truthy(&(is_al))) &&
                    (al_truthy(&(xa_sb_has_p(hn, env))) || al_truthy(&(xa_sb_has_p(hn, funs))))) {
                    xa_typ_f64_test_vars(rem, env, funs, mset, acc)
                } else if al_truthy(&(isnot)) {
                    xa_typ_f64_test_vars(cons(cons(head(args), truth.is_none()), rem), env, funs, mset, acc)
                } else {
                    let vn = head(args).to_string();
                    xa_typ_f64_test_vars(rem, env, funs, mset, if (al_truthy(&(xa_sb_has_p(vn, env))) && (xa_sb_has_p(vn, mset)).is_none()) {
                        cons(cons(vn, tgt), acc)
                    } else {
                        acc
                    })
                }
            } else {
                xa_typ_f64_test_vars(rem, env, funs, mset, acc)
            }
        } else {
            xa_typ_f64_test_vars(rem, env, funs, mset, acc)
        }
    }
}

/// Refined mono descriptor a local of current type `tp` takes once a scalar predicate proving `tgt` holds,
/// or `'dead` when no value of `tp` can satisfy the predicate (making the branch unreachable). `fixnump` and
/// `integerp` accept every exact-integer, `num` or gradual type, nullable or not, keeping `i64` (also from `opt:i64`).
/// A compound `(or ...)` / `(opt ...)` descriptor is refined, never killed: `(or int str)` under `integerp`
/// narrows to its integer member exactly as `(or f64 str)` under `f64p` narrows to `f64`. A newtype is read through
/// its erased base (`xa-typ-pred-refine-nt`).
pub fn xa_typ_pred_refine_one(tp: Val, tgt: Val) -> Val {
    if (al_truthy(&(xa_sym_lit_p(tgt))) || (pairp(tgt) && al_eq(head(tgt), sym("sym-not")))) {
        xa_sym_mono_refine(tp, tgt)
    } else if al_truthy(&(xa_nt_code_p(tp))) {
        xa_typ_pred_refine_nt(tp, tgt)
    } else if (al_truthy(&(xa_typ_is_opt_p(tp))) && al_truthy(&(xa_nt_code_p(xa_typ_opt_inner(tp))))) {
        xa_typ_pred_refine_nt(xa_typ_opt_inner(tp), tgt)
    } else if (tgt == "f64") {
        if ((tp == 1) ||
            (stringp(tp) &&
                (!(al_truthy(&(xa_str_in(tp, "f64", "opt:f64", "float", "any", "__err__", "num", "opt:num"))))))) {
            sym("dead")
        } else {
            "f64"
        }
    } else if (tgt == "int") {
        if ((tp == 1) || (tp == "opt:i64")) {
            1
        } else if (tp.is_none() || (tp == 0)) {
            "int"
        } else if stringp(tp).is_none() {
            "int"
        } else if al_truthy(&(xa_str_in(tp, "int", "num", "opt:int", "opt:num", "any", "__err__"))) {
            "int"
        } else {
            sym("dead")
        }
    } else {
        if ((tp == 1) || (tp == "opt:i64")) {
            1
        } else if (tp.is_none() || (tp == 0)) {
            1
        } else if stringp(tp).is_none() {
            1
        } else if al_truthy(&(xa_str_in(tp, "int", "num", "opt:int", "opt:num", "any", "__err__"))) {
            1
        } else {
            sym("dead")
        }
    }
}

/// Refined mono descriptor of a newtype local (nominal code `c`, a nullable one without its `opt:`) once a scalar
/// predicate proving `tgt` holds: the newtype is erased to its base, so `(fixnump uid)` holds for every `UserId`. It
/// stays itself (never the bare scalar, which would drop its identity) when its representation class
/// (`xa-nt-code-cls`: `f` for `f64`, `i` for `i64`, `o` for any other base) may pass the test, and the path is dead
/// only when the class cannot.
pub fn xa_typ_pred_refine_nt(c: Val, tgt: Val) -> Val {
    let cls = xa_nt_code_cls(c);
    if (cls == "o") {
        c
    } else if (tgt == "f64") {
        if (cls == "f") {
            c
        } else {
            sym("dead")
        }
    } else {
        if (cls == "i") {
            c
        } else {
            sym("dead")
        }
    }
}

/// Refines immutable locals through `(local . proved-type)` facts and returns nil when one of them makes the
/// path unreachable.
pub fn xa_typ_f64_refine(vars: Val, env: Val) -> Val {
    if vars.is_none() {
        cons(true, env)
    } else {
        let vn = head(head(vars));
        let tgt = tail(head(vars));
        let nt = xa_typ_pred_refine_fact(xa_sb_get_val(vn, env), tgt);
        if al_eq(nt, sym("dead")) {
            None
        } else {
            xa_typ_f64_refine(tail(vars), xa_avl_put(vn, nt, env))
        }
    }
}

/// Extracts `(vnm . struct-name)` from a `match`-generated boxed or raw struct predicate expression, or `nil`.
pub fn xa_struct_match_test_pair(test: Val) -> Val {
    if (pairp(test) &&
        symbolp(head(test)) &&
        ((head(test).to_string() == "__xa_raw_f64_struct_p") ||
            (head(test).to_string() == "__xa_raw_i64_struct_p")) &&
        (xa_list_len(tail(test)) == 3) &&
        symbolp(nth(1, test))) {
        let qtag = nth(3, test);
        if (pairp(qtag) && (head(qtag) == sym("quote")) && pairp(tail(qtag)) && symbolp(nth(1, qtag))) {
            let qs = (nth(1, qtag)).to_string();
            if ((qs.len() >= 10) &&
                ((&qs[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__struct_")) {
                cons(
                    (nth(1, test)).to_string(),
                    (&qs[9..qs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                )
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(test) &&
        symbolp(head(test)) &&
        (head(test).to_string() == "and") &&
        (xa_list_len(tail(test)) == 2)) {
        let p1 = nth(1, test);
        let p2 = nth(2, test);
        if (pairp(p1) &&
            symbolp(head(p1)) &&
            ((head(p1).to_string() == "__xa_plain_vec_p") || (head(p1).to_string() == "__xa_b_vecp")) &&
            (xa_list_len(tail(p1)) == 1) &&
            symbolp(nth(1, p1)) &&
            pairp(p2) &&
            symbolp(head(p2)) &&
            (head(p2).to_string() == "and") &&
            (xa_list_len(tail(p2)) == 2)) {
            let p2b = nth(2, p2);
            if (pairp(p2b) &&
                symbolp(head(p2b)) &&
                (head(p2b).to_string() == "__xa_b_eq") &&
                (xa_list_len(tail(p2b)) == 2)) {
                let qtag = nth(2, p2b);
                if (pairp(qtag) && (head(qtag) == sym("quote")) && pairp(tail(qtag)) && symbolp(nth(1, qtag))) {
                    let qs = (nth(1, qtag)).to_string();
                    if ((qs.len() >= 10) &&
                        ((&qs[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__struct_")) {
                        cons(
                            (nth(1, p1)).to_string(),
                            (&qs[9..qs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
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

/// Tests whether a `match`-generated struct predicate is statically guaranteed true in mono env `env`.
pub fn xa_typ_struct_match_always_true_p(test: Val, env: Val, state: Val) -> Val {
    let pr = xa_struct_match_test_pair(test);
    if pr.is_none() {
        None
    } else {
        let vnm = head(pr);
        let sn = tail(pr);
        let hit = (if al_truthy(&(xa_sb_has_p(vnm, nth(3, state)))) { None } else { xa_avl_get(vnm, env) });
        ((!hit.is_none()) && (tail(hit) == concat("struct:", sn)))
    }
}

/// Applies float facts to the selected branch of a test, pruning unreachable `else` branches of `match` struct checks.
pub fn xa_typ_f64_test_env(test: Val, truth: Val, env: Val, state: Val) -> Val {
    if (truth.is_none() && al_truthy(&(xa_typ_struct_match_always_true_p(test, env, state)))) {
        None
    } else {
        xa_typ_f64_refine(xa_typ_f64_test_vars(vec![cons(test, truth)], env, nth(5, state), nth(3, state), None), env)
    }
}

/// Looks up a variable's gradual type in the local type environment, defaulting to `0` (`any`).
pub fn xa_typ_env_get(nm: Val, env: Val) -> Val {
    let hit = xa_avl_get(nm, env);
    if hit.is_none() {
        0
    } else {
        tail(hit)
    }
}

/// Binds formal parameters to their declared gradual types in the local type environment (shadowing extras to `0`).
pub fn xa_typ_env_bind_params(params: Val, ptypes: Val, env: Val) -> Val {
    if params.is_none() {
        env
    } else if ptypes.is_none() {
        xa_typ_env_shadow(params, env)
    } else {
        xa_typ_env_bind_params(tail(params), tail(ptypes), xa_avl_put(head(params).to_string(), head(ptypes), env))
    }
}

/// Refines dynamic locals through held-`f64p` facts as `xa-gtyp-f64p-kind` classifies them, returning nil only when
/// one makes the path unreachable; every other numeric fact is left to `xa-gtyp-narrow-pred-num`.
pub fn xa_gtyp_f64_refine(vars: Val, env: Val, subst: Val) -> Val {
    if vars.is_none() {
        cons(true, env)
    } else {
        let vn = head(head(vars));
        let k = if (tail(head(vars)) == "f64") {
            xa_gtyp_f64p_kind(xa_sb_get_val(vn, head(env)), subst)
        } else {
            sym("keep")
        };
        if al_eq(k, sym("dead")) {
            None
        } else if al_eq(k, sym("f64")) {
            xa_gtyp_f64_refine(tail(vars), xa_gtyp_env_put(vn, "f64", env), subst)
        } else {
            xa_gtyp_f64_refine(tail(vars), env, subst)
        }
    }
}

/// Tests whether a `match`-generated boxed or raw struct predicate is statically guaranteed true because `v` already holds non-nullable `struct:<name>`.
pub fn xa_gtyp_struct_match_always_true_p(test: Val, env: Val, state: Val, subst: Val) -> Val {
    let pr = xa_struct_match_test_pair(test);
    if pr.is_none() {
        None
    } else {
        let vnm = head(pr);
        let sn = tail(pr);
        let hit = (if al_truthy(&(xa_sb_has_p(vnm, state[4]))) { None } else { xa_avl_get(vnm, head(env)) });
        let cur = (if hit.is_none() { None } else { xa_gtyp_deref(tail(hit), subst) });
        ((cur == concat("struct:", sn)) || (pairp(cur) && ((head(cur) == "g") && (nth(1, cur) == sn))))
    }
}

/// Applies float facts after resolving any substitutions already established by the test, and prunes
/// unreachable `else` branches of `match`-generated struct checks when the scrutinee already has that struct type.
pub fn xa_gtyp_f64_test_env(test: Val, truth: Val, env: Val, state: Val, subst: Val) -> Val {
    if (truth.is_none() && al_truthy(&(xa_gtyp_struct_match_always_true_p(test, env, state, subst)))) {
        None
    } else {
        xa_gtyp_f64_refine(xa_typ_f64_test_vars(vec![cons(test, truth)], head(env), state[1], state[4], None), env, subst)
    }
}

/// Shadows a list of newly bound variable names (bare or typed pairs) to `0` (`any`) in the gradual type environment.
pub fn xa_typ_env_shadow(syms: Val, env: Val) -> Val {
    if syms.is_none() {
        env
    } else {
        let nm = xa_chk_binder_name(head(syms));
        xa_typ_env_shadow(tail(syms), (if nm.is_none() { env } else { xa_avl_put(nm.to_string(), 0, env) }))
    }
}

/// Explicit-stack scan collecting `__xa_setq`-mutated variable names so the type inferencer widens them to `0` (`any`).
pub fn xa_typ_scan_mset_loop(stk: Val, mset: Val) -> Val {
    if stk.is_none() {
        mset
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if pairp(expr).is_none() {
            xa_typ_scan_mset_loop(rem, mset)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_typ_scan_mset_loop(xa_rev_prepend(expr, rem), mset)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_typ_scan_mset_loop(rem, mset)
                } else if (hn == "__xa_setq") {
                    let nmset = if (pairp(args) && symbolp(head(args))) {
                        xa_avl_put(head(args).to_string(), true, mset)
                    } else {
                        mset
                    };
                    xa_typ_scan_mset_loop((if pairp(tail(args)) { cons(nth(1, args), rem) } else { rem }), nmset)
                } else if ((hn == "let") || (hn == "let*")) {
                    xa_typ_scan_mset_loop(xa_rev_prepend(tail(args), xa_push_mc_rhss(head(args), rem)), mset)
                } else if (hn == "mv-let") {
                    xa_typ_scan_mset_loop(xa_rev_prepend(tail(args), rem), mset)
                } else if (hn == "lambda") {
                    xa_typ_scan_mset_loop(xa_rev_prepend(nth(4, xa_parse_lambda_hdr(args)), rem), mset)
                } else if (hn == "case") {
                    xa_typ_scan_mset_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), mset)
                } else if (hn == "cond") {
                    xa_typ_scan_mset_loop(xa_leaf_cond_push(args, rem), mset)
                } else {
                    xa_typ_scan_mset_loop(xa_rev_prepend(args, rem), mset)
                }
            }
        }
    }
}

/// Recognizes a `cond` catch-all that codegen also treats as unconditional: `t` unless a local `t` is in scope, or
/// `else`/`otherwise` unless bound as a local or a module function (the `xa-air-l-kw-free-p` rule).
pub fn xa_typ_cond_catch_all_p(test: Val, lex: Val, funs: Val) -> Val {
    if (test.is_none() || symbolp(test).is_none()) {
        None
    } else if (test == true) {
        (xa_avl_get("t", lex)).is_none()
    } else {
        let nm = test.to_string();
        (
            ((nm == "else") || (nm == "otherwise")) &&
            ((xa_avl_get(nm, lex)).is_none() && (xa_sb_has_p(nm, funs)).is_none())
        )
    }
}

/// Tests whether a mono gradual type never holds `nil` at runtime (fixnum, `f64`, string, symbol, slice, pid, packed
/// vector, `vec`, `pvec`, `map`, `pair`, function, future, tuple or struct/ADT); `any`, `bool`, `list` and `opt:*` may.
pub fn xa_typ_never_nil_p(tp: Val) -> Val {
    if (tp == 1) {
        true
    } else if al_truthy(&(xa_norm_or_desc_p(tp))) {
        xa_typ_never_nil_all_p(tail(tp))
    } else if stringp(tp).is_none() {
        None
    } else if (al_truthy(&(xa_typ_is_struct_p(tp))) ||
        al_truthy(&(xa_typ_is_tup_p(tp))) ||
        al_truthy(&(xa_typ_is_vecn_p(tp))) ||
        al_truthy(&(xa_sym_lit_p(tp)))) {
        true
    } else {
        xa_str_in(
            tp,
            "f64",
            "str",
            "sym",
            "slice",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "vec",
            "pvec",
            "map",
            "pair",
            "fn",
            "future",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        )
    }
}

/// Tests whether every member of a closed-union descriptor never holds `nil` at runtime.
pub fn xa_typ_never_nil_all_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if al_truthy(&(xa_typ_never_nil_p(head(ms)))) {
        xa_typ_never_nil_all_p(tail(ms))
    } else {
        None
    }
}

/// Recognizes a `cond` test naming an unmutated local whose mono type never holds `nil`, so the clause always runs;
/// with `defer` (checking only) an `opt:*` local also qualifies under `?has_gen`, as `xa-gtyp-check-mod` then checks
/// its flow-narrowed fallthrough precisely.
pub fn xa_typ_cond_local_never_nil_p(test: Val, env: Val, state: Val, defer: Val) -> Val {
    if (test.is_none() || symbolp(test).is_none()) {
        None
    } else {
        let nm = test.to_string();
        let hit = xa_avl_get(nm, env);
        let stypes = nth(2, state);
        if (!hit.is_none()) {
            if (xa_sb_has_p(nm, nth(3, state))).is_none() {
                al_or(
                    xa_typ_never_nil_p(tail(hit)),
                    || if al_truthy(&(defer)) {
                        if al_truthy(&(xa_typ_is_opt_p(tail(hit)))) {
                            (if (!stypes.is_none()) { xa_sb_has_p(" ?has_gen", stypes) } else { None })
                        } else {
                            None
                        }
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
    }
}

/// Collects reachable `cond` arm tails when no path can fall through the last clause: a catch-all ends the scan, while
/// a never-`nil` local test (`exh`) closes the fallthrough and later arms still join.
pub fn xa_typ_cond_exprs(cls: Val, env: Val, state: Val, acc: Val, exh: Val) -> Val {
    if cls.is_none() {
        if al_truthy(&(exh)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            let test = head(cl);
            let branch = xa_typ_f64_test_env(test, true, env, state);
            let next = xa_typ_f64_test_env(test, None, env, state);
            let nacc = if al_truthy(&(branch)) {
                cons(cons(xa_typ_last_expr(tail(cl)), tail(branch)), acc)
            } else {
                acc
            };
            if (next.is_none() || al_truthy(&(xa_typ_cond_catch_all_p(test, env, nth(5, state))))) {
                reverse(nacc)
            } else {
                xa_typ_cond_exprs(tail(cls), tail(next), state, nacc, (if al_truthy(&(exh)) { exh } else { xa_typ_cond_local_never_nil_p(test, env, state, None) }))
            }
        }
    }
}

/// Extracts tail expressions of all `case` branches when an `else`/`t` default arm is present.
pub fn xa_typ_case_exprs(cls: Val, hasdef: Val, acc: Val) -> Val {
    if cls.is_none() {
        if al_truthy(&(hasdef)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            let isdef = (if al_truthy(&(hasdef)) { hasdef } else { xa_case_is_def_head_p(head(cl)) });
            xa_typ_case_exprs(tail(cls), isdef, cons(xa_typ_last_expr(tail(cl)), acc))
        }
    }
}

/// Looks up a struct's 1-based field type directly in the `stypes` table, defaulting to `0`.
pub fn xa_typ_st_field(sname: Val, idx: Val, stypes: Val) -> Val {
    if stypes.is_none() {
        0
    } else {
        let rec = xa_sb_get_val(sname, stypes);
        if rec.is_none() {
            0
        } else if ((idx < 1) || (idx > head(rec))) {
            0
        } else {
            nth((idx - 1), tail(rec))
        }
    }
}

/// Checks whether `(quote __struct_<name>)` names a declared struct matching `hn`'s layout (`vec` vs raw f64/i64),
/// returning `(list st ftypes)` or `nil`.
pub fn xa_typ_vec_struct_spec(hn: Val, args: Val, stypes: Val) -> Val {
    if (pairp(args) &&
        pairp(head(args)) &&
        symbolp(head(head(args))) &&
        (head(head(args)).to_string() == "quote") &&
        pairp(tail(head(args))) &&
        tail(tail(head(args))).is_none() &&
        symbolp(nth(1, head(args)))) {
        let qs = string_downcase((nth(1, head(args))).to_string());
        if (qs == "__pvec") {
            if ((hn == "vec") && (xa_list_len(args) == 5)) {
                vec!["pvec", vec![0, 0, 0, 0]]
            } else {
                None
            }
        } else if ((qs.len() >= 10) &&
            ((&qs[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__struct_")) {
            let st = concat("struct:", (&qs[9..qs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let rec = xa_sb_get_val(st, stypes);
            if ((!rec.is_none()) && (head(rec) >= 0) && (xa_list_len(tail(args)) == head(rec))) {
                let ftypes = tail(rec);
                let isgen = xa_typ_stypes_generic_p(st, stypes);
                let israwf64 = (if isgen.is_none() { xa_typ_all_f64_fields_p(ftypes) } else { None });
                let israwi64 = if israwf64.is_none() {
                    (if isgen.is_none() { xa_typ_all_i64_fields_p(ftypes) } else { None })
                } else {
                    None
                };
                let repok = (if (hn == "vec") { (israwf64.is_none() && israwi64.is_none()) } else { (if (hn == "__xa_raw_f64_struct") { israwf64 } else { israwi64 }) });
                if al_truthy(&(repok)) {
                    vec![st, ftypes]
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

/// Checks whether `(vec <tagk> ...)` names a declared ADT variant with matching arity, returning `(list dstr ftypes)` or `nil`.
pub fn xa_typ_vec_adt_spec(hn: Val, args: Val, stypes: Val) -> Val {
    if ((hn == "vec") && pairp(args) && numberp(head(args))) {
        let tagk = head(args);
        let dstr = xa_sb_get_val(concat("datatag:", tagk.to_string()), stypes);
        if dstr.is_none() {
            None
        } else {
            let tname = (&dstr[7..dstr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let dhit = xa_sb_get_val(concat("data:", tname), stypes);
            if dhit.is_none() {
                None
            } else {
                let base = head(dhit);
                let vmeta = nth(1, dhit);
                let idx = (tagk - base);
                if ((idx >= 0) && (idx < xa_list_len(vmeta))) {
                    let ftypes = nth(3, nth(idx, vmeta));
                    if (xa_list_len(tail(args)) == xa_list_len(ftypes)) {
                        vec![dstr, ftypes]
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// Gives the generated nullary constructor's singleton literal its declared ADT type without retyping user literals.
pub fn xa_typ_nullary_adt_literal(args: Val, fn_: Val, stypes: Val) -> Val {
    if (pairp(args) && tail(args).is_none() && numberp(head(args)) && (!f64p(head(args)))) {
        let tag = head(args);
        let spec = xa_typ_vec_adt_spec("vec", args, stypes);
        if spec.is_none() {
            None
        } else {
            let ty = head(spec);
            let rec = xa_sb_get_val(
                concat("data:", (&ty[7..ty.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                stypes
            );
            let variant = nth((tag - head(rec)), nth(1, rec));
            if (fn_ == head(variant).to_string()) {
                ty
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Advances explicit-stack field-type validation for a candidate struct/ADT `(vec tag ...)` constructor call.
pub fn xa_typ_vec_chk_step(st: Val, fb: Val, es: Val, fts: Val, env: Val, kstk: Val, state: Val) -> Val {
    if es.is_none() {
        xa_typ_cont(st, kstk, state)
    } else {
        let ft = head(fts);
        if (ft.is_none() || (ft == 0) || (ft == "bool")) {
            xa_typ_vec_chk_step(st, fb, tail(es), tail(fts), env, kstk, state)
        } else {
            xa_typ_eval(head(es), env, cons(vec![12, st, fb, tail(es), tail(fts), env, ft], kstk), state)
        }
    }
}

/// Types `(vec tag ...)` and raw struct constructors as `"struct:<name>"` or `"pvec"` only when arity, layout,
/// and every element statically fit the declared fields; otherwise falls back to `"vec"` (or `0` for raw ops).
pub fn xa_typ_eval_vec(hn: Val, args: Val, env: Val, kstk: Val, state: Val) -> Val {
    let stypes = nth(2, state);
    let fb = (if (hn == "vec") { "vec" } else { 0 });
    let sp0 = xa_typ_vec_struct_spec(hn, args, stypes);
    let sp = (if (!sp0.is_none()) { sp0 } else { xa_typ_vec_adt_spec(hn, args, stypes) });
    if sp.is_none() {
        xa_typ_cont(fb, kstk, state)
    } else {
        xa_typ_vec_chk_step(nth(0, sp), fb, tail(args), nth(1, sp), env, kstk, state)
    }
}

/// Looks up a struct or ADT record in `stypes`, normalizing bare names with the `"struct:"` prefix.
pub fn xa_typ_stypes_rec(sname: Val, stypes: Val) -> Val {
    if stypes.is_none() {
        None
    } else {
        let hit = xa_sb_get_val(sname, stypes);
        if (!hit.is_none()) {
            hit
        } else if ((sname.len() >= 7) &&
            ((&sname[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:")) {
            None
        } else {
            xa_sb_get_val(concat("struct:", string_downcase(sname)), stypes)
        }
    }
}

/// Infers the result type of `vec-set`/`put` on a struct: preserves `"struct:<name>"` only if the updated
/// slot's value matches; an ADT target always widens to `"vec"` (its variant, hence field types, is unknown).
pub fn xa_typ_vecset_struct(hn: Val, val: Val, args: Val, env: Val, rem: Val, state: Val) -> Val {
    let rec = xa_typ_stypes_rec(val, nth(2, state));
    let _seal = (if rec.is_none() { true } else { xa_ref_vecset_seal(hn, xa_ref_type_nm(val)) });
    if rec.is_none() {
        xa_typ_cont(val, rem, state)
    } else if (head(rec) < 0) {
        xa_typ_cont("vec", rem, state)
    } else {
        let nf = head(rec);
        let ftypes = tail(rec);
        let isgen = xa_typ_stypes_generic_p(val, nth(2, state));
        let israwf64 = if isgen.is_none() {
            if (nf >= 1) {
                (if (nf <= 6) { xa_typ_all_f64_fields_p(ftypes) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let israwi64 = if al_truthy(&(israwf64)) {
            None
        } else {
            if isgen.is_none() {
                if (nf >= 1) {
                    (if (nf <= 6) { xa_typ_all_i64_fields_p(ftypes) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        };
        if ((xa_list_len(args) == 3) &&
            numberp(nth(1, args)) &&
            (nth(1, args) >= 1) &&
            (nth(1, args) <= nf)) {
            let exp = (if al_truthy(&(israwf64)) { "f64" } else { (if al_truthy(&(israwi64)) { 1 } else { nth((nth(1, args) - 1), ftypes) }) });
            if (exp.is_none() || (exp == 0)) {
                xa_typ_cont(val, rem, state)
            } else {
                xa_typ_eval(nth(2, args), env, cons(vec![13, val, exp], rem), state)
            }
        } else {
            xa_typ_cont("vec", rem, state)
        }
    }
}

/// Detects whether a function body is a single `__xa_raw_i64_ref` accessor (which may return arbitrary i64,
/// not guaranteed 61-bit fixnum).
pub fn xa_typ_body_is_raw_i64_ref_p(body: Val) -> Val {
    if (pairp(body) && tail(body).is_none()) {
        let e = head(body);
        (pairp(e) && (symbolp(head(e)) && (head(e).to_string() == "__xa_raw_i64_ref")))
    } else {
        None
    }
}

/// Detects whether a function body is a raw-i64 struct constructor or single-field `vec-set` updater.
pub fn xa_typ_body_is_raw_i64_ctor_p(body: Val) -> Val {
    if (pairp(body) && tail(body).is_none()) {
        let e = head(body);
        if (pairp(e) && symbolp(head(e))) {
            let hn = head(e).to_string();
            if (hn == "__xa_raw_i64_struct") {
                true
            } else if (hn == "vec-set") {
                (
                    (xa_list_len(tail(e)) == 3) &&
                    (symbolp(nth(1, e)) && (numberp(nth(2, e)) && symbolp(nth(3, e))))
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

/// Verifies that `fname` was originally a pre-`-O2` generated raw-i64 field accessor (not a user wrapper expanded by `-O2`).
pub fn xa_typ_stypes_has_ri64_ref_p(fname: Val, body: Val, stypes: Val) -> Val {
    if xa_typ_body_is_raw_i64_ref_p(body).is_none() {
        None
    } else if ((!stypes.is_none()) && al_truthy(&(xa_sb_has_p(" ?ri64_tracked", stypes)))) {
        (!((xa_sb_get_val(concat(" ?ri64ref:", fname), stypes)).is_none()))
    } else {
        true
    }
}

/// Verifies that `fname` was originally a pre-`-O2` generated raw-i64 constructor/updater (not a user wrapper expanded by `-O2`).
pub fn xa_typ_stypes_has_ri64_ctor_p(fname: Val, body: Val, stypes: Val) -> Val {
    if xa_typ_body_is_raw_i64_ctor_p(body).is_none() {
        None
    } else if ((!stypes.is_none()) && al_truthy(&(xa_sb_has_p(" ?ri64_tracked", stypes)))) {
        (!((xa_sb_get_val(concat(" ?ri64ctor:", fname), stypes)).is_none()))
    } else {
        true
    }
}

/// Checks whether a function name is a genuine raw-i64 struct field accessor via `xa-typ-stypes-has-ri64-ref-p`.
pub fn xa_typ_fn_is_raw_i64_p(hn: Val, funs: Val, stypes: Val) -> Val {
    let frec = xa_sb_get_val(hn, funs);
    if frec.is_none() {
        None
    } else {
        xa_typ_stypes_has_ri64_ref_p(hn, nth(3, frec), stypes)
    }
}

/// Returns a struct field's gradual type. Under sound/inference modes (`(nth 4 state)` non-nil), only
/// unforgeable raw-f64 structs guarantee their field type (`"f64"`); boxed and raw-i64 structs widen to `0`.
pub fn xa_typ_st_field_for(sname: Val, idx: Val, state: Val) -> Val {
    let ft = xa_typ_st_field(sname, idx, nth(2, state));
    if (nth(4, state)).is_none() {
        ft
    } else {
        let rec = xa_typ_stypes_rec(sname, nth(2, state));
        if ((!rec.is_none()) &&
            (xa_typ_stypes_generic_p(sname, nth(2, state))).is_none() &&
            (head(rec) >= 1) &&
            (head(rec) <= 6) &&
            al_truthy(&(xa_typ_all_f64_fields_p(tail(rec)))) &&
            (ft == "f64")) {
            "f64"
        } else {
            0
        }
    }
}

/// Looks up a callee's gradual return type (widening raw-i64 accessors in infer/sound mode and treating
/// direct self-calls as `"__err__"` bottom in return-inference mode).
pub fn xa_typ_eval_fn_ret(hn: Val, kstk: Val, state: Val) -> Val {
    let fhit = xa_sb_get_val(hn, nth(1, state));
    let rt = (if fhit.is_none() { 0 } else { tail(fhit) });
    if (!(rt == 0)) {
        if ((!((nth(4, state)).is_none())) &&
            (rt == 1) &&
            al_truthy(&(xa_typ_fn_is_raw_i64_p(hn, nth(5, state), nth(2, state))))) {
            xa_typ_cont(0, kstk, state)
        } else {
            xa_typ_cont(rt, kstk, state)
        }
    } else if (al_eq(nth(4, state), true) && (hn == head(state))) {
        xa_typ_cont("__err__", kstk, state)
    } else {
        xa_typ_cont(0, kstk, state)
    }
}

/// Type-inference call dispatcher handling internal parallel ops, shadowing locals, struct/ADT constructors,
/// `vec-ref`/`at`/`put`, and builtins.
pub fn xa_typ_eval_call(hn0: Val, args: Val, env: Val, kstk: Val, state: Val) -> Val {
    if ((hn0 == "__xa_par_vec") || (hn0 == "__xa_par_run")) {
        xa_typ_cont("vec", kstk, state)
    } else if (hn0 == "__xa_par_ref") {
        xa_typ_cont(0, kstk, state)
    } else if (hn0 == "__xa_future") {
        xa_typ_cont("future", kstk, state)
    } else if al_truthy(&(xa_nt_cast_head_p(hn0))) {
        xa_typ_cont(xa_nt_cast_code(args, nth(2, state), head(state)), kstk, state)
    } else if (!((xa_sb_has_p(hn0, env)).is_none())) {
        xa_typ_cont(0, kstk, state)
    } else if al_truthy(&(xa_sb_has_p(hn0, nth(5, state)))) {
        let fhit = xa_sb_get_val(hn0, nth(1, state));
        let rt = (if fhit.is_none() { 0 } else { tail(fhit) });
        if ((rt == 0) &&
            (nth(4, state)).is_none() &&
            al_truthy(&(xa_pub_std_name_p(hn0))) &&
            (xa_sb_get_val(concat(" ?user_std:", hn0), nth(2, state))).is_none()) {
            let bt = xa_typ_builtin_ret(hn0, xa_list_len(args));
            if (!(bt == 0)) {
                xa_typ_cont(bt, kstk, state)
            } else {
                xa_typ_eval_fn_ret(hn0, kstk, state)
            }
        } else {
            xa_typ_eval_fn_ret(hn0, kstk, state)
        }
    } else {
        let hn = xa_bi_name(hn0);
        let argc = xa_list_len(args);
        if ((hn == "error") || (hn == "__xa_contract_fail")) {
            xa_typ_cont("__err__", kstk, state)
        } else if (hn == "not") {
            xa_typ_cont("bool", kstk, state)
        } else if (hn == "cons") {
            xa_typ_cont((if (argc == 2) { "pair" } else { 0 }), kstk, state)
        } else if (hn == "list") {
            xa_typ_cont((if (argc > 0) { "list" } else { 0 }), kstk, state)
        } else if ((hn == "vec") || (hn == "__xa_raw_f64_struct") || (hn == "__xa_raw_i64_struct")) {
            xa_typ_eval_vec(hn, args, env, kstk, state)
        } else if (hn == "__xa_raw_f64_ref") {
            xa_typ_cont("f64", kstk, state)
        } else if (hn == "__xa_raw_i64_ref") {
            xa_typ_cont(0, kstk, state)
        } else if ((hn == "__xa_plain_vec_p") ||
            (hn == "__xa_raw_f64_struct_p") ||
            (hn == "__xa_raw_i64_struct_p")) {
            xa_typ_cont("bool", kstk, state)
        } else if (hn == "vec-set") {
            if (argc >= 1) {
                xa_typ_eval(head(args), env, cons(vec![5, args, env], kstk), state)
            } else {
                xa_typ_cont("vec", kstk, state)
            }
        } else if (hn == "vec-ref") {
            if ((argc == 2) && numberp(nth(1, args)) && (nth(1, args) >= 1)) {
                xa_typ_eval(head(args), env, cons(vec![4, nth(1, args)], kstk), state)
            } else {
                xa_typ_cont(0, kstk, state)
            }
        } else if ((hn == "at") && (argc == 2)) {
            xa_typ_eval(head(args), env, cons(vec![6, nth(1, args)], kstk), state)
        } else if ((hn == "put") && (argc == 3)) {
            xa_typ_eval(head(args), env, cons(vec![7, args, env], kstk), state)
        } else if (al_truthy(&(xa_str_in(hn, "get", "map-get"))) &&
            (argc == 2) &&
            al_truthy(&(xa_rec_kw_lit_p(nth(1, args))))) {
            xa_typ_eval(head(args), env, cons(vec![15, (nth(1, nth(1, args))).to_string()], kstk), state)
        } else if ((hn == "int") && (argc == 1)) {
            xa_typ_eval(head(args), env, cons(vec![8], kstk), state)
        } else if ((hn == "mod") && (argc == 2)) {
            xa_typ_eval(nth(1, args), env, cons(vec![8], kstk), state)
        } else if ((argc == 2) && ((hn == "+") || (hn == "-") || (hn == "*") || (hn == "/"))) {
            xa_typ_eval(head(args), env, cons(vec![9, nth(1, args), env], kstk), state)
        } else if al_truthy(&(xa_vlu_bi_p(hn, argc))) {
            xa_typ_eval(head(args), env, cons(vec![16, (if ((hn == "vec-append") && (argc == 2)) { nth(1, args) } else { None }), env], kstk), state)
        } else {
            let bt = xa_typ_builtin_ret(hn, argc);
            if (!(bt == 0)) {
                xa_typ_cont(bt, kstk, state)
            } else {
                xa_typ_eval_fn_ret(hn0, kstk, state)
            }
        }
    }
}

/// Lowercase numeric-tower name the `(quote <T>)` tag of a typed `let`/`let*` binder declares, or nil for every
/// other tag. Only `int` and `num` are read here, and only when the module declares no struct or ADT shadowing
/// that name: they are the two annotations the generic pass reads back wider than a literal initializer's own
/// `i64` or `f64`, so Pass A must honour them or the two passes disagree about the binding's type.
pub fn xa_typ_ann_num_name(tag: Val, state: Val) -> Val {
    if (pairp(tag) &&
        symbolp(head(tag)) &&
        (head(tag).to_string() == "quote") &&
        pairp(tail(tag)) &&
        tail(tail(tag)).is_none() &&
        symbolp(nth(1, tag)) &&
        (!((nth(1, tag)).is_none()))) {
        let s = string_downcase((nth(1, tag)).to_string());
        if (!((xa_typ_stypes_rec(s, nth(2, state))).is_none())) {
            None
        } else if (s == "int") {
            "int"
        } else if ((s == "num") || (s == "number")) {
            "num"
        } else {
            None
        }
    } else {
        None
    }
}

/// Widens a typed binder's initializer type to the `int` or `num` the binder declares, leaving every other
/// inferred type exactly as it was: `(let (((x int) 5)) x)` infers `int`, not the literal's `i64`.
pub fn xa_typ_ann_widen(d: Val, val: Val) -> Val {
    if (d == "int") {
        if ((val == 1) || (val == "i64b") || (val == "int")) {
            "int"
        } else {
            val
        }
    } else if (d == "num") {
        if ((val == 1) ||
            (stringp(val) && al_truthy(&(xa_str_in(val, "i64b", "int", "num", "f64", "float"))))) {
            "num"
        } else {
            val
        }
    } else {
        val
    }
}

/// Type-inference step for `let`/`let*`, threading inferred initializer types into the body environment.
pub fn xa_typ_eval_let(isstar: Val, args: Val, env: Val, kstk: Val, state: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    if body.is_none() {
        xa_typ_cont(0, kstk, state)
    } else {
        let lastb = xa_typ_last_expr(body);
        if bnds.is_none() {
            xa_typ_eval(lastb, env, kstk, state)
        } else {
            let b0 = head(bnds);
            let v0 = xa_mac_bnd_var(b0).to_string();
            let fr = if al_truthy(&(isstar)) {
                vec![2, v0, tail(bnds), lastb, env]
            } else {
                vec![1, v0, tail(bnds), lastb, env, env]
            };
            xa_typ_eval(nth(1, b0), env, cons(fr, kstk), state)
        }
    }
}

/// Legacy-pass view of a Wave-T18 pattern marker: a typed match chain (`__xa_mexh`) and a field default
/// (`__xa_mdflt`) are typed as their wrapped code; every binder, probe and narrowing marker is unknown (0), since
/// only the generic checker models narrowed pattern types.
pub fn xa_typ_eval_mty_marker(args: Val, env: Val, kstk: Val, state: Val) -> Val {
    if al_truthy(&(xa_mty_legacy_inner_p(args))) {
        xa_typ_eval(nth(1, args), env, kstk, state)
    } else {
        xa_typ_cont(0, kstk, state)
    }
}

/// Legacy-pass view of an ADT `match` field-read marker (see `xa-gtyp-mfld-spec`): the accessor call `(acc v)`
/// whose type the binder takes when `v` is statically the variant's monomorphic ADT (ignoring lexical shadowing of
/// `acc`, since runtime projection lowers directly to `__xa_b_vec-ref`), else nil.
pub fn xa_typ_mfld_call(args: Val, env: Val) -> Val {
    let spec = xa_gtyp_mfld_spec(args);
    let rhs = (if spec.is_none() { None } else { nth(1, args) });
    let vs = if (pairp(rhs) && pairp(tail(rhs)) && symbolp(nth(1, rhs)) && (!((nth(1, rhs)).is_none()))) {
        nth(1, rhs)
    } else {
        None
    };
    let vh = (if vs.is_none() { None } else { xa_avl_get(vs.to_string(), env) });
    if ((!vh.is_none()) && (tail(vh) == concat("struct:", nth(1, spec)))) {
        vec![head(spec), vs]
    } else {
        None
    }
}

/// Legacy type of a generic ADT `match` field binder from the marker's instantiated raw-type hint (see
/// `xa-mac-mfld-hint`), when the matched value is statically that ADT and the accessor is unshadowed; else nil.
pub fn xa_typ_mfld_hint(args: Val, env: Val, state: Val) -> Val {
    let spec = xa_gtyp_mfld_spec(args);
    let call = (if (pairp(spec) && pairp(tail(tail(spec)))) { xa_typ_mfld_call(args, env) } else { None });
    let ty = if call.is_none() {
        0
    } else {
        xa_norm_type_in(nth(2, spec), nth(2, state), true, None, true)
    };
    if (ty == 0) {
        None
    } else {
        ty
    }
}

/// Core explicit-stack gradual type inferencer computing the static type of an expression under `env` and `state`.
pub fn xa_typ_eval(expr: Val, env: Val, kstk: Val, state: Val) -> Val {
    if expr.is_none() {
        xa_typ_cont("nil", kstk, state)
    } else if f64p(expr) {
        xa_typ_cont("f64", kstk, state)
    } else if numberp(expr) {
        xa_typ_cont(xa_typ_int_lit_type(expr), kstk, state)
    } else if stringp(expr) {
        xa_typ_cont("str", kstk, state)
    } else if symbolp(expr) {
        let nm = expr.to_string();
        let hit = xa_avl_get(nm, env);
        if hit.is_none().is_none() {
            xa_typ_cont(tail(hit), kstk, state)
        } else if (nm == "t") {
            xa_typ_cont("bool", kstk, state)
        } else {
            xa_typ_cont(0, kstk, state)
        }
    } else if pairp(expr).is_none() {
        xa_typ_cont(0, kstk, state)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_typ_cont(0, kstk, state)
        } else {
            let hn = hd.to_string();
            if (hn == "quote") {
                xa_typ_cont(xa_typ_quote_type(head(args)), kstk, state)
            } else if (hn == "__xa_vec_lit") {
                xa_typ_cont(al_or(xa_typ_nullary_adt_literal(args, nth(0, state), nth(2, state)), || "vec"), kstk, state)
            } else if ((hn == "progn") || (hn == "with-arena")) {
                if args.is_none() {
                    xa_typ_cont(0, kstk, state)
                } else {
                    xa_typ_eval(xa_typ_last_expr(args), env, kstk, state)
                }
            } else if (hn == "__xa_uniq") {
                if al_truthy(&(xa_mty_marker_spec(args))) {
                    xa_typ_eval_mty_marker(args, env, kstk, state)
                } else if al_truthy(&(xa_trdyn_mspec(args))) {
                    xa_typ_cont(0, kstk, state)
                } else if al_truthy(&(xa_typ_mfld_hint(args, env, state))) {
                    xa_typ_cont(xa_typ_mfld_hint(args, env, state), kstk, state)
                } else if al_truthy(&(xa_typ_mfld_call(args, env))) {
                    xa_typ_eval_fn_ret((head(xa_typ_mfld_call(args, env))).to_string(), kstk, state)
                } else if (pairp(tail(args)) && pairp(tail(tail(args))) && al_truthy(&(xa_cc_copy_tag_p(nth(2, args))))) {
                    xa_typ_eval(nth(1, nth(2, args)), env, kstk, state)
                } else if pairp(tail(args)) {
                    let d = (if pairp(tail(tail(args))) { xa_typ_ann_num_name(nth(2, args), state) } else { None });
                    xa_typ_eval(nth(1, args), env, (if d.is_none() { kstk } else { cons(vec![14, d], kstk) }), state)
                } else {
                    xa_typ_cont(0, kstk, state)
                }
            } else if (hn == "let") {
                xa_typ_eval_let(None, args, env, kstk, state)
            } else if (hn == "let*") {
                xa_typ_eval_let(true, args, env, kstk, state)
            } else if (hn == "mv-let") {
                let body = tail(tail(args));
                if body.is_none() {
                    xa_typ_cont(0, kstk, state)
                } else {
                    xa_typ_eval(xa_typ_last_expr(body), xa_typ_env_shadow(head(args), env), kstk, state)
                }
            } else if (hn == "lambda") {
                xa_typ_cont("fn", kstk, state)
            } else if (hn == "__xa_setq") {
                if pairp(tail(args)) {
                    xa_typ_eval(nth(1, args), env, kstk, state)
                } else {
                    xa_typ_cont(0, kstk, state)
                }
            } else if (hn == "if") {
                if (xa_list_len(args) == 3) {
                    let yes = xa_typ_f64_test_env(head(args), true, env, state);
                    let no = xa_typ_f64_test_env(head(args), None, env, state);
                    if yes.is_none() {
                        if al_truthy(&(no)) {
                            xa_typ_eval(nth(2, args), tail(no), kstk, state)
                        } else {
                            xa_typ_cont("__err__", kstk, state)
                        }
                    } else if no.is_none() {
                        xa_typ_eval(nth(1, args), tail(yes), kstk, state)
                    } else {
                        xa_typ_eval(nth(1, args), tail(yes), cons(vec![0, None, vec![nth(2, args)], tail(no)], kstk), state)
                    }
                } else {
                    xa_typ_cont(0, kstk, state)
                }
            } else if (hn == "cond") {
                let es = xa_typ_cond_exprs(args, env, state, None, None);
                if es.is_none() {
                    xa_typ_cont(0, kstk, state)
                } else {
                    xa_typ_eval(head(head(es)), tail(head(es)), cons(vec![11, None, tail(es)], kstk), state)
                }
            } else if (hn == "case") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_typ_cont(0, kstk, state)
                } else {
                    let es = xa_typ_case_exprs(tail(args), None, None);
                    if es.is_none() {
                        xa_typ_cont(0, kstk, state)
                    } else {
                        xa_typ_eval(head(es), env, cons(vec![0, None, tail(es), env], kstk), state)
                    }
                }
            } else if (hn == "and") {
                if args.is_none() {
                    xa_typ_cont("bool", kstk, state)
                } else {
                    xa_typ_eval(xa_typ_last_expr(args), env, cons(vec![3], kstk), state)
                }
            } else if (hn == "or") {
                if args.is_none() {
                    xa_typ_cont(0, kstk, state)
                } else {
                    xa_typ_eval(head(args), env, cons(vec![0, None, tail(args), env], kstk), state)
                }
            } else if ((hn == "__xa_while") || (hn == "catch-return") || (hn == "return-val")) {
                xa_typ_cont(0, kstk, state)
            } else if (hn == "values") {
                if args.is_none() {
                    xa_typ_cont("nil", kstk, state)
                } else {
                    xa_typ_cont(0, kstk, state)
                }
            } else {
                xa_typ_eval_call(hn, args, env, kstk, state)
            }
        }
    }
}

/// Continuation machine for `xa-typ-eval` handling branch joins, `let`/`let*` bindings, struct
/// indexing/updates, `int`, and `+`/`-`/`*`/`/` f64 propagation.
pub fn xa_typ_cont(val: Val, kstk: Val, state: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let nacc = xa_typ_join2(nth(1, fr), val);
            let todo = nth(2, fr);
            if (nacc == 0) {
                xa_typ_cont(0, rem, state)
            } else if todo.is_none() {
                xa_typ_cont((if nacc.is_none() { 0 } else { nacc }), rem, state)
            } else {
                xa_typ_eval(head(todo), nth(3, fr), cons(vec![0, nacc, tail(todo), nth(3, fr)], rem), state)
            }
        } else if (kind == 11) {
            let joined = xa_typ_join2(nth(1, fr), val);
            let todo = nth(2, fr);
            if ((joined == 0) || todo.is_none()) {
                xa_typ_cont(joined, rem, state)
            } else {
                xa_typ_eval(head(head(todo)), tail(head(todo)), cons(vec![11, joined, tail(todo)], rem), state)
            }
        } else if (kind == 1) {
            let vn = nth(1, fr);
            let btodo = nth(2, fr);
            let lastb = nth(3, fr);
            let oenv = nth(4, fr);
            let cenv = nth(5, fr);
            let btyp = (if ((val == "__err__") || (!((xa_sb_has_p(vn, nth(3, state))).is_none()))) { 0 } else { val });
            let nenv = xa_avl_put(vn, btyp, cenv);
            if btodo.is_none() {
                xa_typ_eval(lastb, nenv, rem, state)
            } else {
                let bn = head(btodo);
                let nvn = xa_mac_bnd_var(bn).to_string();
                xa_typ_eval(nth(1, bn), oenv, cons(vec![1, nvn, tail(btodo), lastb, oenv, nenv], rem), state)
            }
        } else if (kind == 2) {
            let vn = nth(1, fr);
            let btodo = nth(2, fr);
            let lastb = nth(3, fr);
            let cenv = nth(4, fr);
            let btyp = (if ((val == "__err__") || (!((xa_sb_has_p(vn, nth(3, state))).is_none()))) { 0 } else { val });
            let nenv = xa_avl_put(vn, btyp, cenv);
            if btodo.is_none() {
                xa_typ_eval(lastb, nenv, rem, state)
            } else {
                let bn = head(btodo);
                let nvn = xa_mac_bnd_var(bn).to_string();
                xa_typ_eval(nth(1, bn), nenv, cons(vec![2, nvn, tail(btodo), lastb, nenv], rem), state)
            }
        } else if (kind == 3) {
            xa_typ_cont((if (val == "bool") { "bool" } else { 0 }), rem, state)
        } else if (kind == 4) {
            if al_truthy(&(xa_typ_is_struct_p(val))) {
                xa_typ_cont(xa_typ_st_field_for(val, nth(1, fr), state), rem, state)
            } else {
                xa_typ_cont(0, rem, state)
            }
        } else if (kind == 5) {
            if al_truthy(&(xa_typ_is_struct_p(val))) {
                xa_typ_vecset_struct("vec-set", val, nth(1, fr), nth(2, fr), rem, state)
            } else {
                xa_typ_cont("vec", rem, state)
            }
        } else if (kind == 6) {
            if ((val == "str") || (val == "slice") || (val == "i32-vec") || (val == "u8-vec")) {
                xa_typ_cont(1, rem, state)
            } else if ((val == "f64-vec") || (val == "f32-vec")) {
                xa_typ_cont("f64", rem, state)
            } else {
                let arg1 = nth(1, fr);
                if (al_truthy(&(xa_typ_is_struct_p(val))) && numberp(arg1) && (arg1 >= 1)) {
                    xa_typ_cont(xa_typ_st_field_for(val, arg1, state), rem, state)
                } else {
                    xa_typ_cont(0, rem, state)
                }
            }
        } else if (kind == 7) {
            if ((val == "map") ||
                (val == "vec") ||
                (val == "i64-vec") ||
                (val == "f64-vec") ||
                (val == "f32-vec") ||
                (val == "i32-vec") ||
                (val == "u8-vec")) {
                xa_typ_cont(val, rem, state)
            } else if al_truthy(&(xa_typ_is_struct_p(val))) {
                xa_typ_vecset_struct("put", val, nth(1, fr), nth(2, fr), rem, state)
            } else {
                xa_typ_cont(0, rem, state)
            }
        } else if (kind == 8) {
            xa_typ_cont((if (val == 1) { 1 } else { (if ((val == "int") || (val == "num")) { "int" } else { 0 }) }), rem, state)
        } else if (kind == 9) {
            if al_truthy(&(xa_typ_num_base_mono_p(val))) {
                xa_typ_eval(nth(1, fr), nth(2, fr), cons(vec![10, val], rem), state)
            } else {
                xa_typ_cont(0, rem, state)
            }
        } else if (kind == 10) {
            xa_typ_cont(xa_typ_num_res_mono(nth(1, fr), val), rem, state)
        } else if (kind == 12) {
            if (val == nth(6, fr)) {
                xa_typ_vec_chk_step(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, state)
            } else {
                xa_typ_cont(nth(2, fr), rem, state)
            }
        } else if (kind == 13) {
            if (val == "__err__") {
                xa_typ_cont("__err__", rem, state)
            } else {
                xa_typ_cont((if (val == nth(2, fr)) { nth(1, fr) } else { "vec" }), rem, state)
            }
        } else if (kind == 14) {
            xa_typ_cont(xa_typ_ann_widen(nth(1, fr), val), rem, state)
        } else if (kind == 15) {
            xa_typ_cont(xa_rec_mono_get(val, nth(1, fr)), rem, state)
        } else if (kind == 16) {
            let k = xa_vlu_mono_vec_kind(val);
            if stringp(k) {
                xa_typ_cont(k, rem, state)
            } else if (!((nth(1, fr)).is_none())) {
                xa_typ_eval(nth(1, fr), nth(2, fr), cons(vec![16, None, None], rem), state)
            } else {
                xa_typ_cont(0, rem, state)
            }
        } else {
            xa_typ_cont(0, rem, state)
        }
    }
}

/// Evaluates `xa-typ-eval` and maps unreachable `"__err__"` bottom results back to `0` (`any`).
pub fn xa_typ_infer_val(expr: Val, env: Val, state: Val) -> Val {
    let r = xa_typ_eval(expr, env, None, state);
    if (r == "__err__") {
        0
    } else {
        r
    }
}

/// Merges declared `i64` parameter types with inferred fixparam flags so codegen treats either as proven fixnum.
pub fn xa_typ_merge_fp_flags(ptypes: Val, pflags: Val, acc: Val) -> Val {
    if ptypes.is_none() {
        reverse(acc)
    } else {
        let pt = head(ptypes);
        let pf = (if pflags.is_none() { 0 } else { head(pflags) });
        let nf = (if ((pt == 1) || (pf == 1)) { 1 } else { 0 });
        xa_typ_merge_fp_flags(tail(ptypes), (if pflags.is_none() { None } else { tail(pflags) }), cons(nf, acc))
    }
}

/// Checks whether a fixparam flag list contains at least one proven fixnum (`1`) parameter.
pub fn xa_typ_has_one_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == 1) {
        true
    } else {
        xa_typ_has_one_p(tail(xs))
    }
}

/// Refines untyped (`0`) parameter slots in `ftypes` to `1` (`i64`) whenever inter-procedural fixparam
/// inference proved them fixnum.
pub fn xa_typ_enrich_ptypes(ptypes: Val, pflags: Val, acc: Val) -> Val {
    if ptypes.is_none() {
        reverse(acc)
    } else {
        let pt = head(ptypes);
        let pf = (if pflags.is_none() { 0 } else { head(pflags) });
        let nt = (if ((pt == 0) && (pf == 1)) { 1 } else { pt });
        xa_typ_enrich_ptypes(tail(ptypes), (if pflags.is_none() { None } else { tail(pflags) }), cons(nt, acc))
    }
}

/// Converts a fixparam flag list (`1`/`0`) into a gradual parameter-type list for functions lacking explicit
/// annotations.
pub fn xa_typ_flags_to_ptypes(pflags: Val, acc: Val) -> Val {
    if pflags.is_none() {
        reverse(acc)
    } else {
        xa_typ_flags_to_ptypes(tail(pflags), cons((if (head(pflags) == 1) { 1 } else { 0 }), acc))
    }
}

/// Synchronizes `ftypes` and `xcmfixparams` bidirectionally across all functions so declared `i64` params
/// and inferred fixparams reinforce each other.
pub fn xa_typ_sync_fix_loop(names: Val, funs: Val, ftypes: Val, fixp: Val) -> Val {
    if names.is_none() {
        cons(ftypes, fixp)
    } else {
        let fn_ = head(names);
        let fhit = xa_sb_get_val(fn_, ftypes);
        let pflags = xa_sb_get_val(fn_, fixp);
        if (!fhit.is_none()) {
            let ptypes = head(fhit);
            let ret = tail(fhit);
            let mflags = xa_typ_merge_fp_flags(ptypes, pflags, None);
            let nfixp = (if al_truthy(&(xa_typ_has_one_p(mflags))) { xa_sb_put(fn_, mflags, fixp) } else { fixp });
            let eptypes = (if pflags.is_none() { ptypes } else { xa_typ_enrich_ptypes(ptypes, pflags, None) });
            let nftypes = (if pflags.is_none() { ftypes } else { xa_sb_put(fn_, cons(eptypes, ret), ftypes) });
            xa_typ_sync_fix_loop(tail(names), funs, nftypes, nfixp)
        } else if (!pflags.is_none()) {
            if al_truthy(&(xa_typ_has_one_p(pflags))) {
                let nptypes = xa_typ_flags_to_ptypes(pflags, None);
                xa_typ_sync_fix_loop(tail(names), funs, xa_sb_put(fn_, cons(nptypes, 0), ftypes), fixp)
            } else {
                xa_typ_sync_fix_loop(tail(names), funs, ftypes, fixp)
            }
        } else {
            xa_typ_sync_fix_loop(tail(names), funs, ftypes, fixp)
        }
    }
}

/// Reuse mutability facts across the gradual passes, generic inference, and bottom-flag probes.
pub fn xa_typ_build_msets(names: Val, funs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        let body = nth(3, funs.get(fn_));
        let ms = (if body.is_none() { None } else { xa_typ_scan_mset_loop(body, None) });
        xa_typ_build_msets(tail(names), funs, (if ms.is_none() { acc } else { map_put(acc, fn_, ms) }))
    }
}

/// Runs one inter-procedural gradual return-type inference pass over functions whose return type is still `0` (`any`).
pub fn xa_typ_infer_round(names: Val, funs: Val, ftypes: Val, stypes: Val, msets: Val) -> Val {
    if names.is_none() {
        ftypes
    } else {
        let fn_ = head(names);
        let fhit = xa_sb_get_val(fn_, ftypes);
        let ptypes = (if fhit.is_none() { None } else { head(fhit) });
        let ret = (if fhit.is_none() { 0 } else { tail(fhit) });
        if (!(ret == 0)) {
            xa_typ_infer_round(tail(names), funs, ftypes, stypes, msets)
        } else {
            let frec = xa_sb_get_val(fn_, funs);
            let params = nth(2, frec);
            let body = nth(3, frec);
            if body.is_none() {
                xa_typ_infer_round(tail(names), funs, ftypes, stypes, msets)
            } else {
                let mset = msets.get(fn_);
                let env0 = xa_typ_env_bind_params(params, ptypes, None);
                let state = vec![fn_, ftypes, stypes, mset, true, funs];
                let inf = xa_typ_infer_val(xa_typ_last_expr(body), env0, state);
                if ((inf == 0) || (inf == "nil")) {
                    xa_typ_infer_round(tail(names), funs, ftypes, stypes, msets)
                } else {
                    let nptypes = (if ptypes.is_none() { xa_typ_mk_zeros(xa_list_len(params), None) } else { ptypes });
                    xa_typ_infer_round(tail(names), funs, xa_sb_put(fn_, cons(nptypes, inf), ftypes), stypes, msets)
                }
            }
        }
    }
}

/// Expected argument-type table for `f32-vec`, `i32-vec`, and `u8-vec` builtins indexed by call arity and
/// argument position.
pub fn xa_typ_builtin_vec3_arg(hn: Val, argc: Val, idx: Val) -> Val {
    if (((argc == 1) && al_truthy(&(xa_str_in(hn, "f32-vec-len", "f32-vec-sum")))) ||
        ((argc == 2) && al_truthy(&(xa_str_in(hn, "f32-vec-dot", "f32-vec-add"))))) {
        "f32-vec"
    } else if ((argc == 2) && (hn == "f32-vec-scale")) {
        if (idx == 0) {
            "f32-vec"
        } else {
            0
        }
    } else if (((argc == 2) && (hn == "f32-vec-ref")) || ((argc == 3) && (hn == "f32-vec-set"))) {
        if (idx == 0) {
            "f32-vec"
        } else if (idx == 1) {
            1
        } else {
            0
        }
    } else if ((argc == 2) && (hn == "f32-vec-make")) {
        if (idx == 0) {
            1
        } else {
            0
        }
    } else if (((argc == 1) && al_truthy(&(xa_str_in(hn, "i32-vec-len", "i32-vec-sum")))) ||
        ((argc == 2) && al_truthy(&(xa_str_in(hn, "i32-vec-add", "i32-vec-dot"))))) {
        "i32-vec"
    } else if (((argc == 2) && (hn == "i32-vec-ref")) || ((argc == 3) && (hn == "i32-vec-set"))) {
        if (idx == 0) {
            "i32-vec"
        } else {
            1
        }
    } else if ((argc == 2) && (hn == "i32-vec-make")) {
        1
    } else if ((argc == 1) && al_truthy(&(xa_str_in(hn, "u8-vec-len", "u8-vec-sum")))) {
        "u8-vec"
    } else if (((argc == 2) &&
            al_truthy(&(xa_str_in(hn, "u8-vec-ref", "u8-vec-u16-at", "u8-vec-u32-at", "u8-vec-u56-at")))) ||
        ((argc == 3) &&
            al_truthy(&(xa_str_in(hn, "u8-vec-set", "u8-vec-set-u16", "u8-vec-set-u32", "u8-vec-set-u56", "u8-vec-find")))) ||
        ((argc == 4) && (hn == "u8-vec-fill"))) {
        if (idx == 0) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 2) && (hn == "u8-vec-make")) {
        1
    } else if ((argc == 3) && (hn == "u8-vec-copy-str")) {
        if (idx == 0) {
            "u8-vec"
        } else if (idx == 1) {
            1
        } else {
            "str"
        }
    } else if ((argc == 5) && (hn == "u8-vec-copy-str-2d")) {
        if (idx == 0) {
            "u8-vec"
        } else if (idx == 4) {
            "str"
        } else {
            1
        }
    } else if ((argc == 5) && al_truthy(&(xa_str_in(hn, "u8-vec-copy", "u8-vec-eq-range")))) {
        if ((idx == 0) || (idx == 2)) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 6) && (hn == "u8-vec-lut256")) {
        if ((idx == 0) || (idx == 2) || (idx == 4)) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 6) && (hn == "u8-vec-swizzle4")) {
        if ((idx == 0) || (idx == 2)) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 7) && (hn == "u8-vec-deinterleave")) {
        if ((idx == 0) || (idx == 3)) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 7) && (hn == "u8-vec-interleave")) {
        if ((idx == 0) || (idx == 2)) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 8) && (hn == "u8-vec-blit-2d")) {
        if ((idx == 0) || (idx == 3)) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 8) && (hn == "u8-vec-byte-op")) {
        if (idx == 1) {
            "u8-vec"
        } else if ((idx == 3) || (idx == 5)) {
            0
        } else {
            1
        }
    } else if ((argc == 8) && (hn == "u8-vec-macc-u8")) {
        if (idx == 1) {
            1
        } else if ((idx == 6) || (idx == 7)) {
            "i64-vec"
        } else {
            "u8-vec"
        }
    } else if ((argc == 8) && (hn == "u8-vec-resample-h")) {
        if (idx == 0) {
            "i32-vec"
        } else if (idx == 2) {
            "u8-vec"
        } else if ((idx == 1) || (idx == 3)) {
            1
        } else {
            "i64-vec"
        }
    } else if ((argc == 8) && (hn == "u8-vec-resample-v16")) {
        if (idx == 0) {
            "u8-vec"
        } else if (idx == 2) {
            "i32-vec"
        } else if ((idx == 1) || (idx == 3)) {
            1
        } else {
            "i64-vec"
        }
    } else if ((argc == 9) && (hn == "u8-vec-png-unfilter-row")) {
        if ((idx == 2) || (idx == 6)) {
            "u8-vec"
        } else if (idx == 4) {
            0
        } else {
            1
        }
    } else if ((argc == 6) && (hn == "u8-vec-vp8-lpf")) {
        if (idx == 1) {
            "u8-vec"
        } else {
            1
        }
    } else {
        None
    }
}

/// Recognize the arity of each strbuf append for typing and ownership transfer.
pub fn xa_strbuf_update_p(hn: Val, argc: Val) -> Val {
    al_or(
        if (argc == 2) {
            al_or(
                xa_str_in(hn, "strbuf-push-byte!", "strbuf-push-str!", "strbuf-push-i64!"),
                || al_or(xa_word_push_p(hn), || xa_word_pushf_p(hn))
            )
        } else {
            None
        },
        || if (argc == (if (hn == "strbuf-push-backref!") { 3 } else { 4 })) {
            xa_str_in(hn, "strbuf-push-slice!", "strbuf-push-backref!")
        } else {
            None
        }
    )
}

/// Filters builtin signatures by initial byte before checking arity and argument position.
pub fn xa_typ_builtin_arg_type(hn: Val, argc: Val, idx: Val) -> Val {
    if (hn.len() == 0) {
        0
    } else {
        match al_at(hn, 0) {
            101 => {
                if ((argc == 1) && (hn == "ext-bytes-from-str")) {
                    "str"
                } else if ((argc == 1) && (hn == "ext-bytes-len")) {
                    "ext-bytes"
                } else if ((argc == 2) &&
                    al_truthy(&(xa_str_in(
                        hn,
                        "ext-bytes-u8-at",
                        "ext-bytes-u16-at",
                        "ext-bytes-u32-at",
                        "ext-bytes-i64-at",
                        "ext-bytes-u64-at"
                    )))) {
                    if (idx == 0) {
                        "ext-bytes"
                    } else {
                        1
                    }
                } else if ((argc == 2) && (hn == "ext-bytes-eq")) {
                    "ext-bytes"
                } else if ((argc == 3) && al_truthy(&(xa_str_in(hn, "ext-bytes-slice", "ext-bytes-to-str")))) {
                    if (idx == 0) {
                        "ext-bytes"
                    } else {
                        1
                    }
                } else if ((argc == 3) && (hn == "ext-bytes-eq-str-at")) {
                    if (idx == 0) {
                        "ext-bytes"
                    } else if (idx == 1) {
                        1
                    } else {
                        "str"
                    }
                } else if ((argc == 4) && (hn == "ext-bytes-crc32c")) {
                    if (idx == 1) {
                        "ext-bytes"
                    } else {
                        1
                    }
                } else if ((argc == 4) && (hn == "ext-bytes-cmp-str-range")) {
                    if (idx == 0) {
                        "ext-bytes"
                    } else if (idx == 3) {
                        "str"
                    } else {
                        1
                    }
                } else if ((argc == 4) && al_truthy(&(xa_str_in(hn, "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at")))) {
                    if (idx == 0) {
                        "ext-bytes"
                    } else if (idx == 2) {
                        "f32-vec"
                    } else {
                        1
                    }
                } else if ((argc == 9) && (hn == "ext-bytes-f32-dot-batch")) {
                    if (idx == 0) {
                        "f32-vec"
                    } else if (idx == 1) {
                        "ext-bytes"
                    } else if (idx == 5) {
                        "i32-vec"
                    } else if (idx == 8) {
                        "f64-vec"
                    } else {
                        1
                    }
                } else if ((argc == 5) && (hn == "ext-bytes-f32-certify-slab")) {
                    if (idx == 0) {
                        "ext-bytes"
                    } else {
                        1
                    }
                } else if ((argc == 4) && (hn == "ext-bytes-f32-beam-search")) {
                    if (idx == 0) {
                        "f32-vec"
                    } else if (idx == 1) {
                        "ext-bytes"
                    } else if (idx == 2) {
                        "i64-vec"
                    } else {
                        "f64-vec"
                    }
                } else {
                    0
                }
            }
            102 => {
                if ((argc == 1) && (hn == "ffi-ext-bytes-wrap")) {
                    1
                } else if ((argc == 3) && al_truthy(&(xa_str_in(hn, "ffi-f64-dot-ptr", "ffi-f64-dot-norm-ptr")))) {
                    "int"
                } else if (((hn == "fx-") && ((argc == 1) || (argc == 2))) ||
                    ((argc == 2) &&
                        al_truthy(&(xa_str_in(
                            hn,
                            "fx+",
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
                            "fxmulhi"
                        ))))) {
                    1
                } else if (((argc == 1) &&
                        al_truthy(&(xa_str_in(hn, "f64sqrt", "f64-floor", "f64-ceil", "f64-trunc", "f64->int", "f64->str", "f64->bits")))) ||
                    ((argc == 2) &&
                        al_truthy(&(xa_str_in(hn, "f64+", "f64-", "f64*", "f64/", "f64<", "f64>", "f64="))))) {
                    "f64"
                } else if (((argc == 1) && al_truthy(&(xa_str_in(hn, "f64-vec-len", "f64-vec-sum")))) ||
                    ((argc == 2) && al_truthy(&(xa_str_in(hn, "f64-vec-dot", "f64-vec-add", "f64-vec-mul"))))) {
                    "f64-vec"
                } else if ((argc == 2) && (hn == "f64-vec-scale")) {
                    if (idx == 0) {
                        "f64-vec"
                    } else {
                        "f64"
                    }
                } else if ((argc == 3) && (hn == "f64-vec-set")) {
                    if (idx == 0) {
                        "f64-vec"
                    } else if (idx == 1) {
                        1
                    } else {
                        0
                    }
                } else if ((argc == 2) && (hn == "f64-vec-ref")) {
                    if (idx == 0) {
                        "f64-vec"
                    } else {
                        1
                    }
                } else if ((argc == 2) && (hn == "f64-vec-make")) {
                    if (idx == 0) {
                        1
                    } else {
                        0
                    }
                } else if ((argc == 1) && (hn == "force")) {
                    "future"
                } else {
                    let ty = xa_typ_builtin_vec3_arg(hn, argc, idx);
                    if ty.is_none() {
                        0
                    } else {
                        ty
                    }
                }
            }
            105 => {
                if ((argc == 1) && al_truthy(&(xa_str_in(hn, "i64-popcnt", "i64-ctz", "i64-clz")))) {
                    "int"
                } else if ((argc == 2) && (hn == "i64-vec-make")) {
                    1
                } else if ((argc == 1) && al_truthy(&(xa_str_in(hn, "i64-vec-len", "i64-vec-sum")))) {
                    "i64-vec"
                } else if ((argc == 2) && (hn == "i64-vec-ref")) {
                    if (idx == 0) {
                        "i64-vec"
                    } else {
                        1
                    }
                } else if ((argc == 3) && (hn == "i64-vec-set")) {
                    if (idx == 0) {
                        "i64-vec"
                    } else if (idx == 1) {
                        1
                    } else {
                        "int"
                    }
                } else {
                    let ty = xa_typ_builtin_vec3_arg(hn, argc, idx);
                    if ty.is_none() {
                        0
                    } else {
                        ty
                    }
                }
            }
            117 => {
                let ty = xa_typ_builtin_vec3_arg(hn, argc, idx);
                if ty.is_none() {
                    xa_word_arg_type(hn, argc, idx)
                } else {
                    ty
                }
            }
            98 | 99 | 104 | 110 | 115 | 116 => {
                if ((argc == 1) && (hn == "strbuf-new")) {
                    1
                } else if ((argc == 1) && al_truthy(&(xa_str_in(hn, "strbuf-to-str", "strbuf-len", "strbuf-clear!")))) {
                    "strbuf"
                } else if al_truthy(&(xa_strbuf_update_p(hn, argc))) {
                    if (idx == 0) {
                        "strbuf"
                    } else if (hn == "strbuf-push-i64!") {
                        0
                    } else if ((idx == 1) && al_truthy(&(xa_str_in(hn, "strbuf-push-str!", "strbuf-push-slice!")))) {
                        "str"
                    } else if al_truthy(&(xa_word_pushf_p(hn))) {
                        "num"
                    } else {
                        if al_truthy(&(xa_word_push_p(hn))) {
                            "int"
                        } else {
                            1
                        }
                    }
                } else if (((argc == 4) && (hn == "bytes-find-byte-in")) ||
                    ((argc == 3) && al_truthy(&(xa_str_in(hn, "bytes-find-json-special", "bytes-skip-json-ws")))) ||
                    ((argc == 2) && (hn == "bytes-find-html-special"))) {
                    if (idx == 0) {
                        "str"
                    } else {
                        1
                    }
                } else if ((argc == 3) && (hn == "bytes-span-eq")) {
                    if (idx == 1) {
                        1
                    } else {
                        "str"
                    }
                } else if (al_truthy(&(xa_str_in(hn, "string-append", "cat"))) ||
                    ((argc == 2) && (hn == "hmac-sha256")) ||
                    ((argc == 1) &&
                        al_truthy(&(xa_str_in(hn, "string-length", "string-downcase", "string-to-symbol", "sha256", "try-parse-lisp"))))) {
                    "str"
                } else if (((argc == 2) && al_truthy(&(xa_str_in(hn, "string-ref", "char-code-at", "byte")))) ||
                    ((argc == 3) && al_truthy(&(xa_str_in(hn, "substring", "sub"))))) {
                    if (idx == 0) {
                        "str"
                    } else {
                        1
                    }
                } else if ((argc == 1) && (hn == "symbol-to-string")) {
                    "sym"
                } else if ((argc == 1) && (hn == "number-to-string")) {
                    "int"
                } else if ((argc == 2) && (idx == 0) && (hn == "send")) {
                    "pid"
                } else if ((argc == 2) && (idx == 0) && (hn == "has")) {
                    "map"
                } else {
                    xa_word_arg_type(hn, argc, idx)
                }
            }
            100 | 103 | 109 => {
                if ((argc == 1) && (hn == "monitor")) {
                    "pid"
                } else if ((argc == 2) && (hn == "mod")) {
                    "int"
                } else if (((argc == 1) && al_truthy(&(xa_str_in(hn, "map-len", "map-keys")))) ||
                    ((argc == 2) &&
                        ((hn == "map-merge") ||
                            ((idx == 0) && al_truthy(&(xa_str_in(hn, "map-get", "get", "map-has", "map-del", "del")))))) ||
                    ((argc == 3) && (idx == 0) && al_truthy(&(xa_str_in(hn, "map-put", "map-get-or", "get-or")))) ||
                    ((argc == 3) && (idx == 2) && (hn == "map-fold"))) {
                    "map"
                } else {
                    xa_typ_mut_bytes_arg_type(hn, argc, idx)
                }
            }
            112 => {
                if (((argc == 1) && (hn == "pvec-len")) ||
                    ((argc == 2) && (idx == 0) && al_truthy(&(xa_str_in(hn, "pvec-ref", "pvec-push")))) ||
                    ((argc == 3) && (idx == 0) && al_truthy(&(xa_str_in(hn, "pvec-set", "pvec-get-or"))))) {
                    "pvec"
                } else if (((argc == 2) && (idx == 1) && (hn == "pvec-ref")) ||
                    ((argc == 3) && (idx == 1) && al_truthy(&(xa_str_in(hn, "pvec-set", "pvec-get-or"))))) {
                    1
                } else if ((argc == 2) && (idx == 1) && (hn == "pmap-vec")) {
                    "vec"
                } else {
                    0
                }
            }
            118 => {
                if ((argc == 3) && (hn == "vec-get-or")) {
                    if (idx == 0) {
                        "vec"
                    } else if (idx == 1) {
                        1
                    } else {
                        0
                    }
                } else {
                    xa_word_arg_type(hn, argc, idx)
                }
            }
            97 => {
                if ((argc == 2) && (idx == 1) && (hn == "at")) {
                    1
                } else {
                    xa_word_arg_type(hn, argc, idx)
                }
            }
            _ => {
                0
            }
        }
    }
}

/// Pushes a sequence of body expressions onto the bidirectional typecheck stack, passing `exp` only to the
/// final tail expression.
pub fn xa_typ_chk_push_seq(exprs: Val, env: Val, exp: Val, stk: Val) -> Val {
    if exprs.is_none() {
        stk
    } else if tail(exprs).is_none() {
        cons(vec![head(exprs), env, exp], stk)
    } else {
        xa_typ_chk_push_seq(tail(exprs), env, exp, cons(vec![head(exprs), env, 0], stk))
    }
}

/// Checks `let` initializers in outer scope and extends the type environment with inferred types of unmutated bindings.
pub fn xa_typ_chk_let_bnds(bnds: Val, oenv: Val, cenv: Val, state: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(cenv, stk)
    } else {
        let b = head(bnds);
        let vn = xa_mac_bnd_var(b).to_string();
        let rhs = nth(1, b);
        let tb = xa_typ_infer_val(rhs, oenv, state);
        let tbind = (if (xa_sb_has_p(vn, nth(3, state))).is_none() { tb } else { 0 });
        xa_typ_chk_let_bnds(tail(bnds), oenv, xa_avl_put(vn, tbind, cenv), state, cons(vec![rhs, oenv, 0], stk))
    }
}

/// Checks `let*` initializers sequentially while threading each unmutated binding's inferred type into
/// subsequent bindings.
pub fn xa_typ_chk_letstar_bnds(bnds: Val, cenv: Val, state: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(cenv, stk)
    } else {
        let b = head(bnds);
        let vn = xa_mac_bnd_var(b).to_string();
        let rhs = nth(1, b);
        let tb = xa_typ_infer_val(rhs, cenv, state);
        let tbind = (if (xa_sb_has_p(vn, nth(3, state))).is_none() { tb } else { 0 });
        xa_typ_chk_letstar_bnds(tail(bnds), xa_avl_put(vn, tbind, cenv), state, cons(vec![rhs, cenv, 0], stk))
    }
}

/// Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
/// test's mono type minus `opt:` must be compatible with `exp`; a `nil`-typed test never takes the clause.
pub fn xa_typ_chk_test_only(test: Val, env: Val, exp: Val, state: Val) -> Val {
    if (exp == 0) {
        true
    } else {
        let tr = if al_truthy(&(xa_typ_cond_catch_all_p(test, env, nth(5, state)))) {
            "bool"
        } else {
            xa_typ_eval(test, env, None, state)
        };
        let vt = (if al_truthy(&(xa_typ_is_opt_p(tr))) { xa_typ_opt_inner(tr) } else { tr });
        if ((tr == "nil") || (tr == "__err__")) {
            true
        } else if al_truthy(&(xa_typ_compat_p(vt, exp))) {
            true
        } else {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": return expected ", concat(xa_typ_name(exp), concat(", got ", xa_typ_name(vt)))))));
        }
    }
}

/// Checks each reachable `cond` test and body with facts from preceding tests and its own guard, stopping after a
/// catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
pub fn xa_typ_chk_cond_cls(cls: Val, env: Val, exp: Val, stk: Val, state: Val, exh: Val) -> Val {
    if cls.is_none() {
        if (al_truthy(&(exh)) || (exp == 0)) {
            stk
        } else {
            cons(vec![None, env, exp], stk)
        }
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_typ_chk_cond_cls(tail(cls), env, exp, stk, state, exh)
        } else {
            let test = head(cl);
            let test_stk = cons(vec![test, env, 0], stk);
            let branch = xa_typ_f64_test_env(test, true, env, state);
            let next = xa_typ_f64_test_env(test, None, env, state);
            let body_stk = if al_truthy(&(branch)) {
                if tail(cl).is_none() {
                    {
                        let _ok = xa_typ_chk_test_only(test, env, exp, state);
                        test_stk
                    }
                } else {
                    xa_typ_chk_push_seq(tail(cl), tail(branch), exp, test_stk)
                }
            } else {
                test_stk
            };
            if (next.is_none() || al_truthy(&(xa_typ_cond_catch_all_p(test, env, nth(5, state))))) {
                body_stk
            } else {
                xa_typ_chk_cond_cls(tail(cls), tail(next), exp, body_stk, state, (if al_truthy(&(exh)) { exh } else { xa_typ_cond_local_never_nil_p(test, env, state, true) }))
            }
        }
    }
}

/// Pushes all `case` clause body sequences checked against `exp` onto the typecheck stack,
/// checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
pub fn xa_typ_chk_case_cls(cls: Val, hasdef: Val, env: Val, exp: Val, stk: Val) -> Val {
    if cls.is_none() {
        if (al_truthy(&(hasdef)) || (exp == 0)) {
            stk
        } else {
            cons(vec![None, env, exp], stk)
        }
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_typ_chk_case_cls(tail(cls), hasdef, env, exp, stk)
        } else {
            let nd = if al_truthy(&(hasdef)) {
                hasdef
            } else {
                (if pairp(tail(cl)) { xa_case_is_def_head_p(head(cl)) } else { None })
            };
            let s1 = if tail(cl).is_none() {
                (if (exp == 0) { stk } else { cons(vec![None, env, exp], stk) })
            } else {
                xa_typ_chk_push_seq(tail(cl), env, exp, stk)
            };
            xa_typ_chk_case_cls(tail(cls), nd, env, exp, s1)
        }
    }
}

/// Pushes a list of expressions onto the typecheck stack with unconstrained (`0`) expected return type.
pub fn xa_typ_chk_push_all0(exprs: Val, env: Val, stk: Val) -> Val {
    if exprs.is_none() {
        stk
    } else {
        xa_typ_chk_push_all0(tail(exprs), env, cons(vec![head(exprs), env, 0], stk))
    }
}

/// Defers an `opt:*` mismatch against a nil-accepting target to `xa-gtyp-check-mod-lim` when `?has_gen` is set,
/// because flow-sensitive nullable narrowing runs in `xa-gtyp-check-mod-lim` rather than the legacy mono pass.
pub fn xa_typ_opt_defer_p(ta: Val, exp: Val, stypes: Val) -> Val {
    if al_truthy(&(xa_typ_opt_like_p(ta))) {
        if al_truthy(&(al_or(xa_typ_opt_like_p(exp), || ((exp == "nil") || ((exp == "bool") || (exp == "list")))))) {
            (if (!stypes.is_none()) { xa_sb_has_p(" ?has_gen", stypes) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Recognizes both nullable runtime descriptor forms: the `"opt:<inner>"` string and the `(opt . inner)` pair.
pub fn xa_typ_opt_like_p(tp: Val) -> Val {
    al_or(xa_typ_is_opt_p(tp), || (pairp(tp) && al_eq(head(tp), sym("opt"))))
}

/// Verifies every call argument's inferred gradual type is compatible with the callee's declared parameter type.
pub fn xa_typ_chk_fn_args(hn: Val, args: Val, ptypes: Val, env: Val, state: Val) -> Val {
    if (args.is_none() || ptypes.is_none()) {
        true
    } else {
        let tk = head(ptypes);
        if (tk == 0) {
            xa_typ_chk_fn_args(hn, tail(args), tail(ptypes), env, state)
        } else {
            let ta = xa_typ_infer_val(head(args), env, state);
            if (al_truthy(&(xa_typ_compat_p(ta, tk))) ||
                al_truthy(&(xa_typ_opt_defer_p(ta, tk, nth(2, state))))) {
                xa_typ_chk_fn_args(hn, tail(args), tail(ptypes), env, state)
            } else {
                panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to ", concat(hn, concat(" expected ", concat(xa_typ_name(tk), concat(", got ", xa_typ_name(ta)))))))));
            }
        }
    }
}

/// Tests whether a non-generic gradual type is statically known to be non-numeric (unwrapping `opt:` for coarse legacy checking).
pub fn xa_typ_non_num_p(ta0: Val) -> Val {
    let ta = (if al_truthy(&(xa_typ_is_opt_p(ta0))) { xa_typ_opt_inner(ta0) } else { ta0 });
    if al_truthy(&(xa_norm_or_desc_p(ta))) {
        xa_typ_non_num_all_p(tail(ta))
    } else if (pairp(ta) && al_eq(head(ta), sym("opt"))) {
        xa_typ_non_num_p(tail(ta))
    } else {
        (
            (!(ta == 0)) &&
            (
                (!(ta == 1)) &&
                (
                    (!(ta == "i64b")) &&
                    ((!(ta == "int")) && ((!(ta == "num")) && ((!(ta == "f64")) && (!(ta == "__err__")))))
                )
            )
        )
    }
}

/// Tests whether EVERY member of a closed-union descriptor is non-numeric. The legacy mono pass stays
/// permissive on a union that still has a numeric member, because flow-sensitive narrowing
/// (`(if (numberp x) (+ x 1) 0)`) is proved by `xa-gtyp-check-mod-lim`, which rejects the un-narrowed call.
pub fn xa_typ_non_num_all_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if xa_typ_non_num_p(head(ms)).is_none() {
        None
    } else if tail(ms).is_none() {
        true
    } else {
        xa_typ_non_num_all_p(tail(ms))
    }
}

/// Tests whether a non-generic gradual type is statically known not to be a pair or list (unwrapping `opt:` for coarse legacy
/// checking); `"nil"` is the empty list, so `(car nil)` / `(cdr nil)` stay legal and return `nil`.
pub fn xa_typ_non_pair_p(ta0: Val) -> Val {
    let ta = (if al_truthy(&(xa_typ_is_opt_p(ta0))) { xa_typ_opt_inner(ta0) } else { ta0 });
    if al_truthy(&(xa_norm_or_desc_p(ta))) {
        xa_typ_non_pair_all_p(tail(ta))
    } else if (pairp(ta) && al_eq(head(ta), sym("opt"))) {
        xa_typ_non_pair_p(tail(ta))
    } else {
        (
            (!(ta == 0)) &&
            ((!(ta == "__err__")) && ((!(ta == "nil")) && ((!(ta == "pair")) && (!(ta == "list")))))
        )
    }
}

/// Tests whether EVERY member of a closed-union descriptor is a non-pair type. The legacy mono pass stays
/// permissive on a union that still has a pair/list member; `xa-gtyp-check-mod-lim` rejects the
/// un-narrowed `car` / `cdr` call and accepts the `pairp`-narrowed one.
pub fn xa_typ_non_pair_all_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if xa_typ_non_pair_p(head(ms)).is_none() {
        None
    } else if tail(ms).is_none() {
        true
    } else {
        xa_typ_non_pair_all_p(tail(ms))
    }
}

/// Strips one or more leading `"opt:"` prefixes from a mono-pass type string, mapping `"i64"` back to `1`.
pub fn xa_typ_unwrap_opt_str(t0: Val) -> Val {
    if (stringp(t0) &&
        (t0.len() >= 5) &&
        ((&t0[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
        let inner = (&t0[4..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (inner == "i64") {
            1
        } else {
            xa_typ_unwrap_opt_str(inner)
        }
    } else {
        t0
    }
}

/// Unwraps `"opt:..."` on a non-mutated local variable in the else branch of an unshadowed `(null v)` / `(__xa_b_null v)` test.
pub fn xa_typ_null_else_env(test: Val, env: Val, state: Val) -> Val {
    if (pairp(test) &&
        symbolp(head(test)) &&
        pairp(tail(test)) &&
        tail(tail(test)).is_none() &&
        symbolp(nth(1, test))) {
        let rhn = head(test).to_string();
        let bn = xa_bi_name(rhn);
        let unshad = al_or(
            xa_bi_alias_p(rhn),
            || ((xa_sb_has_p(rhn, env)).is_none() && (xa_sb_has_p(rhn, nth(5, state))).is_none())
        );
        if ((bn == "null") && al_truthy(&(unshad))) {
            let vn = (nth(1, test)).to_string();
            let mset = nth(4, state);
            let cur = (if al_truthy(&(xa_sb_has_p(vn, mset))) { 0 } else { xa_typ_env_get(vn, env) });
            if (stringp(cur) &&
                (cur.len() >= 5) &&
                ((&cur[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
                xa_avl_put(vn, xa_typ_unwrap_opt_str(cur), env)
            } else {
                env
            }
        } else {
            env
        }
    } else {
        env
    }
}

/// Refines local variable types to `"pair"` inside truthy branches guarded by unshadowed `(pairp v)` (including `and` conjunctions).
pub fn xa_typ_pairp_env_loop(stk: Val, env: Val, state: Val) -> Val {
    if stk.is_none() {
        env
    } else {
        let c = head(stk);
        let rem = tail(stk);
        if (pairp(c) && symbolp(head(c)) && (head(c).to_string() == "and")) {
            xa_typ_pairp_env_loop(xa_rev_prepend(tail(c), rem), env, state)
        } else if (pairp(c) &&
            symbolp(head(c)) &&
            (xa_bi_name(head(c).to_string()) == "pairp") &&
            pairp(tail(c)) &&
            tail(tail(c)).is_none() &&
            symbolp(nth(1, c))) {
            let rhn = head(c).to_string();
            let unshad = al_or(
                xa_bi_alias_p(rhn),
                || ((xa_sb_has_p(rhn, env)).is_none() && (xa_sb_has_p(rhn, nth(5, state))).is_none())
            );
            let vn = (nth(1, c)).to_string();
            let mset = nth(4, state);
            let cur = xa_typ_env_get(vn, env);
            xa_typ_pairp_env_loop(rem, if (unshad.is_none() || al_truthy(&(xa_sb_has_p(vn, mset))) || (cur == "pair") || (cur == "list")) {
                env
            } else {
                xa_avl_put(vn, "pair", env)
            }, state)
        } else {
            xa_typ_pairp_env_loop(rem, env, state)
        }
    }
}

/// Verifies every builtin call argument's inferred gradual type matches `xa-typ-bi-argk` (allowing
/// `"bool"` for `symbol-to-string` and rejecting known non-numeric / non-pair arguments).
pub fn xa_typ_chk_bi_args(hn: Val, argc: Val, args: Val, idx: Val, env: Val, state: Val) -> Val {
    if ((idx == 0) && al_truthy(&(xa_vlu_bi_p(hn, argc)))) {
        xa_vlu_mono_chk_bi(hn, argc, args, env, state)
    } else if args.is_none() {
        true
    } else {
        let tk = xa_typ_bi_argk(hn, argc, args, idx, env, state);
        if (!(tk == 0)) {
            let ta = xa_typ_infer_val(head(args), env, state);
            let ok = if ((hn == "symbol-to-string") && (argc == 1)) {
                al_or(xa_typ_compat_p(ta, "sym"), || xa_typ_compat_p(ta, "bool"))
            } else {
                xa_typ_compat_p(ta, tk)
            };
            if al_truthy(&(ok)) {
                xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)
            } else {
                panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to ", concat(hn, concat(" expected ", concat(xa_typ_name(tk), concat(", got ", xa_typ_name(ta)))))))));
            }
        } else if al_truthy(&(xa_str_in(hn, "+", "-", "*", "/", "<", "<=", ">", ">="))) {
            let ta = xa_typ_infer_val(head(args), env, state);
            if al_truthy(&(xa_typ_non_num_p(ta))) {
                panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to ", concat(hn, concat(" expected numeric, got ", xa_typ_name(ta)))))));
            } else {
                xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)
            }
        } else if (((hn == "car") || (hn == "cdr")) && (argc == 1) && (!numberp(head(args)))) {
            let ta = xa_typ_infer_val(head(args), env, state);
            if al_truthy(&(xa_typ_non_pair_p(ta))) {
                panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to ", concat(hn, concat(" expected pair/list, got ", xa_typ_name(ta)))))));
            } else {
                xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)
            }
        } else {
            xa_typ_chk_bi_args(hn, argc, tail(args), (idx + 1), env, state)
        }
    }
}

/// Verifies an expression's inferred gradual type is compatible with its expected return type `exp`
/// (skipping `"__err__"` and deferring `opt:*` narrowing mismatches to `xa-gtyp-check-mod-lim`).
pub fn xa_typ_chk_ret(expr: Val, env: Val, exp: Val, state: Val) -> Val {
    if (exp == 0) {
        true
    } else {
        let tr = xa_typ_eval(expr, env, None, state);
        if (tr == "__err__") {
            true
        } else if al_truthy(&(xa_typ_compat_p(tr, exp))) {
            true
        } else if al_truthy(&(xa_typ_opt_defer_p(tr, exp, nth(2, state)))) {
            true
        } else {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": return expected ", concat(xa_typ_name(exp), concat(", got ", xa_typ_name(tr)))))));
        }
    }
}

/// Bidirectional call-site checker validating return compatibility, callee/builtin argument types, and
/// recursively checking arguments.
pub fn xa_typ_chk_call(hn: Val, args: Val, expr: Val, env: Val, exp: Val, rem: Val, state: Val) -> Val {
    let _nt = xa_nt_chk_mono_call(hn, args, expr, env, exp, state);
    let ok1 = (if (exp == 0) { true } else { xa_typ_chk_ret(expr, env, exp, state) });
    let ok2 = if (xa_sb_has_p(hn, env)).is_none() {
        {
            let fhit = xa_sb_get_val(hn, nth(1, state));
            if (!fhit.is_none()) {
                let ptypes = head(fhit);
                if ((xa_list_len(args) == xa_list_len(ptypes)) &&
                    (if al_truthy(&(xa_rest_any_p(nth(2, state)))) {
                        xa_sb_get(concat(" ?rest:", hn), nth(2, state))
                    } else {
                        None
                    }).is_none()) {
                    xa_typ_chk_fn_args(hn, args, ptypes, env, state)
                } else {
                    true
                }
            } else if (xa_sb_has_p(hn, nth(5, state))).is_none() {
                xa_typ_chk_bi_args(xa_bi_name(hn), xa_list_len(args), args, 0, env, state)
            } else {
                true
            }
        }
    } else {
        true
    };
    if (al_truthy(&(ok1)) && al_truthy(&(ok2))) {
        xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state)
    } else {
        None
    }
}

/// Type-checks `__xa_setq` RHS compatibility against both the target variable's declared type and the
/// enclosing expected type.
pub fn xa_typ_chk_setq(args: Val, env: Val, exp: Val, rem: Val, state: Val) -> Val {
    let rhs = (if pairp(tail(args)) { nth(1, args) } else { None });
    let trhs = xa_typ_infer_val(rhs, env, state);
    let tv = if (pairp(args) && symbolp(head(args))) {
        xa_typ_env_get(head(args).to_string(), env)
    } else {
        0
    };
    if ((!(tv == 0)) && (!(al_truthy(&(xa_typ_compat_p(trhs, tv)))))) {
        panic!("{}", concat("Type error in ", concat(head(state), concat(": setq expected ", concat(xa_typ_name(tv), concat(", got ", xa_typ_name(trhs)))))));
    } else if ((!(exp == 0)) && (!(al_truthy(&(xa_typ_compat_p(trhs, exp)))))) {
        panic!("{}", concat("Type error in ", concat(head(state), concat(": return expected ", concat(xa_typ_name(exp), concat(", got ", xa_typ_name(trhs)))))));
    } else {
        xa_typ_chk_loop((if pairp(tail(args)) { cons(vec![rhs, env, 0], rem) } else { rem }), state)
    }
}

/// Checks short-circuit operands with `f64p` and `(pairp v)` refinements from preceding tests.
pub fn xa_typ_chk_short_circuit(args: Val, truth: Val, env: Val, stk: Val, state: Val) -> Val {
    if args.is_none() {
        stk
    } else {
        let test = head(args);
        let next = xa_typ_f64_test_env(test, truth, env, state);
        let s1 = cons(vec![test, env, 0], stk);
        if al_truthy(&(next)) {
            let nenv = if al_truthy(&(truth)) {
                xa_typ_pairp_env_loop(vec![test], tail(next), state)
            } else {
                tail(next)
            };
            xa_typ_chk_short_circuit(tail(args), truth, nenv, s1, state)
        } else {
            s1
        }
    }
}

/// Explicit-stack bidirectional gradual typechecker enforcing declared parameter, builtin, `setq`, and return types.
pub fn xa_typ_chk_loop(stk: Val, state: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let item = head(stk);
        let rem = tail(stk);
        let expr = head(item);
        let env = nth(1, item);
        let exp = nth(2, item);
        if pairp(expr).is_none() {
            if (al_truthy(&(xa_nt_chk_sym_val(expr, env, nth(2, state)))) &&
                ((exp == 0) || al_truthy(&(xa_typ_chk_ret(expr, env, exp, state))))) {
                xa_typ_chk_loop(rem, state)
            } else {
                None
            }
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_typ_chk_loop(xa_typ_chk_push_all0(expr, env, rem), state)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    if ((exp == 0) || al_truthy(&(xa_typ_chk_ret(expr, env, exp, state)))) {
                        xa_typ_chk_loop(rem, state)
                    } else {
                        None
                    }
                } else if __xar_case_k == sym("progn") || __xar_case_k == sym("with-arena") {
                    xa_typ_chk_loop(xa_typ_chk_push_seq(args, env, exp, rem), state)
                } else if __xar_case_k == sym("let") {
                    let res = xa_typ_chk_let_bnds(head(args), env, env, state, rem);
                    xa_typ_chk_loop(xa_typ_chk_push_seq(tail(args), head(res), exp, tail(res)), state)
                } else if __xar_case_k == sym("let*") {
                    let res = xa_typ_chk_letstar_bnds(head(args), env, state, rem);
                    xa_typ_chk_loop(xa_typ_chk_push_seq(tail(args), head(res), exp, tail(res)), state)
                } else if __xar_case_k == sym("mv-let") {
                    let s1 = cons(vec![nth(1, args), env, 0], rem);
                    let nenv = xa_typ_env_shadow(head(args), env);
                    xa_typ_chk_loop(xa_typ_chk_push_seq(tail(tail(args)), nenv, exp, s1), state)
                } else if __xar_case_k == sym("lambda") {
                    if al_truthy(&(xa_typ_chk_ret(expr, env, exp, state))) {
                        let lh = xa_parse_lambda_hdr(args);
                        let nenv = xa_typ_env_shadow(nth(1, lh), env);
                        xa_typ_chk_loop(xa_typ_chk_push_all0(nth(4, lh), nenv, rem), state)
                    } else {
                        None
                    }
                } else if __xar_case_k == sym("if") {
                    let yes = (if pairp(args) { xa_typ_f64_test_env(head(args), true, env, state) } else { cons(true, env) });
                    let no = (if pairp(args) { xa_typ_f64_test_env(head(args), None, env, state) } else { cons(true, env) });
                    let tenv = (if (al_truthy(&(yes)) && pairp(args)) { xa_typ_pairp_env_loop(vec![head(args)], tail(yes), state) } else { (if al_truthy(&(yes)) { tail(yes) } else { env }) });
                    let eenv = (if (al_truthy(&(no)) && pairp(args)) { xa_typ_null_else_env(head(args), tail(no), state) } else { (if al_truthy(&(no)) { tail(no) } else { env }) });
                    let s1 = if al_truthy(&(no)) {
                        cons(vec![(if pairp(tail(tail(args))) { nth(2, args) } else { None }), eenv, exp], rem)
                    } else {
                        rem
                    };
                    let s2 = if (al_truthy(&(yes)) && pairp(tail(args))) {
                        cons(vec![nth(1, args), tenv, exp], s1)
                    } else {
                        s1
                    };
                    let s3 = (if pairp(args) { cons(vec![head(args), env, 0], s2) } else { s2 });
                    xa_typ_chk_loop(s3, state)
                } else if __xar_case_k == sym("and") || __xar_case_k == sym("or") {
                    if al_truthy(&(xa_typ_chk_ret(expr, env, exp, state))) {
                        xa_typ_chk_loop(xa_typ_chk_short_circuit(args, al_eq(hd, sym("and")), env, rem, state), state)
                    } else {
                        None
                    }
                } else if __xar_case_k == sym("cond") {
                    xa_typ_chk_loop(xa_typ_chk_cond_cls(args, env, exp, rem, state, None), state)
                } else if __xar_case_k == sym("case") {
                    let s1 = (if pairp(args) { cons(vec![head(args), env, 0], rem) } else { rem });
                    let s2 = (if pairp(tail(args)) { xa_typ_chk_case_cls(tail(args), xa_nt_chk_case_mono(
                        head(args),
                        tail(args),
                        env,
                        state,
                        xa_sym_case_exh_mono(head(args), tail(args), env, state)
                    ), env, exp, s1) } else { (if (exp == 0) { s1 } else { cons(vec![None, env, exp], s1) }) });
                    xa_typ_chk_loop(s2, state)
                } else if __xar_case_k == sym("error") {
                    if ((xa_sb_has_p("error", env)).is_none() && (xa_sb_has_p("error", nth(5, state))).is_none()) {
                        xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state)
                    } else {
                        xa_typ_chk_call("error", args, expr, env, exp, rem, state)
                    }
                } else {
                    let hn = hd.to_string();
                    if ((hn.len() > 0) && (al_at(hn, 0) == 95)) {
                        if (hn == "__xa_vec_lit") {
                            if al_truthy(&(xa_typ_chk_ret(expr, env, exp, state))) {
                                xa_typ_chk_loop(rem, state)
                            } else {
                                None
                            }
                        } else if (hn == "__xa_contract_fail") {
                            xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state)
                        } else if (hn == "__xa_uniq") {
                            if al_truthy(&(xa_mty_marker_spec(args))) {
                                if al_truthy(&(xa_mty_legacy_inner_p(args))) {
                                    xa_typ_chk_loop(cons(vec![nth(1, args), env, exp], rem), state)
                                } else {
                                    xa_typ_chk_loop(rem, state)
                                }
                            } else if al_truthy(&(xa_trdyn_mspec(args))) {
                                xa_typ_chk_loop(rem, state)
                            } else if (!xa_gtyp_mfld_spec(args).is_none()) {
                                if al_truthy(&(xa_typ_chk_ret(expr, env, exp, state))) {
                                    xa_typ_chk_loop(rem, state)
                                } else {
                                    None
                                }
                            } else if (pairp(tail(args)) && pairp(tail(tail(args))) && al_truthy(&(xa_cc_copy_tag_p(nth(2, args))))) {
                                xa_typ_chk_loop(cons(vec![nth(1, nth(2, args)), env, exp], rem), state)
                            } else if pairp(tail(args)) {
                                xa_typ_chk_loop(cons(vec![nth(1, args), env, exp], rem), state)
                            } else {
                                xa_typ_chk_loop(rem, state)
                            }
                        } else if (hn == "__xa_setq") {
                            xa_typ_chk_setq(args, env, exp, rem, state)
                        } else {
                            xa_typ_chk_call(hn, args, expr, env, exp, rem, state)
                        }
                    } else {
                        xa_typ_chk_call(hn, args, expr, env, exp, rem, state)
                    }
                }
            }
        }
    }
}

/// Normalizes a gradual base type to the generic unifier's representation (`nil` for any,
/// `"i64"`/`"f64"`/canonical string, or `("?" inner)` for `"opt:..."`).
pub fn xa_gtyp_norm_base(t0: Val) -> Val {
    if (t0.is_none() || (t0 == 0)) {
        None
    } else if (t0 == 1) {
        "i64"
    } else if stringp(t0) {
        if (t0 == "any") {
            None
        } else if ((t0 == "i64") || (t0 == "fixnum")) {
            "i64"
        } else if (t0 == "int") {
            "int"
        } else if ((t0 == "num") || (t0 == "number")) {
            "num"
        } else if (t0 == "float") {
            "f64"
        } else if (t0 == "boolean") {
            "bool"
        } else if (t0 == "string") {
            "str"
        } else if (t0 == "symbol") {
            "sym"
        } else if (t0 == "vector") {
            "vec"
        } else if (t0 == "pvec") {
            "pvec"
        } else if (t0 == "function") {
            "fn"
        } else if al_truthy(&(xa_typ_is_vecn_p(t0))) {
            let vk = xa_typ_vecn_kind(t0);
            let vl = xa_typ_vecn_len(t0);
            if ((!vl.is_none()) && (!al_truthy(&(xa_vlin_desc_suffix_p(xa_vecn_desc_suffix(t0)))))) {
                xa_gtyp_mk_vn(vk, (if (vk == "vec") { None } else { xa_vecn_packed_elem(vk) }), vl)
            } else {
                vk
            }
        } else if al_truthy(&(xa_typ_is_tup_p(t0))) {
            "vec"
        } else if al_truthy(&(xa_typ_rec_code_p(t0))) {
            xa_gtrec_from_code(t0)
        } else if al_truthy(&(xa_typ_is_opt_p(t0))) {
            let in_ = xa_typ_opt_inner(t0);
            xa_gtyp_mk_opt((if (in_ == 1) { "i64" } else { (if al_truthy(&(xa_typ_rec_code_p(in_))) { xa_gtrec_from_code(in_) } else { in_ }) }))
        } else {
            t0
        }
    } else if al_truthy(&(xa_norm_or_desc_p(t0))) {
        xa_gtyp_mk_or(xa_gtyp_norm_list(tail(t0), None))
    } else if (pairp(t0) && al_eq(head(t0), sym("opt")) && al_truthy(&(xa_norm_or_desc_p(tail(t0))))) {
        xa_gtyp_mk_opt(xa_gtyp_mk_or(xa_gtyp_norm_list(tail(tail(t0)), None)))
    } else {
        None
    }
}

/// Static type of an integer literal in the generic checker: a 61-bit fixnum is `i64`; a BigInt inside the
/// signed 64-bit range is `"i64b"` (compatible with `i64`, `int`, and `num`, never with non-numeric types or
/// nominal newtypes); anything wider is the exact `int`.
pub fn xa_gtyp_int_lit_type(x: Val) -> Val {
    if al_truthy(&(xa_fixnum_fits(x))) {
        "i64"
    } else if ((x >= -9223372036854775808) && (x <= 9223372036854775807)) {
        "i64b"
    } else {
        "int"
    }
}

/// Constructs a normalized nullable generic type `("?" t0)` (or `("?" t0 'inf)` when `inf` is non-nil for
/// inferred branch-join nullability), collapsing `any`, `bool`, `list`, `(list T)`, heterogeneous lists, `nil`, and nested `(? ...)`.
pub fn xa_gtyp_mk_opt_k(t0: Val, inf: Val) -> Val {
    if t0.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_ea_p(t0))) {
        vec!["ea"]
    } else if al_truthy(&(xa_gtyp_ja_p(t0))) {
        xa_gtyp_mk_ja(vec![t0, "nil"])
    } else if (t0 == "__err__") {
        "nil"
    } else if ((t0 == "bool") || (t0 == "list") || (t0 == "nil")) {
        t0
    } else if (pairp(t0) && (head(t0) == "?")) {
        if (al_truthy(&(inf)) && (!((xa_nth_safe(2, t0)).is_none()))) {
            t0
        } else {
            vec!["?", nth(1, t0)]
        }
    } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "h")) && (nth(1, t0) == "list")) {
        t0
    } else {
        if al_truthy(&(inf)) {
            vec!["?", t0, sym("inf")]
        } else {
            vec!["?", t0]
        }
    }
}

/// Constructs an explicit normalized nullable generic type `("?" t0)`.
pub fn xa_gtyp_mk_opt(t0: Val) -> Val {
    xa_gtyp_mk_opt_k(t0, None)
}

/// Tail-recursive structural membership test deduplicating closed-union members.
pub fn xa_gtyp_or_member_p(m: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == m) {
        true
    } else {
        xa_gtyp_or_member_p(m, tail(xs))
    }
}

/// Adds one member to a closed-union accumulator `(reversed-members . nullable-flag)`, flattening nested
/// `("or" ...)` and join-synthesized `("ja" ...)`, extracting `"nil"` / `("?" T)` nullability, dropping bottom
/// and duplicates; explicit `("ea")` yields `'ea`, inferred `nil` yields `'any`, and an overflowing `"ja"` yields `'over`.
pub fn xa_gtyp_or_add(m: Val, acc: Val) -> Val {
    if al_eq(acc, sym("ea")) {
        acc
    } else if al_truthy(&(xa_gtyp_ea_p(m))) {
        sym("ea")
    } else if al_eq(acc, sym("any")) {
        acc
    } else if m.is_none() {
        sym("any")
    } else if al_eq(acc, sym("over")) {
        acc
    } else if (m == "__err__") {
        acc
    } else if (m == "nil") {
        cons(head(acc), true)
    } else if al_truthy(&(xa_gtyp_ja_p(m))) {
        if al_eq(nth(1, m), sym("over")) {
            sym("over")
        } else {
            xa_gtyp_or_add_list(nth(1, m), acc)
        }
    } else if (pairp(m) && (head(m) == "?")) {
        xa_gtyp_or_add(nth(1, m), cons(head(acc), true))
    } else if (pairp(m) && (head(m) == "or")) {
        xa_gtyp_or_add_list(nth(1, m), acc)
    } else if al_truthy(&(xa_gtyp_or_member_p(m, head(acc)))) {
        acc
    } else {
        cons(cons(m, head(acc)), tail(acc))
    }
}

/// Folds a member list into a closed-union accumulator.
pub fn xa_gtyp_or_add_list(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xa_gtyp_or_add_list(tail(ms), xa_gtyp_or_add(head(ms), acc))
    }
}

/// Finalizes canonicalized union members into `T`, `("or" ms)` (or `("or" ms 'inf)` when `inf` is non-nil),
/// or their nullable `("?" ...)` wrapper.
pub fn xa_gtyp_mk_or_fin_k(rs: Val, optp: Val, inf: Val) -> Val {
    if rs.is_none() {
        if al_truthy(&(optp)) {
            "nil"
        } else {
            None
        }
    } else if tail(rs).is_none() {
        if al_truthy(&(optp)) {
            xa_gtyp_mk_opt(head(rs))
        } else {
            head(rs)
        }
    } else {
        let u = (if al_truthy(&(inf)) { vec!["or", rs, sym("inf")] } else { vec!["or", rs] });
        if al_truthy(&(optp)) {
            xa_gtyp_mk_opt(u)
        } else {
            u
        }
    }
}

/// Finalizes canonicalized declared union members into `T`, `("or" ms)`, or their nullable `("?" ...)` wrapper.
pub fn xa_gtyp_mk_or_fin(rs: Val, optp: Val) -> Val {
    xa_gtyp_mk_or_fin_k(rs, optp, None)
}

/// Maximum member count of one canonical closed union; it bounds the member-by-member search the unifier
/// runs for union subtyping.
pub fn xa_gtyp_or_lim() -> Val {
    32
}

/// Raises the closed-union member-budget diagnostic, naming the enclosing function when `subst` records `" ?fn"`.
pub fn xa_gtyp_or_budget_err(subst: Val) -> Val {
    let fn_ = (if subst.is_none() { None } else { subst.get(" ?fn") });
    panic!("{}", if stringp(fn_) {
    concat("Type error in ", concat(fn_, ": closed union exceeds the member type budget"))
} else {
    "Type error: closed union exceeds the member type budget"
});
}

/// Constructs the canonical closed-union type of `ms` under `subst`, carrying optional `'inf` provenance and naming
/// the enclosing function on member-budget overflow.
pub fn xa_gtyp_mk_or_k_in(ms: Val, inf: Val, subst: Val) -> Val {
    let acc = xa_gtyp_or_add_list(ms, cons(None, None));
    if al_eq(acc, sym("ea")) {
        vec!["ea"]
    } else if al_eq(acc, sym("any")) {
        None
    } else if al_eq(acc, sym("over")) {
        xa_gtyp_or_budget_err(subst)
    } else {
        let rs = reverse(head(acc));
        if (xa_list_len(rs) > xa_gtyp_or_lim()) {
            xa_gtyp_or_budget_err(subst)
        } else {
            xa_gtyp_mk_or_fin_k(rs, tail(acc), inf)
        }
    }
}

/// Constructs the canonical closed-union type of `ms` under `subst` (naming the enclosing function on budget overflow).
pub fn xa_gtyp_mk_or_in(ms: Val, subst: Val) -> Val {
    xa_gtyp_mk_or_k_in(ms, None, subst)
}

/// Constructs the canonical closed-union type of `ms`, carrying the optional `'inf` provenance marker when
/// `inf` is non-nil (for inferred branch joins and narrowed symbol unions).
pub fn xa_gtyp_mk_or_k(ms: Val, inf: Val) -> Val {
    xa_gtyp_mk_or_k_in(ms, inf, None)
}

/// Constructs the canonical closed-union type of `ms`: flattened, deduplicated, `any`-absorbing, with
/// `"nil"` members hoisted into a surrounding `("?" ...)`.
pub fn xa_gtyp_mk_or(ms: Val) -> Val {
    xa_gtyp_mk_or_k_in(ms, None, None)
}

/// Tests whether `nil` is a value of some member of a closed union (`"nil"`, `"bool"`, a `list` of any
/// shape, or a nullable `(? T)` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
pub fn xa_gtyp_or_nil_ok_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if ((head(ms) == "nil") ||
        (head(ms) == "bool") ||
        (head(ms) == "list") ||
        (pairp(head(ms)) && (head(head(ms)) == "?")) ||
        (pairp(head(ms)) &&
            ((head(head(ms)) == "g") || (head(head(ms)) == "h")) &&
            (nth(1, head(ms)) == "list"))) {
        true
    } else {
        xa_gtyp_or_nil_ok_p(tail(ms))
    }
}

/// Tests whether any member of a closed union is statically known not to be a vector-like value (including an
/// unrefined or non-vec rigid `("tp" ...)` parameter), so an un-narrowed union never reaches `vec-ref` / `vec-set`.
pub fn xa_gtyp_or_non_vec_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if (pairp(head(ms)) &&
        (head(head(ms)) == "tp") &&
        (!al_truthy(&(xa_gtyp_vec_tp_p(head(ms))))) &&
        (!(stringp(xa_gtyp_tp_ref_kind(head(ms))) &&
            al_truthy(&(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(head(ms)))))))) {
        true
    } else if al_truthy(&({
        let k = xa_gtyp_member_kind(head(ms));
        ((!k.is_none()) && (xa_str_in(k, "vec", "tuple", "struct")).is_none())
    })) {
        true
    } else {
        xa_gtyp_or_non_vec_p(tail(ms))
    }
}

/// Tests whether a dereferenced type term carries no length or index at all (`pid`, `future`, `strbuf`, a function
/// value), so `len` / `vec-len` / `at` never silently report `i64` for a value that traps at runtime.
pub fn xa_gtyp_no_len_p(t0: Val) -> Val {
    if (t0 == "pid") {
        true
    } else {
        if (t0 == "future") {
            true
        } else {
            if (t0 == "strbuf") {
                true
            } else {
                if (pairp(t0) && (head(t0) == "fn")) {
                    true
                } else {
                    if pairp(t0) {
                        if ((head(t0) == "g") || (head(t0) == "m")) {
                            xa_str_in(nth(1, t0), "pid", "future")
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Tests whether any member of a closed union carries no length or index, so an un-narrowed union never
/// reaches `len` / `at`.
pub fn xa_gtyp_or_non_len_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&({
        let k = xa_gtyp_member_kind(head(ms));
        (
            (!k.is_none()) &&
            (xa_str_in(
                k,
                "str",
                "vec",
                "tuple",
                "struct",
                "map",
                "pvec",
                "list",
                "pair",
                "slice",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec",
                "nil"
            )).is_none()
        )
    })) {
        true
    } else {
        xa_gtyp_or_non_len_p(tail(ms))
    }
}

/// Tests whether any member of a closed union is a value the runtime `at` never indexes: besides the members
/// `xa-gtyp-or-non-len-p` rejects, a map (`at` traps; use `get`) or a persistent vector (use `pvec-ref`).
pub fn xa_gtyp_or_non_idx_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if (pairp(head(ms)) &&
        (head(head(ms)) == "tp") &&
        (!(al_truthy(&(xa_str_in(
            xa_gtyp_tp_ref_kind(head(ms)),
            "vec",
            "str",
            "pair",
            "nil",
            "slice",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        ))))) &&
        (!(stringp(xa_gtyp_tp_ref_kind(head(ms))) &&
            al_truthy(&(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(head(ms)))))))) {
        true
    } else if al_truthy(&({
        let k = xa_gtyp_member_kind(head(ms));
        (
            (!k.is_none()) &&
            (xa_str_in(
                k,
                "str",
                "vec",
                "tuple",
                "struct",
                "list",
                "pair",
                "slice",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec",
                "nil"
            )).is_none()
        )
    })) {
        true
    } else {
        xa_gtyp_or_non_idx_p(tail(ms))
    }
}

/// Recognizes the canonical closed-union generic type term `("or" (m1 m2 ...))`.
pub fn xa_gtyp_or_p(tp: Val) -> Val {
    (pairp(tp) && ((head(tp) == "or") && pairp(nth(1, tp))))
}

/// Constructs a 3-elem `("fn" ps r)` when effect is unconstrained (`nil`) or a 4-elem `("fn" ps r eff)` otherwise.
pub fn xa_gtyp_mk_fn(fps: Val, fret: Val, eff: Val) -> Val {
    if eff.is_none() {
        vec!["fn", fps, fret]
    } else {
        vec!["fn", fps, fret, eff]
    }
}

/// Returns the optional 4th effect slot `("eff" mask evars)` of a function type term, or `nil` if unconstrained.
pub fn xa_gtyp_fn_eff(ft: Val) -> Val {
    if (pairp(ft) && (head(ft) == "fn")) {
        xa_nth_safe(3, ft)
    } else {
        None
    }
}

/// Formats a parsed effect `("eff" mask evars)` into readable surface syntax (`()`, `!io`, `!e`, `(!io !e)`).
pub fn xa_gtyp_fmt_eff_items(cs: Val, evs: Val, acc: Val) -> Val {
    if (!cs.is_none()) {
        xa_gtyp_fmt_eff_items(tail(cs), evs, cons(concat("!", head(cs)), acc))
    } else if (!evs.is_none()) {
        let ev = head(evs);
        xa_gtyp_fmt_eff_items(None, tail(evs), cons((if stringp(ev) { concat("!", ev) } else { "!e?" }), acc))
    } else {
        reverse(acc)
    }
}

/// Joins a non-empty list of formatted effect tokens with spaces inside parentheses.
pub fn xa_gtyp_fmt_eff_join(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        concat(acc, ")")
    } else {
        let sep = (if (acc.len() == 1) { "" } else { " " });
        xa_gtyp_fmt_eff_join(tail(xs), concat(acc, concat(sep, head(xs))))
    }
}

/// Pretty-prints an effect term `("eff" mask evars)` for type and capability diagnostics (formatting `nil` as `"dynamic"`).
pub fn xa_gtyp_fmt_eff(eff: Val) -> Val {
    if eff.is_none() {
        "dynamic"
    } else {
        let mask = nth(1, eff);
        let evs = nth(2, eff);
        let cs = (if (mask == 0) { None } else { xa_mask_to_caps(mask) });
        let items = xa_gtyp_fmt_eff_items(cs, evs, None);
        if items.is_none() {
            "()"
        } else if tail(items).is_none() {
            head(items)
        } else {
            xa_gtyp_fmt_eff_join(items, "(")
        }
    }
}

/// Generic-unifier term of an effect used as a type argument: a concrete capability (or `!pure`) becomes a
/// closed `("eff" mask ())`, and an effect variable resolves through `tmap` so an instantiated
/// effect-parameterized type substitutes the effect its use site supplied, else it stays rigid.
pub fn xa_gtyp_eff_term(x: Val, tmap: Val) -> Val {
    if al_truthy(&(xa_eff_list_targ_p(x))) {
        let eff = xa_parse_fn_type_eff(x, None, None);
        let _chk = xa_gtyp_chk_eff_var_names(nth(2, eff));
        xa_gtyp_subst_eff(eff, tmap)
    } else {
        let nm = xa_eff_token_name(x);
        if al_eq(nm, sym("cap")) {
            xa_parse_fn_type_eff(x, None, None)
        } else {
            let hit = xa_avl_get(concat("!", nm), tmap);
            if ((!hit.is_none()) && pairp(tail(hit)) && (head(tail(hit)) == "eff")) {
                tail(hit)
            } else {
                vec!["eff", 0, vec![nm]]
            }
        }
    }
}

/// Tests whether an effect variable token (string or `("euv" id)`) already appears in `xs`.
pub fn xa_gtyp_eff_var_mem_p(v: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (v == head(xs)) {
        true
    } else {
        xa_gtyp_eff_var_mem_p(v, tail(xs))
    }
}

/// Prepends each effect variable of `xs` not already present in `acc`, keeping substituted effect sets duplicate-free.
pub fn xa_gtyp_eff_add_uniq(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if al_truthy(&(xa_gtyp_eff_var_mem_p(head(xs), acc))) {
        xa_gtyp_eff_add_uniq(tail(xs), acc)
    } else {
        xa_gtyp_eff_add_uniq(tail(xs), cons(head(xs), acc))
    }
}

/// Substitutes effect parameters bound in `tmap` into a parsed `("eff" mask evars)` term, so a field such as
/// `(fn (A) R !e)` of `(Router !io)` is read back with `!io` instead of the formal `!e`.
pub fn xa_gtyp_subst_eff(eff: Val, tmap: Val) -> Val {
    if (eff.is_none() || tmap.is_none() || (nth(2, eff)).is_none()) {
        eff
    } else {
        xa_gtyp_subst_eff_loop(nth(2, eff), tmap, nth(1, eff), None)
    }
}

/// Tail-recursive worker of `xa-gtyp-subst-eff` folding each formal effect variable into the substituted
/// capability mask and deduplicated residual effect-variable list.
pub fn xa_gtyp_subst_eff_loop(evs: Val, tmap: Val, mask: Val, acc: Val) -> Val {
    if evs.is_none() {
        vec!["eff", mask, reverse(acc)]
    } else {
        let ev = head(evs);
        let hit = (if stringp(ev) { xa_avl_get(concat("!", ev), tmap) } else { None });
        if ((!hit.is_none()) && pairp(tail(hit)) && (head(tail(hit)) == "eff")) {
            xa_gtyp_subst_eff_loop(tail(evs), tmap, (mask | nth(1, tail(hit))), xa_gtyp_eff_add_uniq(nth(2, tail(hit)), acc))
        } else {
            xa_gtyp_subst_eff_loop(tail(evs), tmap, mask, (if al_truthy(&(xa_gtyp_eff_var_mem_p(ev, acc))) { acc } else { cons(ev, acc) }))
        }
    }
}

/// Rejects `!unique` and any other reserved word used as an effect VARIABLE. `!unique` reads as a
/// uniqueness annotation everywhere else in the surface syntax, so binding it as an effect parameter
/// would make `(Bad !unique)` mean two different things in two different passes.
pub fn xa_gtyp_chk_eff_var_name(nm: Val) -> Val {
    if (nm == "unique") {
        panic!("{}", "Type error: !unique is not a valid effect variable");
    } else {
        true
    }
}

/// Validates every effect variable name in an effect-list type argument against `xa-gtyp-chk-eff-var-name`.
pub fn xa_gtyp_chk_eff_var_names(evs: Val) -> Val {
    if evs.is_none() {
        true
    } else {
        let _c = xa_gtyp_chk_eff_var_name(head(evs));
        xa_gtyp_chk_eff_var_names(tail(evs))
    }
}

/// Raises the kind mismatch between a declared type parameter and the argument written at a use site:
/// an effect parameter (`!e`) demands an effect argument (`!io`, `!pure`, `!e2`) and a type parameter
/// demands a type, because the two live in different kinds and are substituted by different machinery.
pub fn xa_gtyp_kind_err(hs: Val, param: Val, arg: Val, want_eff: Val) -> Val {
    panic!("{}", concat("Type error: Type ", concat(hs, concat(if al_truthy(&(want_eff)) {
    " expects an effect argument for "
} else {
    " expects a type argument for "
}, concat(param, concat(", got ", arg.to_string()))))));
}

/// Checks every written type argument of a parameterized nominal type against its declared parameter's
/// kind. `params` keeps declaration order with effect parameters marked by their `!` prefix; a `nil`
/// `params` (a builtin container, or a type whose header is not recorded) admits no effect argument at all.
pub fn xa_gtyp_chk_targ_kinds(hs: Val, params: Val, args: Val) -> Val {
    if args.is_none() {
        true
    } else {
        let p = (if pairp(params) { head(params) } else { None });
        let pstr = (if stringp(p) { p } else { "" });
        let want_eff = ((pstr.len() > 0) && (al_at(pstr, 0) == 33));
        let got = if al_truthy(&(xa_eff_list_targ_p(head(args)))) {
            sym("cap")
        } else {
            xa_eff_token_name(head(args))
        };
        if (al_truthy(&(want_eff)) && got.is_none()) {
            xa_gtyp_kind_err(hs, pstr, head(args), true)
        } else if (want_eff.is_none() && (!got.is_none())) {
            xa_gtyp_kind_err(hs, (if (pstr == "") { "this position" } else { pstr }), head(args), None)
        } else {
            xa_gtyp_chk_targ_kinds(hs, (if pairp(params) { tail(params) } else { None }), tail(args))
        }
    }
}

/// Primitive or declared type a bare type symbol names in the generic pass. A `num` or `number` the program
/// declares a struct, ADT or alias for resolves to that declaration; every other name keeps `xa-norm-sym-type`.
pub fn xa_gtyp_sym_type(low: Val, st0: Val) -> Val {
    if (!((xa_nt_code_of_raw(string_to_symbol(low), st0)).is_none())) {
        xa_nt_norm_code(string_to_symbol(low), st0)
    } else if (al_truthy(&(xa_num_prim_name_p(low))) && al_truthy(&(xa_tdecl_any_p(low, st0)))) {
        concat("struct:", low)
    } else {
        xa_norm_sym_type(low)
    }
}

/// Explicit-stack evaluator instantiating a raw surface type expression into a generic-unifier term (`"tp"`,
/// `"uv"`, `"g"`, `"?"`, `"values"`, `"fn"`, or base string). A bare name resolves to its `tmap` binding, else
/// to a declared nullary type, else to an implicit module-wide type parameter, else to a builtin or struct name; in
/// a type argument slot its generic type uses as a vector length or row, a shadowed implicit parameter stays itself.
pub fn xa_gtyp_raw_eval(rawt: Val, tmap: Val, st0: Val, kstk: Val) -> Val {
    if (rawt.is_none() || (rawt == 0)) {
        xa_gtyp_raw_cont(None, tmap, st0, kstk)
    } else if (rawt == 1) {
        xa_gtyp_raw_cont("i64", tmap, st0, kstk)
    } else if (!xa_eff_token_name(rawt).is_none()) {
        let _evn = xa_gtyp_chk_eff_var_name(xa_eff_token_name(rawt));
        xa_gtyp_raw_cont(xa_gtyp_eff_term(rawt, tmap), tmap, st0, kstk)
    } else if al_truthy(&(xa_eff_list_targ_p(rawt))) {
        xa_gtyp_raw_cont(xa_gtyp_eff_term(rawt, tmap), tmap, st0, kstk)
    } else if (!xa_vecn_parse(rawt).is_none()) {
        let pr = xa_vecn_parse(rawt);
        let vn = xa_vecn_raw_len(pr, rawt, tmap, st0);
        let vk = nth(0, pr);
        if (vk == "vec") {
            xa_gtyp_raw_eval(nth(1, pr), tmap, st0, cons(vec![10, vk, vn], kstk))
        } else {
            xa_gtyp_raw_cont(xa_gtyp_mk_vn(vk, xa_vecn_packed_elem(vk), vn), tmap, st0, kstk)
        }
    } else if (al_truthy(&(xa_nt_ntu_p(rawt))) || al_truthy(&(xa_nt_ntb_p(rawt)))) {
        xa_gtyp_raw_eval(nth(1, rawt), tmap, st0, kstk)
    } else if al_truthy(&(xa_bor_type_p(rawt))) {
        xa_gtyp_raw_eval(xa_bor_erase(rawt), tmap, st0, kstk)
    } else if al_truthy(&(xa_rec_type_p(rawt))) {
        xa_gtrec_raw_start(rawt, tmap, st0, kstk)
    } else if al_truthy(&(xa_type_is_unique_p(rawt))) {
        let ubase = xa_type_unique_base(rawt);
        if (pairp(rawt) && pairp(tail(rawt))) {
            let args = tail(rawt);
            xa_gtyp_raw_eval(head(args), tmap, st0, cons(vec![0, ubase, None, tail(args)], kstk))
        } else {
            xa_gtyp_raw_cont(xa_gtyp_norm_base(ubase), tmap, st0, kstk)
        }
    } else if stringp(rawt) {
        xa_gtyp_raw_cont((if (rawt == "any") { vec!["ea"] } else { xa_gtyp_norm_base(rawt) }), tmap, st0, kstk)
    } else if symbolp(rawt) {
        let low = string_downcase(rawt.to_string());
        let thit = xa_avl_get(low, tmap);
        if (!thit.is_none()) {
            xa_gtyp_raw_cont(tail(thit), tmap, st0, kstk)
        } else if (low == "any") {
            xa_gtyp_raw_cont(vec!["ea"], tmap, st0, kstk)
        } else {
            let alltp = xa_sb_get_val(" ?all_tparams", st0);
            if (xa_sb_has_p(low, alltp)).is_none() {
                xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(low, st0)), tmap, st0, kstk)
            } else if (xa_tparam_shadowed_p(low, st0, true)).is_none() {
                xa_gtyp_raw_cont(vec!["tp", low], tmap, st0, kstk)
            } else if al_truthy(&(xa_gtyp_lr_slot_p(kstk, st0))) {
                xa_gtyp_raw_cont(xa_gtyp_lr_term(low, tmap), tmap, st0, kstk)
            } else {
                xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(low, st0)), tmap, st0, kstk)
            }
        }
    } else if (pairp(rawt) && symbolp(head(rawt))) {
        let hs = string_downcase(head(rawt).to_string());
        let tm = xa_sb_get_val(concat(" ?typmeta:", hs), st0);
        if ((!tm.is_none()) && (nth(0, tm) > 0)) {
            let args = tail(rawt);
            if args.is_none() {
                xa_gtyp_raw_cont(concat("struct:", hs), tmap, st0, kstk)
            } else {
                let _kc = xa_gtyp_chk_targ_kinds(hs, nth(1, tm), args);
                xa_gtyp_raw_eval(head(args), tmap, st0, cons(vec![0, hs, None, tail(args)], kstk))
            }
        } else if ((hs == "vec") ||
            (hs == "list") ||
            (hs == "pvec") ||
            (hs == "map") ||
            (hs == "pair") ||
            (hs == "tuple") ||
            (hs == "pid") ||
            (hs == "future")) {
            let args = tail(rawt);
            if args.is_none() {
                xa_gtyp_raw_cont(hs, tmap, st0, kstk)
            } else {
                let _kc = xa_gtyp_chk_targ_kinds(hs, None, args);
                xa_gtyp_raw_eval(head(args), tmap, st0, cons(vec![0, hs, None, tail(args)], kstk))
            }
        } else if (hs == "or") {
            let args = xa_or_nil_members_as_type(tail(rawt), None);
            if args.is_none() {
                xa_gtyp_raw_cont(None, tmap, st0, kstk)
            } else if tail(args).is_none() {
                xa_gtyp_raw_eval(head(args), tmap, st0, kstk)
            } else {
                xa_gtyp_raw_eval(head(args), tmap, st0, cons(vec![5, None, tail(args)], kstk))
            }
        } else if al_truthy(&(xa_sym_type_quote_p(rawt))) {
            xa_gtyp_raw_cont(xa_sym_type_quote_norm(rawt), tmap, st0, kstk)
        } else if (hs == "?") {
            if pairp(tail(rawt)) {
                xa_gtyp_raw_eval(nth(1, rawt), tmap, st0, cons(vec![4], kstk))
            } else {
                xa_gtyp_raw_cont(None, tmap, st0, kstk)
            }
        } else if (hs == "fn") {
            let args = tail(rawt);
            let alen = xa_list_len(args);
            if (((alen == 2) || (alen == 3)) && al_truthy(&(xa_proper_list_p(head(args))))) {
                let fps = head(args);
                let fret = nth(1, args);
                let feff = if (alen == 3) {
                    xa_gtyp_subst_eff(xa_parse_fn_type_eff(nth(2, args), None, None), tmap)
                } else {
                    None
                };
                if fps.is_none() {
                    xa_gtyp_raw_eval(fret, tmap, st0, cons(vec![2, None, feff], kstk))
                } else {
                    xa_gtyp_raw_eval(head(fps), tmap, st0, cons(vec![1, None, tail(fps), fret, feff], kstk))
                }
            } else {
                xa_gtyp_raw_cont("fn", tmap, st0, kstk)
            }
        } else if (hs == "values") {
            let args = tail(rawt);
            if args.is_none() {
                xa_gtyp_raw_cont(None, tmap, st0, kstk)
            } else if tail(args).is_none() {
                xa_gtyp_raw_eval(head(args), tmap, st0, kstk)
            } else {
                xa_gtyp_raw_eval(head(args), tmap, st0, cons(vec![3, None, tail(args)], kstk))
            }
        } else if ((hs == "struct") && pairp(tail(rawt)) && symbolp(nth(1, rawt))) {
            xa_gtyp_raw_cont(concat("struct:", string_downcase((nth(1, rawt)).to_string())), tmap, st0, kstk)
        } else {
            let args = tail(rawt);
            if args.is_none() {
                xa_gtyp_raw_cont(concat("struct:", hs), tmap, st0, kstk)
            } else {
                xa_gtyp_raw_eval(head(args), tmap, st0, cons(vec![0, hs, None, tail(args)], kstk))
            }
        }
    } else {
        xa_gtyp_raw_cont(None, tmap, st0, kstk)
    }
}

/// Continuation step of `xa-gtyp-raw-eval` assembling `("g" ...)`, `("fn" ...)`, `("values" ...)`, and `("?" ...)` terms.
pub fn xa_gtyp_raw_cont(val: Val, tmap: Val, st0: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(2, fr));
            let todo = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_raw_cont(vec!["g", nth(1, fr), reverse(ndone)], tmap, st0, rem)
            } else {
                xa_gtyp_raw_eval(head(todo), tmap, st0, cons(vec![0, nth(1, fr), ndone, tail(todo)], rem))
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_raw_eval(nth(3, fr), tmap, st0, cons(vec![2, reverse(ndone), nth(4, fr)], rem))
            } else {
                xa_gtyp_raw_eval(head(todo), tmap, st0, cons(vec![1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem))
            }
        } else if (kind == 2) {
            xa_gtyp_raw_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), tmap, st0, rem)
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_raw_cont(vec!["values", reverse(ndone), true], tmap, st0, rem)
            } else {
                xa_gtyp_raw_eval(head(todo), tmap, st0, cons(vec![3, ndone, tail(todo)], rem))
            }
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_raw_cont(xa_gtyp_mk_or(reverse(ndone)), tmap, st0, rem)
            } else {
                xa_gtyp_raw_eval(head(todo), tmap, st0, cons(vec![5, ndone, tail(todo)], rem))
            }
        } else if (kind == 10) {
            xa_gtyp_raw_cont(xa_gtyp_mk_vn(nth(1, fr), val, nth(2, fr)), tmap, st0, rem)
        } else if (kind == 11) {
            xa_gtrec_raw_cont(val, tmap, st0, fr, rem)
        } else {
            xa_gtyp_raw_cont(xa_gtyp_mk_opt(val), tmap, st0, rem)
        }
    }
}

/// Builds a rigid skolem substitution map (`tp -> ("tp" tp)`) for checking a generic function's own body.
pub fn xa_gtyp_skolem_tmap(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        xa_gtyp_skolem_tmap(tail(tps), xa_avl_put(head(tps), vec!["tp", head(tps)], acc))
    }
}

/// Rigid map of the plain (non-effect) parameters of type metadata `tm` (` ?typmeta:<n>`) for reading the raw field
/// types of an instance whose arguments are unknown: each stays the declaration's own parameter even where a declared
/// nullary type shares its name. Nil for a non-generic declaration.
pub fn xa_gtyp_tm_own_tmap(tm: Val) -> Val {
    let tps = if (tm.is_none() || (pairp(nth(1, tm))).is_none()) {
        None
    } else {
        xa_nt_plain_tps(nth(1, tm), None)
    };
    if tps.is_none() {
        None
    } else {
        xa_gtyp_skolem_tmap(tps, None)
    }
}

/// Instantiates a list of raw surface type expressions under a type-parameter substitution map `tmap`.
pub fn xa_gtyp_raw_list(xs: Val, tmap: Val, st0: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_raw_list(tail(xs), tmap, st0, cons(xa_gtyp_raw_eval(head(xs), tmap, st0, None), acc))
    }
}

/// Zips formal generic type-parameter names with concrete type arguments into an AVL substitution map.
pub fn xa_gtyp_bind_tmap(tps: Val, targs: Val, tmap: Val) -> Val {
    if (tps.is_none() || targs.is_none()) {
        tmap
    } else {
        xa_gtyp_bind_tmap(tail(tps), tail(targs), xa_avl_put(head(tps), head(targs), tmap))
    }
}

/// Allocates fresh unification variables `("uv" id)` for every generic type parameter referenced in a signature.
/// With the module's `st0` (an implicit module-wide parameter set), a name a declared nullary type shadows stays
/// that type in a type-name position (`xa-tparam-shadowed-p`), but a vector length or record row variable spelled
/// with it is still the implicit parameter and gets its variable under `xa-gtyp-lr-key`; `stk` is then the signature
/// `(rawps rawret)`. A nil `st0` marks `alltp` as the signature's own header scope.
pub fn xa_gtyp_fresh_tmap_loop(stk: Val, alltp: Val, tmap: Val, gid: Val, st0: Val) -> Val {
    xa_gtyp_fresh_tmap_walk(stk, alltp, tmap, gid, st0, stk, None)
}

/// Worker of `xa-gtyp-fresh-tmap-loop`: `shd` collects the shadowed names met in `sig`, which then binds those it uses
/// as lengths or rows (`xa-gtyp-fresh-lr-loop`).
pub fn xa_gtyp_fresh_tmap_walk(stk: Val, alltp: Val, tmap: Val, gid: Val, st0: Val, sig: Val, shd: Val) -> Val {
    if (alltp.is_none() || stk.is_none()) {
        if shd.is_none() {
            cons(tmap, gid)
        } else {
            xa_gtyp_fresh_lr_loop(xa_gtyp_lr_roots(sig), shd, tmap, gid, st0)
        }
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let low = string_downcase(x.to_string());
            if ((xa_sb_has_p(low, alltp)).is_none() || (!((xa_sb_has_p(low, tmap)).is_none()))) {
                xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, shd)
            } else if (st0.is_none() || (xa_tparam_shadowed_p(low, st0, true)).is_none()) {
                xa_gtyp_fresh_tmap_walk(rem, alltp, xa_avl_put(low, vec!["uv", gid], tmap), (gid + 1), st0, sig, shd)
            } else {
                xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, xa_avl_put(low, true, shd))
            }
        } else if pairp(x) {
            xa_gtyp_fresh_tmap_walk(cons(head(x), cons(tail(x), rem)), alltp, tmap, gid, st0, sig, shd)
        } else {
            xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, shd)
        }
    }
}

/// `tmap` key of an implicit parameter used as a vector length or record row variable while a declared nullary type
/// of the same name shadows it in type-name positions, so the two meanings of one spelling never share an entry.
pub fn xa_gtyp_lr_key(nm: Val) -> Val {
    concat(" ?lr:", nm)
}

/// Name a `tmap` key spells: the parameter inside an `xa-gtyp-lr-key`, else the key itself.
pub fn xa_gtyp_lr_plain(k: Val) -> Val {
    if (stringp(k) && (k.len() > 5) && al_truthy(&(string_eq_at(k, 0, " ?lr:")))) {
        (&k[5..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        k
    }
}

/// Binding `(t . term)` of length or row variable `nm` in `tmap`: its own entry (a header parameter, or an implicit
/// one no declared type shadows), else its `xa-gtyp-lr-key` entry, else nil.
pub fn xa_gtyp_lr_get(nm: Val, tmap: Val) -> Val {
    let hit = xa_avl_get(nm, tmap);
    if ((!hit.is_none()) || tmap.is_none() || stringp(nm).is_none()) {
        hit
    } else {
        xa_avl_get(xa_gtyp_lr_key(nm), tmap)
    }
}

/// `xa-gtyp-lr-plain` of every key in `ks`, in order.
pub fn xa_gtyp_lr_plain_list(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_lr_plain_list(tail(ks), cons(xa_gtyp_lr_plain(head(ks)), acc))
    }
}

/// Role-scan worklist (`xa-vecn-roles-push`) of a signature `(rawps rawret)`: each parameter type, then the result.
pub fn xa_gtyp_lr_roots(sig: Val) -> Val {
    xa_vecn_roles_push_args(
        head(sig),
        (if pairp(tail(sig)) { vec![cons(nth(1, sig), None)] } else { None })
    )
}

/// Gives each name of `shd` that the role-scan worklist `stk` meets as a vector length or a record row variable a
/// fresh variable under its `xa-gtyp-lr-key`. Returns `(tmap . gid)`.
pub fn xa_gtyp_fresh_lr_loop(stk: Val, shd: Val, tmap: Val, gid: Val, st0: Val) -> Val {
    if stk.is_none() {
        cons(tmap, gid)
    } else {
        let it = head(stk);
        let typ = head(it);
        let rem = tail(stk);
        if ((!tail(it).is_none()) && symbolp(typ) && (!typ.is_none())) {
            let low = string_downcase(typ.to_string());
            let k = xa_gtyp_lr_key(low);
            if ((!((xa_sb_has_p(low, shd)).is_none())) && (xa_sb_has_p(k, tmap)).is_none()) {
                xa_gtyp_fresh_lr_loop(rem, shd, xa_avl_put(k, vec!["uv", gid], tmap), (gid + 1), st0)
            } else {
                xa_gtyp_fresh_lr_loop(rem, shd, tmap, gid, st0)
            }
        } else if (pairp(typ) && al_truthy(&(xa_proper_list_p(typ)))) {
            xa_gtyp_fresh_lr_loop(xa_gtyp_lr_push(typ, rem, st0), shd, tmap, gid, st0)
        } else {
            xa_gtyp_fresh_lr_loop(rem, shd, tmap, gid, st0)
        }
    }
}

/// `xa-vecn-roles-push` of `typ`, except that each argument of a generic declared type application is pushed in the
/// role its parameter has inside that declaration (`xa-gtyp-tparam-role`).
pub fn xa_gtyp_lr_push(typ: Val, rem: Val, st0: Val) -> Val {
    if (xa_gtyp_gen_app_tm(typ, st0)).is_none() {
        xa_vecn_roles_push(typ, rem)
    } else {
        xa_gtyp_lr_push_targs(string_downcase(head(typ).to_string()), tail(typ), 0, st0, rem)
    }
}

/// Type metadata (` ?typmeta:<name>`) of `typ` when it applies a declared generic struct, ADT or newtype, else nil
/// (a length-indexed vector, a record, a builtin container, or a non-generic head).
pub fn xa_gtyp_gen_app_tm(typ: Val, st0: Val) -> Val {
    let h = head(typ);
    let hs = (if (symbolp(h) && (!h.is_none())) { string_downcase(h.to_string()) } else { None });
    let tm = (if hs.is_none() { None } else { xa_sb_get_val(concat(" ?typmeta:", hs), st0) });
    if (tm.is_none() ||
        (!(nth(0, tm) > 0)) ||
        (!xa_vecn_parse(typ).is_none()) ||
        al_truthy(&(xa_rec_type_p(typ)))) {
        None
    } else {
        tm
    }
}

/// Pushes the type arguments `args` of generic type `hs`, from parameter index `idx` on, each in its parameter's role.
pub fn xa_gtyp_lr_push_targs(hs: Val, args: Val, idx: Val, st0: Val, rem: Val) -> Val {
    if pairp(args).is_none() {
        rem
    } else {
        xa_gtyp_lr_push_targs(hs, tail(args), (idx + 1), st0, cons(cons(head(args), xa_gtyp_tparam_role(hs, idx, st0)), rem))
    }
}

/// Role of the `idx`-th parameter of declared generic type `hs` inside its own definition: t when it only names vector
/// lengths, `row` when it only names record row variables, else nil (a value type, or no such parameter). Passing it
/// as an argument of a declared generic type counts as that type's own parameter's uses, followed transitively
/// (`xa-gtyp-trole-loop`), so nested and self- or mutually recursive length- or row-indexed types keep the role.
pub fn xa_gtyp_tparam_role(hs: Val, idx: Val, st0: Val) -> Val {
    let tm = xa_sb_get_val(concat(" ?typmeta:", hs), st0);
    let p = (if (tm.is_none() || (!(nth(0, tm) > 0))) { None } else { xa_nth_safe(idx, nth(1, tm)) });
    if stringp(p).is_none() {
        None
    } else {
        xa_gtyp_trole_loop(vec![cons(p, xa_gtyp_tm_role_items(tm))], xa_avl_put(xa_gtyp_trole_key(hs, idx), true, None), st0, None, None, None)
    }
}

/// Role-scan items (`xa-vecn-roles-push`) of the raw field types of type metadata `tm`, every variant's for an ADT.
pub fn xa_gtyp_tm_role_items(tm: Val) -> Val {
    xa_vecn_roles_push_args(
        (if al_truthy(&(nth(3, tm))) { xa_data_vars_raw_types(nth(2, tm), None) } else { nth(2, tm) }),
        None
    )
}

/// Visited-set key of the `idx`-th parameter of declared generic type `hs` in `xa-gtyp-trole-loop`.
pub fn xa_gtyp_trole_key(hs: Val, idx: Val) -> Val {
    concat(hs, concat(" ", idx.to_string()))
}

/// Explicit-stack worker of `xa-gtyp-tparam-role`. Each frame `(p . items)` scans role-scan items `(typ . role)` of one
/// declaration for uses of its parameter `p`, accumulating length (`ln`), row (`rw`) and value (`vl`) uses; `vis` holds
/// the `(type, index)` parameters already opened, so a recursive type ends. A value use settles the role at nil.
pub fn xa_gtyp_trole_loop(frs: Val, vis: Val, st0: Val, ln: Val, rw: Val, vl: Val) -> Val {
    if (frs.is_none() || al_truthy(&(vl))) {
        if al_truthy(&(vl)) {
            None
        } else if al_truthy(&(ln)) {
            true
        } else if al_truthy(&(rw)) {
            sym("row")
        } else {
            None
        }
    } else if tail(head(frs)).is_none() {
        xa_gtyp_trole_loop(tail(frs), vis, st0, ln, rw, vl)
    } else {
        let p = head(head(frs));
        let it = head(tail(head(frs)));
        let typ = head(it);
        let role = tail(it);
        let frs1 = cons(cons(p, tail(tail(head(frs)))), tail(frs));
        if (al_eq(role, sym("row")) && symbolp(typ)) {
            xa_gtyp_trole_loop(frs1, vis, st0, ln, (if al_truthy(&(rw)) { rw } else { (string_downcase(typ.to_string()) == p) }), vl)
        } else if (al_truthy(&(role)) && symbolp(typ)) {
            xa_gtyp_trole_loop(frs1, vis, st0, (if al_truthy(&(ln)) { ln } else { (xa_vecn_len_sym_name(typ) == p) }), rw, vl)
        } else if symbolp(typ) {
            xa_gtyp_trole_loop(frs1, vis, st0, ln, rw, (string_downcase(typ.to_string()) == p))
        } else if (pairp(typ) && al_truthy(&(xa_proper_list_p(typ)))) {
            let tm = xa_gtyp_gen_app_tm(typ, st0);
            if tm.is_none() {
                xa_gtyp_trole_loop(cons(cons(p, xa_vecn_roles_push(typ, tail(head(frs1)))), tail(frs1)), vis, st0, ln, rw, vl)
            } else {
                xa_gtyp_trole_targs(string_downcase(head(typ).to_string()), tm, tail(typ), 0, frs1, vis, st0, ln, rw, vl)
            }
        } else {
            xa_gtyp_trole_loop(frs1, vis, st0, ln, rw, vl)
        }
    }
}

/// Scans the arguments `args` of a declared generic application `hs` (metadata `tm`) from parameter index `idx` on, for
/// the parameter `p` of the top frame of `frs`. An argument spelling exactly `p` opens a frame below the top one for
/// `hs`'s own parameter at that index, once per `vis` entry; every other argument is pushed in value position.
pub fn xa_gtyp_trole_targs(hs: Val, tm: Val, args: Val, idx: Val, frs: Val, vis: Val, st0: Val, ln: Val, rw: Val, vl: Val) -> Val {
    if pairp(args).is_none() {
        xa_gtyp_trole_loop(frs, vis, st0, ln, rw, vl)
    } else {
        let a = head(args);
        let top = head(frs);
        let q = xa_nth_safe(idx, nth(1, tm));
        let k = xa_gtyp_trole_key(hs, idx);
        if (a.is_none() ||
            symbolp(a).is_none() ||
            stringp(q).is_none() ||
            (string_downcase(a.to_string()) == head(top)).is_none()) {
            xa_gtyp_trole_targs(hs, tm, tail(args), (idx + 1), cons(cons(head(top), cons(cons(a, None), tail(top))), tail(frs)), vis, st0, ln, rw, vl)
        } else if (!((xa_sb_has_p(k, vis)).is_none())) {
            xa_gtyp_trole_targs(hs, tm, tail(args), (idx + 1), frs, vis, st0, ln, rw, vl)
        } else {
            xa_gtyp_trole_targs(hs, tm, tail(args), (idx + 1), cons(top, cons(cons(q, xa_gtyp_tm_role_items(tm)), tail(frs))), xa_avl_put(k, true, vis), st0, ln, rw, vl)
        }
    }
}

/// True when the innermost frame of `xa-gtyp-raw-eval`'s stack `kstk` is a type argument slot that its declared
/// generic type uses as a vector length or record row variable (`xa-gtyp-tparam-role`).
pub fn xa_gtyp_lr_slot_p(kstk: Val, st0: Val) -> Val {
    let fr = (if pairp(kstk) { head(kstk) } else { None });
    (
        pairp(fr) &&
        (
            (head(fr) == 0) &&
            (
                stringp(nth(1, fr)) &&
                (!((xa_gtyp_tparam_role(nth(1, fr), xa_list_len(nth(2, fr)), st0)).is_none()))
            )
        )
    )
}

/// Term of implicit length or row variable `low` in `tmap` (`xa-gtyp-lr-get`), else its rigid `("tp" low)`.
pub fn xa_gtyp_lr_term(low: Val, tmap: Val) -> Val {
    let h = xa_gtyp_lr_get(low, tmap);
    if h.is_none() {
        vec!["tp", low]
    } else {
        tail(h)
    }
}

/// Marks type parameters absent from a variant's fields as bottom, so joins can use the other variant's payload type.
pub fn xa_gtyp_variant_bottom(params: Val, used: Val, tmap: Val) -> Val {
    if params.is_none() {
        tmap
    } else {
        xa_gtyp_variant_bottom(tail(params), used, if al_truthy(&(xa_sb_has_p(head(params), used))) {
            tmap
        } else {
            xa_avl_put(head(params), "__err__", tmap)
        })
    }
}

/// Refines a variant's return type without constraining any type parameter that its fields actually use.
pub fn xa_gtyp_variant_tmap(params: Val, fields: Val, tmap: Val) -> Val {
    xa_gtyp_variant_bottom(params, head(xa_gtyp_fresh_tmap_loop(vec![fields], xa_str_list_to_avl(params, None), None, 0, None)), tmap)
}

/// Allocates fresh unification variables for an explicit list of generic type-parameter names.
pub fn xa_gtyp_fresh_from_list(tps: Val, tmap: Val, gid: Val) -> Val {
    if tps.is_none() {
        cons(tmap, gid)
    } else {
        let tp = head(tps);
        if (xa_sb_has_p(tp, tmap)).is_none() {
            xa_gtyp_fresh_from_list(tail(tps), xa_avl_put(tp, vec!["uv", gid], tmap), (gid + 1))
        } else {
            xa_gtyp_fresh_from_list(tail(tps), tmap, gid)
        }
    }
}

/// Extracts the ordered list of allocated unification variables corresponding to a type's formal `tps`.
pub fn xa_gtyp_uvs_from_tmap(tps: Val, tmap: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        let hit = xa_avl_get(head(tps), tmap);
        xa_gtyp_uvs_from_tmap(tail(tps), tmap, cons((if hit.is_none() { None } else { tail(hit) }), acc))
    }
}

/// Substitution key of unification variable id `id`: the fixnum itself (hashed and compared without building a
/// string), else its printed form as before.
pub fn xa_gtyp_uv_key(id: Val) -> Val {
    if (numberp(id) && (!f64p(id))) {
        id
    } else {
        id.to_string()
    }
}

/// Follows unification-variable chains without stripping join-synthesized `("ja" ...)` provenance; stored nil is `any`.
pub fn xa_gtyp_deref_raw(tp: Val, subst: Val) -> Val {
    if (al_truthy(&(subst)) && pairp(tp) && (head(tp) == "uv")) {
        let key = xa_gtyp_uv_key(nth(1, tp));
        let val = subst.get(key);
        if al_truthy(&(val)) {
            xa_gtyp_deref_raw(val, subst)
        } else if subst.contains_key(key) {
            None
        } else {
            tp
        }
    } else {
        tp
    }
}

/// Follows unification-variable chains without a presence pair; stored nil, explicit `("ea")`, and join-synthesized
/// `("ja" ...)` all mean `any`.
pub fn xa_gtyp_deref(tp: Val, subst: Val) -> Val {
    if pairp(tp) {
        if ((head(tp) == "ja") || (head(tp) == "ea")) {
            None
        } else if (al_truthy(&(subst)) && (head(tp) == "uv")) {
            let key = xa_gtyp_uv_key(nth(1, tp));
            let val = subst.get(key);
            if al_truthy(&(val)) {
                xa_gtyp_deref(val, subst)
            } else if subst.contains_key(key) {
                None
            } else {
                tp
            }
        } else {
            tp
        }
    } else {
        tp
    }
}

/// Size budget (term nodes) for one resolved/unified generic type: resolution copies shared sub-terms per occurrence,
/// so `(cons v v)` chains and nested generic calls (`(dup (dup ...))`) would otherwise grow exponentially.
pub fn xa_gtyp_size_lim() -> Val {
    4096
}

/// Rejects a generic type operation whose node count `n` passed `lim`, naming the enclosing function recorded in `subst`.
pub fn xa_gtyp_size_chk_in(n: Val, lim: Val, subst: Val) -> Val {
    if (n > lim) {
        let fn_ = (if subst.is_none() { None } else { subst.get(" ?fn") });
        panic!("{}", if stringp(fn_) {
    concat("Type error: inferred type exceeds the type size budget (in ", concat(fn_, ")"))
} else {
    "Type error: inferred type exceeds the type size budget"
});
    } else {
        true
    }
}

/// Rejects a generic type operation whose node count `n` passed the budget with a clean compile-time error.
pub fn xa_gtyp_size_chk(n: Val, lim: Val) -> Val {
    xa_gtyp_size_chk_in(n, lim, None)
}

/// Module-wide generic inference work budget: 200000 charged type nodes in untrusted Tier-1 sandbox compiles (a
/// 32,768-node sandbox snippet plus stdlib uses about 20000-60000), else unbounded (`nil`) for trusted AOT/JIT builds
/// and the unforgeable compiler-internal defmacro scratch sandbox (`xa-macro-scratch`), which still enforces every
/// per-operation F1 alias/size/unify/join/fmt DoS budget.
pub fn xa_gtyp_work_lim(mod_: Val) -> Val {
    if al_truthy(&(xa_cmod_sandbox_p(mod_))) {
        let cspec = xa_cmod_caps(mod_);
        if (pairp(cspec) && al_eq(head(cspec), sym("xa-macro-scratch"))) {
            None
        } else {
            200000
        }
    } else {
        None
    }
}

/// Counts the nodes of generic type terms (dereferencing bound unification variables), stopping once past `lim`.
pub fn xa_gtyp_size_n(stk: Val, subst: Val, n: Val, lim: Val) -> Val {
    if (stk.is_none() || (n > lim)) {
        n
    } else {
        let t0 = xa_gtyp_deref_raw(head(stk), subst);
        let rem = tail(stk);
        if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m"))) {
            let s1 = xa_rev_prepend(nth(2, t0), rem);
            let lits = xa_nth_safe(3, t0);
            let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
            xa_gtyp_size_n(s2, subst, (n + 1), lim)
        } else if (pairp(t0) && (head(t0) == "h")) {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_size_n((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst, (n + 1), lim)
        } else if (pairp(t0) && (head(t0) == "values")) {
            xa_gtyp_size_n(xa_rev_prepend(nth(1, t0), rem), subst, (n + 1), lim)
        } else if al_truthy(&(xa_gtyp_or_p(t0))) {
            xa_gtyp_size_n(xa_rev_prepend(nth(1, t0), rem), subst, (n + 1), lim)
        } else if (pairp(t0) && (head(t0) == "?")) {
            xa_gtyp_size_n(cons(nth(1, t0), rem), subst, (n + 1), lim)
        } else if (pairp(t0) && (head(t0) == "fn")) {
            xa_gtyp_size_n(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, (n + 1), lim)
        } else if (pairp(t0) && (head(t0) == "u")) {
            xa_gtyp_size_n(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, (n + 1), lim)
        } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
            xa_gtyp_size_n(cons(nth(2, t0), rem), subst, (n + 1), lim)
        } else if (pairp(t0) && (head(t0) == "poly")) {
            xa_gtyp_size_n(cons(nth(2, t0), rem), subst, (n + 1), lim)
        } else {
            xa_gtyp_size_n(rem, subst, (n + 1), lim)
        }
    }
}

/// Checker state slots: fn, funs, ft2, st0, mset, grtbl, isinf, skolem map, wlim, raw-signature index,
/// `" ?strict_tc"`, precomputed monomorphic signature index, pre-normalized `ft2` index, `" ?has-user-std"`, and `" ?has-struct-data"`.
pub fn xa_gtyp_make_state(fn_: Val, funs: Val, ft2: Val, st0: Val, mset: Val, grtbl: Val, isinf: Val, sktmap: Val, wlim: Val) -> Val {
    vec![
        fn_,
        funs,
        ft2,
        st0,
        mset,
        grtbl,
        isinf,
        sktmap,
        wlim,
        xa_sb_get_val(" ?gfn-index", st0),
        ((!st0.is_none()) && (!((xa_sb_get_val(" ?strict_tc", st0)).is_none()))),
        xa_sb_get_val(" ?gfn-mono", st0),
        xa_sb_get_val(" ?ft2-norm", st0),
        ((!st0.is_none()) && (!((xa_sb_get_val(" ?has-user-std", st0)).is_none()))),
        ((!st0.is_none()) && (!((xa_sb_get_val(" ?has-struct-data", st0)).is_none())))
    ]
}

/// Charges a sub-expression's type size (capped by `xa-gtyp-size-lim`) to the work clock kept in the fresh-id counter
/// of `dyn` whenever `state` carries a budget, failing once the clock passes it.
pub fn xa_gtyp_charge(val: Val, wlim: Val, dyn_: Val) -> Val {
    let w = (tail(dyn_) + xa_gtyp_size_n(vec![val], head(dyn_), 0, xa_gtyp_size_lim()));
    if (w > wlim) {
        panic!("{}", "Type error: type inference exceeds the sandbox work budget");
    } else {
        cons(head(dyn_), w)
    }
}

/// Explicit-stack deep substitution replacing all bound unification variables inside `"g"`, `"m"`, `"h"`,
/// `"values"`, `"?"`, `"fn"`, and `"u"` types; every visited node counts toward `xa-gtyp-size-lim`.
pub fn xa_gtyp_resolve_eval(tp: Val, subst: Val, kstk: Val) -> Val {
    if (kstk.is_none() && (!pairp(tp))) {
        tp
    } else {
        xa_gtyp_resolve_ev(tp, subst, kstk, 0)
    }
}

/// Worker of `xa-gtyp-resolve-eval` threading the visited-node count `n`; `"ja"` leaves resolve their members under an
/// independent local budget so join provenance never inflates an enclosing type's size budget.
pub fn xa_gtyp_resolve_ev(tp: Val, subst: Val, kstk: Val, n: Val) -> Val {
    let d = xa_gtyp_deref_raw(tp, subst);
    let _c = xa_gtyp_size_chk_in(n, xa_gtyp_size_lim(), subst);
    if (pairp(d) && ((head(d) == "g") || (head(d) == "m")) && pairp(nth(2, d))) {
        let args = nth(2, d);
        let lits = xa_nth_safe(3, d);
        xa_gtyp_resolve_ev(head(args), subst, cons(vec![0, head(d), nth(1, d), None, tail(args), lits], kstk), (n + 1))
    } else if (pairp(d) && (head(d) == "h") && pairp(xa_nth_safe(2, d))) {
        let lits = nth(2, d);
        xa_gtyp_resolve_ev(head(lits), subst, cons(vec![8, nth(1, d), None, tail(lits), xa_gtyp_het_obl(d)], kstk), (n + 1))
    } else if (pairp(d) && (head(d) == "values") && pairp(nth(1, d))) {
        let ts = nth(1, d);
        let expl = xa_nth_safe(2, d);
        xa_gtyp_resolve_ev(head(ts), subst, cons(vec![5, None, tail(ts), expl], kstk), (n + 1))
    } else if al_truthy(&(xa_gtyp_or_p(d))) {
        let ms = nth(1, d);
        xa_gtyp_resolve_ev(head(ms), subst, cons(vec![9, None, tail(ms), xa_nth_safe(2, d)], kstk), (n + 1))
    } else if (al_truthy(&(xa_gtyp_ja_p(d))) && pairp(nth(1, d))) {
        let ms = nth(1, d);
        xa_gtyp_resolve_ev(head(ms), subst, cons(vec![11, None, tail(ms), (n + 1)], kstk), 0)
    } else if (pairp(d) && (head(d) == "?")) {
        xa_gtyp_resolve_ev(nth(1, d), subst, cons(vec![6, xa_nth_safe(2, d)], kstk), (n + 1))
    } else if (pairp(d) && (head(d) == "fn")) {
        let fps = nth(1, d);
        let fret = nth(2, d);
        let feff = xa_gtyp_fn_eff(d);
        if fps.is_none() {
            xa_gtyp_resolve_ev(fret, subst, cons(vec![2, None, feff], kstk), (n + 1))
        } else {
            xa_gtyp_resolve_ev(head(fps), subst, cons(vec![1, None, tail(fps), fret, feff], kstk), (n + 1))
        }
    } else if (pairp(d) && (head(d) == "u")) {
        xa_gtyp_resolve_ev(nth(1, d), subst, cons(vec![3, nth(2, d)], kstk), (n + 1))
    } else if al_truthy(&(xa_gtyp_vn_p(d))) {
        xa_gtyp_resolve_ev(nth(2, d), subst, cons(vec![10, nth(1, d), xa_vecn_resolve_len(nth(3, d), subst), xa_nth_safe(4, d)], kstk), (n + 1))
    } else {
        xa_gtyp_resolve_cont(d, subst, kstk, (n + 1))
    }
}

/// Continuation step of `xa-gtyp-resolve-eval` rebuilding resolved `"g"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
pub fn xa_gtyp_resolve_cont(val: Val, subst: Val, kstk: Val, n: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            let lits = nth(5, fr);
            if todo.is_none() {
                let rargs = reverse(ndone);
                if pairp(lits) {
                    xa_gtyp_resolve_ev(head(lits), subst, cons(vec![7, nth(1, fr), nth(2, fr), rargs, None, tail(lits)], rem), n)
                } else if (!lits.is_none()) {
                    xa_gtyp_resolve_cont(vec![nth(1, fr), nth(2, fr), rargs, lits], subst, rem, n)
                } else {
                    xa_gtyp_resolve_cont(xa_gtrec_resolved_fix(vec![nth(1, fr), nth(2, fr), rargs]), subst, rem, n)
                }
            } else {
                xa_gtyp_resolve_ev(head(todo), subst, cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(todo), lits], rem), n)
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_resolve_ev(nth(3, fr), subst, cons(vec![2, reverse(ndone), nth(4, fr)], rem), n)
            } else {
                xa_gtyp_resolve_ev(head(todo), subst, cons(vec![1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), n)
            }
        } else if (kind == 2) {
            xa_gtyp_resolve_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), subst, rem, n)
        } else if (kind == 3) {
            xa_gtyp_resolve_ev(nth(1, fr), subst, cons(vec![4, val], rem), n)
        } else if (kind == 4) {
            xa_gtyp_resolve_cont(vec!["u", nth(1, fr), val], subst, rem, n)
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            let expl = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_resolve_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, subst, rem, n)
            } else {
                xa_gtyp_resolve_ev(head(todo), subst, cons(vec![5, ndone, tail(todo), expl], rem), n)
            }
        } else if (kind == 6) {
            xa_gtyp_resolve_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), subst, rem, n)
        } else if (kind == 7) {
            let ndone = cons(val, nth(4, fr));
            let todo = nth(5, fr);
            if todo.is_none() {
                xa_gtyp_resolve_cont(vec![nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)], subst, rem, n)
            } else {
                xa_gtyp_resolve_ev(head(todo), subst, cons(vec![7, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo)], rem), n)
            }
        } else if (kind == 9) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            let inf = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_resolve_cont(xa_gtyp_mk_or_k_in(reverse(ndone), inf, subst), subst, rem, n)
            } else {
                xa_gtyp_resolve_ev(head(todo), subst, cons(vec![9, ndone, tail(todo), inf], rem), n)
            }
        } else if (kind == 10) {
            xa_gtyp_resolve_cont(if (nth(2, fr)).is_none() {
                (if (nth(1, fr) == "vec") { vec!["g", "vec", vec![val]] } else { nth(1, fr) })
            } else {
                xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            }, subst, rem, n)
        } else if (kind == 11) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_resolve_cont(xa_gtyp_mk_ja(reverse(ndone)), subst, rem, nth(3, fr))
            } else {
                xa_gtyp_resolve_ev(head(todo), subst, cons(vec![11, ndone, tail(todo), nth(3, fr)], rem), n)
            }
        } else {
            let ndone = cons(val, nth(2, fr));
            let todo = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_resolve_cont(xa_gtyp_mk_h(nth(1, fr), reverse(ndone), nth(4, fr)), subst, rem, n)
            } else {
                xa_gtyp_resolve_ev(head(todo), subst, cons(vec![8, nth(1, fr), ndone, tail(todo), nth(4, fr)], rem), n)
            }
        }
    }
}

/// Deeply resolves every type term in a list under `subst`.
pub fn xa_gtyp_resolve_list(xs: Val, subst: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_resolve_list(tail(xs), subst, cons(xa_gtyp_resolve_eval(head(xs), subst, None), acc))
    }
}

/// Explicit-stack pretty-printer formatting a generic/unifier/function/nullable/values/union type for diagnostics (bounded at 256 visited nodes).
pub fn xa_gtyp_fmt_eval(tp: Val, subst: Val, kstk: Val) -> Val {
    xa_gtyp_fmt_eval_n(tp, subst, kstk, 0)
}

/// Worker of `xa-gtyp-fmt-eval` threading visited-node budget `n`, truncating huge DAGs to `"..."` once `n > 256`.
pub fn xa_gtyp_fmt_eval_n(tp: Val, subst: Val, kstk: Val, n: Val) -> Val {
    if (n > 256) {
        xa_gtyp_fmt_cont_n("...", subst, kstk, n)
    } else {
        let d = xa_gtyp_deref(tp, subst);
        let n1 = al_wrap((n + 1));
        if d.is_none() {
            xa_gtyp_fmt_cont_n("any", subst, kstk, n1)
        } else if (d == "__unk__") {
            xa_gtyp_fmt_cont_n("unknown", subst, kstk, n1)
        } else if (d == "__het__") {
            xa_gtyp_fmt_cont_n("mixed", subst, kstk, n1)
        } else if (d == "__err__") {
            xa_gtyp_fmt_cont_n("?", subst, kstk, n1)
        } else if (d == "i64b") {
            xa_gtyp_fmt_cont_n("int", subst, kstk, n1)
        } else if al_truthy(&(xa_nt_code_p(d))) {
            xa_gtyp_fmt_cont_n(xa_nt_code_name(d), subst, kstk, n1)
        } else if stringp(d) {
            xa_gtyp_fmt_cont_n((if al_truthy(&(xa_sym_lit_p(d))) { xa_sym_disp(d) } else { d }), subst, kstk, n1)
        } else if (pairp(d) && (head(d) == "uv")) {
            xa_gtyp_fmt_cont_n("?", subst, kstk, n1)
        } else if (pairp(d) && (head(d) == "tp")) {
            xa_gtyp_fmt_cont_n(xa_gtyp_tp_fmt_name(nth(1, d)), subst, kstk, n1)
        } else if (pairp(d) && (head(d) == "h")) {
            xa_gtyp_fmt_cont_n(concat(nth(1, d), " (heterogeneous)"), subst, kstk, n1)
        } else if (pairp(d) && (head(d) == "values")) {
            let ts = nth(1, d);
            if pairp(ts) {
                xa_gtyp_fmt_eval_n(head(ts), subst, cons(vec![0, "values", "", tail(ts)], kstk), n1)
            } else {
                xa_gtyp_fmt_cont_n("(values)", subst, kstk, n1)
            }
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            let ms = nth(1, d);
            xa_gtyp_fmt_eval_n(head(ms), subst, cons(vec![0, "or", "", tail(ms)], kstk), n1)
        } else if (pairp(d) && (head(d) == "?")) {
            xa_gtyp_fmt_eval_n(nth(1, d), subst, cons(vec![5], kstk), n1)
        } else if al_truthy(&(xa_gtrec_term_p(d))) {
            xa_gtyp_fmt_cont_n(xa_gtrec_fmt(d, subst), subst, kstk, n1)
        } else if (pairp(d) &&
            (head(d) == "g") &&
            (nth(1, d) == "vec") &&
            pairp(nth(2, d)) &&
            (xa_gtyp_deref(head(nth(2, d)), subst)).is_none() &&
            (!((xa_nth_safe(3, d)).is_none()))) {
            xa_gtyp_fmt_cont_n("vec", subst, kstk, n1)
        } else if (pairp(d) && ((head(d) == "g") || (head(d) == "m")) && pairp(nth(2, d))) {
            let args = nth(2, d);
            xa_gtyp_fmt_eval_n(head(args), subst, cons(vec![0, nth(1, d), "", tail(args)], kstk), n1)
        } else if (pairp(d) && (head(d) == "fn")) {
            let fps = nth(1, d);
            let fret = nth(2, d);
            let feff = xa_gtyp_fn_eff(d);
            if fps.is_none() {
                xa_gtyp_fmt_eval_n(fret, subst, cons(vec![2, "", feff], kstk), n1)
            } else {
                xa_gtyp_fmt_eval_n(head(fps), subst, cons(vec![1, "", tail(fps), fret, feff], kstk), n1)
            }
        } else if (pairp(d) && (head(d) == "u")) {
            xa_gtyp_fmt_eval_n(nth(1, d), subst, cons(vec![3, nth(2, d)], kstk), n1)
        } else if (pairp(d) && (head(d) == "eff")) {
            xa_gtyp_fmt_cont_n(xa_gtyp_fmt_eff(d), subst, kstk, n1)
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            if (nth(1, d) == "vec") {
                xa_gtyp_fmt_eval_n(nth(2, d), subst, cons(vec![6, "vec", xa_vecn_fmt_len(nth(3, d), subst)], kstk), n1)
            } else {
                xa_gtyp_fmt_cont_n(concat("(", concat(nth(1, d), concat(" ", concat(xa_vecn_fmt_len(nth(3, d), subst), ")")))), subst, kstk, n1)
            }
        } else {
            xa_gtyp_fmt_cont_n("any", subst, kstk, n1)
        }
    }
}

/// Continuation step of `xa-gtyp-fmt-eval-n` formatting `(Name Arg1 Arg2)`, `(? T)`, `(fn (A B) R [eff])`, and `(union A B)`.
pub fn xa_gtyp_fmt_cont_n(val: Val, subst: Val, kstk: Val, n: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (n > 256) {
            xa_gtyp_fmt_cont_n("...", subst, rem, n)
        } else if (kind == 0) {
            let nacc = concat(nth(2, fr), concat(" ", val));
            let todo = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_fmt_cont_n(concat("(", concat(nth(1, fr), concat(nacc, ")"))), subst, rem, n)
            } else {
                xa_gtyp_fmt_eval_n(head(todo), subst, cons(vec![0, nth(1, fr), nacc, tail(todo)], rem), n)
            }
        } else if (kind == 1) {
            let cur = nth(1, fr);
            let nacc = (if (cur.len() == 0) { val } else { concat(cur, concat(" ", val)) });
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_fmt_eval_n(nth(3, fr), subst, cons(vec![2, nacc, nth(4, fr)], rem), n)
            } else {
                xa_gtyp_fmt_eval_n(head(todo), subst, cons(vec![1, nacc, tail(todo), nth(3, fr), nth(4, fr)], rem), n)
            }
        } else if (kind == 2) {
            let feff = nth(2, fr);
            if (feff.is_none() || ((nth(1, feff) == 0) && (nth(2, feff)).is_none())) {
                xa_gtyp_fmt_cont_n(concat("(fn (", concat(nth(1, fr), concat(") ", concat(val, ")")))), subst, rem, n)
            } else {
                xa_gtyp_fmt_cont_n(concat("(fn (", concat(nth(1, fr), concat(") ", concat(val, concat(" ", concat(xa_gtyp_fmt_eff(feff), ")")))))), subst, rem, n)
            }
        } else if (kind == 3) {
            xa_gtyp_fmt_eval_n(nth(1, fr), subst, cons(vec![4, val], rem), n)
        } else if (kind == 4) {
            xa_gtyp_fmt_cont_n(concat("(union ", concat(nth(1, fr), concat(" ", concat(val, ")")))), subst, rem, n)
        } else if (kind == 6) {
            xa_gtyp_fmt_cont_n(concat("(", concat(nth(1, fr), concat(" ", concat(val, concat(" ", concat(nth(2, fr), ")")))))), subst, rem, n)
        } else {
            xa_gtyp_fmt_cont_n(concat("(? ", concat(val, ")")), subst, rem, n)
        }
    }
}

/// Explicit-stack occurs check preventing cyclic/infinite unification bindings (bounded by 4x `xa-gtyp-size-lim` nodes).
pub fn xa_gtyp_occurs_p(uid: Val, stk: Val, subst: Val) -> Val {
    xa_gtyp_occurs_n(uid, stk, subst, 0)
}

/// Worker of `xa-gtyp-occurs-p` threading the visited-node count `n`.
pub fn xa_gtyp_occurs_n(uid: Val, stk: Val, subst: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        let n1 = (n + 1);
        let _c = xa_gtyp_size_chk(n1, (4 * xa_gtyp_size_lim()));
        if (pairp(t0) && (head(t0) == "uv")) {
            if (nth(1, t0) == uid) {
                true
            } else {
                xa_gtyp_occurs_n(uid, rem, subst, n1)
            }
        } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m"))) {
            let s1 = xa_rev_prepend(nth(2, t0), rem);
            let lits = xa_nth_safe(3, t0);
            let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
            xa_gtyp_occurs_n(uid, s2, subst, n1)
        } else if (pairp(t0) && (head(t0) == "h")) {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_occurs_n(uid, (if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst, n1)
        } else if (pairp(t0) && (head(t0) == "values")) {
            xa_gtyp_occurs_n(uid, xa_rev_prepend(nth(1, t0), rem), subst, n1)
        } else if al_truthy(&(xa_gtyp_or_p(t0))) {
            xa_gtyp_occurs_n(uid, xa_rev_prepend(nth(1, t0), rem), subst, n1)
        } else if (pairp(t0) && (head(t0) == "?")) {
            xa_gtyp_occurs_n(uid, cons(nth(1, t0), rem), subst, n1)
        } else if (pairp(t0) && (head(t0) == "fn")) {
            xa_gtyp_occurs_n(uid, cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, n1)
        } else if (pairp(t0) && (head(t0) == "u")) {
            xa_gtyp_occurs_n(uid, cons(nth(1, t0), cons(nth(2, t0), rem)), subst, n1)
        } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
            xa_gtyp_occurs_n(uid, cons(nth(2, t0), cons(nth(3, t0), rem)), subst, n1)
        } else if al_truthy(&(xa_vlin_p(t0))) {
            xa_gtyp_occurs_n(uid, xa_vlu_push_vars(nth(2, t0), rem), subst, n1)
        } else {
            xa_gtyp_occurs_n(uid, rem, subst, n1)
        }
    }
}

/// Zips two parallel type-argument lists onto the unification constraint stack.
pub fn xa_gtyp_push_pairs<A, B>(xs: Vec<A>, ys: Vec<B>, stk: XaCompAnaPairList<A, B>) -> XaCompAnaPairList<A, B> {
    if (xs.is_none() || ys.is_none()) {
        stk
    } else {
        xa_gtyp_push_pairs(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), stk))
    }
}

/// Tests gradual compatibility between a parameterized container `("g"|"m" ctor args)` and a bare
/// container base name (`vec`, `list`/`pair`, `map`, `pvec`, `future`, `tuple`).
pub fn xa_gtyp_gradual_compat_p(g: Val, s: String) -> bool {
    let c = nth(1, g);
    if (c == "vec") {
        (s == "vec")
    } else if (c == "tuple") {
        (s == "vec")
    } else if (c == "list") {
        ((s == "list") || (s == "pair"))
    } else if (c == "map") {
        (s == "map")
    } else if (c == "pair") {
        ((s == "pair") || (s == "list"))
    } else if (c == "pvec") {
        (s == "pvec")
    } else if (c == "future") {
        (s == "future")
    } else if (c == "pid") {
        (s == "pid")
    } else {
        None
    }
}

/// Tests gradual compatibility between a statically heterogeneous container `("h" ctor)` and a bare
/// container base string (allowing `"pair"` for `"list"`).
pub fn xa_gtyp_het_compat_str_p(h: Val, s: String) -> bool {
    let c = nth(1, h);
    ((c == s) || ((c == "list") && (s == "pair")))
}

/// Tests whether a statically heterogeneous container `("h" ctor)` may unify with a parameterized type
/// `("g" ctor args)`, permitting only unconstrained `any` (`nil`) element slots.
pub fn xa_gtyp_het_compat_g_p(h: Val, g: Val, subst: Val) -> Val {
    let hc = nth(1, h);
    let gc = nth(1, g);
    let gargs = nth(2, g);
    if ((hc == gc) && (xa_list_len(gargs) == 1)) {
        (xa_gtyp_deref(head(gargs), subst)).is_none()
    } else if ((hc == "list") && (gc == "pair") && (xa_list_len(gargs) == 2)) {
        (
            (xa_gtyp_deref(nth(0, gargs), subst)).is_none() &&
            (xa_gtyp_deref(nth(1, gargs), subst)).is_none()
        )
    } else {
        None
    }
}

/// Type of a heterogeneous `(list ...)` literal: `("h" "list" ds)` records its distinct element types `ds` so
/// the literal can still flow into a closed-union element type such as `(list (or i64 str))`. It stays
/// element-less past `xa-gtyp-or-lim` distinct types or when an element type is not closed
/// (`xa-gtyp-het-closed-p`), so `ds` never holds a variable, skolem or function type that the instantiation,
/// generalization, erasure and effect-binding walkers would have to rewrite. An element-less literal still records
/// the resolved element types owing a negative effect claim as `("h" "list" nil obl)`, so the list owes them too.
pub fn xa_gtyp_mk_het_list(ts: Val, subst: Val) -> Val {
    let ds = xa_gtyp_het_distinct(ts, subst, None, 0);
    if ds.is_none() {
        xa_gtyp_mk_h("list", None, xa_gtyp_het_obl_collect(ts, subst, None))
    } else {
        vec!["h", "list", ds]
    }
}

/// Heterogeneous container type `("h" ctor ds obl)` with recorded element types `ds` and obligated element types
/// `obl` (`xa-gtyp-mk-het-list`), dropping empty trailing slots so a list owing nothing keeps its old shape.
pub fn xa_gtyp_mk_h(ctor: Val, ds: Val, obl: Val) -> Val {
    if pairp(obl) {
        vec!["h", ctor, (if pairp(ds) { ds } else { None }), obl]
    } else if pairp(ds) {
        vec!["h", ctor, ds]
    } else {
        vec!["h", ctor]
    }
}

/// Obligation slot (slot 3) of a heterogeneous type: the element types owing a negative effect claim, else nil.
pub fn xa_gtyp_het_obl(h: Val) -> Val {
    let o = xa_nth_safe(3, h);
    if pairp(o) {
        o
    } else {
        None
    }
}

/// Distinct resolved element types of `ts` that owe a negative effect claim at any depth (`xa-gtyp-eff-claim-neg-p`,
/// which reads a nested obligated list through its slot 3), appended to `acc`.
pub fn xa_gtyp_het_obl_collect(ts: Val, subst: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        let d = xa_gtyp_deref(head(ts), subst);
        if al_truthy(&(xa_gtyp_eff_claim_neg_p(d, subst))) {
            let r = xa_gtyp_resolve_eval(d, subst, None);
            xa_gtyp_het_obl_collect(tail(ts), subst, (if al_truthy(&(xa_gtyp_or_member_p(r, acc))) { acc } else { cons(r, acc) }))
        } else {
            xa_gtyp_het_obl_collect(tail(ts), subst, acc)
        }
    }
}

/// Union of two obligation slots (`xa-gtyp-het-obl`), keeping the order of `a` then the new members of `b`.
pub fn xa_gtyp_het_obl_union(a: Val, b: Val) -> Val {
    if b.is_none() {
        a
    } else if al_truthy(&(xa_gtyp_or_member_p(head(b), a))) {
        xa_gtyp_het_obl_union(a, tail(b))
    } else {
        xa_gtyp_het_obl_union(xa_append_fast(a, vec![head(b)]), tail(b))
    }
}

/// Collects the distinct (`equal`) dereferenced element types of a heterogeneous list literal, or `nil` once
/// more than `xa-gtyp-or-lim` of them turn up or one of them is not closed.
pub fn xa_gtyp_het_distinct(ts: Val, subst: Val, acc: Val, n: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        let d = xa_gtyp_deref(head(ts), subst);
        if al_truthy(&(xa_gtyp_or_member_p(d, acc))) {
            xa_gtyp_het_distinct(tail(ts), subst, acc, n)
        } else if (n >= xa_gtyp_or_lim()) {
            None
        } else if (xa_gtyp_het_closed_p(vec![d], subst, 0)).is_none() {
            None
        } else {
            xa_gtyp_het_distinct(tail(ts), subst, cons(d, acc), (n + 1))
        }
    }
}

/// Explicit-stack test that a type term is closed and first-order within a 64-node budget: no gradual `any`,
/// unbound unification variable, rigid skolem, generalized binding or function type (whose effects an
/// effect-polymorphic callee would have to bind) at any depth. Bound variables are followed through `subst`.
pub fn xa_gtyp_het_closed_p(stk: Val, subst: Val, n: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (n > 64) {
            None
        } else if t0.is_none() {
            None
        } else if stringp(t0) {
            if ((t0 == "fn") || (t0 == "__het__")) {
                None
            } else {
                xa_gtyp_het_closed_p(rem, subst, (n + 1))
            }
        } else if pairp(t0).is_none() {
            None
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let s1 = xa_rev_prepend(nth(2, t0), rem);
            let lits = xa_nth_safe(3, t0);
            xa_gtyp_het_closed_p((if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 }), subst, (n + 1))
        } else if ((head(t0) == "h") && pairp(xa_gtyp_het_obl(t0))) {
            None
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_het_closed_p((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst, (n + 1))
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_het_closed_p(xa_rev_prepend(nth(1, t0), rem), subst, (n + 1))
        } else if (head(t0) == "?") {
            xa_gtyp_het_closed_p(cons(nth(1, t0), rem), subst, (n + 1))
        } else if (head(t0) == "u") {
            xa_gtyp_het_closed_p(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, (n + 1))
        } else {
            None
        }
    }
}

/// True when a heterogeneous list type records its element types. Only a literal (`xa-gtyp-mk-het-list`) or a
/// branch join of two literals records them; a type-variable binding or a container-literal element join
/// strips them (`xa-gtyp-strip-vec-tp`), so a recorded list always covers every element the value can hold.
pub fn xa_gtyp_het_list_elems_p(h: Val) -> Val {
    ((nth(1, h) == "list") && pairp(xa_nth_safe(2, h)))
}

/// Tests whether a dereferenced element type is a closed union or a nullable closed union.
pub fn xa_gtyp_or_elem_type_p(d: Val, subst: Val) -> Val {
    al_or(
        xa_gtyp_or_p(d),
        || if pairp(d) {
            (if (head(d) == "?") { xa_gtyp_or_p(xa_gtyp_deref(nth(1, d), subst)) } else { None })
        } else {
            None
        }
    )
}

/// True when a heterogeneous list literal type meets `(list E)` with a closed-union element `E`: the unifier
/// then checks every recorded element type against `E` on its own (`(list 1 "a")` into `(list (or i64 str))`).
pub fn xa_gtyp_het_or_elem_p(h: Val, g: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_het_list_elems_p(h))) {
        if (nth(1, g) == "list") {
            if (xa_list_len(nth(2, g)) == 1) {
                xa_gtyp_or_elem_type_p(xa_gtyp_deref(head(nth(2, g)), subst), subst)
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

/// Branch join of two heterogeneous list types: the result records the element types of both sides, or none
/// when either side records none; then it owes the obligations of both sides (slot 3, or a side's own recorded
/// obligated element types).
pub fn xa_gtyp_het_list_join(h1: Val, h2: Val, subst: Val) -> Val {
    if (al_truthy(&(xa_gtyp_het_list_elems_p(h1))) && al_truthy(&(xa_gtyp_het_list_elems_p(h2)))) {
        xa_gtyp_mk_het_list(xa_append_fast(nth(2, h1), nth(2, h2)), subst)
    } else {
        xa_gtyp_mk_h("list", None, xa_gtyp_het_obl_union(xa_gtyp_het_own_obl(h1, subst), xa_gtyp_het_own_obl(h2, subst)))
    }
}

/// Obligations a heterogeneous type owes: its slot 3, or the obligated members of its recorded element types.
pub fn xa_gtyp_het_own_obl(h: Val, subst: Val) -> Val {
    xa_gtyp_het_obl_union(xa_gtyp_het_obl(h), xa_gtyp_het_obl_collect(xa_gtyp_het_elems(h), subst, None))
}

/// Element types a heterogeneous literal type `("h" ctor elems)` carries (one per literal slot or distinct closed
/// set from `xa-gtyp-mk-het-list`), or `nil` when it carries none (an `append` result or non-closed element).
pub fn xa_gtyp_het_elems(h: Val) -> Val {
    let es = xa_nth_safe(2, h);
    if pairp(es) {
        es
    } else {
        None
    }
}

/// Tests whether every rigid effect variable string in `evs1` appears in `evs2`.
pub fn xa_gtyp_evars_subset_p(evs1: Val, evs2: Val) -> Val {
    if evs1.is_none() {
        true
    } else if pairp(head(evs1)) {
        xa_gtyp_evars_subset_p(tail(evs1), evs2)
    } else if al_truthy(&(xa_str_in_list_p(head(evs1), evs2))) {
        xa_gtyp_evars_subset_p(tail(evs1), evs2)
    } else {
        None
    }
}

/// Tests whether an effect variable list contains an instantiated call-site effect unification variable `("euv" ...)`.
pub fn xa_gtyp_evars_has_euv_p(evs: Val) -> Val {
    if evs.is_none() {
        None
    } else if (pairp(head(evs)) && (head(head(evs)) == "euv")) {
        true
    } else {
        xa_gtyp_evars_has_euv_p(tail(evs))
    }
}

