// [Alien pure view (rust) | 160 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Finalize a lowered expression value for the current tail/multi-value context and invoke the
/// continuation machine.
pub fn xa_air_l_return(vres: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    let fr = xa_air_l_finish_val(vres, in_tail, want_mv, st);
    xa_air_l_cont(head(fr), kstk, tail(fr))
}

/// Emit a `jump` to a control-flow join block, attaching `catch-result-count` when joining multi-value results.
pub fn xa_air_l_jump_result(jblk: Val, vals: Val, vres: Val, want_mv: Val, st: Val) -> Val {
    let jump = xa_air_l_jump_term(jblk, vals, st);
    if (want_mv <= 1) {
        jump
    } else {
        xa_air_mk_term(
            "jump",
            xa_air_term_args(jump),
            None,
            vec![vec!["catch-result-count", xa_air_l_result_count(vres)]]
        )
    }
}

/// Open a control-flow join block with fresh result parameters (plus mutable threads) and continue with
/// its merged value(s).
pub fn xa_air_l_open_join_return(jblk: Val, want_mv: Val, in_tail: Val, rem: Val, st: Val) -> Val {
    let vr = xa_air_l_fresh_vals_loop("mr_", want_mv, st, None);
    let pnames = head(vr);
    let jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None);
    let st1 = xa_air_l_open_blk_mut(jblk, jparams, None, tail(vr));
    xa_air_l_return(if (want_mv == 1) {
        vec![sym("ok"), head(pnames)]
    } else {
        vec![sym("mv"), pnames, None, vec!["join", jblk]]
    }, in_tail, want_mv, rem, st1)
}

/// Normalize an `(ok v)` or `(mv vs ...)` result to an exact list of `want-n` SSA variables, padding with
/// `nil` or truncating.
pub fn xa_air_l_res_to_vars(vres: Val, want_n: Val, st: Val) -> Val {
    let vs = (if al_eq(head(vres), sym("ok")) { vec![nth(1, vres)] } else { nth(1, vres) });
    let n = xa_list_len(vs);
    if (n == want_n) {
        cons(vs, st)
    } else if (n < want_n) {
        xa_air_l_pad_vals_loop(vs, want_n, st, None)
    } else {
        cons(xa_air_l_take_n(vs, want_n, None), st)
    }
}

/// Check whether indirect closure calls may be marked `pure`: the per-function declared caps lack `!dyn`
/// (bit 256) AND either the module-wide pure-clo flag is set or the capability checker already verified
/// this module (pureclop = `'caps-verified`), so per-function declared caps are authoritative.
pub fn xa_air_l_pure_clo_ok_p(st: Val) -> Val {
    ((!xa_air_l_st_pureclop(st).is_none()) && ((xa_air_l_st_fncaps(st) & 256) == 0))
}

/// Return `((pure t))` when closure calls are statically known pure, otherwise `nil`.
pub fn xa_air_l_clo_call_attrs(st: Val) -> Val {
    if al_truthy(&(xa_air_l_pure_clo_ok_p(st))) {
        vec![vec!["pure", true]]
    } else {
        None
    }
}

/// Recognize a `case` catch-all clause key (`t` or `else`).
pub fn xa_air_l_is_case_default_p(hd: Val) -> Val {
    (al_eq(hd, true) || (symbolp(hd) && (symbol_to_string(hd) == "else")))
}

/// Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`).
pub fn xa_air_l_is_cond_default_p(tst: Val, env: Val, fn_sigs: Val) -> Val {
    al_or(
        (if al_eq(tst, true) { xa_air_l_kw_free_p("t", env, fn_sigs) } else { None }),
        || al_or(
            if symbolp(tst) {
                if (symbol_to_string(tst) == "else") {
                    xa_air_l_kw_free_p("else", env, fn_sigs)
                } else {
                    None
                }
            } else {
                None
            },
            || if symbolp(tst) {
                if (symbol_to_string(tst) == "otherwise") {
                    xa_air_l_kw_free_p("otherwise", env, fn_sigs)
                } else {
                    None
                }
            } else {
                None
            }
        )
    )
}

/// Emit `n` nested `h.arena.exit` instructions along a local `return-val` exit, promoting surviving
/// result values out of each arena.
pub fn xa_air_l_unwind_arenas_loop(n: Val, vars: Val, st: Val) -> Val {
    if (n <= 0) {
        cons(vars, st)
    } else if vars.is_none() {
        let nr = xa_air_l_emit_nil(st);
        let er = xa_air_l_emit1("ev", "val", "h.arena.exit", vec![vec![sym("var"), head(nr)]], tail(nr));
        xa_air_l_unwind_arenas_loop(al_wrap((n - 1)), None, tail(er))
    } else {
        let er = xa_air_l_emit_mv("ev", xa_list_len(vars), "h.arena.exit", xa_air_l_map_vars(vars, None), None, st);
        xa_air_l_unwind_arenas_loop(al_wrap((n - 1)), head(er), tail(er))
    }
}

/// Lower a sequential expression list (`progn`/body), discarding non-final results and forwarding tail/MV
/// context to the last form.
pub fn xa_air_l_eval_seq(exprs: Val, env: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    if exprs.is_none() {
        let nr = xa_air_l_emit_nil(st);
        xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
    } else if tail(exprs).is_none() {
        xa_air_l_eval(head(exprs), env, in_tail, want_mv, kstk, st)
    } else {
        xa_air_l_eval(
            head(exprs),
            env,
            None,
            1,
            cons(vec![sym("seq"), tail(exprs), env, in_tail, want_mv], kstk),
            st
        )
    }
}

/// Check whether `args` of an `and` condition is the exact shadow-proof 61-bit fixnum guard pattern
/// `((__xa_b_numberp x) (__xa_b_not (__xa_b_f64p x)) (__xa_b_>= x -2^60) (__xa_b_<= x 2^60-1))`, returning `x` or nil.
pub fn xa_air_l_cond_fixnum_and_sym(args: Val) -> Val {
    if (!(xa_list_len(args) == 4)) {
        None
    } else {
        let c0 = nth(0, args);
        if (!(pairp(c0) &&
            al_truthy(&(xa_air_proper_list_p(c0))) &&
            (xa_list_len(c0) == 2) &&
            al_truthy(&(xa_air_l_sym_eq(head(c0), "__xa_b_numberp"))) &&
            symbolp(nth(1, c0)) &&
            (!((nth(1, c0)).is_none())) &&
            (!(al_eq(nth(1, c0), true))))) {
            None
        } else {
            let vs = nth(1, c0);
            let c_nf = nth(1, args);
            let c_lo = nth(2, args);
            let c_hi = nth(3, args);
            if (pairp(c_nf) &&
                al_truthy(&(xa_air_proper_list_p(c_nf))) &&
                (xa_list_len(c_nf) == 2) &&
                al_truthy(&(xa_air_l_sym_eq(head(c_nf), "__xa_b_not"))) &&
                al_truthy(&({
                    let nf1 = nth(1, c_nf);
                    if pairp(nf1) {
                        if al_truthy(&(xa_air_proper_list_p(nf1))) {
                            if (xa_list_len(nf1) == 2) {
                                if al_truthy(&(xa_air_l_sym_eq(head(nf1), "__xa_b_f64p"))) {
                                    al_eq(nth(1, nf1), vs)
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
                })) &&
                pairp(c_lo) &&
                al_truthy(&(xa_air_proper_list_p(c_lo))) &&
                (xa_list_len(c_lo) == 3) &&
                al_truthy(&(xa_air_l_sym_eq(head(c_lo), "__xa_b_>="))) &&
                al_eq(nth(1, c_lo), vs) &&
                (nth(2, c_lo) == -1152921504606846976) &&
                pairp(c_hi) &&
                al_truthy(&(xa_air_proper_list_p(c_hi))) &&
                (xa_list_len(c_hi) == 3) &&
                al_truthy(&(xa_air_l_sym_eq(head(c_hi), "__xa_b_<="))) &&
                al_eq(nth(1, c_hi), vs) &&
                (nth(2, c_hi) == 1152921504606846975)) {
                vs
            } else {
                None
            }
        }
    }
}

/// Return the immutable lexical variable name of symbol expression `e` when `allow` is true, else nil.
pub fn xa_air_l_cond_ref_sym(allow: Val, e: Val, env: Val) -> Val {
    if (al_truthy(&(allow)) && symbolp(e) && (!e.is_none()) && (!(al_eq(e, true)))) {
        let sn = symbol_to_string(e);
        let vh = xa_sb_get_val(sn, env);
        if stringp(vh) {
            sn
        } else {
            None
        }
    } else {
        None
    }
}

/// Return the proven non-nil refinement kind of an elided `opt:<inner>` parameter named by symbol `e`, else nil.
pub fn xa_air_l_known_opt_kind(e: Val, env: Val, st: Val) -> Val {
    let fb = xa_air_l_st_fbip(st);
    if ((!pairp(fb)) ||
        (!pairp(tail(fb))) ||
        (!pairp(tail(tail(fb)))) ||
        (!symbolp(e)) ||
        e.is_none() ||
        al_eq(e, true)) {
        None
    } else {
        let km = nth(2, fb);
        let vh = xa_sb_get_val(symbol_to_string(e), env);
        let hit = (if (stringp(vh) && (!km.is_none())) { xa_sb_get_val(vh, km) } else { None });
        if (pairp(hit) && al_eq(head(hit), sym("opt"))) {
            tail(hit)
        } else {
            None
        }
    }
}

/// Lower a boolean condition directly into control-flow branches; under `-g` at the condition's own source line.
pub fn xa_air_l_eval_cond(test: Val, env: Val, true_blk: Val, false_blk: Val, allow_t: Val, allow_f: Val, kstk: Val, st: Val) -> Val {
    if xa_air_l_st_dbg(st).is_none() {
        xa_air_l_eval_cond_at(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st)
    } else {
        xa_dws_l_eval_cond(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st)
    }
}

/// Lower a boolean condition directly into control-flow branches
/// (`and`/`or`/`not`/`null`/comparisons/`h.is`/plain-vec/raw-struct) with type-refinement propagation.
pub fn xa_air_l_eval_cond_at(test: Val, env: Val, true_blk: Val, false_blk: Val, allow_t: Val, allow_f: Val, kstk: Val, st: Val) -> Val {
    if (!(pairp(test) && al_truthy(&(xa_air_proper_list_p(test))) && symbolp(head(test)))) {
        let okind = (if al_truthy(&(allow_t)) { xa_air_l_known_opt_kind(test, env, st) } else { None });
        let rsym = (if okind.is_none() { None } else { xa_air_l_cond_ref_sym(allow_t, test, env) });
        xa_air_l_eval(
            test,
            env,
            None,
            1,
            cons(vec![sym("cond-val"), true_blk, false_blk, env, rsym, okind], kstk),
            st
        )
    } else {
        let hn0 = symbol_to_string(head(test));
        let is_alias = xa_bi_alias_p(hn0);
        let hn = (if al_truthy(&(is_alias)) { xa_bi_name(hn0) } else { hn0 });
        let args = tail(test);
        let fn_sigs = xa_air_l_st_fnsigs(st);
        if ((!al_truthy(&(is_alias))) && (hn == "and")) {
            let fx_sym = xa_air_l_cond_fixnum_and_sym(args);
            if (!fx_sym.is_none()) {
                let ref_sym = xa_air_l_cond_ref_sym(allow_t, fx_sym, env);
                xa_air_l_eval(
                    fx_sym,
                    env,
                    None,
                    1,
                    cons(vec![sym("cond-is"), "fix", ref_sym, true_blk, false_blk, env], kstk),
                    st
                )
            } else if args.is_none() {
                let st1 = xa_air_l_close_blk(xa_air_l_jump_term(true_blk, None, st), st);
                xa_air_l_cont(vec![sym("cond-done"), None, true, None, env, env], kstk, st1)
            } else if tail(args).is_none() {
                xa_air_l_eval_cond(head(args), env, true_blk, false_blk, allow_t, allow_f, kstk, st)
            } else {
                let br = xa_air_l_fresh_blk("and_", st);
                let nxt = head(br);
                let st1 = tail(br);
                xa_air_l_eval_cond(head(args), env, nxt, false_blk, true, None, cons(vec![sym("cond-and-next"), nxt, tail(args), env, true_blk, false_blk, allow_t, allow_f], kstk), st1)
            }
        } else if ((!al_truthy(&(is_alias))) && (hn == "or")) {
            if args.is_none() {
                let st1 = xa_air_l_close_blk(xa_air_l_jump_term(false_blk, None, st), st);
                xa_air_l_cont(vec![sym("cond-done"), None, None, true, env, env], kstk, st1)
            } else if tail(args).is_none() {
                xa_air_l_eval_cond(head(args), env, true_blk, false_blk, allow_t, allow_f, kstk, st)
            } else {
                let br = xa_air_l_fresh_blk("or_", st);
                let nxt = head(br);
                let st1 = tail(br);
                xa_air_l_eval_cond(head(args), env, true_blk, nxt, None, true, cons(vec![sym("cond-or-next"), nxt, tail(args), env, true_blk, false_blk, allow_t, allow_f], kstk), st1)
            }
        } else if ((!al_truthy(&(is_alias))) && (hn == "progn")) {
            xa_air_l_eval_cond_body(args, env, true_blk, false_blk, allow_t, allow_f, None, kstk, st)
        } else if ((!al_truthy(&(is_alias))) &&
            ((hn == "let") || (hn == "let*")) &&
            al_truthy(&(xa_air_l_cond_let_ok_p((hn == "let*"), args, st)))) {
            xa_air_l_eval_cond_let((hn == "let*"), args, env, true_blk, false_blk, allow_t, allow_f, kstk, st)
        } else if ((!al_truthy(&(is_alias))) && (hn == "__xa_plain_vec_p") && (xa_list_len(args) == 1)) {
            let a0 = head(args);
            let ref_sym = xa_air_l_cond_ref_sym(allow_t, a0, env);
            xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons(vec![sym("cond-plain-vec-p"), ref_sym, true_blk, false_blk, env], kstk),
                st
            )
        } else if ((!al_truthy(&(is_alias))) &&
            ((hn == "__xa_raw_f64_struct_p") || (hn == "__xa_raw_i64_struct_p")) &&
            (xa_list_len(args) == 3) &&
            al_truthy(&({
                let nf = nth(1, args);
                let tag_sym = xa_air_l_unwrap_tag_sym(nth(2, args));
                if numberp(nf) {
                    if (!f64p(nf)) {
                        if (nf >= 0) {
                            (if al_truthy(&(xa_air_l_fixnum_fits((nf + 1)))) { symbolp(tag_sym) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            let sub = (if (hn == "__xa_raw_f64_struct_p") { 120 } else { 152 });
            let a0 = head(args);
            let nf = nth(1, args);
            let tag_sym = xa_air_l_unwrap_tag_sym(nth(2, args));
            let ref_sym = xa_air_l_cond_ref_sym(allow_t, a0, env);
            xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons(vec![sym("cond-raw-struct-p"), sub, nf, tag_sym, ref_sym, true_blk, false_blk, env], kstk),
                st
            )
        } else if ((!al_truthy(&(is_alias))) && (!(al_truthy(&(xa_air_l_kw_free_p(hn, env, fn_sigs)))))) {
            xa_air_l_eval(
                test,
                env,
                None,
                1,
                cons(vec![sym("cond-val"), true_blk, false_blk, env, None, None], kstk),
                st
            )
        } else if ((hn == "not") && (xa_list_len(args) == 1)) {
            xa_air_l_eval_cond(head(args), env, false_blk, true_blk, allow_f, allow_t, cons(vec![sym("cond-swap")], kstk), st)
        } else if ((hn == "null") && (xa_list_len(args) == 1)) {
            let a0 = head(args);
            let okind = (if al_truthy(&(allow_f)) { xa_air_l_known_opt_kind(a0, env, st) } else { None });
            let rsym = (if okind.is_none() { None } else { xa_air_l_cond_ref_sym(allow_f, a0, env) });
            xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons(vec![sym("cond-null"), true_blk, false_blk, env, rsym, okind], kstk),
                st
            )
        } else if ((!xa_air_l_cmp_op(hn).is_none()) && (xa_list_len(args) == 2)) {
            let cop = xa_air_l_cmp_op(hn);
            xa_air_l_eval(
                head(args),
                env,
                None,
                1,
                cons(vec![sym("cond-cmp-l"), cop, nth(1, args), env, true_blk, false_blk], kstk),
                st
            )
        } else if ((!xa_air_l_pred_kind(hn).is_none()) && (xa_list_len(args) == 1)) {
            let pk = xa_air_l_pred_kind(hn);
            let a0 = head(args);
            let ref_sym = (if (!(pk == "number")) { xa_air_l_cond_ref_sym(allow_t, a0, env) } else { None });
            xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons(vec![sym("cond-is"), pk, ref_sym, true_blk, false_blk, env], kstk),
                st
            )
        } else {
            xa_air_l_eval(
                test,
                env,
                None,
                1,
                cons(vec![sym("cond-val"), true_blk, false_blk, env, None, None], kstk),
                st
            )
        }
    }
}

/// Lower a `progn`/`let` body in test position: earlier forms as discarded values, the final form as the condition.
/// `outer-env` is nil when the body binds nothing (its branch scopes then stand), else the scope of the `let` itself:
/// the condition's scopes and refinement mention the `let` names, so the `cond-env-exit` frame reports `outer-env`.
pub fn xa_air_l_eval_cond_body(body: Val, env: Val, true_blk: Val, false_blk: Val, allow_t: Val, allow_f: Val, outer_env: Val, kstk: Val, st: Val) -> Val {
    if body.is_none() {
        let st1 = xa_air_l_close_blk(xa_air_l_jump_term(false_blk, None, st), st);
        let oe = (if outer_env.is_none() { env } else { outer_env });
        xa_air_l_cont(vec![sym("cond-done"), None, None, true, oe, oe], kstk, st1)
    } else if tail(body).is_none() {
        xa_air_l_eval_cond(head(body), env, true_blk, false_blk, allow_t, allow_f, (if outer_env.is_none() { kstk } else { cons(vec![sym("cond-env-exit"), outer_env], kstk) }), st)
    } else {
        xa_air_l_eval(
            head(body),
            env,
            None,
            1,
            cons(vec![sym("cond-seq"), tail(body), env, true_blk, false_blk, allow_t, allow_f, outer_env], kstk),
            st
        )
    }
}

/// True for a well-formed `let`/`let*` (proper binding list, every binding parseable, no duplicate `let` names) that
/// binds no `__xa_setq`-assigned name (whose mutable slot would add block arguments to the condition's edges).
pub fn xa_air_l_cond_let_ok_p(seq_p: Val, args: Val, st: Val) -> Val {
    if pairp(args) {
        if al_truthy(&(xa_air_proper_list_p(head(args)))) {
            if al_truthy(&(xa_air_l_cond_let_binds_ok_p(head(args), xa_air_l_st_setqnames(st)))) {
                if al_truthy(&(seq_p)) {
                    seq_p
                } else {
                    (!(al_truthy(&(xa_air_err_p(xa_air_l_check_let_binds(head(args), HashMap::new()))))))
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

/// True when every binding parses and none of the bound names is in the setq name set `sq`.
pub fn xa_air_l_cond_let_binds_ok_p(bs: Val, sq: Val) -> Val {
    if bs.is_none() {
        true
    } else {
        let bn = xa_air_l_let_bind_name(head(bs));
        if (!bn.is_none()) {
            if (sq.is_none() || (xa_sb_has_p(head(bn), sq)).is_none()) {
                xa_air_l_cond_let_binds_ok_p(tail(bs), sq)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Lower a well-formed `let`/`let*` in test position: bindings evaluate exactly as in value position, then the body
/// runs in test position (`xa-air-l-eval-cond-body`) and the branch scopes revert to `env`.
pub fn xa_air_l_eval_cond_let(seq_p: Val, args: Val, env: Val, true_blk: Val, false_blk: Val, allow_t: Val, allow_f: Val, kstk: Val, st: Val) -> Val {
    let bs = head(args);
    let body = tail(args);
    if bs.is_none() {
        xa_air_l_eval_cond_body(body, env, true_blk, false_blk, allow_t, allow_f, None, kstk, st)
    } else {
        let b0 = xa_air_l_let_bind_name(head(bs));
        xa_air_l_eval(
            nth(1, b0),
            env,
            None,
            1,
            cons(
                if al_truthy(&(seq_p)) {
                    vec![
                        sym("cond-letstar-rhs"),
                        head(b0),
                        tail(bs),
                        body,
                        env,
                        true_blk,
                        false_blk,
                        allow_t,
                        allow_f,
                        env
                    ]
                } else {
                    vec![
                        sym("cond-let-rhs"),
                        head(b0),
                        tail(bs),
                        None,
                        body,
                        env,
                        true_blk,
                        false_blk,
                        allow_t,
                        allow_f
                    ]
                },
                kstk
            ),
            st
        )
    }
}

/// Emit a chain of `h.null?`/`h.eq`/`h.equal` branches testing a `case` subject against one clause's literal keys.
pub fn xa_air_l_eval_case_keys(keys: Val, subj: Val, hit_blk: Val, next_blk: Val, env: Val, kstk: Val, st: Val) -> Val {
    if keys.is_none() {
        let st1 = xa_air_l_close_blk(xa_air_l_jump_term(next_blk, None, st), st);
        xa_air_l_cont(vec![sym("case-keys-done")], kstk, st1)
    } else {
        let k = head(keys);
        let rem = tail(keys);
        let kr = (if k.is_none() { xa_air_l_emit1("c", "b1", "h.null?", vec![vec![sym("var"), subj]], st) } else { (if al_eq(k, true) { {
            let r0 = xa_air_l_emit_t(st);
            let r1 = xa_air_l_emit1(
                "c",
                "b1",
                "h.eq",
                vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
                tail(r0)
            );
            r1
        } } else { (if (numberp(k) && al_truthy(&(xa_air_l_fixnum_fits(k)))) { {
            let r0 = xa_air_l_emit_int(k, st);
            let r1 = xa_air_l_emit1(
                "c",
                "b1",
                "h.eq",
                vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
                tail(r0)
            );
            r1
        } } else { (if symbolp(k) { {
            let r0 = xa_air_l_emit_sym(symbol_to_string(k), st);
            let r1 = xa_air_l_emit1(
                "c",
                "b1",
                "h.eq",
                vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
                tail(r0)
            );
            r1
        } } else { {
            let r0 = xa_air_l_quote_eval(k, st);
            let r1 = xa_air_l_emit1(
                "c",
                "b1",
                "h.equal",
                vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
                tail(r0)
            );
            r1
        } }) }) }) });
        let cvar = head(kr);
        let st1 = tail(kr);
        if rem.is_none() {
            let st2 = xa_air_l_close_blk(xa_air_l_br_term(cvar, hit_blk, next_blk, st1), st1);
            xa_air_l_cont(vec![sym("case-keys-done")], kstk, st2)
        } else {
            let br = xa_air_l_fresh_blk("ck_", st1);
            let nk = head(br);
            let __th_1 = br;
            let __th_2 = tail(__th_1);
            let __th_3 = xa_air_l_close_blk(xa_air_l_br_term(cvar, hit_blk, nk, tail(br)), __th_2);
            let __th_4 = xa_air_l_open_blk_mut(nk, None, None, __th_3);
            xa_air_l_eval_case_keys(rem, subj, hit_blk, next_blk, env, kstk, __th_4)
        }
    }
}

/// Advance lowering through `case` clauses one by one, dispatching key tests or default/fallback `nil` arms.
pub fn xa_air_l_step_case_clause(cls: Val, subj: Val, env: Val, in_tail: Val, want_mv: Val, jblk: Val, jcnt: Val, kstk: Val, st: Val) -> Val {
    if cls.is_none() {
        let nr = xa_air_l_emit_nil(st);
        xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
    } else {
        let cl = head(cls);
        let rem = tail(cls);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            xa_air_l_cont(vec![sym("err"), "air-lower: malformed case clause"], kstk, st)
        } else {
            let hd = head(cl);
            let body = tail(cl);
            if al_truthy(&(xa_air_l_is_case_default_p(hd))) {
                xa_air_l_eval_seq(body, env, in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st)
            } else if (pairp(hd) && (!al_truthy(&(xa_air_proper_list_p(hd))))) {
                xa_air_l_cont(vec![sym("err"), "air-lower: malformed case key list"], kstk, st)
            } else {
                let keys = (if hd.is_none() { None } else { (if pairp(hd) { hd } else { vec![hd] }) });
                if keys.is_none() {
                    xa_air_l_step_case_clause(rem, subj, env, in_tail, want_mv, jblk, jcnt, kstk, st)
                } else {
                    let brh = xa_air_l_fresh_blk("chit_", st);
                    let hit_b = head(brh);
                    let brn = xa_air_l_fresh_blk("cnxt_", tail(brh));
                    let nxt_b = head(brn);
                    let st1 = tail(brn);
                    xa_air_l_eval_case_keys(keys, subj, hit_b, nxt_b, env, cons(
                        vec![sym("case-after-keys"), hit_b, nxt_b, body, rem, subj, env, in_tail, want_mv, jblk, jcnt],
                        kstk
                    ), st1)
                }
            }
        }
    }
}

/// Advance lowering through `cond` clauses, handling default clauses, 1-element value-returning tests,
/// and guarded test/body arms.
pub fn xa_air_l_step_cond_clause(cls: Val, env: Val, in_tail: Val, want_mv: Val, jblk: Val, jcnt: Val, kstk: Val, st: Val) -> Val {
    if cls.is_none() {
        let nr = xa_air_l_emit_nil(st);
        xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
    } else {
        let cl = head(cls);
        let rem = tail(cls);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            xa_air_l_cont(vec![sym("err"), "air-lower: malformed cond clause"], kstk, st)
        } else {
            let tst = head(cl);
            let body = tail(cl);
            if al_truthy(&(xa_air_l_is_cond_default_p(tst, env, xa_air_l_st_fnsigs(st)))) {
                if body.is_none() {
                    let tr = xa_air_l_emit_t(st);
                    xa_air_l_return(vec![sym("ok"), head(tr)], in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(tr))
                } else {
                    xa_air_l_eval_seq(body, env, in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st)
                }
            } else if ((!body.is_none()) && (numberp(tst) || stringp(tst))) {
                xa_air_l_eval_seq(body, env, in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st)
            } else if body.is_none() {
                xa_air_l_eval(
                    tst,
                    env,
                    None,
                    1,
                    cons(vec![sym("cond-1test"), rem, env, in_tail, want_mv, jblk, jcnt], kstk),
                    st
                )
            } else {
                let brt = xa_air_l_fresh_blk("cth_", st);
                let thn_b = head(brt);
                let bre = xa_air_l_fresh_blk("cel_", tail(brt));
                let els_b = head(bre);
                let st1 = tail(bre);
                xa_air_l_eval_cond(tst, env, thn_b, els_b, true, true, cons(vec![sym("cond-after-test"), thn_b, els_b, body, rem, env, in_tail, want_mv, jblk, jcnt], kstk), st1)
            }
        }
    }
}

/// Return t when `rt-name` is one of the 13 scalar FFI builtins lowered inline to AIR-L.
pub fn xa_air_l_ffi_inline_p(rt_name: Val) -> Val {
    (
        (rt_name == "rt_ffi_ptr_add") ||
        (
            (rt_name == "rt_ffi_read_i64") ||
            (
                (rt_name == "rt_ffi_read_i64_fx") ||
                (
                    (rt_name == "rt_ffi_write_i64") ||
                    (
                        (rt_name == "rt_ffi_read_i32") ||
                        (
                            (rt_name == "rt_ffi_read_u32") ||
                            (
                                (rt_name == "rt_ffi_write_i32") ||
                                (
                                    (rt_name == "rt_ffi_read_u8") ||
                                    (
                                        (rt_name == "rt_ffi_write_u8") ||
                                        (
                                            (rt_name == "rt_ffi_read_u32_be") ||
                                            (
                                                (rt_name == "rt_ffi_write_u32_be") ||
                                                ((rt_name == "rt_ffi_read_u64_be") || (rt_name == "rt_ffi_write_u64_be"))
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

/// Shared helper: convert the fixnum-sum result `(sum . st)` from `xa-air-l-emit-ffi-addr-guard` into a
/// cap-ffi-tagged raw foreign pointer; returns `(ptr-var . st)` for the open fast block.
pub fn xa_air_l_emit_ffi_addr_ptr(gr: Val) -> Val {
    let addr = xa_air_l_emit1(
        "ffa",
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(gr)], vec![sym("imm-i"), 3]],
        tail(gr)
    );
    xa_air_l_emit1_attrs(
        "ffp",
        "ptr",
        "l.i64.to.ptr",
        vec![vec![sym("var"), head(addr)]],
        vec![vec!["cap", "ffi"]],
        tail(addr)
    )
}

/// Shared helper: from `(sum wp wo st)` produced by `xa-air-l-emit-ffi-addr-guard`, emit base `ptr`
/// (`(l.i64.to.ptr (l.shr wp 3))`) and signed byte offset `(l.sar wo 3)` returning `(list ptr off st)`.
// local
fn xa_air_l_emit_ffi_base_off(wp: Val, wo: Val, st: Val) -> Val {
    let base = xa_air_l_emit1("ffb", "i64", "l.shr", vec![vec![sym("var"), wp], vec![sym("imm-i"), 3]], st);
    let ptr = xa_air_l_emit1_attrs(
        "ffp",
        "ptr",
        "l.i64.to.ptr",
        vec![vec![sym("var"), head(base)]],
        vec![vec!["cap", "ffi"]],
        tail(base)
    );
    let off = xa_air_l_emit1("ffo", "i64", "l.sar", vec![vec![sym("var"), wo], vec![sym("imm-i"), 3]], tail(ptr));
    vec![head(ptr), head(off), tail(off)]
}

/// Guard inline scalar FFI base pointer and offset as fixnums with `wp > 0` and non-wrapping sum; branch to
/// `b-cold` on any edge case and leave the fast block open returning `(list sum wp wo st)`.
pub fn xa_air_l_emit_ffi_addr_guard(pv: Val, offv: Val, allow_zero_sum_p: Val, b_cold: Val, st: Val) -> Val {
    let wpr = xa_air_l_emit1("fpw", "i64", "l.val.bits", vec![vec![sym("var"), pv]], st);
    let wp = head(wpr);
    let ptg = xa_air_l_emit1("fpt", "i64", "l.and", vec![vec![sym("var"), wp], vec![sym("imm-i"), 7]], tail(wpr));
    let pfix = xa_air_l_emit1(
        "fpf",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(ptg)], vec![sym("imm-i"), 0]],
        tail(ptg)
    );
    let bp1 = xa_air_l_fresh_blk("ffp_", tail(pfix));
    let st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(pfix)],
                vec![sym("blk-ref"), head(bp1), None],
                vec![sym("blk-ref"), b_cold, None]
            ],
            None,
            None
        ),
        tail(bp1)
    );
    let st1o = xa_air_l_open_blk(head(bp1), None, None, st1);
    let ppos = xa_air_l_emit1("fpp", "b1", "l.gt", vec![vec![sym("var"), wp], vec![sym("imm-i"), 0]], st1o);
    let bp2 = xa_air_l_fresh_blk("ffo_", tail(ppos));
    let st2 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(ppos)],
                vec![sym("blk-ref"), head(bp2), None],
                vec![sym("blk-ref"), b_cold, None]
            ],
            None,
            None
        ),
        tail(bp2)
    );
    let st2o = xa_air_l_open_blk(head(bp2), None, None, st2);
    let wor = xa_air_l_emit1("fow", "i64", "l.val.bits", vec![vec![sym("var"), offv]], st2o);
    let wo = head(wor);
    let otg = xa_air_l_emit1("fot", "i64", "l.and", vec![vec![sym("var"), wo], vec![sym("imm-i"), 7]], tail(wor));
    let ofix = xa_air_l_emit1(
        "fof",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(otg)], vec![sym("imm-i"), 0]],
        tail(otg)
    );
    let bp3 = xa_air_l_fresh_blk("ffs_", tail(ofix));
    let st3 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(ofix)],
                vec![sym("blk-ref"), head(bp3), None],
                vec![sym("blk-ref"), b_cold, None]
            ],
            None,
            None
        ),
        tail(bp3)
    );
    let st3o = xa_air_l_open_blk(head(bp3), None, None, st3);
    let sumr = xa_air_l_emit1("fsu", "i64", "l.add", vec![vec![sym("var"), wp], vec![sym("var"), wo]], st3o);
    let sum_2 = head(sumr);
    let sok = xa_air_l_emit1(
        "fsk",
        "b1",
        (if al_truthy(&(allow_zero_sum_p)) { "l.ge" } else { "l.gt" }),
        vec![vec![sym("var"), sum_2], vec![sym("imm-i"), 0]],
        tail(sumr)
    );
    let bfast = xa_air_l_fresh_blk("fff_", tail(sok));
    let st4 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(sok)],
                vec![sym("blk-ref"), head(bfast), None],
                vec![sym("blk-ref"), b_cold, None]
            ],
            None,
            None
        ),
        tail(bfast)
    );
    vec![sum_2, wp, wo, xa_air_l_open_blk(head(bfast), None, None, st4)]
}

/// Guard an inline FFI write value as a fixnum (and in `[0..255]` when `u8-p` is true), branching to
/// `b-cold` on failure and returning `(wv . st)` in the open fast block.
pub fn xa_air_l_emit_ffi_val_guard(vv: Val, u8_p: Val, b_cold: Val, st: Val) -> Val {
    let wvr = xa_air_l_emit1("fvw", "i64", "l.val.bits", vec![vec![sym("var"), vv]], st);
    let wv = head(wvr);
    let vtg = xa_air_l_emit1("fvt", "i64", "l.and", vec![vec![sym("var"), wv], vec![sym("imm-i"), 7]], tail(wvr));
    let vfix = xa_air_l_emit1(
        "fvf",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(vtg)], vec![sym("imm-i"), 0]],
        tail(vtg)
    );
    let bv1 = xa_air_l_fresh_blk("ffv_", tail(vfix));
    let st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(vfix)],
                vec![sym("blk-ref"), head(bv1), None],
                vec![sym("blk-ref"), b_cold, None]
            ],
            None,
            None
        ),
        tail(bv1)
    );
    let st1o = xa_air_l_open_blk(head(bv1), None, None, st1);
    if u8_p.is_none() {
        cons(wv, st1o)
    } else {
        let vok = xa_air_l_emit1("fvu", "b1", "l.ule", vec![vec![sym("var"), wv], vec![sym("imm-i"), 2040]], st1o);
        let bv2 = xa_air_l_fresh_blk("ffb_", tail(vok));
        let st2 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), head(vok)],
                    vec![sym("blk-ref"), head(bv2), None],
                    vec![sym("blk-ref"), b_cold, None]
                ],
                None,
                None
            ),
            tail(bv2)
        );
        cons(wv, xa_air_l_open_blk(head(bv2), None, None, st2))
    }
}

/// Emit the cold `call.rt` fallback block for an inline scalar FFI op and open `b-join` with its `val` result.
pub fn xa_air_l_emit_ffi_cold_join(rt_name: Val, vnames: Val, b_cold: Val, b_join: Val, st: Val) -> Val {
    let stc = xa_air_l_open_blk(b_cold, None, vec!["cold"], st);
    let cargs = cons(vec![sym("imm-sym"), rt_name], xa_air_l_map_vars(vnames, None));
    let cr = xa_air_l_emit1_attrs("ffc", "val", "call.rt", cargs, vec![vec!["cap", "ffi"]], stc);
    let st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(cr)]]]],
            None,
            None
        ),
        tail(cr)
    );
    let resr = xa_air_l_fresh_val("ffr_", st1);
    cons(head(resr), xa_air_l_open_blk(b_join, vec![vec![head(resr), "val", None]], None, tail(resr)))
}

/// Lower 32-bit scalar FFI ops (`rt_ffi_read_i32`, `rt_ffi_read_u32`, `rt_ffi_read_u32_be`, `rt_ffi_write_i32`, `rt_ffi_write_u32_be`) to inline AIR-L.
// local
fn xa_air_l_emit_ffi_i32(rt_name: Val, pv: Val, offv: Val, vnames: Val, b_cold: Val, b_join: Val, st0: Val) -> Val {
    if ((rt_name == "rt_ffi_write_i32") || (rt_name == "rt_ffi_write_u32_be")) {
        let be_p = (rt_name == "rt_ffi_write_u32_be");
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), None, b_cold, nth(3, gr));
        let iv = xa_air_l_emit1(
            "ffi",
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(vr)], vec![sym("imm-i"), 3]],
            tail(vr)
        );
        let ok = if al_truthy(&(be_p)) {
            xa_air_l_emit1(
                "ffq",
                "b1",
                "l.ule",
                vec![vec![sym("var"), head(iv)], vec![sym("imm-i"), 4294967295]],
                tail(iv)
            )
        } else {
            {
                let adj = xa_air_l_emit1(
                    "ffa",
                    "i64",
                    "l.add",
                    vec![vec![sym("var"), head(iv)], vec![sym("imm-i"), 2147483648]],
                    tail(iv)
                );
                xa_air_l_emit1(
                    "ffq",
                    "b1",
                    "l.ule",
                    vec![vec![sym("var"), head(adj)], vec![sym("imm-i"), 6442450943]],
                    tail(adj)
                )
            }
        };
        let bok = xa_air_l_fresh_blk("ffok_", tail(ok));
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), head(ok)],
                    vec![sym("blk-ref"), head(bok), None],
                    vec![sym("blk-ref"), b_cold, None]
                ],
                None,
                None
            ),
            tail(bok)
        );
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), xa_air_l_open_blk(head(bok), None, None, st1));
        let wv0 = xa_air_l_emit1(
            "ffw",
            "i32",
            "l.trunc",
            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), head(iv)]],
            nth(2, bo)
        );
        let wv = if al_truthy(&(be_p)) {
            xa_air_l_emit1("ffbs", "i32", "l.bswap", vec![vec![sym("var"), head(wv0)]], tail(wv0))
        } else {
            wv0
        };
        let sts = xa_air_l_emit_0(
            "l.storex",
            vec![
                vec![sym("imm-type"), "i32"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0],
                vec![sym("var"), head(wv)]
            ],
            tail(wv)
        );
        let nr = xa_air_l_emit_nil(sts);
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(nr)]]]],
                None,
                None
            ),
            tail(nr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    } else {
        let be_p = (rt_name == "rt_ffi_read_u32_be");
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr));
        let wr0 = xa_air_l_emit1(
            "ffw",
            "i32",
            "l.loadx",
            vec![
                vec![sym("imm-type"), "i32"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0]
            ],
            nth(2, bo)
        );
        let wr = if al_truthy(&(be_p)) {
            xa_air_l_emit1("ffbs", "i32", "l.bswap", vec![vec![sym("var"), head(wr0)]], tail(wr0))
        } else {
            wr0
        };
        let exop = (if (rt_name == "rt_ffi_read_i32") { "l.sext" } else { "l.zext" });
        let xr = xa_air_l_emit1(
            "ffz",
            "i64",
            exop,
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(wr)]],
            tail(wr)
        );
        let sh = xa_air_l_emit1(
            "ffh",
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(xr)], vec![sym("imm-i"), 3]],
            tail(xr)
        );
        let fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sh)]],
            vec![vec!["tag0", true]],
            tail(sh)
        );
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(fwr)]]]],
                None,
                None
            ),
            tail(fwr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    }
}

/// Lower big-endian 64-bit unsigned FFI ops (`rt_ffi_read_u64_be`, `rt_ffi_write_u64_be`) to inline AIR-L with `l.bswap`.
// local
fn xa_air_l_emit_ffi_u64_be(rt_name: Val, pv: Val, offv: Val, vnames: Val, b_cold: Val, b_join: Val, st0: Val) -> Val {
    if (rt_name == "rt_ffi_write_u64_be") {
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), None, b_cold, nth(3, gr));
        let ok = xa_air_l_emit1(
            "ffq",
            "b1",
            "l.ge",
            vec![vec![sym("var"), head(vr)], vec![sym("imm-i"), 0]],
            tail(vr)
        );
        let bok = xa_air_l_fresh_blk("ffok_", tail(ok));
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), head(ok)],
                    vec![sym("blk-ref"), head(bok), None],
                    vec![sym("blk-ref"), b_cold, None]
                ],
                None,
                None
            ),
            tail(bok)
        );
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), xa_air_l_open_blk(head(bok), None, None, st1));
        let iv = xa_air_l_emit1(
            "ffi",
            "i64",
            "l.shr",
            vec![vec![sym("var"), head(vr)], vec![sym("imm-i"), 3]],
            nth(2, bo)
        );
        let sw = xa_air_l_emit1("ffbs", "i64", "l.bswap", vec![vec![sym("var"), head(iv)]], tail(iv));
        let sts = xa_air_l_emit_0(
            "l.storex",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0],
                vec![sym("var"), head(sw)]
            ],
            tail(sw)
        );
        let nr = xa_air_l_emit_nil(sts);
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(nr)]]]],
                None,
                None
            ),
            tail(nr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    } else {
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr));
        let raw0 = xa_air_l_emit1(
            "ffv",
            "i64",
            "l.loadx",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0]
            ],
            nth(2, bo)
        );
        let raw = xa_air_l_emit1("ffbs", "i64", "l.bswap", vec![vec![sym("var"), head(raw0)]], tail(raw0));
        let fits = xa_air_l_emit1(
            "ffq",
            "b1",
            "l.ult",
            vec![vec![sym("var"), head(raw)], vec![sym("imm-i"), 1152921504606846976]],
            tail(raw)
        );
        let bok = xa_air_l_fresh_blk("ffok_", tail(fits));
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), head(fits)],
                    vec![sym("blk-ref"), head(bok), None],
                    vec![sym("blk-ref"), b_cold, None]
                ],
                None,
                None
            ),
            tail(bok)
        );
        let sh = xa_air_l_emit1(
            "ffh",
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(raw)], vec![sym("imm-i"), 3]],
            xa_air_l_open_blk(head(bok), None, None, st1)
        );
        let fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sh)]],
            vec![vec!["tag0", true]],
            tail(sh)
        );
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(fwr)]]]],
                None,
                None
            ),
            tail(fwr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    }
}

/// Lower scalar integer FFI builtins (`ffi-ptr-add`, `ffi-read/write-i64`, `ffi-read-i64-fx`, `ffi-read/write-i32/u32`, `ffi-read/write-u32/u64-be`, `ffi-read/write-u8`) to inline AIR-L fast paths,
/// using `call.rt rt_ffi_*` on edge cases and, for memory accesses, in a Tier-1 sandbox (its entry gate refuses).
pub fn xa_air_l_emit_ffi_scalar(rt_name: Val, vnames: Val, st: Val) -> Val {
    let bc = xa_air_l_fresh_blk("ffcl_", st);
    let bj = xa_air_l_fresh_blk("ffjn_", tail(bc));
    let b_cold = head(bc);
    let b_join = head(bj);
    let st0 = (if (rt_name == "rt_ffi_ptr_add") { tail(bj) } else { xa_air_l_emit_sb2_br(b_cold, tail(bj)) });
    let pv = nth(0, vnames);
    let offv = nth(1, vnames);
    if ((rt_name == "rt_ffi_read_i32") ||
        (rt_name == "rt_ffi_read_u32") ||
        (rt_name == "rt_ffi_write_i32") ||
        (rt_name == "rt_ffi_read_u32_be") ||
        (rt_name == "rt_ffi_write_u32_be")) {
        xa_air_l_emit_ffi_i32(rt_name, pv, offv, vnames, b_cold, b_join, st0)
    } else if ((rt_name == "rt_ffi_read_u64_be") || (rt_name == "rt_ffi_write_u64_be")) {
        xa_air_l_emit_ffi_u64_be(rt_name, pv, offv, vnames, b_cold, b_join, st0)
    } else if (rt_name == "rt_ffi_ptr_add") {
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, true, b_cold, st0);
        let fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(gr)]],
            vec![vec!["tag0", true]],
            nth(3, gr)
        );
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(fwr)]]]],
                None,
                None
            ),
            tail(fwr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    } else if ((rt_name == "rt_ffi_read_i64") || (rt_name == "rt_ffi_read_i64_fx")) {
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr));
        let raw = xa_air_l_emit1(
            "ffv",
            "i64",
            "l.loadx",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0]
            ],
            nth(2, bo)
        );
        let sh = xa_air_l_emit1(
            "ffh",
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(raw)], vec![sym("imm-i"), 3]],
            tail(raw)
        );
        let chk = xa_air_l_emit1(
            "ffk",
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(sh)], vec![sym("imm-i"), 3]],
            tail(sh)
        );
        let fits = xa_air_l_emit1(
            "ffq",
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(chk)], vec![sym("var"), head(raw)]],
            tail(chk)
        );
        let bok = xa_air_l_fresh_blk("ffok_", tail(fits));
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), head(fits)],
                    vec![sym("blk-ref"), head(bok), None],
                    vec![sym("blk-ref"), b_cold, None]
                ],
                None,
                None
            ),
            tail(bok)
        );
        let fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sh)]],
            vec![vec!["tag0", true]],
            xa_air_l_open_blk(head(bok), None, None, st1)
        );
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(fwr)]]]],
                None,
                None
            ),
            tail(fwr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    } else if (rt_name == "rt_ffi_write_i64") {
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), None, b_cold, nth(3, gr));
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), tail(vr));
        let iv = xa_air_l_emit1(
            "ffi",
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(vr)], vec![sym("imm-i"), 3]],
            nth(2, bo)
        );
        let sts = xa_air_l_emit_0(
            "l.storex",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0],
                vec![sym("var"), head(iv)]
            ],
            tail(iv)
        );
        let nr = xa_air_l_emit_nil(sts);
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(nr)]]]],
                None,
                None
            ),
            tail(nr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    } else if (rt_name == "rt_ffi_read_u8") {
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr));
        let br = xa_air_l_emit1(
            "ffb",
            "i8",
            "l.loadx",
            vec![
                vec![sym("imm-type"), "i8"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0]
            ],
            nth(2, bo)
        );
        let zr = xa_air_l_emit1(
            "ffz",
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(br)]],
            tail(br)
        );
        let sh = xa_air_l_emit1(
            "ffh",
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(zr)], vec![sym("imm-i"), 3]],
            tail(zr)
        );
        let fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sh)]],
            vec![vec!["tag0", true]],
            tail(sh)
        );
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(fwr)]]]],
                None,
                None
            ),
            tail(fwr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    } else {
        let gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0);
        let vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), true, b_cold, nth(3, gr));
        let bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), tail(vr));
        let iv = xa_air_l_emit1(
            "ffi",
            "i64",
            "l.shr",
            vec![vec![sym("var"), head(vr)], vec![sym("imm-i"), 3]],
            nth(2, bo)
        );
        let bv = xa_air_l_emit1(
            "ffb",
            "i8",
            "l.trunc",
            vec![vec![sym("imm-type"), "i8"], vec![sym("var"), head(iv)]],
            tail(iv)
        );
        let sts = xa_air_l_emit_0(
            "l.storex",
            vec![
                vec![sym("imm-type"), "i8"],
                vec![sym("var"), nth(0, bo)],
                vec![sym("var"), nth(1, bo)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 0],
                vec![sym("var"), head(bv)]
            ],
            tail(bv)
        );
        let nr = xa_air_l_emit_nil(sts);
        let stf = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), b_join, vec![vec![sym("var"), head(nr)]]]],
                None,
                None
            ),
            tail(nr)
        );
        xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    }
}

/// Finish basic primitives or pass all produced values to the continuation.
// local
fn xa_air_l_finish_args_simple(tag: Val, data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    if al_eq(tag, sym("values")) {
        let in_tail = nth(0, data);
        let want_mv = nth(1, data);
        xa_air_l_return(vec![sym("mv"), vnames], in_tail, want_mv, kstk, st)
    } else if al_eq(tag, sym("prim-h")) {
        let op = nth(0, data);
        let r = xa_air_l_emit1("v", "val", op, xa_air_l_map_vars(vnames, None), st);
        let st1 = if (op == "h.vec.new") {
            xa_vlin_sv_put_vs(head(r), 104, xa_list_len(vnames), tail(r))
        } else {
            tail(r)
        };
        xa_air_l_return(vec![sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, st1)
    } else if al_eq(tag, sym("prim-pair2")) {
        let r1 = xa_air_l_emit1("v", "val", nth(0, data), vec![vec![sym("var"), head(vnames)]], st);
        let r2 = xa_air_l_emit1("v", "val", nth(1, data), vec![vec![sym("var"), head(r1)]], tail(r1));
        xa_air_l_return(vec![sym("ok"), head(r2)], nth(2, data), nth(3, data), kstk, tail(r2))
    } else if al_eq(tag, sym("prim-null")) {
        let rc = xa_air_l_emit1("c", "b1", "h.null?", vec![vec![sym("var"), head(vnames)]], st);
        let rb = xa_air_l_b1_to_val(head(rc), tail(rc));
        xa_air_l_return(vec![sym("ok"), head(rb)], nth(0, data), nth(1, data), kstk, tail(rb))
    } else if al_eq(tag, sym("prim-is")) {
        let rc = xa_air_l_emit1(
            "c",
            "b1",
            "h.is",
            vec![vec![sym("imm-kind"), nth(0, data)], vec![sym("var"), head(vnames)]],
            st
        );
        let rb = xa_air_l_b1_to_val(head(rc), tail(rc));
        xa_air_l_return(vec![sym("ok"), head(rb)], nth(1, data), nth(2, data), kstk, tail(rb))
    } else if al_eq(tag, sym("val-cmp")) {
        let rc = xa_air_l_emit1("c", "b1", nth(0, data), xa_air_l_map_vars(vnames, None), st);
        let rb = xa_air_l_b1_to_val(head(rc), tail(rc));
        xa_air_l_return(vec![sym("ok"), head(rb)], nth(1, data), nth(2, data), kstk, tail(rb))
    } else {
        None
    }
}

/// Arithmetic primitive completion for finished call arguments, folding empty and singleton argument lists.
// local
fn xa_air_l_finish_args_arith(tag: Val, data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    if al_eq(tag, sym("prim-add")) {
        if vnames.is_none() {
            let r = xa_air_l_emit_int(0, st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        } else if tail(vnames).is_none() {
            let rz = xa_air_l_emit_int(0, st);
            let r = xa_air_l_emit1(
                "v",
                "val",
                "h.add",
                vec![vec![sym("var"), head(vnames)], vec![sym("var"), head(rz)]],
                tail(rz)
            );
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        } else {
            let r = xa_air_l_fold_arith("h.add", vnames, st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        }
    } else if al_eq(tag, sym("prim-sub")) {
        if tail(vnames).is_none() {
            let rz = xa_air_l_emit_int(0, st);
            let r = xa_air_l_emit1(
                "v",
                "val",
                "h.sub",
                vec![vec![sym("var"), head(rz)], vec![sym("var"), head(vnames)]],
                tail(rz)
            );
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        } else {
            let r = xa_air_l_fold_arith("h.sub", vnames, st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        }
    } else if al_eq(tag, sym("prim-mul")) {
        if vnames.is_none() {
            let r = xa_air_l_emit_int(1, st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        } else if tail(vnames).is_none() {
            let ro = xa_air_l_emit_int(1, st);
            let r = xa_air_l_emit1(
                "v",
                "val",
                "h.mul",
                vec![vec![sym("var"), head(vnames)], vec![sym("var"), head(ro)]],
                tail(ro)
            );
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        } else {
            let r = xa_air_l_fold_arith("h.mul", vnames, st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        }
    } else if al_eq(tag, sym("prim-div")) {
        let r = xa_air_l_fold_binop_loop("h.div", head(vnames), tail(vnames), st);
        xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    } else if al_eq(tag, sym("prim-fxsub")) {
        if tail(vnames).is_none() {
            let rz = xa_air_l_emit_int(0, st);
            let r = xa_air_l_emit1(
                "v",
                "val",
                "h.fx.sub",
                vec![vec![sym("var"), head(rz)], vec![sym("var"), head(vnames)]],
                tail(rz)
            );
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        } else {
            let r = xa_air_l_emit1("v", "val", "h.fx.sub", xa_air_l_map_vars(vnames, None), st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        }
    } else {
        None
    }
}

/// Collection primitive completion for finished call arguments, building lists, strings, and maps.
// local
fn xa_air_l_finish_args_coll(tag: Val, data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    if al_eq(tag, sym("prim-list")) {
        if vnames.is_none() {
            let rn = xa_air_l_emit_nil(st);
            xa_air_l_return(vec![sym("ok"), head(rn)], nth(0, data), nth(1, data), kstk, tail(rn))
        } else {
            let rn = xa_air_l_emit_nil(st);
            let rl = xa_air_l_build_list_loop(reverse(vnames), head(rn), tail(rn));
            xa_air_l_return(vec![sym("ok"), head(rl)], nth(0, data), nth(1, data), kstk, tail(rl))
        }
    } else if al_eq(tag, sym("prim-cat")) {
        if vnames.is_none() {
            let r = xa_air_l_emit_str_const("", st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        } else if tail(vnames).is_none() {
            let re = xa_air_l_emit_str_const("", st);
            let rc = xa_air_l_emit1(
                "s",
                "val",
                "h.str.cat",
                vec![vec![sym("var"), head(vnames)], vec![sym("var"), head(re)]],
                tail(re)
            );
            xa_air_l_return(vec![sym("ok"), head(rc)], nth(0, data), nth(1, data), kstk, tail(rc))
        } else {
            let r = xa_air_l_emit1("v", "val", "h.str.cat", xa_air_l_map_vars(vnames, None), st);
            xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        }
    } else if al_eq(tag, sym("prim-map")) {
        let rm = xa_air_l_emit1("m", "val", "call.rt", vec![vec![sym("imm-sym"), "rt_b_make_map"]], st);
        let rp = xa_air_l_build_map_loop(vnames, head(rm), tail(rm));
        xa_air_l_return(vec![sym("ok"), head(rp)], nth(0, data), nth(1, data), kstk, tail(rp))
    } else {
        None
    }
}

/// Foreign and external call completion for finished call arguments, including error traps.
// local
fn xa_air_l_finish_args_ffi_ext(tag: Val, data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    if al_eq(tag, sym("prim-ffi-null-ptr")) {
        let r = xa_air_l_emit_int(0, st);
        xa_air_l_return(vec![sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    } else if al_eq(tag, sym("prim-ffi-ptr-null-p")) {
        let rz = xa_air_l_emit_int(0, st);
        let rc = xa_air_l_emit1(
            "c",
            "b1",
            "h.eq",
            vec![vec![sym("var"), head(vnames)], vec![sym("var"), head(rz)]],
            tail(rz)
        );
        let rb = xa_air_l_b1_to_val(head(rc), tail(rc));
        xa_air_l_return(vec![sym("ok"), head(rb)], nth(0, data), nth(1, data), kstk, tail(rb))
    } else if al_eq(tag, sym("call-ext")) {
        let csym = nth(0, data);
        let params = nth(1, data);
        let rty = nth(2, data);
        let in_tail = nth(3, data);
        let want_mv = nth(4, data);
        let st0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(st, 512));
        let mr = xa_air_l_ext_marshal_args(vnames, params, None, 0, st0);
        let raw_ops = nth(0, mr);
        let cstr_cnt = nth(1, mr);
        let st1 = nth(2, mr);
        let cargs = cons(vec![sym("imm-sym"), csym], cons(vec![sym("imm-i"), 0], raw_ops));
        let attrs = vec![vec!["cap", "ffi"]];
        let cr = xa_air_l_ext_emit_call(rty, cargs, attrs, st1);
        let raw_ret = head(cr);
        let st2 = xa_air_l_ext_emit_cleanups(cstr_cnt, tail(cr));
        let ur = xa_air_l_ext_unmarshal_ret(rty, raw_ret, st2);
        xa_air_l_return(vec![sym("ok"), head(ur)], in_tail, want_mv, kstk, tail(ur))
    } else if al_eq(tag, sym("prim-error")) {
        if vnames.is_none() {
            let rm = xa_air_l_emit_str_const("error", st);
            let st1 = xa_air_l_close_blk(
                xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "user"], vec![sym("var"), head(rm)]], None, None),
                tail(rm)
            );
            xa_air_l_cont(vec![sym("term")], kstk, st1)
        } else {
            let st1 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "trap",
                    cons(vec![sym("imm-sym"), "user"], xa_air_l_map_vars(vnames, None)),
                    None,
                    None
                ),
                st
            );
            xa_air_l_cont(vec![sym("term")], kstk, st1)
        }
    } else {
        None
    }
}

/// Raw struct and element reference completion for finished call arguments, using checked or known offsets.
// local
fn xa_air_l_finish_args_raw(tag: Val, data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    if al_eq(tag, sym("raw-f64-struct")) {
        let r = xa_air_l_emit_raw_f64_struct(nth(0, data), vnames, st);
        xa_air_l_return(vec![sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
    } else if al_eq(tag, sym("raw-i64-struct")) {
        let r = xa_air_l_emit_raw_i64_struct(nth(0, data), vnames, st);
        xa_air_l_return(vec![sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
    } else if al_eq(tag, sym("raw-f64-ref")) {
        let ci = nth(0, data);
        if numberp(ci) {
            let r = if al_truthy(&(nth(3, data))) {
                xa_air_l_emit_raw_known_f64_ref(nth(0, vnames), ci, st)
            } else {
                xa_air_l_emit_raw_checked_ref(120, nth(0, vnames), ci, st)
            };
            xa_air_l_return(vec![sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
        } else {
            let r = xa_air_l_emit1(
                "rr",
                "val",
                "call.rt",
                cons(vec![sym("imm-sym"), "rt_b_vec_ref"], xa_air_l_map_vars(vnames, None)),
                st
            );
            xa_air_l_return(vec![sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
        }
    } else if al_eq(tag, sym("raw-i64-ref")) {
        let ci = nth(0, data);
        if numberp(ci) {
            let r = if al_truthy(&(nth(3, data))) {
                xa_air_l_emit_raw_known_i64_ref(nth(0, vnames), ci, st)
            } else {
                xa_air_l_emit_raw_checked_ref(152, nth(0, vnames), ci, st)
            };
            xa_air_l_return(vec![sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
        } else {
            let r = xa_air_l_emit1(
                "rr",
                "val",
                "call.rt",
                cons(vec![sym("imm-sym"), "rt_b_vec_ref"], xa_air_l_map_vars(vnames, None)),
                st
            );
            xa_air_l_return(vec![sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
        }
    } else {
        None
    }
}

/// True when `rt-name` is a provably non-allocating `ext-bytes` or `mut-bytes` runtime leaf eligible for `(attr nogc t)`.
// local
fn xa_air_l_ext_bytes_nogc_rt_p(rt_name: Val) -> Val {
    (
        (rt_name == "rt_ext_bytes_len") ||
        (
            (rt_name == "rt_ext_bytes_u8_at") ||
            (
                (rt_name == "rt_ext_bytes_u16_at") ||
                (
                    (rt_name == "rt_ext_bytes_u32_at") ||
                    (
                        (rt_name == "rt_ext_bytes_eq") ||
                        (
                            (rt_name == "rt_ext_bytes_eq_str_at") ||
                            (
                                (rt_name == "rt_ext_bytes_cmp_str_range") ||
                                (
                                    (rt_name == "rt_ext_bytes_crc32c") ||
                                    (
                                        (rt_name == "rt_mut_bytes_len") ||
                                        (
                                            (rt_name == "rt_mut_bytes_u8_at") ||
                                            (
                                                (rt_name == "rt_mut_bytes_u16_at") ||
                                                (
                                                    (rt_name == "rt_mut_bytes_u32_at") ||
                                                    (
                                                        (rt_name == "rt_mut_bytes_set_u8") ||
                                                        (
                                                            (rt_name == "rt_mut_bytes_set_u16") ||
                                                            (
                                                                (rt_name == "rt_mut_bytes_set_u32") ||
                                                                (
                                                                    (rt_name == "rt_mut_bytes_set_i64") ||
                                                                    (
                                                                        (rt_name == "rt_mut_bytes_fill") ||
                                                                        (
                                                                            (rt_name == "rt_mut_bytes_copy_from") ||
                                                                            (
                                                                                (rt_name == "rt_mut_bytes_swizzle4") ||
                                                                                (
                                                                                    (rt_name == "rt_mut_bytes_color_conv") ||
                                                                                    ((rt_name == "rt_mut_bytes_png_unfilter") || (rt_name == "rt_mut_bytes_yuv420_to_rgba"))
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

/// Runtime call completion for finished call arguments, choosing tail, multi-value, FFI, and plain call emission.
// local
fn xa_air_l_finish_args_call_rt(data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    let rt_name = nth(0, data);
    let cap = nth(1, data);
    let in_tail = nth(2, data);
    let want_mv = nth(3, data);
    let xattrs0 = xa_air_l_nth_or_nil(data, 4);
    let xattrs = if al_truthy(&(xa_air_l_ext_bytes_nogc_rt_p(rt_name))) {
        cons(vec!["nogc", true], xattrs0)
    } else {
        xattrs0
    };
    let attrs = (if cap.is_none() { xattrs } else { cons(vec!["cap", cap], xattrs) });
    let st1 = (if cap.is_none() { st } else { xa_air_l_st_add_cap(st, xa_air_cap_bit(cap)) });
    let mv_rt_p = (
        (rt_name == "rt_b_apply") ||
        ((rt_name == "rt_b_funcall") || (rt_name == "rt_ffi_f64_dot_norm_ptr"))
    );
    let rcnt = xa_air_l_st_retcnt(st1);
    let eff_mv0 = if (al_truthy(&(in_tail)) && (xa_air_l_retcnt_capacity(rcnt) > want_mv)) {
        xa_air_l_retcnt_capacity(rcnt)
    } else {
        want_mv
    };
    let eff_mv = (if ((rt_name == "rt_ffi_f64_dot_norm_ptr") && (eff_mv0 < 2)) { 2 } else { eff_mv0 });
    let call_args = cons(vec![sym("imm-sym"), rt_name], xa_air_l_map_vars(vnames, None));
    let tg = xa_air_l_tail_retguard_kind(st1);
    let tg_ok = (tg.is_none() || stringp(tg));
    if ((rt_name == "rt_ffi_ext_bytes_wrap") &&
        al_truthy(&(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st1))))) {
        xa_air_l_cont(vec![sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"], kstk, st1)
    } else if ((rt_name == "rt_b_funcall") && pairp(vnames) && (xa_list_len(tail(vnames)) > 1030)) {
        xa_air_l_cont(vec![sym("err"), "Too many call arguments (max 1030)"], kstk, st1)
    } else if ((rt_name == "rt_b_funcall") &&
        pairp(vnames) &&
        al_truthy(&(in_tail)) &&
        al_truthy(&(tg_ok)) &&
        (xa_air_l_st_adepth(st1) == 0) &&
        xa_air_l_st_cstack(st1).is_none()) {
        let a0 = (if cap.is_none() { vec![vec!["pure", true]] } else { None });
        let a1 = (if stringp(tg) { cons(vec!["ret-guard", tg], a0) } else { a0 });
        let st2 = xa_air_l_close_blk(xa_air_mk_term("tailcall.clo", xa_air_l_map_vars(vnames, None), None, a1), st1);
        xa_air_l_cont(vec![sym("term")], kstk, st2)
    } else if (al_truthy(&(mv_rt_p)) &&
        al_truthy(&(in_tail)) &&
        al_truthy(&(tg_ok)) &&
        (xa_air_l_st_adepth(st1) == 0) &&
        xa_air_l_st_cstack(st1).is_none()) {
        let a1 = (if stringp(tg) { cons(vec!["ret-guard", tg], attrs) } else { attrs });
        let st2 = xa_air_l_close_blk(xa_air_mk_term("tailcall.rt", call_args, None, a1), st1);
        xa_air_l_cont(vec![sym("term")], kstk, st2)
    } else if (al_truthy(&(mv_rt_p)) && (eff_mv > 8)) {
        xa_air_l_cont(vec![sym("err"), "air-lower: call.rt exceeds max 8 return values"], kstk, st1)
    } else if (al_truthy(&(mv_rt_p)) && (eff_mv > 1)) {
        let r = xa_air_l_emit_mv("r", eff_mv, "call.rt", call_args, attrs, st1);
        xa_air_l_return(vec![sym("mv"), head(r), None, "call"], in_tail, want_mv, kstk, tail(r))
    } else if (al_truthy(&(xa_air_l_ffi_inline_p(rt_name))) &&
        (!((rt_name == "rt_ffi_ptr_add") && al_truthy(&(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st1))))))) {
        let r = xa_air_l_emit_ffi_scalar(rt_name, vnames, st1);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else {
        let svr = xa_vlin_sv_try_call_rt(rt_name, vnames, st1);
        if (!svr.is_none()) {
            xa_air_l_return(vec![sym("ok"), head(svr)], in_tail, want_mv, kstk, tail(svr))
        } else {
            let r = xa_air_l_emit1_attrs("r", "val", "call.rt", call_args, attrs, st1);
            let st2 = xa_vlin_sv_note_rt_res(rt_name, vnames, head(r), tail(r));
            xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, st2)
        }
    }
}

/// Direct function call completion for finished call arguments, covering self tail calls, guarded tail calls, and multi-value returns.
// local
fn xa_air_l_finish_args_call_fn(data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    let fname = nth(0, data);
    let retcnt = nth(1, data);
    let fcaps = nth(2, data);
    let in_tail = nth(3, data);
    let want_mv = nth(4, data);
    let callee_rg = nth(5, data);
    let rcc = nth(7, data);
    let st00 = xa_air_l_st_add_cap(st, fcaps);
    let eff_tail = if al_truthy(&(in_tail)) {
        ((xa_air_l_st_adepth(st00) == 0) && xa_air_l_st_cstack(st00).is_none())
    } else {
        None
    };
    let has_rg = (!(al_truthy(&(xa_air_l_ret_guards_covered_p(xa_air_l_st_retguards(st00), callee_rg)))));
    let self_tgt = xa_air_l_st_selftgt(st00);
    let self_p = if al_truthy(&(eff_tail)) {
        ((fname == xa_air_l_st_fn(st00)) && (xa_list_len(vnames) == xa_air_l_st_arity(st00)))
    } else {
        None
    };
    let cvr = if (rcc.is_none() || al_truthy(&(self_p))) {
        cons(xa_air_l_map_vars(vnames, None), st00)
    } else {
        xa_air_l_rcc_conv_args(vnames, head(rcc), st00, None)
    };
    let vargs = head(cvr);
    let st0 = tail(cvr);
    let callee_rty = (if rcc.is_none() { "val" } else { tail(rcc) });
    let rty_ok = (callee_rty == xa_air_l_rcc_cur_rty(st0));
    let tg = xa_air_l_tail_retguard_kind(st0);
    let bm = xa_bor_utbl_bmask(
        xa_air_l_dual_root(fname, xa_air_l_st_fnsigs(st0)),
        xa_air_l_nth_or_nil(xa_air_l_st_fbip(st0), 5)
    );
    let battrs = (if (bm > 0) { vec![vec!["bmask", bm]] } else { None });
    if (xa_list_len(vnames) > 1030) {
        xa_air_l_cont(vec![sym("err"), "Too many call arguments (max 1030)"], kstk, st0)
    } else if (retcnt > 8) {
        xa_air_l_cont(
            vec![sym("err"), concat("air-lower: call exceeds max 8 return values calling ", fname)],
            kstk,
            st0
        )
    } else if al_truthy(&(self_p)) {
        let pguards = xa_air_l_st_pguards(st0);
        let pgr = if pguards.is_none() {
            cons(vnames, st0)
        } else {
            xa_air_l_apply_pguards_loop(vnames, pguards, st0, None)
        };
        let sr = if rcc.is_none() {
            cons(xa_air_l_map_vars(head(pgr), None), tail(pgr))
        } else {
            xa_air_l_rcc_conv_args(head(pgr), head(rcc), tail(pgr), None)
        };
        let cvargs = head(sr);
        xa_air_l_cont(vec![sym("term")], kstk, xa_air_l_s1_self_jump(vnames, cvargs, self_tgt, tail(sr)))
    } else if (pairp(xa_air_l_nth_or_nil(data, 8)) &&
        (retcnt == 1) &&
        rcc.is_none() &&
        (xa_list_len(vnames) == 1)) {
        let r = xa_air_l_emit_sacc_inline(fname, xa_air_l_nth_or_nil(data, 8), head(vnames), st0);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if ((retcnt == 1) &&
        rcc.is_none() &&
        (xa_list_len(vnames) == 3) &&
        al_truthy(&(xa_air_l_std_getor_call_p(fname, xa_air_l_st_fnsigs(st0))))) {
        let r = xa_air_l_emit1_attrs(
            "r",
            "val",
            "call",
            cons(vec![sym("imm-sym"), fname], vargs),
            vec![vec!["std-getor", true]],
            st0
        );
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if (al_truthy(&(eff_tail)) &&
        (!al_truthy(&(has_rg))) &&
        al_truthy(&(rty_ok)) &&
        ((retcnt == xa_air_l_st_retcnt(st0)) ||
            ((retcnt >= 0) && ((xa_air_l_st_retcnt(st0) < 0) || (retcnt <= xa_air_l_st_retcnt(st0)))))) {
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term("tailcall", cons(vec![sym("imm-sym"), fname], vargs), None, None),
            st0
        );
        xa_air_l_cont(vec![sym("term")], kstk, st1)
    } else if (al_truthy(&(eff_tail)) && stringp(tg) && al_truthy(&(rty_ok))) {
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "tailcall",
                cons(vec![sym("imm-sym"), fname], vargs),
                None,
                vec![vec!["ret-guard", tg]]
            ),
            st0
        );
        xa_air_l_cont(vec![sym("term")], kstk, st1)
    } else if (retcnt == 0) {
        let st1 = if battrs.is_none() {
            xa_air_l_emit_0("call", cons(vec![sym("imm-sym"), fname], vargs), st0)
        } else {
            xa_air_l_emit_inst(
                xa_air_mk_inst(None, "call", cons(vec![sym("imm-sym"), fname], vargs), None, None, battrs),
                st0
            )
        };
        xa_air_l_return(vec![sym("mv"), None], in_tail, want_mv, kstk, st1)
    } else if ((retcnt == 1) && (callee_rty == "f64")) {
        let r = xa_air_l_emit1_attrs("rf", "f64", "call", cons(vec![sym("imm-sym"), fname], vargs), battrs, st0);
        let b = xa_air_l_emit1_facts(
            "r",
            "val",
            "h.f64.box",
            vec![vec![sym("var"), head(r)]],
            vec![vec!["kind", "f64"]],
            tail(r)
        );
        xa_air_l_return(vec![sym("ok"), head(b)], in_tail, want_mv, kstk, tail(b))
    } else if (retcnt == 1) {
        let rg0 = (if (pairp(callee_rg) && tail(callee_rg).is_none()) { head(callee_rg) } else { None });
        let r = xa_air_l_emit_call1_attrs(fname, vargs, rg0, battrs, st0);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, xa_vlin_sv_note_retguard(head(r), rg0, xa_air_l_sacc_note(head(r), rg0, tail(r))))
    } else {
        let r = xa_air_l_emit_mv(
            "r",
            xa_air_l_retcnt_capacity(retcnt),
            "call",
            cons(vec![sym("imm-sym"), fname], vargs),
            if (al_truthy(&(nth(6, data))) && (retcnt >= 2)) {
                cons(vec!["mv-exact", true], battrs)
            } else {
                battrs
            },
            st0
        );
        xa_air_l_return(vec![sym("mv"), head(r), None, (if (retcnt < 0) { "call" } else { None })], in_tail, want_mv, kstk, tail(r))
    }
}

/// Verifier-valid fact a single-value return guard descriptor proves for every value its callee returns, or nil.
pub fn xa_air_l_retguard_fact(rg0: Val) -> Val {
    if stringp(rg0) {
        if (rg0 == "fix") {
            "fix"
        } else if al_truthy(&(xa_air_l_gk_int_p(rg0))) {
            None
        } else if (!xa_air_kind_info(rg0).is_none()) {
            vec!["kind", rg0]
        } else {
            None
        }
    } else if pairp(rg0) {
        if (al_eq(head(rg0), sym("tup")) ||
            al_eq(head(rg0), sym("struct")) ||
            al_eq(head(rg0), sym("adt")) ||
            al_eq(head(rg0), sym("pvec"))) {
            vec!["kind", "vec"]
        } else if al_eq(head(rg0), sym("tvec")) {
            vec!["kind", nth(1, rg0)]
        } else if al_truthy(&(xa_air_l_gk_rec_p(rg0))) {
            vec!["kind", "map"]
        } else if al_eq(head(rg0), sym("raw-f64-struct")) {
            vec!["kind", "raw-f64-struct"]
        } else if al_eq(head(rg0), sym("raw-i64-struct")) {
            vec!["kind", "raw-i64-struct"]
        } else if (al_truthy(&(xa_air_l_gk_symlit_p(rg0))) ||
            (al_truthy(&(xa_air_l_gk_or_p(rg0))) && al_truthy(&(xa_air_l_cw_all_symlit_p(tail(rg0)))))) {
            vec!["kind", "symbol"]
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves, plus `attrs`.
pub fn xa_air_l_emit_call1_attrs(fname: Val, vargs: Val, rg0: Val, attrs: Val, st: Val) -> Val {
    let rfact = xa_air_l_retguard_fact(rg0);
    let cargs = cons(vec![sym("imm-sym"), fname], vargs);
    if attrs.is_none() {
        if rfact.is_none() {
            xa_air_l_emit1("r", "val", "call", cargs, st)
        } else {
            xa_air_l_emit1_facts("r", "val", "call", cargs, vec![rfact], st)
        }
    } else if rfact.is_none() {
        xa_air_l_emit1_attrs("r", "val", "call", cargs, attrs, st)
    } else {
        let vr = xa_air_l_fresh_val_loop("r", xa_air_l_st_vid(st), xa_air_l_st_used(st));
        let vn = head(vr);
        let ins = xa_air_mk_inst(vec![vec![vn, "val"]], "call", cargs, vec![rfact], None, attrs);
        cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))
    }
}

/// Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves.
pub fn xa_air_l_emit_call1(fname: Val, vargs: Val, rg0: Val, st: Val) -> Val {
    xa_air_l_emit_call1_attrs(fname, vargs, rg0, None, st)
}

/// Key of the known-struct map entry proving that SSA value `v` is an exact boxed struct `(nf . tag)`.
pub fn xa_air_l_sacc_key(v: Val) -> Val {
    concat(v, " st")
}

/// Record that SSA value `v` passed the boxed struct guard `rg0` (a `(struct nf tag)` descriptor), so later -O2
/// accessor inlining on `v` skips its shape test; any other descriptor leaves the state unchanged.
pub fn xa_air_l_sacc_note(v: Val, rg0: Val, st: Val) -> Val {
    if (stringp(v) && pairp(rg0) && al_eq(head(rg0), sym("struct"))) {
        let km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2);
        xa_air_l_st_set_fbip_at(
            st,
            2,
            xa_sb_put(
                xa_air_l_sacc_key(v),
                cons(nth(1, rg0), nth(2, rg0)),
                (if km.is_none() { HashMap::new() } else { km })
            )
        )
    } else {
        st
    }
}

/// True when SSA value `v` is proven to be a boxed struct with `nf` fields and tag `tag` in the current function.
pub fn xa_air_l_sacc_proven_p(v: Val, nf: Val, tag: Val, st: Val) -> Val {
    let km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2);
    let hit = (if (km.is_none() || (!stringp(v))) { None } else { xa_sb_get_val(xa_air_l_sacc_key(v), km) });
    (pairp(hit) && ((head(hit) == nf) && (tail(hit) == tag)))
}

/// Refine field value `v` at the head of the block its return-guard test `rg0` passed into with the fact that guard
/// proves (pinned `h.refine`), so the accessor's join keeps it. Returns `(value . st)`.
pub fn xa_air_l_sacc_refine_field(v: Val, rg0: Val, st: Val) -> Val {
    let f = xa_air_l_retguard_fact(rg0);
    if f.is_none() {
        cons(v, st)
    } else {
        xa_air_l_emit1("sarf", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), f]], st)
    }
}

/// Load field slot `k` of `obj` (a value of `vec` kind) into a fresh block: the current block jumps to it and its
/// leading pinned `h.refine` gives the constant-offset load an in-bounds `vec` base. Returns `(field . st)`.
pub fn xa_air_l_sacc_load(obj: Val, k: Val, st: Val) -> Val {
    let bf = xa_air_l_fresh_blk("safl_", st);
    let st1 = {
        let __th_1 = tail(bf);
        let __th_2 = xa_air_l_close_blk(
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), head(bf), None]], None, None),
            __th_1
        );
        xa_air_l_open_blk(head(bf), None, None, __th_2)
    };
    let rr = xa_air_l_emit1(
        "sar",
        "val",
        "h.refine",
        vec![vec![sym("var"), obj], vec![sym("imm-fact"), vec!["kind", "vec"]]],
        st1
    );
    xa_air_l_emit1(
        "saf",
        "val",
        "l.load",
        vec![
            vec![sym("imm-type"), "val"],
            vec![sym("var"), head(rr)],
            vec![sym("imm-i"), al_wrap((11 + al_wrap((8 * k))))]
        ],
        tail(rr)
    )
}

/// Inline an accessor call on an `obj` proven to be its exact struct: a constant-offset load checked by the accessor's
/// own return guard, whose failure raises the same `Type error` in place. Returns `(result . st)`.
pub fn xa_air_l_emit_sacc_proven(k: Val, rg0: Val, obj: Val, st: Val) -> Val {
    let fr = xa_air_l_sacc_load(obj, k, st);
    let gr = (if rg0.is_none() { fr } else { xa_air_l_emit_one_retguard_nonopt(head(fr), rg0, tail(fr)) });
    cons(head(gr), xa_air_l_sacc_note(head(gr), rg0, tail(gr)))
}

/// Inline an accessor call on an unproven `obj`: the accessor's struct shape test, a constant-offset load and its
/// return-guard test; any failing test calls the accessor itself on a cold path, which raises exactly its own error.
/// Returns `(result . st)`.
pub fn xa_air_l_emit_sacc_checked(fname: Val, k: Val, nf: Val, tag: Val, rg0: Val, obj: Val, st: Val) -> Val {
    let bfld = xa_air_l_fresh_blk("sash_", st);
    let bok = xa_air_l_fresh_blk("saok_", tail(bfld));
    let bslow = xa_air_l_fresh_blk("sasl_", tail(bok));
    let bj = xa_air_l_fresh_blk("saj_", tail(bslow));
    let sr = xa_air_l_emit_struct_retguard(obj, vec![sym("struct"), nf, tag], head(bfld), head(bslow), tail(bj));
    let fr = xa_air_l_sacc_load(head(sr), k, xa_air_l_open_blk(head(bfld), None, None, tail(sr)));
    let gr = if rg0.is_none() {
        xa_air_l_emit_guard_jump(head(fr), head(bok), tail(fr))
    } else {
        xa_air_l_emit_guard_test_br(head(fr), rg0, head(bok), head(bslow), tail(fr))
    };
    let vr = xa_air_l_sacc_refine_field(head(fr), rg0, xa_air_l_open_blk(head(bok), None, None, tail(gr)));
    let st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(vr)]]]],
            None,
            None
        ),
        tail(vr)
    );
    let cr = xa_air_l_emit_call1(fname, vec![vec![sym("var"), obj]], rg0, xa_air_l_open_blk(head(bslow), None, vec!["cold"], st1));
    let st2 = xa_air_l_close_blk(
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(cr)]]]],
            None,
            None
        ),
        tail(cr)
    );
    let resr = xa_air_l_fresh_val("sav_", st2);
    let st3 = xa_air_l_open_blk(head(bj), vec![vec![head(resr), "val", None]], None, tail(resr));
    cons(head(resr), xa_air_l_sacc_note(head(resr), rg0, st3))
}

/// Inline an -O2 call to the boxed struct field accessor `fname` described by `sacc` `(k nf tag rguards)` on `obj`,
/// skipping the struct shape test when `obj` is proven to be that struct. Returns `(result . st)`.
pub fn xa_air_l_emit_sacc_inline(fname: Val, sacc: Val, obj: Val, st: Val) -> Val {
    let k = nth(0, sacc);
    let nf = nth(1, sacc);
    let tag = nth(2, sacc);
    let rgs = nth(3, sacc);
    let rg0 = (if pairp(rgs) { head(rgs) } else { None });
    if al_truthy(&(xa_air_l_sacc_proven_p(obj, nf, tag, st))) {
        xa_air_l_emit_sacc_proven(k, rg0, obj, st)
    } else {
        xa_air_l_emit_sacc_checked(fname, k, nf, tag, rg0, obj, st)
    }
}

/// Closure call completion for finished call arguments, choosing tail, multi-value, and plain closure call emission.
// local
fn xa_air_l_finish_args_call_clo(data: Val, vnames: Val, kstk: Val, st: Val) -> Val {
    let in_tail = nth(0, data);
    let want_mv = nth(1, data);
    let pure_ok = xa_air_l_pure_clo_ok_p(st);
    let st0 = (if al_truthy(&(pure_ok)) { st } else { xa_air_l_st_add_cap(st, 256) });
    let eff_tail = if al_truthy(&(in_tail)) {
        ((xa_air_l_st_adepth(st0) == 0) && xa_air_l_st_cstack(st0).is_none())
    } else {
        None
    };
    let tg = xa_air_l_tail_retguard_kind(st0);
    let vargs = xa_air_l_map_vars(vnames, None);
    let cattrs = xa_air_l_clo_call_attrs(st0);
    if (pairp(vnames) && (xa_list_len(tail(vnames)) > 1030)) {
        xa_air_l_cont(vec![sym("err"), "Too many call arguments (max 1030)"], kstk, st0)
    } else if (want_mv > 8) {
        xa_air_l_cont(vec![sym("err"), "air-lower: h.mv.call exceeds max 8 return values"], kstk, st0)
    } else if (al_truthy(&(eff_tail)) && (tg.is_none() || stringp(tg))) {
        let tattrs = (if stringp(tg) { cons(vec!["ret-guard", tg], cattrs) } else { cattrs });
        let st1 = xa_air_l_close_blk(xa_air_mk_term("tailcall.clo", vargs, None, tattrs), st0);
        xa_air_l_cont(vec![sym("term")], kstk, st1)
    } else if (want_mv > 1) {
        let r = xa_air_l_emit_mv("r", want_mv, "h.mv.call", vargs, cattrs, st0);
        xa_air_l_return(vec![sym("mv"), head(r), None, "call"], in_tail, want_mv, kstk, tail(r))
    } else {
        let r = xa_air_l_emit1_attrs("r", "val", "call.clo", vargs, cattrs, st0);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    }
}

/// Emit the AIR-H instruction or terminator for a planned primitive, raw-struct op, direct call, runtime
/// call, or closure call after all arguments are evaluated.
pub fn xa_air_l_finish_args(tag: Val, data: Val, vnames: Val, env: Val, kstk: Val, st: Val) -> Val {
    if (al_eq(tag, sym("values")) ||
        al_eq(tag, sym("prim-h")) ||
        al_eq(tag, sym("prim-pair2")) ||
        al_eq(tag, sym("prim-null")) ||
        al_eq(tag, sym("prim-is")) ||
        al_eq(tag, sym("val-cmp"))) {
        xa_air_l_finish_args_simple(tag, data, vnames, kstk, st)
    } else if (al_eq(tag, sym("prim-add")) ||
        al_eq(tag, sym("prim-sub")) ||
        al_eq(tag, sym("prim-mul")) ||
        al_eq(tag, sym("prim-div")) ||
        al_eq(tag, sym("prim-fxsub"))) {
        xa_air_l_finish_args_arith(tag, data, vnames, kstk, st)
    } else if (al_eq(tag, sym("prim-list")) || al_eq(tag, sym("prim-cat")) || al_eq(tag, sym("prim-map"))) {
        xa_air_l_finish_args_coll(tag, data, vnames, kstk, st)
    } else if al_eq(tag, sym("prim-call-rt")) {
        xa_air_l_finish_args_call_rt(data, vnames, kstk, st)
    } else if (al_eq(tag, sym("prim-ffi-null-ptr")) ||
        al_eq(tag, sym("prim-ffi-ptr-null-p")) ||
        al_eq(tag, sym("call-ext")) ||
        al_eq(tag, sym("prim-error"))) {
        xa_air_l_finish_args_ffi_ext(tag, data, vnames, kstk, st)
    } else if (al_eq(tag, sym("raw-f64-struct")) ||
        al_eq(tag, sym("raw-i64-struct")) ||
        al_eq(tag, sym("raw-f64-ref")) ||
        al_eq(tag, sym("raw-i64-ref"))) {
        xa_air_l_finish_args_raw(tag, data, vnames, kstk, st)
    } else if al_eq(tag, sym("call-fn")) {
        xa_air_l_finish_args_call_fn(data, vnames, kstk, st)
    } else {
        xa_air_l_finish_args_call_clo(data, vnames, kstk, st)
    }
}

/// Evaluate call argument expressions left-to-right via the continuation stack and append pre-evaluated
/// trailing values (used by `->>`).
pub fn xa_air_l_eval_args_last(exprs: Val, last_vs: Val, env: Val, tag: Val, data: Val, kstk: Val, st: Val) -> Val {
    if exprs.is_none() {
        xa_air_l_finish_args(tag, data, last_vs, env, kstk, st)
    } else {
        xa_air_l_eval(
            head(exprs),
            env,
            None,
            1,
            cons(vec![sym("args-next"), tail(exprs), env, None, tag, data, last_vs], kstk),
            st
        )
    }
}

/// Evaluate call argument expressions left-to-right before dispatching to `xa-air-l-finish-args`.
pub fn xa_air_l_eval_args(exprs: Val, env: Val, tag: Val, data: Val, kstk: Val, st: Val) -> Val {
    xa_air_l_eval_args_last(exprs, None, env, tag, data, kstk, st)
}

/// Check whether a symbol passed as the callee to `apply`/`funcall` resolves to a statically known user
/// function or non-higher-order builtin whose exact capabilities are verified directly on `h.clo.new`.
pub fn xa_air_l_direct_callee_sym_p(s: Val, env: Val, fn_sigs: Val) -> Val {
    if ((!symbolp(s)) || al_eq(s, true)) {
        None
    } else {
        let raw = symbol_to_string(s);
        let is_alias = xa_bi_alias_p(raw);
        let nm = (if al_truthy(&(is_alias)) { xa_bi_name(raw) } else { raw });
        if al_truthy(&(is_alias)) {
            (if al_truthy(&(xa_air_l_builtin_sym_p(nm))) { xa_fncap_ho_kind(nm).is_none() } else { None })
        } else if al_truthy(&(xa_sb_has_p(nm, env))) {
            None
        } else if al_truthy(&(xa_sb_has_p(nm, fn_sigs))) {
            true
        } else if al_truthy(&(xa_air_l_builtin_sym_p(nm))) {
            xa_fncap_ho_kind(nm).is_none()
        } else {
            None
        }
    }
}

/// Check whether a `funcall`/`apply` callee expression is a statically known non-HO symbol or unshadowed inline
/// `lambda` whose capabilities are checked directly on its `h.clo.new`.
pub fn xa_air_l_direct_callee_p(s: Val, env: Val, fn_sigs: Val) -> Val {
    al_or(
        xa_air_l_direct_callee_sym_p(s, env, fn_sigs),
        || if pairp(s) {
            if al_truthy(&(xa_air_proper_list_p(s))) {
                if al_truthy(&(xa_air_l_sym_eq(head(s), "lambda"))) {
                    (if pairp(tail(s)) { xa_air_l_kw_free_p("lambda", env, fn_sigs) } else { None })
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

/// Format a compile-time call arity mismatch error.
pub fn xa_air_l_arity_err(name: Val, lo: Val, hi: Val, argc: Val) -> Val {
    xa_air_err(concat("Arity mismatch: ", concat(name, concat(" expects ", concat((if (lo == hi) { concat(number_to_string(lo), (if (lo == 1) { " argument" } else { " arguments" })) } else { (if (hi < 0) { concat("at least ", concat(number_to_string(lo), (if (lo == 1) { " argument" } else { " arguments" }))) } else { concat(number_to_string(lo), concat(" to ", concat(number_to_string(hi), " arguments"))) }) }), concat(", got ", number_to_string(argc)))))))
}

/// Validate arity and select the AIR-H lowering plan (tag + metadata) for a builtin or runtime primitive call.
pub fn xa_air_l_plan_builtin_opts(fn_name: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val, pure_clo_ok: Val) -> Val {
    if ((fn_name == "not") || (fn_name == "null")) {
        if (!(argc == 1)) {
            xa_air_l_arity_err(fn_name, 1, 1, argc)
        } else {
            xa_air_ok(vec![sym("prim-null"), vec![in_tail, want_mv]])
        }
    } else if (!xa_air_l_pred_kind(fn_name).is_none()) {
        if (!(argc == 1)) {
            xa_air_l_arity_err(fn_name, 1, 1, argc)
        } else {
            xa_air_ok(vec![sym("prim-is"), vec![xa_air_l_pred_kind(fn_name), in_tail, want_mv]])
        }
    } else if (!xa_air_l_cmp_op(fn_name).is_none()) {
        if (!(argc == 2)) {
            xa_air_l_arity_err(fn_name, 2, 2, argc)
        } else {
            xa_air_ok(vec![sym("val-cmp"), vec![xa_air_l_cmp_op(fn_name), in_tail, want_mv]])
        }
    } else if (fn_name == "+") {
        xa_air_ok(vec![sym("prim-add"), vec![in_tail, want_mv]])
    } else if (fn_name == "-") {
        if (argc == 0) {
            xa_air_l_arity_err(fn_name, 1, -1, argc)
        } else {
            xa_air_ok(vec![sym("prim-sub"), vec![in_tail, want_mv]])
        }
    } else if (fn_name == "*") {
        xa_air_ok(vec![sym("prim-mul"), vec![in_tail, want_mv]])
    } else if (fn_name == "/") {
        if (!(argc == 2)) {
            xa_air_l_arity_err(fn_name, 2, 2, argc)
        } else {
            xa_air_ok(vec![sym("prim-div"), vec![in_tail, want_mv]])
        }
    } else if (fn_name == "fx-") {
        if ((argc < 1) || (argc > 2)) {
            xa_air_l_arity_err(fn_name, 1, 2, argc)
        } else {
            xa_air_ok(vec![sym("prim-fxsub"), vec![in_tail, want_mv]])
        }
    } else if (!xa_air_l_unary_h_op(fn_name).is_none()) {
        if (!(argc == 1)) {
            xa_air_l_arity_err(fn_name, 1, 1, argc)
        } else {
            xa_air_ok(vec![sym("prim-h"), vec![xa_air_l_unary_h_op(fn_name), in_tail, want_mv]])
        }
    } else if (!xa_air_l_compound_pair_ops(fn_name).is_none()) {
        if (!(argc == 1)) {
            xa_air_l_arity_err(fn_name, 1, 1, argc)
        } else {
            let ops = xa_air_l_compound_pair_ops(fn_name);
            xa_air_ok(vec![sym("prim-pair2"), vec![head(ops), tail(ops), in_tail, want_mv]])
        }
    } else if (!xa_air_l_binary_h_op(fn_name).is_none()) {
        if (!(argc == 2)) {
            xa_air_l_arity_err(fn_name, 2, 2, argc)
        } else {
            xa_air_ok(vec![sym("prim-h"), vec![xa_air_l_binary_h_op(fn_name), in_tail, want_mv]])
        }
    } else if (!xa_air_l_ternary_h_op(fn_name).is_none()) {
        if (!(argc == 3)) {
            xa_air_l_arity_err(fn_name, 3, 3, argc)
        } else {
            xa_air_ok(vec![sym("prim-h"), vec![xa_air_l_ternary_h_op(fn_name), in_tail, want_mv]])
        }
    } else if (fn_name == "list") {
        xa_air_ok(vec![sym("prim-list"), vec![in_tail, want_mv]])
    } else if (fn_name == "vec") {
        xa_air_ok(vec![sym("prim-h"), vec!["h.vec.new", in_tail, want_mv]])
    } else if ((fn_name == "cat") || (fn_name == "string-append")) {
        xa_air_ok(vec![sym("prim-cat"), vec![in_tail, want_mv]])
    } else if (fn_name == "map") {
        if (!(al_mod(argc, 2) == 0)) {
            xa_air_err("air-lower: map literal requires even number of args")
        } else {
            xa_air_ok(vec![sym("prim-map"), vec![in_tail, want_mv]])
        }
    } else if (fn_name == "ffi-null-ptr") {
        if (!(argc == 0)) {
            xa_air_l_arity_err(fn_name, 0, 0, argc)
        } else {
            xa_air_ok(vec![sym("prim-ffi-null-ptr"), vec![in_tail, want_mv]])
        }
    } else if (fn_name == "ffi-ptr-null?") {
        if (!(argc == 1)) {
            xa_air_l_arity_err(fn_name, 1, 1, argc)
        } else {
            xa_air_ok(vec![sym("prim-ffi-ptr-null-p"), vec![in_tail, want_mv]])
        }
    } else if ((fn_name == "error") || (fn_name == "__xa_contract_fail")) {
        xa_air_ok(vec![sym("prim-error"), None])
    } else if (!xa_air_l_rt_builtin(fn_name).is_none()) {
        let bi = xa_air_l_rt_builtin(fn_name);
        let mn = nth(0, bi);
        let mx = nth(1, bi);
        let rtn = nth(2, bi);
        let cap0 = (if al_truthy(&(xa_op_stdio_fd_call_p(fn_name, args))) { "io" } else { nth(3, bi) });
        let cap = if ((cap0 == "dyn") &&
                (al_truthy(&(pure_clo_ok)) ||
                    (pairp(args) && al_truthy(&(xa_air_l_direct_callee_p(head(args), env, fn_sigs)))))) {
            None
        } else {
            cap0
        };
        if ((argc < mn) || ((mx >= 0) && (argc > mx))) {
            xa_air_l_arity_err(fn_name, mn, mx, argc)
        } else if ((rtn == "rt_b_funcall") && (al_wrap((argc - 1)) > 1030)) {
            xa_air_err("Too many call arguments (max 1030)")
        } else {
            xa_air_ok(vec![sym("prim-call-rt"), vec![rtn, cap, in_tail, want_mv]])
        }
    } else {
        if xa_builtin_info(fn_name).is_none() {
            xa_air_err(concat("Unbound variable: ", fn_name))
        } else {
            xa_air_err(concat("air-lower: unknown function ", fn_name))
        }
    }
}

/// Plan a builtin call with `pure-clo-ok` disabled.
pub fn xa_air_l_plan_builtin(fn_name: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val) -> Val {
    xa_air_l_plan_builtin_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, None)
}

/// Resolve a symbol call following Lisp-1 precedence: `__xa_b_` aliases, lexical bindings (closure call),
/// user functions, then builtins.
pub fn xa_air_l_plan_call_opts(fn_name: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val, pure_clo_ok: Val) -> Val {
    if ((fn_name.len() > 0) && (al_at(fn_name, 0) == 95) && al_truthy(&(xa_bi_alias_p(fn_name)))) {
        xa_air_l_plan_builtin_opts(xa_bi_name(fn_name), argc, args, env, fn_sigs, in_tail, want_mv, pure_clo_ok)
    } else if al_truthy(&(xa_sb_has_p(fn_name, env))) {
        if (argc > 1030) {
            xa_air_err("Too many call arguments (max 1030)")
        } else {
            xa_air_ok(vec![sym("call-clo-sym"), vec![in_tail, want_mv]])
        }
    } else {
        let sig = xa_sb_get_val(fn_name, fn_sigs);
        if pairp(sig) {
            let arity = head(sig);
            let t1 = tail(sig);
            let retcnt = head(t1);
            let t2 = tail(t1);
            let fcaps = head(t2);
            let t3 = tail(t2);
            let t4 = (if pairp(t3) { tail(t3) } else { None });
            let t5 = (if pairp(t4) { tail(t4) } else { None });
            let t6 = (if pairp(t5) { tail(t5) } else { None });
            if (!(argc == arity)) {
                xa_air_l_arity_err(fn_name, arity, arity, argc)
            } else if (pairp(t6) && al_eq(head(t6), sym("extern-c"))) {
                let t7 = tail(t6);
                let t8 = tail(t7);
                xa_air_ok(vec![sym("call-ext"), vec![head(t7), head(t8), head(tail(t8)), in_tail, want_mv]])
            } else if (argc > 1030) {
                xa_air_err("Too many call arguments (max 1030)")
            } else {
                let wn = if (pairp(t6) && al_eq(head(t6), sym("dual")) && pairp(tail(t6))) {
                    head(tail(t6))
                } else {
                    None
                };
                let s3 = (if wn.is_none() { t3 } else { tail(tail(tail(xa_sb_get_val(wn, fn_sigs)))) });
                let s4 = tail(s3);
                let s5 = tail(s4);
                let s6 = (if pairp(s5) { tail(s5) } else { None });
                xa_air_ok(
                    vec![
                        sym("call-fn"),
                        vec![
                            (if wn.is_none() { fn_name } else { wn }),
                            retcnt,
                            fcaps,
                            in_tail,
                            want_mv,
                            head(s3),
                            head(s4),
                            (if pairp(s5) { head(s5) } else { None }),
                            if (pairp(s6) && al_eq(head(s6), sym("sacc")) && pairp(tail(s6))) {
                                head(tail(s6))
                            } else {
                                None
                            }
                        ]
                    ]
                )
            }
        } else if ((fn_name == "t") || (fn_name == "nil")) {
            if (argc > 1030) {
                xa_air_err("Too many call arguments (max 1030)")
            } else {
                xa_air_ok(vec![sym("call-clo-sym"), vec![in_tail, want_mv]])
            }
        } else {
            xa_air_l_plan_builtin_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, pure_clo_ok)
        }
    }
}

/// Plan a symbol call with `pure-clo-ok` disabled.
pub fn xa_air_l_plan_call(fn_name: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val) -> Val {
    xa_air_l_plan_call_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, None)
}

/// Lower one `->>` pipeline step by planning the step callee with the threaded value appended as its
/// final argument.
pub fn xa_air_l_eval_thread_step(step: Val, last_v: Val, env: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    let hd = (if symbolp(step) { step } else { head(step) });
    let explicit_args = (if symbolp(step) { None } else { tail(step) });
    let argc = al_wrap((xa_list_len(explicit_args) + 1));
    if (!symbolp(hd)) {
        xa_air_l_eval_args_last(cons(hd, explicit_args), vec![last_v], env, sym("call-clo"), vec![in_tail, want_mv], kstk, st)
    } else {
        let fn_name = symbol_to_string(hd);
        let pr = xa_air_l_plan_call_opts(fn_name, argc, explicit_args, env, xa_air_l_st_fnsigs(st), in_tail, want_mv, xa_air_l_pure_clo_ok_p(st));
        if al_truthy(&(xa_air_err_p(pr))) {
            xa_air_l_cont(vec![sym("err"), tail(pr)], kstk, st)
        } else {
            let plan = tail(pr);
            let tag = nth(0, plan);
            let data = nth(1, plan);
            if al_eq(tag, sym("call-clo-sym")) {
                xa_air_l_eval_args_last(cons(hd, explicit_args), vec![last_v], env, sym("call-clo"), data, kstk, st)
            } else {
                xa_air_l_eval_args_last(explicit_args, vec![last_v], env, tag, data, kstk, st)
            }
        }
    }
}

/// Push all elements of a list onto an iterative AST scan worklist, optionally pairing each with an extra
/// tag/context.
pub fn xa_air_l_push_list_items(xs: Val, item_tag: Val, extra: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_l_push_list_items(tail(xs), item_tag, extra, cons((if item_tag.is_none() { head(xs) } else { vec![head(xs), extra] }), acc))
    }
}

/// Queue pair children of `xs` while validating proper-list termination in one pass, returning `orig` if improper.
// local
fn xa_air_l_push_setq_proper(xs: Val, orig: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (!pairp(xs)) {
        orig
    } else {
        let e = head(xs);
        xa_air_l_push_setq_proper(tail(xs), orig, (if pairp(e) { cons(e, acc) } else { acc }))
    }
}

/// Queue all `cond` clause test and body forms onto the `__xa_setq` scanner worklist.
pub fn xa_air_l_push_cond_scan(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let cl = head(cls);
        xa_air_l_push_cond_scan(tail(cls), (if pairp(cl) { xa_air_l_push_setq_proper(cl, acc, acc) } else { acc }))
    }
}

/// Queue all `case` clause body forms onto the `__xa_setq` scanner worklist.
pub fn xa_air_l_push_case_scan(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let cl = head(cls);
        xa_air_l_push_case_scan(tail(cls), (if pairp(cl) { xa_air_l_push_setq_proper(tail(cl), acc, acc) } else { acc }))
    }
}

/// Find `__xa_setq` targets without descending into quoted data or nested lambdas.
pub fn xa_air_l_scan_setq_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (!pairp(e)) {
            xa_air_l_scan_setq_loop(rem, acc)
        } else if (!symbolp(head(e))) {
            xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(e, rem, rem), acc)
        } else {
            let hn = head(e);
            let args = tail(e);
            if (al_eq(hn, sym("quote")) || al_eq(hn, sym("lambda")) || al_eq(hn, sym("__xa_vec_lit"))) {
                xa_air_l_scan_setq_loop(rem, acc)
            } else if al_eq(hn, sym("__xa_setq")) {
                if (!al_truthy(&(xa_air_proper_list_p(args)))) {
                    xa_air_l_scan_setq_loop(rem, acc)
                } else {
                    let nm = (if (pairp(args) && symbolp(head(args))) { symbol_to_string(head(args)) } else { None });
                    let nacc = (if nm.is_none() { acc } else { xa_sb_put(nm, true, acc) });
                    let rhs = nth(1, args);
                    xa_air_l_scan_setq_loop((if pairp(rhs) { cons(rhs, rem) } else { rem }), nacc)
                }
            } else if al_eq(hn, sym("case")) {
                if (!al_truthy(&(xa_air_proper_list_p(args)))) {
                    xa_air_l_scan_setq_loop(rem, acc)
                } else {
                    let tail_2 = xa_air_l_push_case_scan(tail(args), rem);
                    xa_air_l_scan_setq_loop((if pairp(head(args)) { cons(head(args), tail_2) } else { tail_2 }), acc)
                }
            } else if al_eq(hn, sym("cond")) {
                if (!al_truthy(&(xa_air_proper_list_p(args)))) {
                    xa_air_l_scan_setq_loop(rem, acc)
                } else {
                    xa_air_l_scan_setq_loop(xa_air_l_push_cond_scan(args, rem), acc)
                }
            } else {
                xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(args, rem, rem), acc)
            }
        }
    }
}

/// Pre-scan a function or lambda body (which may be entirely immutable) for `__xa_setq` targets.
pub fn xa_air_l_scan_setq_names(body: Val) -> Val {
    xa_air_l_scan_setq_loop(body, None)
}

/// Push every expression in a list onto a scope-aware AST worklist paired with the current bound-names set.
pub fn xa_air_l_push_bound_all(xs: Val, bnd: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_l_push_bound_all(tail(xs), bnd, cons(vec![head(xs), bnd], acc))
    }
}

/// Queue `let`/`let*` RHS expressions with their active bound-name set and return the extended sequential
/// binding set.
pub fn xa_air_l_push_let_bnd(bs: Val, seq_p: Val, bnd: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(bnd, acc)
    } else {
        let bn = xa_air_l_let_bind_name(head(bs));
        if bn.is_none() {
            xa_air_l_push_let_bnd(tail(bs), seq_p, bnd, acc)
        } else {
            let s1 = cons(vec![nth(1, bn), bnd], acc);
            let nb = (if al_truthy(&(seq_p)) { xa_sb_put(head(bn), true, bnd) } else { bnd });
            xa_air_l_push_let_bnd(tail(bs), seq_p, nb, s1)
        }
    }
}

/// Queue `cond` clause test and body forms paired with the current lexical bound-name set.
pub fn xa_air_l_push_cond_bnd(cls: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            xa_air_l_push_cond_bnd(tail(cls), bnd, acc)
        } else {
            xa_air_l_push_cond_bnd(tail(cls), bnd, xa_air_l_push_bound_all(tail(cl), bnd, cons(vec![head(cl), bnd], acc)))
        }
    }
}

/// Queue `case` clause body forms paired with the current lexical bound-name set.
pub fn xa_air_l_push_case_bnd(cls: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            xa_air_l_push_case_bnd(tail(cls), bnd, acc)
        } else {
            xa_air_l_push_case_bnd(tail(cls), bnd, xa_air_l_push_bound_all(tail(cl), bnd, acc))
        }
    }
}

/// Walk expressions tracking lexical shadowing to find outer mutable-variable keys written by `__xa_setq`.
pub fn xa_air_l_collect_mkeys_loop(stk: Val, env: Val, seen: Val, acc_rev: Val) -> Val {
    if stk.is_none() {
        reverse(acc_rev)
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = nth(0, it);
        let bnd = nth(1, it);
        if (!(pairp(e) && al_truthy(&(xa_air_proper_list_p(e))))) {
            xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
        } else if (!symbolp(head(e))) {
            xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(e, bnd, rem), env, seen, acc_rev)
        } else {
            let hn = symbol_to_string(head(e));
            let args = tail(e);
            if ((hn == "quote") || (hn == "lambda") || (hn == "__xa_vec_lit")) {
                xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
            } else if (hn == "__xa_setq") {
                let nm = (if (pairp(args) && symbolp(head(args))) { symbol_to_string(head(args)) } else { None });
                let vh = if ((!nm.is_none()) && (xa_sb_has_p(nm, bnd)).is_none()) {
                    xa_sb_get_val(nm, env)
                } else {
                    None
                };
                let mkey = (if (pairp(vh) && al_eq(head(vh), sym("mut"))) { nth(1, vh) } else { None });
                let add_p = ((!mkey.is_none()) && (xa_sb_has_p(mkey, seen)).is_none());
                let nseen = (if al_truthy(&(add_p)) { xa_sb_put(mkey, true, seen) } else { seen });
                let nacc = (if al_truthy(&(add_p)) { cons(mkey, acc_rev) } else { acc_rev });
                let nstk = (if pairp(tail(args)) { cons(vec![nth(1, args), bnd], rem) } else { rem });
                xa_air_l_collect_mkeys_loop(nstk, env, nseen, nacc)
            } else if ((hn == "let") || (hn == "let*")) {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
                } else {
                    let seq_p = (hn == "let*");
                    let pr = xa_air_l_push_let_bnd(head(args), seq_p, bnd, rem);
                    let nbnd = (if al_truthy(&(seq_p)) { head(pr) } else { xa_air_l_bind_let_names(head(args), bnd) });
                    xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(tail(args), nbnd, tail(pr)), env, seen, acc_rev)
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (args.is_none() || tail(args).is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
                } else {
                    let nbnd = xa_air_l_bind_sym_names(head(args), bnd);
                    let s1 = cons(vec![nth(1, args), bnd], rem);
                    xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(tail(tail(args)), nbnd, s1), env, seen, acc_rev)
                }
            } else if (hn == "case") {
                let nstk = if pairp(args) {
                    cons(vec![head(args), bnd], xa_air_l_push_case_bnd(tail(args), bnd, rem))
                } else {
                    rem
                };
                xa_air_l_collect_mkeys_loop(nstk, env, seen, acc_rev)
            } else if (hn == "cond") {
                xa_air_l_collect_mkeys_loop(xa_air_l_push_cond_bnd(args, bnd, rem), env, seen, acc_rev)
            } else {
                xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(args, bnd, rem), env, seen, acc_rev)
            }
        }
    }
}

/// Deduplicate and append mutable-variable keys while preserving first-seen order.
pub fn xa_air_l_union_mkeys_loop(xs: Val, seen: Val, acc_rev: Val) -> Val {
    if xs.is_none() {
        reverse(acc_rev)
    } else {
        let k = head(xs);
        if al_truthy(&(xa_sb_has_p(k, seen))) {
            xa_air_l_union_mkeys_loop(tail(xs), seen, acc_rev)
        } else {
            xa_air_l_union_mkeys_loop(tail(xs), xa_sb_put(k, true, seen), cons(k, acc_rev))
        }
    }
}

/// Collect the ordered union of outer mutable-variable keys and any keys mutated within a list of expressions.
pub fn xa_air_l_collect_setq_mkeys(exprs: Val, env: Val, outer_mkeys: Val) -> Val {
    let init_stk = xa_air_l_push_bound_all(exprs, HashMap::new(), None);
    let found = xa_air_l_collect_mkeys_loop(init_stk, env, HashMap::new(), None);
    xa_air_l_union_mkeys_loop(found, HashMap::new(), reverse(xa_air_l_union_mkeys_loop(outer_mkeys, HashMap::new(), None)))
}

/// Queue `->>` step symbols and subexpressions paired with the current lexical bound-name set for
/// free-variable analysis.
pub fn xa_air_l_push_thread_bnd(steps: Val, bnd: Val, acc: Val) -> Val {
    if steps.is_none() {
        acc
    } else {
        let s = head(steps);
        let s1 = (if symbolp(s) { cons(vec![s, bnd], acc) } else { (if (pairp(s) && al_truthy(&(xa_air_proper_list_p(s)))) { xa_air_l_push_bound_all(s, bnd, acc) } else { acc }) });
        xa_air_l_push_thread_bnd(tail(steps), bnd, s1)
    }
}

/// Compute the ordered list of captured `(name . outer-ssa)` free variables referenced inside a `lambda` body.
pub fn xa_air_l_free_vars_loop(stk: Val, env: Val, st: Val, seen: Val, acc_rev: Val) -> Val {
    if stk.is_none() {
        reverse(acc_rev)
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = nth(0, it);
        let bnd = nth(1, it);
        if symbolp(e) {
            let nm = symbol_to_string(e);
            if ((!al_truthy(&(xa_bi_alias_p(nm)))) &&
                (xa_sb_has_p(nm, bnd)).is_none() &&
                (xa_sb_has_p(nm, seen)).is_none()) {
                let ev = xa_sb_get_val(nm, env);
                if (!ev.is_none()) {
                    let ssa = xa_air_l_lookup_var(ev, st);
                    xa_air_l_free_vars_loop(rem, env, st, xa_sb_put(nm, true, seen), cons(cons(nm, ssa), acc_rev))
                } else {
                    xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                }
            } else {
                xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
            }
        } else if (!(pairp(e) && al_truthy(&(xa_air_proper_list_p(e))))) {
            xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
        } else if (!symbolp(head(e))) {
            xa_air_l_free_vars_loop(xa_air_l_push_bound_all(e, bnd, rem), env, st, seen, acc_rev)
        } else {
            let hn = symbol_to_string(head(e));
            let args = tail(e);
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
            } else if (hn == "lambda") {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                } else {
                    let pr = xa_air_l_parse_params_full(head(args));
                    if al_truthy(&(xa_air_err_p(pr))) {
                        xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                    } else {
                        let rns = nth(2, tail(pr));
                        let nbnd = xa_air_l_seed_param_names_set(rns, bnd);
                        xa_air_l_free_vars_loop(xa_air_l_push_bound_all(tail(args), nbnd, rem), env, st, seen, acc_rev)
                    }
                }
            } else if ((hn == "let") || (hn == "let*")) {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                } else {
                    let seq_p = (hn == "let*");
                    let pr = xa_air_l_push_let_bnd(head(args), seq_p, bnd, rem);
                    let nbnd = (if al_truthy(&(seq_p)) { head(pr) } else { xa_air_l_bind_let_names(head(args), bnd) });
                    xa_air_l_free_vars_loop(xa_air_l_push_bound_all(tail(args), nbnd, tail(pr)), env, st, seen, acc_rev)
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (args.is_none() || tail(args).is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                } else {
                    let nbnd = xa_air_l_bind_sym_names(head(args), bnd);
                    let s1 = cons(vec![nth(1, args), bnd], rem);
                    xa_air_l_free_vars_loop(xa_air_l_push_bound_all(tail(tail(args)), nbnd, s1), env, st, seen, acc_rev)
                }
            } else if (hn == "case") {
                let nstk = if pairp(args) {
                    cons(vec![head(args), bnd], xa_air_l_push_case_bnd(tail(args), bnd, rem))
                } else {
                    rem
                };
                xa_air_l_free_vars_loop(nstk, env, st, seen, acc_rev)
            } else if (hn == "cond") {
                xa_air_l_free_vars_loop(xa_air_l_push_cond_bnd(args, bnd, rem), env, st, seen, acc_rev)
            } else if (hn == "->>") {
                if args.is_none() {
                    xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                } else {
                    xa_air_l_free_vars_loop(cons(vec![head(args), bnd], xa_air_l_push_thread_bnd(tail(args), bnd, rem)), env, st, seen, acc_rev)
                }
            } else if (al_truthy(&(xa_air_l_special_form_p(hn))) || al_truthy(&(xa_bi_alias_p(hn)))) {
                xa_air_l_free_vars_loop(xa_air_l_push_bound_all(args, bnd, rem), env, st, seen, acc_rev)
            } else {
                xa_air_l_free_vars_loop(xa_air_l_push_bound_all(e, bnd, rem), env, st, seen, acc_rev)
            }
        }
    }
}

/// Seed a function or lambda entry environment from parameters, allocating mutable slots for any
/// parameter mutated by `__xa_setq`.
pub fn xa_air_l_seed_param_env_mut(params: Val, raw_pnames: Val, env: Val, used: Val, st: Val) -> Val {
    if params.is_none() {
        vec![env, used, st]
    } else {
        let ssa_nm = nth(0, head(params));
        let raw_nm = (if pairp(raw_pnames) { head(raw_pnames) } else { ssa_nm });
        let br = xa_air_l_bind_lex(raw_nm, ssa_nm, env, st);
        xa_air_l_seed_param_env_mut(tail(params), (if pairp(raw_pnames) { tail(raw_pnames) } else { None }), head(br), xa_sb_put(ssa_nm, true, used), tail(br))
    }
}

/// Bind post-guard `body_0` SSA block parameters back to source parameter names, creating mutable slots
/// where needed.
pub fn xa_air_l_bind_body_params_mut(raw_pnames: Val, bnames: Val, env: Val, bparams_acc: Val, st: Val) -> Val {
    if raw_pnames.is_none() {
        vec![env, reverse(bparams_acc), st]
    } else {
        let raw_nm = head(raw_pnames);
        let bnm = head(bnames);
        let br = xa_air_l_bind_lex(raw_nm, bnm, env, st);
        xa_air_l_bind_body_params_mut(tail(raw_pnames), tail(bnames), head(br), cons(vec![bnm, "val", None], bparams_acc), tail(br))
    }
}

/// Emit `l.load` instructions at offsets `36 + 8*i` from `l.clo.self` to unpack captured closure
/// variables into the lambda entry environment.
pub fn xa_air_l_emit_lam_caps_loop(caps: Val, self_clo: Val, idx: Val, env: Val, st: Val) -> Val {
    if caps.is_none() {
        cons(env, st)
    } else {
        let orig_nm = head(head(caps));
        let off = al_wrap((36 + al_wrap((8 * idx))));
        let lr = xa_air_l_emit1(
            "cap",
            "val",
            "l.load",
            vec![vec![sym("imm-type"), "val"], vec![sym("var"), self_clo], vec![sym("imm-i"), off]],
            st
        );
        let br = xa_air_l_bind_lex(orig_nm, head(lr), env, tail(lr));
        xa_air_l_emit_lam_caps_loop(tail(caps), self_clo, al_wrap((idx + 1)), head(br), tail(br))
    }
}

/// Mint a unique lifted lambda function name `__air_lam_<root>_<id>` avoiding collisions with existing signatures.
pub fn xa_air_l_fresh_lam_name(root_fn: Val, lam_id: Val, fn_sigs: Val) -> Val {
    let cand = xa_cat4("__air_lam_", root_fn, "_", number_to_string(lam_id));
    if (xa_sb_has_p(cand, fn_sigs)).is_none() {
        cons(cand, al_wrap((lam_id + 1)))
    } else {
        xa_air_l_fresh_lam_name(root_fn, al_wrap((lam_id + 1)), fn_sigs)
    }
}

/// Extract `(var <ssa>)` operands for captured outer values to pass into `h.clo.new`.
pub fn xa_air_l_cap_vars_loop(caps: Val, acc: Val) -> Val {
    if caps.is_none() {
        reverse(acc)
    } else {
        xa_air_l_cap_vars_loop(tail(caps), cons(vec![sym("var"), tail(head(caps))], acc))
    }
}

/// Extract a compiler-injected leading `(__xa_lam_ret "<kind>")` return-guard directive from a lambda body,
/// returning `(cons kind-str remaining-body)` or `(cons nil body0)` when absent.
pub fn xa_air_l_extract_lam_ret(body0: Val) -> Val {
    if (pairp(body0) && pairp(tail(body0))) {
        let hd = head(body0);
        if (pairp(hd) &&
            al_truthy(&(xa_air_proper_list_p(hd))) &&
            (xa_list_len(hd) == 2) &&
            al_truthy(&(xa_air_l_sym_eq(head(hd), "__xa_lam_ret"))) &&
            stringp(nth(1, hd))) {
            cons(nth(1, hd), tail(body0))
        } else {
            cons(None, body0)
        }
    } else {
        cons(None, body0)
    }
}

/// Lambda-lift an anonymous `(lambda params body...)` into a top-level AIR function, record it in module
/// state, and emit `h.clo.new` with its captures.
pub fn xa_air_l_lower_lambda(pforms: Val, body0: Val, env: Val, st: Val) -> Val {
    if (!al_truthy(&(xa_air_proper_list_p(pforms)))) {
        cons(xa_air_err("air-lower: lambda params must be proper list"), st)
    } else {
        let pr = xa_air_l_parse_params_full(pforms);
        if al_truthy(&(xa_air_err_p(pr))) {
            cons(pr, st)
        } else {
            let pinfo = tail(pr);
            let params = nth(0, pinfo);
            let pguards = nth(1, pinfo);
            let raw_pnames = nth(2, pinfo);
            let lret = xa_air_l_extract_lam_ret(body0);
            let lam_ret_gk = head(lret);
            let body = xa_air_l_strip_contracts(tail(lret));
            if (xa_list_len(params) > 1030) {
                cons(xa_air_err("air-lower: Too many function parameters (max 1030)"), st)
            } else if body.is_none() {
                cons(xa_air_err("air-lower: empty lambda body"), st)
            } else {
                let bnd0 = xa_air_l_seed_param_names_set(raw_pnames, HashMap::new());
                let caps = xa_air_l_free_vars_loop(xa_air_l_push_bound_all(body, bnd0, None), env, st, HashMap::new(), None);
                let fn_sigs0 = xa_air_l_st_fnsigs(st);
                let root0 = {
                    let rf = xa_air_l_st_rootfn(st);
                    if (stringp(rf) && (rf.len() > 0)) {
                        rf
                    } else {
                        let cf = xa_air_l_st_fn(st);
                        if stringp(cf) {
                            cf
                        } else {
                            "fn"
                        }
                    }
                };
                let lnr = xa_air_l_fresh_lam_name(root0, xa_air_l_st_lamid(st), fn_sigs0);
                let lam_name = head(lnr);
                let nlam_id = tail(lnr);
                let retcnt = if (!lam_ret_gk.is_none()) {
                    1
                } else {
                    xa_air_l_infer_fn_retcnt(body, xa_append_fast(raw_pnames, caps), cons(fn_sigs0, true))
                };
                let rguards = if (lam_ret_gk.is_none() || (lam_ret_gk == "any")) {
                    None
                } else {
                    {
                        let gk = xa_air_l_guard_kind_sym(lam_ret_gk);
                        if gk.is_none() {
                            None
                        } else {
                            vec![gk]
                        }
                    }
                };
                if (retcnt > 8) {
                    cons(xa_air_err("values: more than 8 return values not supported"), st)
                } else {
                    let has_pguards = xa_air_l_has_nonnil_p(pguards);
                    let self_tgt = (if al_truthy(&(has_pguards)) { "body_0" } else { "entry" });
                    let sq = xa_air_l_scan_setq_names(body);
                    let eu = xa_air_l_seed_param_env(params, HashMap::new(), HashMap::new());
                    let used0 = tail(eu);
                    let st_lam1 = xa_air_l_st_inherit_uret(
                        st,
                        xa_air_l_st_mk_lam(
                            st,
                            lam_name,
                            xa_list_len(params),
                            retcnt,
                            fn_sigs0,
                            rguards,
                            self_tgt,
                            (if al_truthy(&(has_pguards)) { pguards } else { None }),
                            nlam_id,
                            sq,
                            root0,
                            used0
                        )
                    );
                    let st_ent0 = xa_air_l_open_blk("entry", params, None, st_lam1);
                    let cap_res = if caps.is_none() {
                        cons(HashMap::new(), st_ent0)
                    } else {
                        {
                            let scr = xa_air_l_emit1("sclo", "val", "l.clo.self", None, st_ent0);
                            xa_air_l_emit_lam_caps_loop(caps, head(scr), 0, HashMap::new(), tail(scr))
                        }
                    };
                    let env1 = head(cap_res);
                    let st_ent1 = tail(cap_res);
                    let prep = if (!al_truthy(&(has_pguards))) {
                        {
                            let se = xa_air_l_seed_param_env_mut(params, raw_pnames, env1, used0, st_ent1);
                            cons(nth(0, se), nth(2, se))
                        }
                    } else {
                        {
                            let gr = xa_air_l_emit_param_guards_loop(params, pguards, st_ent1, None);
                            let gvars = head(gr);
                            let st1 = xa_air_l_close_blk(xa_air_l_jump_term("body_0", gvars, tail(gr)), tail(gr));
                            let bvr = xa_air_l_fresh_vals_loop("bp_", xa_list_len(params), st1, None);
                            let bpnames = head(bvr);
                            let bp_specs = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(bpnames, None), None);
                            let st2 = xa_air_l_open_blk_mut("body_0", bp_specs, None, tail(bvr));
                            let bb = xa_air_l_bind_body_params_mut(raw_pnames, bpnames, env1, None, st2);
                            cons(nth(0, bb), nth(2, bb))
                        }
                    };
                    let res = xa_air_l_eval_seq(body, head(prep), true, xa_air_l_retcnt_capacity(retcnt), None, tail(prep));
                    let vres = head(res);
                    let st_end = tail(res);
                    if al_eq(head(vres), sym("err")) {
                        cons(xa_air_err(nth(1, vres)), st)
                    } else {
                        let raw_blks = reverse(xa_air_l_st_fblks(st_end));
                        let bi = xa_air_l_build_blks_loop(
                            raw_blks,
                            0,
                            xa_air_l_st_loophdr(st_end),
                            self_tgt,
                            None,
                            HashMap::new(),
                            None,
                            0,
                            HashMap::new()
                        );
                        let rets = xa_air_l_n_vals(xa_air_l_retcnt_capacity(retcnt), None);
                        let lam_caps = xa_air_l_st_rcaps(st_end);
                        let lam_fn = xa_air_mk_fn(
                            lam_name,
                            params,
                            rets,
                            0,
                            lam_caps,
                            xa_air_list_to_vec(nth(0, bi)),
                            nth(1, bi),
                            nth(2, bi),
                            nth(3, bi),
                            (if (retcnt < 0) { vec!["var-results"] } else { None })
                        );
                        let fn_sigs1 = xa_sb_put(
                            lam_name,
                            vec![xa_list_len(params), retcnt, lam_caps, rguards],
                            xa_air_l_st_fnsigs(st_end)
                        );
                        let nlifted = cons(lam_fn, xa_air_l_st_lifted(st_end));
                        let st_back = xa_air_l_st_restore_lam(st, st_end, fn_sigs1, nlifted);
                        let cattrs = xa_air_l_caps_attrs(lam_caps);
                        let st_cap = xa_air_l_st_add_cap(st_back, lam_caps);
                        let clo_args = cons(vec![sym("imm-sym"), lam_name], xa_air_l_cap_vars_loop(caps, None));
                        let cr = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", clo_args, cattrs, st_cap);
                        cons(xa_air_ok(head(cr)), tail(cr))
                    }
                }
            }
        }
    }
}

/// Unbox raw-f64-struct constructor fields: an `h.check` of kind `f64` (trapping with `type` like a field type guard;
/// dropped when the field is proven f64) then `h.f64.unbox`, which reuses the raw register of a same-block f64 result
/// whose box H->L lowering then elides.
pub fn xa_air_l_unbox_f64_loop(vnames: Val, st: Val, acc: Val) -> Val {
    if vnames.is_none() {
        cons(reverse(acc), st)
    } else {
        let v = head(vnames);
        let cr = xa_air_l_emit1("fc", "val", "h.check", vec![vec![sym("imm-kind"), "f64"], vec![sym("var"), v]], st);
        let ur = xa_air_l_emit1("fu", "f64", "h.f64.unbox", vec![vec![sym("var"), head(cr)]], tail(cr));
        xa_air_l_unbox_f64_loop(tail(vnames), tail(ur), cons(head(ur), acc))
    }
}

/// Store unboxed `f64` or `i64` field values sequentially at byte offsets `16 + 8*i` of a freshly
/// allocated raw struct.
pub fn xa_air_l_store_raw_fields(mty: Val, p: Val, uvars: Val, idx: Val, st: Val) -> Val {
    if uvars.is_none() {
        st
    } else {
        let st1 = xa_air_l_emit_0(
            "l.store",
            vec![
                vec![sym("imm-type"), mty],
                vec![sym("var"), p],
                vec![sym("imm-i"), al_wrap((16 + al_wrap((idx * 8))))],
                vec![sym("var"), head(uvars)]
            ],
            st
        );
        xa_air_l_store_raw_fields(mty, p, tail(uvars), al_wrap((idx + 1)), st1)
    }
}

/// Strip an outer `(quote sym)` wrapper from a raw-struct tag argument if present.
pub fn xa_air_l_unwrap_tag_sym(tag_q: Val) -> Val {
    if (pairp(tag_q) &&
        al_truthy(&(xa_air_proper_list_p(tag_q))) &&
        al_truthy(&(xa_air_l_sym_eq(head(tag_q), "quote"))) &&
        pairp(tail(tag_q))) {
        nth(1, tag_q)
    } else {
        tag_q
    }
}

/// Lower `__xa_raw_f64_struct`: unbox f64 fields, allocate a subtag-120 object, store its tag and unboxed
/// fields, and tag as pointer 5.
pub fn xa_air_l_emit_raw_f64_struct(tag_q: Val, vnames: Val, st: Val) -> Val {
    let ur = xa_air_l_unbox_f64_loop(vnames, st, None);
    let uvars = head(ur);
    let st1 = tail(ur);
    let tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(tag_q), st1);
    let tag_v = head(tr);
    let st2 = tail(tr);
    let k = xa_list_len(uvars);
    let totb = al_wrap((16 + al_wrap((k * 8))));
    let hdr = al_wrap((al_wrap((totb * 256)) + 120));
    let pr = xa_air_l_emit1("rs", "ptr", "l.alloc", vec![vec![sym("imm-i"), totb], vec![sym("imm-i"), hdr]], st2);
    let p = head(pr);
    let __th_1 = xa_air_l_emit_0(
        "l.store",
        vec![
            vec![sym("imm-type"), "val"],
            vec![sym("var"), p],
            vec![sym("imm-i"), 8],
            vec![sym("var"), tag_v]
        ],
        tail(pr)
    );
    let __th_2 = xa_air_l_store_raw_fields("f64", p, uvars, 0, __th_1);
    xa_air_l_emit1("rfs", "val", "l.tag", vec![vec![sym("var"), p], vec![sym("imm-i"), 5]], __th_2)
}

/// Emit inline fixnum-shift fast paths plus bignum `rt_val_to_raw_i64` / `trap i64` slow paths to unbox
/// raw-i64-struct fields.
pub fn xa_air_l_unbox_i64_loop(vnames: Val, st: Val, acc: Val) -> Val {
    if vnames.is_none() {
        cons(reverse(acc), st)
    } else {
        let v = head(vnames);
        let wr = xa_air_l_emit1("iw", "i64", "l.val.bits", vec![vec![sym("var"), v]], st);
        let w = head(wr);
        let tgr = xa_air_l_emit1("itg", "i64", "l.and", vec![vec![sym("var"), w], vec![sym("imm-i"), 7]], tail(wr));
        let isf = xa_air_l_emit1(
            "ifx",
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 0]],
            tail(tgr)
        );
        let bf = xa_air_l_fresh_blk("rif_", tail(isf));
        let bs = xa_air_l_fresh_blk("ris_", tail(bf));
        let bd = xa_air_l_fresh_blk("rid_", tail(bs));
        let bt = xa_air_l_fresh_blk("rit_", tail(bd));
        let bb = xa_air_l_fresh_blk("rib_", tail(bt));
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), head(isf)],
                    vec![sym("blk-ref"), head(bf), None],
                    vec![sym("blk-ref"), head(bs), None]
                ],
                None,
                None
            ),
            tail(bb)
        );
        let st2 = xa_air_l_open_blk(head(bf), None, None, st1);
        let rfr = xa_air_l_emit1("irf", "i64", "l.sar", vec![vec![sym("var"), w], vec![sym("imm-i"), 3]], st2);
        let st3 = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), head(bd), vec![vec![sym("var"), head(rfr)]]]],
                None,
                None
            ),
            tail(rfr)
        );
        let st4 = xa_air_l_open_blk(head(bs), None, vec!["cold"], st3);
        let is6 = xa_air_l_emit1("ib6", "b1", "l.eq", vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 6]], st4);
        let st4a = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), head(is6)],
                    vec![sym("blk-ref"), head(bb), None],
                    vec![sym("blk-ref"), head(bt), None]
                ],
                None,
                None
            ),
            tail(is6)
        );
        let st4b = xa_air_l_open_blk(head(bt), None, vec!["cold"], st4a);
        let st4c = xa_air_l_close_blk(
            xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "i64"], vec![sym("var"), v]], None, None),
            st4b
        );
        let st4d = xa_air_l_open_blk(head(bb), None, vec!["cold"], st4c);
        let rsr = xa_air_l_emit1(
            "irs",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_val_to_raw_i64"], vec![sym("var"), v]],
            st4d
        );
        let st5 = xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), head(bd), vec![vec![sym("var"), head(rsr)]]]],
                None,
                None
            ),
            tail(rsr)
        );
        let rvr = xa_air_l_fresh_val("iru_", st5);
        let st6 = xa_air_l_open_blk(head(bd), vec![vec![head(rvr), "i64", None]], None, tail(rvr));
        xa_air_l_unbox_i64_loop(tail(vnames), st6, cons(head(rvr), acc))
    }
}

/// Lower `__xa_raw_i64_struct`: unbox i64 fields, allocate a subtag-152 object, store its tag and unboxed
/// fields, and tag as pointer 5.
pub fn xa_air_l_emit_raw_i64_struct(tag_q: Val, vnames: Val, st: Val) -> Val {
    let ur = xa_air_l_unbox_i64_loop(vnames, st, None);
    let rvars = head(ur);
    let st1 = tail(ur);
    let tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(tag_q), st1);
    let tag_v = head(tr);
    let st2 = tail(tr);
    let k = xa_list_len(rvars);
    let totb = al_wrap((16 + al_wrap((k * 8))));
    let hdr = al_wrap((al_wrap((totb * 256)) + 152));
    let pr = xa_air_l_emit1("rs", "ptr", "l.alloc", vec![vec![sym("imm-i"), totb], vec![sym("imm-i"), hdr]], st2);
    let p = head(pr);
    let __th_1 = xa_air_l_emit_0(
        "l.store",
        vec![
            vec![sym("imm-type"), "val"],
            vec![sym("var"), p],
            vec![sym("imm-i"), 8],
            vec![sym("var"), tag_v]
        ],
        tail(pr)
    );
    let __th_2 = xa_air_l_store_raw_fields("i64", p, rvars, 0, __th_1);
    xa_air_l_emit1("ris", "val", "l.tag", vec![vec![sym("var"), p], vec![sym("imm-i"), 5]], __th_2)
}

/// Lower constant-index `__xa_raw_f64_ref` on a raw f64 struct known to hold field `ci`: load the field and box it with
/// `h.f64.box` (elided by H->L lowering when only same-block f64 consumers use it).
pub fn xa_air_l_emit_raw_known_f64_ref(obj_v: Val, ci: Val, st: Val) -> Val {
    let fvr = xa_air_l_emit1(
        "rfv",
        "f64",
        "l.load",
        vec![
            vec![sym("imm-type"), "f64"],
            vec![sym("var"), obj_v],
            vec![sym("imm-i"), al_wrap((11 + al_wrap((al_wrap((ci - 1)) * 8))))]
        ],
        st
    );
    xa_air_l_emit1("rfb", "val", "h.f64.box", vec![vec![sym("var"), head(fvr)]], tail(fvr))
}

/// Lower constant-index `__xa_raw_i64_ref` on a raw i64 struct known to hold field `ci`: load the field and box it as a
/// fixnum, or as a bignum through cold `rt_i64_to_val` when it does not fit.
pub fn xa_air_l_emit_raw_known_i64_ref(obj_v: Val, ci: Val, st: Val) -> Val {
    let rvr = xa_air_l_emit1(
        "rrv",
        "i64",
        "l.load",
        vec![
            vec![sym("imm-type"), "i64"],
            vec![sym("var"), obj_v],
            vec![sym("imm-i"), al_wrap((11 + al_wrap((al_wrap((ci - 1)) * 8))))]
        ],
        st
    );
    let rv = head(rvr);
    let shr = xa_air_l_fresh_val("rsh_", tail(rvr));
    let ovfr = xa_air_l_fresh_val("rov_", tail(shr));
    let st1 = xa_air_l_emit_inst(
        xa_air_mk_inst(
            vec![vec![head(shr), "i64"], vec![head(ovfr), "b1"]],
            "l.mul.ovf",
            vec![vec![sym("var"), rv], vec![sym("imm-i"), 8]],
            None,
            None,
            None
        ),
        tail(ovfr)
    );
    let bo = xa_air_l_fresh_blk("rso_", st1);
    let bv = xa_air_l_fresh_blk("rsv_", tail(bo));
    let bj = xa_air_l_fresh_blk("rsj_", tail(bv));
    let st2 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(ovfr)],
                vec![sym("blk-ref"), head(bv), None],
                vec![sym("blk-ref"), head(bo), None]
            ],
            None,
            None
        ),
        tail(bj)
    );
    let fwr = xa_air_l_emit1(
        "rfx",
        "val",
        "l.fix.word",
        vec![vec![sym("var"), head(shr)]],
        xa_air_l_open_blk(head(bo), None, None, st2)
    );
    let st3 = xa_air_l_close_blk(
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(fwr)]]]],
            None,
            None
        ),
        tail(fwr)
    );
    let bvr = xa_air_l_emit1(
        "rbg",
        "val",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_i64_to_val"], vec![sym("var"), rv]],
        xa_air_l_open_blk(head(bv), None, vec!["cold"], st3)
    );
    let st4 = xa_air_l_close_blk(
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(bvr)]]]],
            None,
            None
        ),
        tail(bvr)
    );
    let resr = xa_air_l_fresh_val("rr_", st4);
    cons(head(resr), xa_air_l_open_blk(head(bj), vec![vec![head(resr), "val", None]], None, tail(resr)))
}

/// Field count of the raw struct (subtag `sub`) that symbol `e` names in `env` when it is a struct parameter whose
/// guard dominates the whole body (or was elided as proven): the third table of the function's FBIP slot. Else nil.
pub fn xa_air_l_known_raw_struct_nf(sub: Val, e: Val, env: Val, st: Val) -> Val {
    let fb = xa_air_l_st_fbip(st);
    if ((!pairp(fb)) || (!pairp(tail(fb))) || (!pairp(tail(tail(fb)))) || (!symbolp(e))) {
        None
    } else {
        let km = nth(2, fb);
        let vh = xa_sb_get_val(symbol_to_string(e), env);
        let hit = (if (stringp(vh) && (!km.is_none())) { xa_sb_get_val(vh, km) } else { None });
        if (pairp(hit) && (head(hit) == sub)) {
            tail(hit)
        } else {
            None
        }
    }
}

/// Map `(pname sub nf)` struct/tuple, `(pname 'opt kind)` optional and `(pname 'st (nf . tag))` exact boxed struct
/// parameter entries through the entry environment to SSA name -> `(sub . nf)` or `('opt . kind)`, and
/// `xa-air-l-sacc-key` of the SSA name -> `(nf . tag)`.
pub fn xa_air_l_known_struct_map(kst: Val, env: Val, acc: Val) -> Val {
    if kst.is_none() {
        acc
    } else {
        let it = head(kst);
        let vh = xa_sb_get_val(nth(0, it), env);
        let tag = nth(1, it);
        xa_air_l_known_struct_map(tail(kst), env, (if al_eq(tag, sym("notc")) { xa_sb_put(" ?notc", true, acc) } else { (if (!stringp(vh)) { acc } else { (if al_eq(tag, sym("st")) { xa_sb_put(xa_air_l_sacc_key(vh), nth(2, it), acc) } else { (if al_eq(tag, sym("vs")) { xa_sb_put(xa_vlin_sv_vs_key(vh), nth(2, it), acc) } else { (if (numberp(tag) || al_eq(tag, sym("opt"))) { xa_sb_put(vh, cons(tag, nth(2, it)), acc) } else { acc }) }) }) }) }))
    }
}

/// Map `(pname uniq base)` unique (`!T`) parameter entries through the entry environment to ownership entries at arena
/// depth 0 (the `__u:<param>` seeds).
pub fn xa_air_l_uniq_param_map(kst: Val, env: Val, acc: Val) -> Val {
    if kst.is_none() {
        acc
    } else {
        let vh = xa_sb_get_val(nth(0, head(kst)), env);
        xa_air_l_uniq_param_map(tail(kst), env, if (stringp(vh) && al_eq(nth(1, head(kst)), sym("uniq"))) {
            xa_sb_put(xa_air_l_uniq_key(nth(0, head(kst)), vh), cons(nth(2, head(kst)), 0), acc)
        } else {
            acc
        })
    }
}

/// Explicit-stack walk behind xa-air-l-uniq-expr-base over `(expr . shadow)` items; `shadow` maps each name a walked
/// `let`/`let*`/`mv-let` binds to its `!T` kind ("" for a plain binder). Every value leaf must yield the one kind `acc`: a leaf
/// with no unique kind, or a second kind, fails the walk with nil, and a diverging leaf (`error`) adds no kind.
pub fn xa_air_l_uniq_walk(stk: Val, acc: Val, env: Val, st: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let step = xa_air_l_uniq_step(head(head(stk)), tail(head(stk)), env, st);
        if step.is_none() {
            None
        } else if al_eq(step, sym("div")) {
            xa_air_l_uniq_walk(tail(stk), acc, env, st)
        } else if stringp(step) {
            if (acc.is_none() || (acc == step)) {
                xa_air_l_uniq_walk(tail(stk), step, env, st)
            } else {
                None
            }
        } else {
            xa_air_l_uniq_walk(xa_append_fast(step, tail(stk)), acc, env, st)
        }
    }
}

/// One xa-air-l-uniq-walk step: the unique container kind leaf `e` yields, `'div` for a form that never returns, the
/// `(expr . shadow)` items (join arms, an update target, a `__xa_uniq` initializer) that decide its kind, or nil.
pub fn xa_air_l_uniq_step(e: Val, sh: Val, env: Val, st: Val) -> Val {
    if symbolp(e) {
        xa_air_l_uniq_sym_sh(e, sh, env, st)
    } else if (!(pairp(e) && symbolp(head(e)) && (!head(e).is_none()) && al_truthy(&(xa_air_proper_list_p(e))))) {
        None
    } else {
        xa_air_l_uniq_form_step(symbol_to_string(head(e)), tail(e), sh, env, st)
    }
}

/// Kind a symbol leaf owns: a walked `let` binder shadows the function scope (a `!T` binder owns its kind, a plain
/// binder none); any other name owns what xa-air-l-uniq-sym-base finds for it in the function scope.
pub fn xa_air_l_uniq_sym_sh(e: Val, sh: Val, env: Val, st: Val) -> Val {
    let nm = (if (e.is_none() || al_eq(e, true)) { "" } else { symbol_to_string(e) });
    if ((!(nm == "")) && al_truthy(&(xa_sb_has_p(nm, sh)))) {
        let k = xa_sb_get_val(nm, sh);
        if (k == "") {
            None
        } else {
            k
        }
    } else {
        xa_air_l_uniq_sym_base(e, env, st)
    }
}

/// Step for a call form `(hn . args)`: a join yields its value arms (a two-armed `if`, which falls through to a shared
/// nil, yields none), `__xa_uniq` its initializer (a contract `cc-borrow` read, or the nil-based marker of a typed match,
/// whose third slot is not `cc-borrow`, is entered or refused accordingly), `return-val` diverges, a local head yields no
/// kind and a module function head its `!T` return kind, else the builtin step.
pub fn xa_air_l_uniq_form_step(hn: Val, args: Val, sh: Val, env: Val, st: Val) -> Val {
    let argc = xa_list_len(args);
    if (hn == "if") {
        if (argc == 3) {
            vec![cons(nth(1, args), sh), cons(nth(2, args), sh)]
        } else {
            None
        }
    } else if (hn == "cond") {
        xa_air_l_uniq_cond_arms(args, sh, env, st, None)
    } else if (hn == "case") {
        if (argc >= 2) {
            xa_air_l_uniq_case_arms(tail(args), sh, None)
        } else {
            None
        }
    } else if (hn == "progn") {
        if (argc >= 1) {
            vec![cons(xa_air_l_uniq_last(args), sh)]
        } else {
            None
        }
    } else if ((hn == "let") || (hn == "let*")) {
        xa_air_l_uniq_let_arm(args, sh, st)
    } else if (hn == "mv-let") {
        xa_air_l_uniq_mvlet_arm(args, sh)
    } else if (hn == "__xa_uniq") {
        if ((argc >= 2) && (!((argc >= 3) && al_eq(nth(2, args), sym("cc-borrow"))))) {
            vec![cons(nth(1, args), sh)]
        } else {
            None
        }
    } else if (hn == "return-val") {
        sym("div")
    } else if ((!al_truthy(&(xa_bi_alias_p(hn)))) &&
        (al_truthy(&(xa_sb_has_p(hn, sh))) || al_truthy(&(xa_sb_has_p(hn, env))))) {
        None
    } else if ((!al_truthy(&(xa_bi_alias_p(hn)))) && al_truthy(&(xa_sb_has_p(hn, xa_air_l_st_fnsigs(st))))) {
        xa_air_l_uniq_call_base(hn, st)
    } else {
        xa_air_l_uniq_bi_step(xa_bi_name(hn), args, argc, sh, env, st)
    }
}

/// Builtin step: a fresh container's kind, an ownership-preserving update's target arm, `'div` for `error` (also its
/// `__xa_b_error` alias, the `match` fallthrough), or nil.
pub fn xa_air_l_uniq_bi_step(bn: Val, args: Val, argc: Val, sh: Val, env: Val, st: Val) -> Val {
    let fp = xa_air_l_uniq_fresh_base(bn, argc);
    let ui = (if fp.is_none() { xa_air_l_uniq_upd_idx(bn, argc) } else { -1 });
    if (!fp.is_none()) {
        fp
    } else if (ui >= 0) {
        vec![cons(nth(ui, args), sh)]
    } else if ((bn == "error") || (bn == "__xa_contract_fail")) {
        sym("div")
    } else if (al_truthy(&(xa_air_l_apply_vec_p(bn, args, env, st))) &&
        (!(al_truthy(&(xa_sb_has_p(symbol_to_string(head(args)), sh)))))) {
        "vec"
    } else {
        None
    }
}

/// Value arms of a `cond` whose every clause has a body and whose last test is an unshadowed `t`, `else` or
/// `otherwise` (a catch-all for codegen and the uniqueness checker alike, so no fallthrough yields nil), else nil.
pub fn xa_air_l_uniq_cond_arms(cls: Val, sh: Val, env: Val, st: Val, acc: Val) -> Val {
    if (!(pairp(cls) &&
        pairp(head(cls)) &&
        al_truthy(&(xa_air_proper_list_p(head(cls)))) &&
        pairp(tail(head(cls))))) {
        None
    } else if pairp(tail(cls)) {
        xa_air_l_uniq_cond_arms(tail(cls), sh, env, st, cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc))
    } else if al_truthy(&(xa_air_l_uniq_catch_all_p(head(head(cls)), sh, env, st))) {
        cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc)
    } else {
        None
    }
}

/// True for a `cond` test codegen (xa-air-l-is-cond-default-p) and the uniqueness checker both take as unconditional,
/// with no walked `let` binder shadowing the keyword.
pub fn xa_air_l_uniq_catch_all_p(tst: Val, sh: Val, env: Val, st: Val) -> Val {
    if symbolp(tst) {
        if (!tst.is_none()) {
            if al_truthy(&(xa_air_l_is_cond_default_p(tst, env, xa_air_l_st_fnsigs(st)))) {
                (!(al_truthy(&(xa_sb_has_p(symbol_to_string(tst), sh)))))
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

/// Value arms of `case` clauses that all have a body, the last one a `t`/`else` default, else nil.
pub fn xa_air_l_uniq_case_arms(cls: Val, sh: Val, acc: Val) -> Val {
    if (!(pairp(cls) &&
        pairp(head(cls)) &&
        al_truthy(&(xa_air_proper_list_p(head(cls)))) &&
        pairp(tail(head(cls))))) {
        None
    } else if pairp(tail(cls)) {
        xa_air_l_uniq_case_arms(tail(cls), sh, cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc))
    } else if al_truthy(&(xa_air_l_is_case_default_p(head(head(cls))))) {
        cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc)
    } else {
        None
    }
}

/// Body value of a walked `let`/`let*` as one arm whose shadow adds the binders, else nil for a malformed form.
pub fn xa_air_l_uniq_let_arm(args: Val, sh: Val, st: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && al_truthy(&(xa_air_proper_list_p(head(args))))) {
        let sh2 = xa_air_l_uniq_let_shadow(head(args), sh, xa_air_l_st_setqnames(st));
        if al_eq(sh2, sym("bad")) {
            None
        } else {
            vec![cons(xa_air_l_uniq_last(tail(args)), sh2)]
        }
    } else {
        None
    }
}

/// Last body form of a walked `mv-let` as one arm whose shadow adds its binders as plain names (the uniqueness checker
/// binds them shared), else nil for a malformed form or an empty body.
pub fn xa_air_l_uniq_mvlet_arm(args: Val, sh: Val) -> Val {
    if (pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        al_truthy(&(xa_air_proper_list_p(head(args))))) {
        let sh2 = xa_air_l_uniq_plain_shadow(head(args), sh);
        if al_eq(sh2, sym("bad")) {
            None
        } else {
            vec![cons(xa_air_l_uniq_last(tail(tail(args))), sh2)]
        }
    } else {
        None
    }
}

/// Shadow map extended with symbol binders that own nothing (""), or `'bad` for a non-symbol binder.
pub fn xa_air_l_uniq_plain_shadow(vars: Val, sh: Val) -> Val {
    if vars.is_none() {
        sh
    } else if ((!symbolp(head(vars))) || head(vars).is_none()) {
        sym("bad")
    } else {
        xa_air_l_uniq_plain_shadow(tail(vars), xa_sb_put(symbol_to_string(head(vars)), "", sh))
    }
}

/// Shadow map extended with a binding list in order: a binder whose initializer is a `(__xa_uniq "kind" ...)` cast (a
/// `!T` binding the uniqueness checker verified) owns that kind; any other binder, or a name `__xa_setq` mutates, owns
/// none (""); `'bad` for a malformed binding.
pub fn xa_air_l_uniq_let_shadow(bnds: Val, sh: Val, sq: Val) -> Val {
    if bnds.is_none() {
        sh
    } else {
        let b0 = xa_air_l_let_bind_name(head(bnds));
        if b0.is_none() {
            sym("bad")
        } else {
            xa_air_l_uniq_let_shadow(tail(bnds), xa_sb_put(
                head(b0),
                (if al_truthy(&(xa_sb_has_p(head(b0), sq))) { "" } else { xa_air_l_uniq_init_kind(nth(1, b0)) }),
                sh
            ), sq)
        }
    }
}

/// Kind a `!T` binder's `(__xa_uniq "kind" init ...)` initializer casts to, else "" (a contract's non-copying rebind of
/// a `cc-borrow` read owns nothing, see xa-cc-borrow-read-p).
pub fn xa_air_l_uniq_init_kind(rhs: Val) -> Val {
    if (pairp(rhs) &&
        symbolp(head(rhs)) &&
        (!head(rhs).is_none()) &&
        (symbol_to_string(head(rhs)) == "__xa_uniq") &&
        pairp(tail(rhs)) &&
        pairp(tail(tail(rhs))) &&
        stringp(nth(1, rhs)) &&
        (!(al_truthy(&(xa_cc_borrow_read_p(nth(2, rhs))))))) {
        nth(1, rhs)
    } else {
        ""
    }
}

/// Last element of a non-empty proper list.
pub fn xa_air_l_uniq_last(xs: Val) -> Val {
    if pairp(tail(xs)) {
        xa_air_l_uniq_last(tail(xs))
    } else {
        head(xs)
    }
}

/// Lower constant-index `__xa_raw_{f64,i64}_ref`: check tag/subtag via `h.is`, refine to the exact raw-struct kind
/// after the subtag check, verify header size, load and box the raw field (with overflow-to-bignum for i64), or
/// fall back to `rt_b_vec_ref`.
pub fn xa_air_l_emit_raw_checked_ref(sub: Val, obj_v: Val, ci: Val, st: Val) -> Val {
    let reqb = al_wrap((16 + al_wrap((ci * 8))));
    let off = al_wrap((11 + al_wrap((al_wrap((ci - 1)) * 8))));
    let kstr = (if (sub == 120) { "raw-f64-struct" } else { "raw-i64-struct" });
    let kr = xa_air_l_emit1("rsk", "b1", "h.is", vec![vec![sym("imm-kind"), kstr], vec![sym("var"), obj_v]], st);
    let bl = xa_air_l_fresh_blk("rsl_", tail(kr));
    let bf = xa_air_l_fresh_blk("rsf_", tail(bl));
    let bs = xa_air_l_fresh_blk("rss_", tail(bf));
    let bj = xa_air_l_fresh_blk("rsj_", tail(bs));
    let st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(kr)],
                vec![sym("blk-ref"), head(bl), None],
                vec![sym("blk-ref"), head(bs), None]
            ],
            None,
            None
        ),
        tail(bj)
    );
    let st2 = xa_air_l_open_blk(head(bl), None, None, st1);
    let vrv = xa_air_l_emit1(
        "rsr",
        "val",
        "h.refine",
        vec![vec![sym("var"), obj_v], vec![sym("imm-fact"), vec!["kind", kstr]]],
        st2
    );
    let rv = head(vrv);
    let hdrr = xa_air_l_emit1(
        "rhdr",
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), rv], vec![sym("imm-i"), -5]],
        tail(vrv)
    );
    let szr = xa_air_l_emit1(
        "rsz",
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 8]],
        tail(hdrr)
    );
    let szok = xa_air_l_emit1(
        "rlen",
        "b1",
        "l.uge",
        vec![vec![sym("var"), head(szr)], vec![sym("imm-i"), reqb]],
        tail(szr)
    );
    let st3 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), head(szok)],
                vec![sym("blk-ref"), head(bf), None],
                vec![sym("blk-ref"), head(bs), None]
            ],
            None,
            None
        ),
        tail(szok)
    );
    let st4 = xa_air_l_open_blk(head(bf), None, None, st3);
    let st5 = if (sub == 120) {
        {
            let fvr = xa_air_l_emit1(
                "rfv",
                "f64",
                "l.load",
                vec![vec![sym("imm-type"), "f64"], vec![sym("var"), rv], vec![sym("imm-i"), off]],
                st4
            );
            let bpr = xa_air_l_emit1(
                "fbp",
                "ptr",
                "l.alloc",
                vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]],
                tail(fvr)
            );
            let st4a = xa_air_l_emit_0(
                "l.store",
                vec![
                    vec![sym("imm-type"), "f64"],
                    vec![sym("var"), head(bpr)],
                    vec![sym("imm-i"), 8],
                    vec![sym("var"), head(fvr)]
                ],
                tail(bpr)
            );
            let bxr = xa_air_l_emit1(
                "fbx",
                "val",
                "l.tag",
                vec![vec![sym("var"), head(bpr)], vec![sym("imm-i"), 5]],
                st4a
            );
            xa_air_l_close_blk(
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(bxr)]]]],
                    None,
                    None
                ),
                tail(bxr)
            )
        }
    } else {
        {
            let rvr = xa_air_l_emit1(
                "rrv",
                "i64",
                "l.load",
                vec![vec![sym("imm-type"), "i64"], vec![sym("var"), rv], vec![sym("imm-i"), off]],
                st4
            );
            let iv = head(rvr);
            let shr = xa_air_l_fresh_val("rsh_", tail(rvr));
            let ovfr = xa_air_l_fresh_val("rov_", tail(shr));
            let st4a = xa_air_l_emit_inst(
                xa_air_mk_inst(
                    vec![vec![head(shr), "i64"], vec![head(ovfr), "b1"]],
                    "l.mul.ovf",
                    vec![vec![sym("var"), iv], vec![sym("imm-i"), 8]],
                    None,
                    None,
                    None
                ),
                tail(ovfr)
            );
            let bo = xa_air_l_fresh_blk("rso_", st4a);
            let bv = xa_air_l_fresh_blk("rsv_", tail(bo));
            let st4b = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    vec![
                        vec![sym("var"), head(ovfr)],
                        vec![sym("blk-ref"), head(bv), None],
                        vec![sym("blk-ref"), head(bo), None]
                    ],
                    None,
                    None
                ),
                tail(bv)
            );
            let st4c = xa_air_l_open_blk(head(bo), None, None, st4b);
            let fwr = xa_air_l_emit1("rfx", "val", "l.fix.word", vec![vec![sym("var"), head(shr)]], st4c);
            let st4d = xa_air_l_close_blk(
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(fwr)]]]],
                    None,
                    None
                ),
                tail(fwr)
            );
            let st4e = xa_air_l_open_blk(head(bv), None, vec!["cold"], st4d);
            let bvr = xa_air_l_emit1(
                "rbg",
                "val",
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_i64_to_val"], vec![sym("var"), iv]],
                st4e
            );
            xa_air_l_close_blk(
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(bvr)]]]],
                    None,
                    None
                ),
                tail(bvr)
            )
        }
    };
    let st6 = xa_air_l_open_blk(head(bs), None, vec!["cold"], st5);
    let cir = xa_air_l_emit_int(ci, st6);
    let svr = xa_air_l_emit1(
        "rsv",
        "val",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_b_vec_ref"], vec![sym("var"), obj_v], vec![sym("var"), head(cir)]],
        tail(cir)
    );
    let st7 = xa_air_l_close_blk(
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), head(bj), vec![vec![sym("var"), head(svr)]]]],
            None,
            None
        ),
        tail(svr)
    );
    let resr = xa_air_l_fresh_val("rr_", st7);
    let st8 = xa_air_l_open_blk(head(bj), vec![vec![head(resr), "val", None]], None, tail(resr));
    cons(head(resr), st8)
}

/// Return true when every byte of `s` from index `i` through `n - 1` is 7-bit ASCII (< 128).
pub fn xa_air_l_symcase_ascii_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_at(s, i) >= 128) {
        None
    } else {
        xa_air_l_symcase_ascii_p(s, al_wrap((i + 1)), n)
    }
}

/// Sample one discriminating byte from a symbol name (`>= 0` fixed offset, `-1` last, `-2` mid, `<= -100` clamped).
pub fn xa_air_l_symcase_byte_at(s: Val, sel: Val) -> Val {
    if (sel >= 0) {
        al_at(s, sel)
    } else if (sel == -1) {
        al_at(s, al_wrap((s.len() - 1)))
    } else if (sel <= -100) {
        let k = al_wrap((-100 - sel));
        let lst = al_wrap((s.len() - 1));
        al_at(s, (if (k < lst) { k } else { lst }))
    } else {
        al_at(s, (s.len() >> 1))
    }
}

/// Pack symbol length and up to two sampled bytes into a compact hash pre-key.
pub fn xa_air_l_symcase_key(s: Val, sel1: Val, sel2: Val) -> Val {
    let n = s.len();
    let b1 = (if sel1.is_none() { 0 } else { xa_air_l_symcase_byte_at(s, sel1) });
    let b2 = (if sel2.is_none() { 0 } else { xa_air_l_symcase_byte_at(s, sel2) });
    al_wrap((al_wrap((n << 16)) + al_wrap((al_wrap((b1 << 8)) + b2))))
}

/// Combine symbol length and three sampled bytes via shifts and XOR when two bytes cannot disambiguate all keys.
pub fn xa_air_l_symcase_key3(s: Val, sel1: Val, sel2: Val, sel3: Val) -> Val {
    let n = s.len();
    let b1 = xa_air_l_symcase_byte_at(s, sel1);
    let b2 = xa_air_l_symcase_byte_at(s, sel2);
    let b3 = xa_air_l_symcase_byte_at(s, sel3);
    (((al_wrap((n << 18)) ^ al_wrap((b1 << 11))) ^ al_wrap((b2 << 5))) ^ b3)
}

/// Build candidate byte-offset selectors `0..lim-1` plus `-1` (last byte) and `-2` (midpoint).
pub fn xa_air_l_symcase_cands_loop(cur: Val, lim: Val, acc: Val) -> Val {
    if (cur >= lim) {
        reverse(cons(-2, cons(-1, acc)))
    } else {
        xa_air_l_symcase_cands_loop(al_wrap((cur + 1)), lim, cons(cur, acc))
    }
}

/// Build clamped byte-offset selectors `-100 - k` for offsets `k` in `cur..lim-1` to distinguish mixed-length names.
pub fn xa_air_l_symcase_clamp_cands_loop(cur: Val, lim: Val, acc: Val) -> Val {
    if (cur >= lim) {
        reverse(acc)
    } else {
        xa_air_l_symcase_clamp_cands_loop(al_wrap((cur + 1)), lim, cons(al_wrap((-100 - cur)), acc))
    }
}

/// Take at most `n` leading elements of `xs` to bound the 3-byte selector triple search.
pub fn xa_air_l_symcase_take(xs: Val, n: Val, acc: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        reverse(acc)
    } else {
        xa_air_l_symcase_take(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Test whether a 0-, 1-, or 2-byte selector tuple assigns a unique pre-key to every symbol entry.
pub fn xa_air_l_symcase_pair_keys(syms: Val, sel1: Val, sel2: Val, seen: Val, acc: Val) -> Val {
    if syms.is_none() {
        reverse(acc)
    } else {
        let it = head(syms);
        let k = xa_air_l_symcase_key(head(it), sel1, sel2);
        if al_truthy(&(xa_sb_has_p(k, seen))) {
            None
        } else {
            xa_air_l_symcase_pair_keys(tail(syms), sel1, sel2, xa_sb_put(k, true, seen), cons(cons(k, it), acc))
        }
    }
}

/// Test whether a 3-byte selector triple assigns a unique pre-key to every symbol entry.
pub fn xa_air_l_symcase_pair_keys3(syms: Val, sel1: Val, sel2: Val, sel3: Val, seen: Val, acc: Val) -> Val {
    if syms.is_none() {
        reverse(acc)
    } else {
        let it = head(syms);
        let k = xa_air_l_symcase_key3(head(it), sel1, sel2, sel3);
        if al_truthy(&(xa_sb_has_p(k, seen))) {
            None
        } else {
            xa_air_l_symcase_pair_keys3(tail(syms), sel1, sel2, sel3, xa_sb_put(k, true, seen), cons(cons(k, it), acc))
        }
    }
}

/// Search pairs of byte-offset selectors for a collision-free symbol pre-key.
pub fn xa_air_l_symcase_find_sels2(syms: Val, c1: Val, rem2: Val, allc: Val) -> Val {
    if c1.is_none() {
        None
    } else if rem2.is_none() {
        let nx = tail(c1);
        if (nx.is_none() || tail(nx).is_none()) {
            None
        } else {
            xa_air_l_symcase_find_sels2(syms, nx, tail(nx), allc)
        }
    } else {
        let res = xa_air_l_symcase_pair_keys(syms, head(c1), head(rem2), None, None);
        if (!res.is_none()) {
            vec![head(c1), head(rem2), res]
        } else {
            xa_air_l_symcase_find_sels2(syms, c1, tail(rem2), allc)
        }
    }
}

/// Try single byte-offset selectors first before falling back to 2-byte selector pairs.
pub fn xa_air_l_symcase_find_sels1(syms: Val, cands: Val, allc: Val) -> Val {
    if cands.is_none() {
        xa_air_l_symcase_find_sels2(syms, allc, (if pairp(allc) { tail(allc) } else { None }), allc)
    } else {
        let res = xa_air_l_symcase_pair_keys(syms, head(cands), None, None, None);
        if (!res.is_none()) {
            vec![head(cands), None, res]
        } else {
            xa_air_l_symcase_find_sels1(syms, tail(cands), allc)
        }
    }
}

/// Search ordered selector triples from the candidate list for a collision-free 3-byte pre-key.
pub fn xa_air_l_symcase_find_sels3(syms: Val, c1: Val, c2: Val, c3: Val) -> Val {
    if c1.is_none() {
        None
    } else if (c2.is_none() || tail(c2).is_none()) {
        if tail(c1).is_none() {
            None
        } else {
            let n2 = tail(tail(c1));
            xa_air_l_symcase_find_sels3(syms, tail(c1), n2, (if pairp(n2) { tail(n2) } else { None }))
        }
    } else if c3.is_none() {
        xa_air_l_symcase_find_sels3(syms, c1, tail(c2), tail(tail(c2)))
    } else {
        let r = xa_air_l_symcase_pair_keys3(syms, head(c1), head(c2), head(c3), None, None);
        if (!r.is_none()) {
            vec![head(c1), head(c2), head(c3), r]
        } else {
            xa_air_l_symcase_find_sels3(syms, c1, c2, tail(c3))
        }
    }
}

/// Find the simplest collision-free byte-selector tuple (0, 1, 2, or 3 bytes) distinguishing all case symbols.
pub fn xa_air_l_symcase_find_sels(syms: Val, minlen: Val, maxlen: Val) -> Val {
    let res0 = xa_air_l_symcase_pair_keys(syms, None, None, None, None);
    if (!res0.is_none()) {
        vec![None, None, None, res0]
    } else {
        let lim = (if (minlen < 16) { minlen } else { 16 });
        let clim = (if (maxlen < 16) { maxlen } else { 16 });
        let cands = xa_append_fast(
            xa_air_l_symcase_cands_loop(0, lim, None),
            xa_air_l_symcase_clamp_cands_loop(lim, clim, None)
        );
        let r12 = xa_air_l_symcase_find_sels1(syms, cands, cands);
        if (!r12.is_none()) {
            vec![head(r12), nth(1, r12), None, nth(2, r12)]
        } else {
            let r3 = xa_air_l_symcase_pair_keys3(syms, 0, -2, -1, None, None);
            if (!r3.is_none()) {
                vec![0, -2, -1, r3]
            } else {
                let tc = xa_air_l_symcase_take(cands, 12, None);
                xa_air_l_symcase_find_sels3(syms, tc, (if pairp(tc) { tail(tc) } else { None }), (if (pairp(tc) && pairp(tail(tc))) { tail(tail(tc)) } else { None }))
            }
        }
    }
}

/// Round a symbol count up to the next power of two (minimum `p`) for perfect-hash table sizing.
pub fn xa_air_l_symcase_next_pow2(n: Val, p: Val) -> Val {
    if (p >= n) {
        p
    } else {
        xa_air_l_symcase_next_pow2(n, al_wrap((p * 2)))
    }
}

/// Test whether `((key * mult) >> sh) & mask` maps every symbol pre-key to a distinct table slot.
pub fn xa_air_l_symcase_try_slots(klist: Val, mask: Val, mult: Val, sh: Val, smap: Val) -> Val {
    if klist.is_none() {
        smap
    } else {
        let it = head(klist);
        let key = head(it);
        let slot = ((al_wrap((key * mult)) >> (sh & 63)) & mask);
        if al_truthy(&(xa_sb_has_p(slot, smap))) {
            None
        } else {
            xa_air_l_symcase_try_slots(tail(klist), mask, mult, sh, xa_sb_put(slot, tail(it), smap))
        }
    }
}

/// Search candidate right-shift amounts for a collision-free multiplicative perfect hash.
pub fn xa_air_l_symcase_try_shifts(klist: Val, mask: Val, mult: Val, shifts: Val) -> Val {
    if shifts.is_none() {
        None
    } else {
        let sh = head(shifts);
        let hit = xa_air_l_symcase_try_slots(klist, mask, mult, sh, None);
        if (!hit.is_none()) {
            cons(sh, hit)
        } else {
            xa_air_l_symcase_try_shifts(klist, mask, mult, tail(shifts))
        }
    }
}

/// Search candidate hash multipliers for a collision-free slot mapping.
pub fn xa_air_l_symcase_try_mults(klist: Val, mask: Val, mults: Val, shifts: Val) -> Val {
    if mults.is_none() {
        None
    } else {
        let mult = head(mults);
        let hit = xa_air_l_symcase_try_shifts(klist, mask, mult, shifts);
        if (!hit.is_none()) {
            cons(mult, hit)
        } else {
            xa_air_l_symcase_try_mults(klist, mask, tail(mults), shifts)
        }
    }
}

/// Search candidate power-of-two table sizes (up to 256) for a minimal collision-free perfect hash.
pub fn xa_air_l_symcase_try_ms(klist: Val, ms: Val, mults: Val, shifts: Val) -> Val {
    if ms.is_none() {
        None
    } else {
        let m = head(ms);
        let hit = xa_air_l_symcase_try_mults(klist, al_wrap((m - 1)), mults, shifts);
        if (!hit.is_none()) {
            vec![m, head(hit), head(tail(hit)), tail(tail(hit))]
        } else {
            xa_air_l_symcase_try_ms(klist, tail(ms), mults, shifts)
        }
    }
}

/// Solve an O(1) multiplicative perfect hash `(sel1 sel2 msz mult sh smap sel3)` for a symbol `case`, or nil.
pub fn xa_air_l_symcase_solve(syms: Val, cnt: Val, minlen: Val, maxlen: Val) -> Val {
    let sels = xa_air_l_symcase_find_sels(syms, minlen, maxlen);
    if sels.is_none() {
        None
    } else {
        let sel1 = head(sels);
        let sel2 = nth(1, sels);
        let sel3 = nth(2, sels);
        let klist = nth(3, sels);
        let m0 = xa_air_l_symcase_next_pow2(cnt, 4);
        let m1 = (if (al_wrap((m0 * 2)) < 256) { al_wrap((m0 * 2)) } else { 256 });
        let m2 = (if (al_wrap((m0 * 4)) < 256) { al_wrap((m0 * 4)) } else { 256 });
        let ms = (if (m0 > 256) { None } else { (if (m0 == 256) { vec![256] } else { (if (m1 == m2) { vec![m0, m1] } else { vec![m0, m1, m2] }) }) });
        let s1 = vec![16, 8, 0, 12, 4, 20, 24, 28, 22, 18, 14, 10, 6, 2, 26, 30, 32, 34, 36];
        let h1 = xa_air_l_symcase_try_ms(klist, ms, vec![1], vec![0, 8, 16, 1, 2, 4, 12, 20]);
        let sol = if (!h1.is_none()) {
            h1
        } else {
            xa_air_l_symcase_try_ms(klist, ms, vec![
                1103515245,
                1664525,
                2147483629,
                1597334677,
                2050157723,
                1839767929,
                134775813,
                2000000033,
                1013904223,
                48271
            ], s1)
        };
        if sol.is_none() {
            None
        } else {
            vec![sel1, sel2, head(sol), nth(1, sol), nth(2, sol), nth(3, sol), sel3]
        }
    }
}

/// Bucket canonical symbol names by first byte and length. Reject skewed tables rather than growing a linear search.
pub fn xa_air_l_symcase_prefix_slots(syms: Val, mask: Val, slots: Val) -> Val {
    if syms.is_none() {
        slots
    } else {
        let it = head(syms);
        let s = head(it);
        let k = (al_wrap((al_at(s, 0) + al_wrap((s.len() << 2)))) & mask);
        let bucket = xa_sb_get_val(k, slots);
        if (pairp(bucket) && pairp(tail(bucket)) && pairp(tail(tail(bucket)))) {
            None
        } else {
            xa_air_l_symcase_prefix_slots(tail(syms), mask, xa_sb_put(k, cons(tail(it), bucket), slots))
        }
    }
}

/// Prefer a cheap bounded prefix dispatch on medium-sized, well-distributed cases; keep the PHF for skewed names.
pub fn xa_air_l_symcase_prefix(syms: Val, cnt: Val) -> Val {
    if ((cnt >= 12) && (cnt <= 64)) {
        let n = xa_air_l_symcase_next_pow2(al_wrap((cnt * 2)), 32);
        let slots = xa_air_l_symcase_prefix_slots(syms, al_wrap((n - 1)), HashMap::new());
        if slots.is_none() {
            None
        } else {
            vec![sym("prefix"), n, slots]
        }
    } else {
        None
    }
}

/// Classify and deduplicate one `case` clause's keys (nil, t, PHF/non-PHF symbol, fixnum, other), keeping first match.
pub fn xa_air_l_case_scan_keys(keys: Val, arm_idx: Val, pst: Val, kept_p: Val) -> Val {
    if keys.is_none() {
        cons(kept_p, pst)
    } else {
        let k = head(keys);
        let rem = tail(keys);
        let seen_sym = nth(0, pst);
        let seen_fx = nth(1, pst);
        let seen_nil = nth(2, pst);
        let t_arm = nth(3, pst);
        let pi = nth(4, pst);
        let nonphf = nth(5, pst);
        let fi = nth(6, pst);
        let all_rev = nth(7, pst);
        if k.is_none() {
            if al_truthy(&(seen_nil)) {
                xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            } else {
                xa_air_l_case_scan_keys(rem, arm_idx, vec![seen_sym, seen_fx, true, t_arm, pi, nonphf, fi, cons(vec![None, None, arm_idx], all_rev)], true)
            }
        } else if (al_eq(k, true) || (symbolp(k) && (string_downcase(symbol_to_string(k)) == "t"))) {
            if (!t_arm.is_none()) {
                xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            } else {
                xa_air_l_case_scan_keys(rem, arm_idx, vec![seen_sym, seen_fx, seen_nil, arm_idx, pi, nonphf, fi, cons(vec![true, true, arm_idx], all_rev)], true)
            }
        } else if symbolp(k) {
            let orig = symbol_to_string(k);
            let low = string_downcase(orig);
            if al_truthy(&(xa_sb_has_p(low, seen_sym))) {
                xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            } else {
                let nsym = xa_sb_put(low, true, seen_sym);
                let slen = low.len();
                if ((slen >= 1) && (slen < 256) && al_truthy(&(xa_air_l_symcase_ascii_p(low, 0, slen)))) {
                    let pc = nth(1, pi);
                    let nmin = (if (pc == 0) { slen } else { (if (slen < nth(2, pi)) { slen } else { nth(2, pi) }) });
                    let nmax = (if (pc == 0) { slen } else { (if (slen > nth(3, pi)) { slen } else { nth(3, pi) }) });
                    let npi = vec![cons(vec![low, orig, arm_idx], nth(0, pi)), al_wrap((pc + 1)), nmin, nmax];
                    xa_air_l_case_scan_keys(rem, arm_idx, vec![
                        nsym,
                        seen_fx,
                        seen_nil,
                        t_arm,
                        npi,
                        nonphf,
                        fi,
                        cons(vec![sym("phf-sym"), orig, arm_idx], all_rev)
                    ], true)
                } else {
                    xa_air_l_case_scan_keys(rem, arm_idx, vec![
                        nsym,
                        seen_fx,
                        seen_nil,
                        t_arm,
                        pi,
                        cons(vec![orig, arm_idx], nonphf),
                        fi,
                        cons(vec![sym("nonphf-sym"), orig, arm_idx], all_rev)
                    ], true)
                }
            }
        } else if (numberp(k) && (!f64p(k)) && al_truthy(&(xa_air_l_fixnum_fits(k)))) {
            if al_truthy(&(xa_sb_has_p(k, seen_fx))) {
                xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            } else {
                let nfx = xa_sb_put(k, true, seen_fx);
                let fc = nth(1, fi);
                let nmin = (if (fc == 0) { k } else { (if (k < nth(2, fi)) { k } else { nth(2, fi) }) });
                let nmax = (if (fc == 0) { k } else { (if (k > nth(3, fi)) { k } else { nth(3, fi) }) });
                let nfi = vec![cons(cons(k, arm_idx), nth(0, fi)), al_wrap((fc + 1)), nmin, nmax];
                xa_air_l_case_scan_keys(rem, arm_idx, vec![seen_sym, nfx, seen_nil, t_arm, pi, nonphf, nfi, cons(vec![sym("fix"), k, arm_idx], all_rev)], true)
            }
        } else {
            xa_air_l_case_scan_keys(rem, arm_idx, vec![
                seen_sym,
                seen_fx,
                seen_nil,
                t_arm,
                pi,
                nonphf,
                fi,
                cons(vec![sym("other"), k, arm_idx], all_rev)
            ], true)
        }
    }
}

/// Scan `case` clauses up to the first default clause; return `(pst arms def-body)` or nil on malformed syntax.
pub fn xa_air_l_case_scan_clauses(cls: Val, pst: Val, arms_rev: Val, next_arm: Val) -> Val {
    if cls.is_none() {
        vec![pst, reverse(arms_rev), None]
    } else {
        let cl = head(cls);
        let rem = tail(cls);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            None
        } else {
            let hd = head(cl);
            let body = tail(cl);
            if al_truthy(&(xa_air_l_is_case_default_p(hd))) {
                vec![pst, reverse(arms_rev), body]
            } else if (pairp(hd) && (!al_truthy(&(xa_air_proper_list_p(hd))))) {
                None
            } else {
                let keys = (if hd.is_none() { None } else { (if pairp(hd) { hd } else { vec![hd] }) });
                if keys.is_none() {
                    xa_air_l_case_scan_clauses(rem, pst, arms_rev, next_arm)
                } else {
                    let kr = xa_air_l_case_scan_keys(keys, next_arm, pst, None);
                    if al_truthy(&(head(kr))) {
                        xa_air_l_case_scan_clauses(rem, tail(kr), cons(cons(next_arm, body), arms_rev), al_wrap((next_arm + 1)))
                    } else {
                        xa_air_l_case_scan_clauses(rem, tail(kr), arms_rev, next_arm)
                    }
                }
            }
        }
    }
}

/// Keep only keys that can still match in the fallback chain after tag-partitioned symbol PHF and/or fixnum dispatch.
pub fn xa_air_l_case_filter_rem(items: Val, use_sym: Val, use_fx: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        let kd = nth(0, it);
        let rem = tail(items);
        if (al_eq(kd, sym("phf-sym")) || al_eq(kd, sym("nonphf-sym"))) {
            if al_truthy(&(use_sym)) {
                xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc)
            } else {
                xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons(vec![sym("sym"), nth(1, it), nth(2, it)], acc))
            }
        } else if al_eq(kd, true) {
            if al_truthy(&(use_sym)) {
                xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc)
            } else {
                xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons(it, acc))
            }
        } else if al_eq(kd, sym("fix")) {
            if al_truthy(&(use_fx)) {
                xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc)
            } else {
                xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons(it, acc))
            }
        } else {
            xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons(it, acc))
        }
    }
}

/// Plan fast-path `case` lowering (symbol PHF and/or fixnum switch/BST plus remaining chain), or nil to use the linear chain.
pub fn xa_air_l_case_plan(cls: Val) -> Val {
    let init_pst = vec![
        HashMap::new(),
        HashMap::new(),
        None,
        None,
        vec![None, 0, 0, 0],
        None,
        vec![None, 0, 0, 0],
        None
    ];
    let sc = xa_air_l_case_scan_clauses(cls, init_pst, None, 0);
    if sc.is_none() {
        None
    } else {
        let pst = nth(0, sc);
        let arms = nth(1, sc);
        let def_body = nth(2, sc);
        let t_arm = nth(3, pst);
        let pi = nth(4, pst);
        let phf_syms = reverse(nth(0, pi));
        let phf_cnt = nth(1, pi);
        let phf_min = nth(2, pi);
        let phf_max = nth(3, pi);
        let nonphf = reverse(nth(5, pst));
        let fi = nth(6, pst);
        let fx_items = reverse(nth(0, fi));
        let fx_cnt = nth(1, fi);
        let fx_min = nth(2, fi);
        let fx_max = nth(3, fi);
        let all_items = reverse(nth(7, pst));
        let prefix = xa_air_l_symcase_prefix(phf_syms, phf_cnt);
        let sol = (if al_truthy(&(prefix)) { prefix } else { (if ((phf_cnt >= 4) && (phf_cnt <= 256)) { xa_air_l_symcase_solve(phf_syms, phf_cnt, phf_min, phf_max) } else { None }) });
        let use_sym = (!sol.is_none());
        let use_fx = (fx_cnt >= 4);
        if ((!al_truthy(&(use_sym))) && (!al_truthy(&(use_fx)))) {
            None
        } else {
            let sym_spec = (if al_truthy(&(use_sym)) { vec![sol, phf_min, phf_max, t_arm, nonphf] } else { None });
            let fx_spec = (if al_truthy(&(use_fx)) { vec![fx_items, fx_cnt, fx_min, fx_max] } else { None });
            let rem_items = xa_air_l_case_filter_rem(all_items, use_sym, use_fx, None);
            vec![arms, def_body, sym_spec, fx_spec, rem_items]
        }
    }
}

/// Allocate one shared arm block per reachable `case` clause and return `(arm-blk-map arm-blks st)`.
pub fn xa_air_l_case_alloc_arms(arms: Val, ab_map: Val, ab_acc: Val, st: Val) -> Val {
    if arms.is_none() {
        vec![ab_map, reverse(ab_acc), st]
    } else {
        let a = head(arms);
        let br = xa_air_l_fresh_blk("csa_", st);
        let ab = head(br);
        xa_air_l_case_alloc_arms(tail(arms), xa_sb_put(head(a), ab, ab_map), cons(cons(ab, tail(a)), ab_acc), tail(br))
    }
}

/// Emit AIR-L instructions loading and zero-extending one discriminating byte from symbol name `nm` (length `ln`).
pub fn xa_air_l_symcase_emit_byte(nm: Val, ln: Val, lm1_opt: Val, sel: Val, st: Val) -> Val {
    if (sel >= 0) {
        let rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.load",
            vec![vec![sym("imm-type"), "i8"], vec![sym("var"), nm], vec![sym("imm-i"), al_wrap((14 + sel))]],
            st
        );
        xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(rb)]],
            tail(rb)
        )
    } else if (sel == -1) {
        let ri = if lm1_opt.is_none() {
            xa_air_l_emit1("csi", "i64", "l.sub", vec![vec![sym("var"), ln], vec![sym("imm-i"), 1]], st)
        } else {
            cons(lm1_opt, st)
        };
        let rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.loadx",
            vec![
                vec![sym("imm-type"), "i8"],
                vec![sym("var"), nm],
                vec![sym("var"), head(ri)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 14]
            ],
            tail(ri)
        );
        xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(rb)]],
            tail(rb)
        )
    } else if (sel <= -100) {
        let k = al_wrap((-100 - sel));
        let rl = if lm1_opt.is_none() {
            xa_air_l_emit1("csl", "i64", "l.sub", vec![vec![sym("var"), ln], vec![sym("imm-i"), 1]], st)
        } else {
            cons(lm1_opt, st)
        };
        let rc = xa_air_l_emit1(
            "csc",
            "b1",
            "l.ult",
            vec![vec![sym("var"), head(rl)], vec![sym("imm-i"), k]],
            tail(rl)
        );
        let ri = xa_air_l_emit1(
            "csi",
            "i64",
            "l.select",
            vec![vec![sym("var"), head(rc)], vec![sym("var"), head(rl)], vec![sym("imm-i"), k]],
            tail(rc)
        );
        let rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.loadx",
            vec![
                vec![sym("imm-type"), "i8"],
                vec![sym("var"), nm],
                vec![sym("var"), head(ri)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 14]
            ],
            tail(ri)
        );
        xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(rb)]],
            tail(rb)
        )
    } else {
        let ri = xa_air_l_emit1("csi", "i64", "l.shr", vec![vec![sym("var"), ln], vec![sym("imm-i"), 1]], st);
        let rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.loadx",
            vec![
                vec![sym("imm-type"), "i8"],
                vec![sym("var"), nm],
                vec![sym("var"), head(ri)],
                vec![sym("imm-i"), 1],
                vec![sym("imm-i"), 14]
            ],
            tail(ri)
        );
        xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(rb)]],
            tail(rb)
        )
    }
}

/// Emit AIR-L instructions computing the packed length+bytes hash pre-key matching `xa-air-l-symcase-key`/`key3`.
pub fn xa_air_l_symcase_emit_key(nm: Val, ln: Val, lm1_opt: Val, sel1: Val, sel2: Val, sel3: Val, st: Val) -> Val {
    if (!sel3.is_none()) {
        let k0 = xa_air_l_emit1("csk", "i64", "l.shl", vec![vec![sym("var"), ln], vec![sym("imm-i"), 18]], st);
        let b1 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel1, tail(k0));
        let s1 = xa_air_l_emit1(
            "css",
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(b1)], vec![sym("imm-i"), 11]],
            tail(b1)
        );
        let k1 = xa_air_l_emit1(
            "csk",
            "i64",
            "l.xor",
            vec![vec![sym("var"), head(k0)], vec![sym("var"), head(s1)]],
            tail(s1)
        );
        let b2 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel2, tail(k1));
        let s2 = xa_air_l_emit1(
            "css",
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(b2)], vec![sym("imm-i"), 5]],
            tail(b2)
        );
        let k2 = xa_air_l_emit1(
            "csk",
            "i64",
            "l.xor",
            vec![vec![sym("var"), head(k1)], vec![sym("var"), head(s2)]],
            tail(s2)
        );
        let b3 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel3, tail(k2));
        xa_air_l_emit1(
            "csk",
            "i64",
            "l.xor",
            vec![vec![sym("var"), head(k2)], vec![sym("var"), head(b3)]],
            tail(b3)
        )
    } else {
        let k0 = xa_air_l_emit1("csk", "i64", "l.shl", vec![vec![sym("var"), ln], vec![sym("imm-i"), 16]], st);
        let k1 = if sel1.is_none() {
            k0
        } else {
            {
                let b1 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel1, tail(k0));
                let s1 = xa_air_l_emit1(
                    "css",
                    "i64",
                    "l.shl",
                    vec![vec![sym("var"), head(b1)], vec![sym("imm-i"), 8]],
                    tail(b1)
                );
                xa_air_l_emit1(
                    "csk",
                    "i64",
                    "l.or",
                    vec![vec![sym("var"), head(k0)], vec![sym("var"), head(s1)]],
                    tail(s1)
                )
            }
        };
        if sel2.is_none() {
            k1
        } else {
            let b2 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel2, tail(k1));
            xa_air_l_emit1(
                "csk",
                "i64",
                "l.or",
                vec![vec![sym("var"), head(k1)], vec![sym("var"), head(b2)]],
                tail(b2)
            )
        }
    }
}

/// Build dense `sw-arm` entries for all `0..lim-1` PHF slots, allocating a verification block for each occupied slot.
pub fn xa_air_l_symcase_build_slots(idx: Val, lim: Val, smap: Val, ab_map: Val, miss_b: Val, margs: Val, sw_acc: Val, sb_acc: Val, st: Val) -> Val {
    if (idx >= lim) {
        vec![reverse(sw_acc), reverse(sb_acc), st]
    } else {
        let hit = xa_sb_get_val(idx, smap);
        if hit.is_none() {
            xa_air_l_symcase_build_slots(al_wrap((idx + 1)), lim, smap, ab_map, miss_b, margs, cons(vec![sym("sw-arm"), idx, vec![sym("blk-ref"), miss_b, margs]], sw_acc), sb_acc, st)
        } else {
            let br = xa_air_l_fresh_blk("css_", st);
            let sb = head(br);
            let ab = xa_sb_get_val(nth(2, hit), ab_map);
            xa_air_l_symcase_build_slots(al_wrap((idx + 1)), lim, smap, ab_map, miss_b, margs, cons(vec![sym("sw-arm"), idx, vec![sym("blk-ref"), sb, margs]], sw_acc), cons(vec![sb, nth(1, hit), ab], sb_acc), tail(br))
        }
    }
}

/// Emit exact `h.eq` symbol verification blocks for every occupied PHF slot.
pub fn xa_air_l_symcase_emit_slot_blks(sblks: Val, subj: Val, miss_b: Val, st: Val) -> Val {
    if sblks.is_none() {
        st
    } else {
        let it = head(sblks);
        let sb = nth(0, it);
        let orig = nth(1, it);
        let ab = nth(2, it);
        let st1 = xa_air_l_open_blk_mut(sb, None, None, st);
        let sr = xa_air_l_emit_sym(orig, st1);
        let er = xa_air_l_emit1(
            "cse",
            "b1",
            "h.eq",
            vec![vec![sym("var"), subj], vec![sym("var"), head(sr)]],
            tail(sr)
        );
        let st2 = xa_air_l_close_blk(xa_air_l_br_term(head(er), ab, miss_b, tail(er)), tail(er));
        xa_air_l_symcase_emit_slot_blks(tail(sblks), subj, miss_b, st2)
    }
}

/// Emit the linear `h.eq` tail chain for excluded non-PHF symbol keys (empty, >= 256 bytes, or non-ASCII).
pub fn xa_air_l_symcase_emit_nonphf(items: Val, subj: Val, ab_map: Val, def_b: Val, st: Val) -> Val {
    let it = head(items);
    let rem = tail(items);
    let ab = xa_sb_get_val(nth(1, it), ab_map);
    let sr = xa_air_l_emit_sym(nth(0, it), st);
    let er = xa_air_l_emit1(
        "csne",
        "b1",
        "h.eq",
        vec![vec![sym("var"), subj], vec![sym("var"), head(sr)]],
        tail(sr)
    );
    if rem.is_none() {
        xa_air_l_close_blk(xa_air_l_br_term(head(er), ab, def_b, tail(er)), tail(er))
    } else {
        let br = xa_air_l_fresh_blk("csnt_", tail(er));
        let nb = head(br);
        let __th_1 = br;
        let __th_2 = tail(__th_1);
        let __th_3 = xa_air_l_close_blk(xa_air_l_br_term(head(er), ab, nb, tail(br)), __th_2);
        let __th_4 = xa_air_l_open_blk_mut(nb, None, None, __th_3);
        xa_air_l_symcase_emit_nonphf(rem, subj, ab_map, def_b, __th_4)
    }
}

/// Build a dense switch with one exact-match chain per nonempty bucket; misses keep the non-PHF fallback.
pub fn xa_air_l_symcase_prefix_arms(idx: Val, n: Val, slots: Val, miss_b: Val, margs: Val, arms: Val, checks: Val, st: Val) -> Val {
    if (idx >= n) {
        vec![reverse(arms), checks, st]
    } else {
        let bucket = xa_sb_get_val(idx, slots);
        let b = (if bucket.is_none() { cons(miss_b, st) } else { xa_air_l_fresh_blk("csp_", st) });
        xa_air_l_symcase_prefix_arms(al_wrap((idx + 1)), n, slots, miss_b, margs, cons(vec![sym("sw-arm"), idx, vec![sym("blk-ref"), head(b), margs]], arms), (if bucket.is_none() { checks } else { cons(cons(head(b), bucket), checks) }), tail(b))
    }
}

/// Compare the interned symbol, not just the hash, so an unlisted name can never select a case body.
pub fn xa_air_l_symcase_prefix_checks(checks: Val, subj: Val, ab_map: Val, miss_b: Val, st: Val) -> Val {
    if checks.is_none() {
        st
    } else {
        let entry = head(checks);
        let __th_1 = st;
        let __th_2 = xa_air_l_open_blk_mut(head(entry), None, None, __th_1);
        let __th_3 = xa_air_l_symcase_emit_nonphf(reverse(tail(entry)), subj, ab_map, miss_b, __th_2);
        xa_air_l_symcase_prefix_checks(tail(checks), subj, ab_map, miss_b, __th_3)
    }
}

/// Dispatch on a canonical name's first byte and length. Even an empty name has a NUL byte at offset zero.
pub fn xa_air_l_symcase_emit_prefix(nm: Val, ln: Val, subj: Val, sol: Val, ab_map: Val, miss_b: Val, st: Val) -> Val {
    let n = nth(1, sol);
    let br = xa_air_l_symcase_emit_byte(nm, ln, None, 0, st);
    let lr = xa_air_l_emit1("cspl", "i64", "l.shl", vec![vec![sym("var"), ln], vec![sym("imm-i"), 2]], tail(br));
    let kr = xa_air_l_emit1(
        "cspk",
        "i64",
        "l.add",
        vec![vec![sym("var"), head(br)], vec![sym("var"), head(lr)]],
        tail(lr)
    );
    let sr = xa_air_l_emit1(
        "csps",
        "i64",
        "l.and",
        vec![vec![sym("var"), head(kr)], vec![sym("imm-i"), al_wrap((n - 1))]],
        tail(kr)
    );
    let margs = xa_air_l_mut_blk_args(tail(sr));
    let ar = xa_air_l_symcase_prefix_arms(0, n, nth(2, sol), miss_b, margs, None, None, tail(sr));
    let sw = xa_air_mk_term(
        "switch",
        cons(
            vec![sym("var"), head(sr)],
            xa_append_fast(nth(0, ar), vec![vec![sym("blk-ref"), miss_b, margs]])
        ),
        None,
        None
    );
    let st1 = xa_air_l_close_blk(sw, nth(2, ar));
    xa_air_l_symcase_prefix_checks(nth(1, ar), subj, ab_map, miss_b, st1)
}

/// Emit the O(1) symbol dispatch subgraph and check its candidate names by identity.
pub fn xa_air_l_symcase_emit(sym_b: Val, subj: Val, sym_spec: Val, ab_map: Val, def_b: Val, st: Val) -> Val {
    let sol = nth(0, sym_spec);
    let t_arm = nth(3, sym_spec);
    let nonphf = nth(4, sym_spec);
    let mr = (if nonphf.is_none() { cons(def_b, st) } else { xa_air_l_fresh_blk("csnp_", st) });
    let miss_b = head(mr);
    let st0 = xa_air_l_open_blk_mut(sym_b, None, None, tail(mr));
    let st1 = if t_arm.is_none() {
        st0
    } else {
        {
            let tab = xa_sb_get_val(t_arm, ab_map);
            let tv = xa_air_l_emit_t(st0);
            let te = xa_air_l_emit1(
                "cst",
                "b1",
                "h.eq",
                vec![vec![sym("var"), subj], vec![sym("var"), head(tv)]],
                tail(tv)
            );
            let bp = xa_air_l_fresh_blk("csph_", tail(te));
            let __th_1 = bp;
            let __th_2 = tail(__th_1);
            let __th_3 = xa_air_l_close_blk(xa_air_l_br_term(head(te), tab, head(bp), tail(bp)), __th_2);
            xa_air_l_open_blk_mut(head(bp), None, None, __th_3)
        }
    };
    let subjr = xa_air_l_emit1(
        "cssr",
        "val",
        "h.refine",
        vec![vec![sym("var"), subj], vec![sym("imm-fact"), vec!["kind", "symbol"]]],
        st1
    );
    let nmr = xa_air_l_emit1(
        "csnm",
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(subjr)], vec![sym("imm-i"), 5]],
        tail(subjr)
    );
    let nm = head(nmr);
    let lnr = xa_air_l_emit1(
        "csln",
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), nm], vec![sym("imm-i"), 6]],
        tail(nmr)
    );
    let ln = head(lnr);
    let st2 = if al_eq(head(sol), sym("prefix")) {
        xa_air_l_symcase_emit_prefix(nm, ln, subj, sol, ab_map, miss_b, tail(lnr))
    } else {
        xa_air_l_symcase_emit_phf(nm, ln, subj, sym_spec, ab_map, miss_b, tail(lnr))
    };
    if nonphf.is_none() {
        st2
    } else {
        xa_air_l_symcase_emit_nonphf(nonphf, subj, ab_map, def_b, xa_air_l_open_blk_mut(miss_b, None, None, st2))
    }
}

/// Emit the multiplicative PHF when the bounded prefix buckets are unsuitable.
pub fn xa_air_l_symcase_emit_phf(nm: Val, ln: Val, subj: Val, sym_spec: Val, ab_map: Val, miss_b: Val, st: Val) -> Val {
    let sol = nth(0, sym_spec);
    let minlen = nth(1, sym_spec);
    let maxlen = nth(2, sym_spec);
    let sel1 = nth(0, sol);
    let sel2 = nth(1, sol);
    let msz = nth(2, sol);
    let mult = nth(3, sol);
    let sh = nth(4, sol);
    let smap = nth(5, sol);
    let sel3 = nth(6, sol);
    let lres = if (minlen == maxlen) {
        {
            let r = xa_air_l_emit1("cslk", "b1", "l.eq", vec![vec![sym("var"), ln], vec![sym("imm-i"), minlen]], st);
            vec![None, head(r), tail(r)]
        }
    } else {
        {
            let dr = xa_air_l_emit1("csld", "i64", "l.sub", vec![vec![sym("var"), ln], vec![sym("imm-i"), minlen]], st);
            let r = xa_air_l_emit1(
                "cslk",
                "b1",
                "l.ule",
                vec![vec![sym("var"), head(dr)], vec![sym("imm-i"), al_wrap((maxlen - minlen))]],
                tail(dr)
            );
            vec![(if (minlen == 1) { head(dr) } else { None }), head(r), tail(r)]
        }
    };
    let lm1_opt = nth(0, lres);
    let lok_v = nth(1, lres);
    let bh = xa_air_l_fresh_blk("csh_", nth(2, lres));
    let st2 = {
        let __th_1 = bh;
        let __th_2 = tail(__th_1);
        let __th_3 = xa_air_l_close_blk(xa_air_l_br_term(lok_v, head(bh), miss_b, tail(bh)), __th_2);
        xa_air_l_open_blk_mut(head(bh), None, None, __th_3)
    };
    let sr = if (sel1.is_none() && sel2.is_none() && sel3.is_none() && (mult == 1) && (sh == 16)) {
        cons(ln, st2)
    } else {
        {
            let kr = xa_air_l_symcase_emit_key(nm, ln, lm1_opt, sel1, sel2, sel3, st2);
            let pr = if (mult == 1) {
                kr
            } else {
                xa_air_l_emit1(
                    "csm",
                    "i64",
                    "l.mul",
                    vec![vec![sym("var"), head(kr)], vec![sym("imm-i"), mult]],
                    tail(kr)
                )
            };
            if (sh == 0) {
                pr
            } else {
                xa_air_l_emit1(
                    "csh",
                    "i64",
                    "l.shr",
                    vec![vec![sym("var"), head(pr)], vec![sym("imm-i"), sh]],
                    tail(pr)
                )
            }
        }
    };
    let slr = xa_air_l_emit1(
        "cssl",
        "i64",
        "l.and",
        vec![vec![sym("var"), head(sr)], vec![sym("imm-i"), al_wrap((msz - 1))]],
        tail(sr)
    );
    let margs = xa_air_l_mut_blk_args(tail(slr));
    let slb = xa_air_l_symcase_build_slots(0, msz, smap, ab_map, miss_b, margs, None, None, tail(slr));
    let sw_arms = nth(0, slb);
    let sblks = nth(1, slb);
    let sw_term = xa_air_mk_term(
        "switch",
        cons(
            vec![sym("var"), head(slr)],
            xa_append_fast(sw_arms, vec![vec![sym("blk-ref"), miss_b, margs]])
        ),
        None,
        None
    );
    let st3 = xa_air_l_close_blk(sw_term, nth(2, slb));
    xa_air_l_symcase_emit_slot_blks(sblks, subj, miss_b, st3)
}

/// Wrap each `(key . arm-idx)` pair into a singleton sorted run for bottom-up tail-recursive merge sort.
pub fn xa_air_l_case_fx_runs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_l_case_fx_runs(tail(xs), cons(vec![head(xs)], acc))
    }
}

/// Merge two sorted lists of `(key . arm-idx)` pairs by ascending fixnum key.
pub fn xa_air_l_case_fx_merge(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(head(a)) < head(head(b))) {
        xa_air_l_case_fx_merge(tail(a), b, cons(head(a), acc))
    } else {
        xa_air_l_case_fx_merge(a, tail(b), cons(head(b), acc))
    }
}

/// Perform one pairwise merge pass over a list of sorted fixnum-key runs.
pub fn xa_air_l_case_fx_merge_pass(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_air_l_case_fx_merge_pass(tail(tail(runs)), cons(xa_air_l_case_fx_merge(head(runs), head(tail(runs)), None), acc))
    }
}

/// Sort `(key . arm-idx)` runs to a single ascending list using bottom-up merge sort.
pub fn xa_air_l_case_fx_sort_loop(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_merge_pass(runs, None))
    }
}

/// Build `sw-arm` operands mapping each fixnum `(key . arm-idx)` entry to its shared arm block.
pub fn xa_air_l_case_fx_mk_arms(items: Val, ab_map: Val, margs: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        let ab = xa_sb_get_val(tail(it), ab_map);
        xa_air_l_case_fx_mk_arms(tail(items), ab_map, margs, cons(vec![sym("sw-arm"), head(it), vec![sym("blk-ref"), ab, margs]], acc))
    }
}

/// Emit a balanced binary search tree of `l.lt`/`l.eq` compares over sorted vector `arr` using an explicit worklist.
pub fn xa_air_l_case_fx_emit_bst(work: Val, arr: Val, kv: Val, ab_map: Val, def_b: Val, st: Val) -> Val {
    if work.is_none() {
        st
    } else {
        let item = head(work);
        let rem = tail(work);
        let blk = nth(0, item);
        let lo = nth(1, item);
        let hi = nth(2, item);
        let open_p = nth(3, item);
        let n = al_wrap((hi - lo));
        let st0 = (if al_truthy(&(open_p)) { st } else { xa_air_l_open_blk_mut(blk, None, None, st) });
        if (n == 1) {
            let e0 = al_vec_ref(arr, lo);
            let ab0 = xa_sb_get_val(tail(e0), ab_map);
            let cr = xa_air_l_emit1("csbe", "b1", "l.eq", vec![vec![sym("var"), kv], vec![sym("imm-i"), head(e0)]], st0);
            let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab0, def_b, tail(cr)), tail(cr));
            xa_air_l_case_fx_emit_bst(rem, arr, kv, ab_map, def_b, st1)
        } else if (n == 2) {
            let e0 = al_vec_ref(arr, lo);
            let ab0 = xa_sb_get_val(tail(e0), ab_map);
            let br1 = xa_air_l_fresh_blk("csb_", st0);
            let cr = xa_air_l_emit1(
                "csbe",
                "b1",
                "l.eq",
                vec![vec![sym("var"), kv], vec![sym("imm-i"), head(e0)]],
                tail(br1)
            );
            let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab0, head(br1), tail(cr)), tail(cr));
            xa_air_l_case_fx_emit_bst(cons(vec![head(br1), al_wrap((lo + 1)), hi, None], rem), arr, kv, ab_map, def_b, st1)
        } else {
            let mid = al_wrap((lo + (n >> 1)));
            let piv = head(al_vec_ref(arr, mid));
            let brl = xa_air_l_fresh_blk("csbl_", st0);
            let brr = xa_air_l_fresh_blk("csbr_", tail(brl));
            let cr = xa_air_l_emit1("csbl", "b1", "l.lt", vec![vec![sym("var"), kv], vec![sym("imm-i"), piv]], tail(brr));
            let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), head(brl), head(brr), tail(cr)), tail(cr));
            xa_air_l_case_fx_emit_bst(cons(vec![head(brl), lo, mid, None], cons(vec![head(brr), mid, hi, None], rem)), arr, kv, ab_map, def_b, st1)
        }
    }
}

/// Emit fixnum `case` dispatch inside `int-b`: unbox `k`, then emit a dense/small `switch` or O(log n) balanced BST.
pub fn xa_air_l_case_fx_emit(int_b: Val, subj: Val, bits_opt: Val, fx_spec: Val, ab_map: Val, def_b: Val, st: Val) -> Val {
    let fx_items = nth(0, fx_spec);
    let fx_cnt = nth(1, fx_spec);
    let fx_min = nth(2, fx_spec);
    let fx_max = nth(3, fx_spec);
    let span = ((fx_max - fx_min) + 1);
    let dense_p = ((span > 0) && ((span <= 256) && (span <= (al_wrap((2 * fx_cnt)) + 8))));
    let st0 = xa_air_l_open_blk_mut(int_b, None, None, st);
    let wr = if bits_opt.is_none() {
        xa_air_l_emit1("sww", "i64", "l.val.bits", vec![vec![sym("var"), subj]], st0)
    } else {
        cons(bits_opt, st0)
    };
    let kr = xa_air_l_emit1(
        "swk",
        "i64",
        "l.sar",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]],
        tail(wr)
    );
    if (al_truthy(&(dense_p)) || (fx_cnt < 8)) {
        let margs = xa_air_l_mut_blk_args(tail(kr));
        let sw_arms = xa_air_l_case_fx_mk_arms(fx_items, ab_map, margs, None);
        let sw_term = xa_air_mk_term(
            "switch",
            cons(vec![sym("var"), head(kr)], xa_append_fast(sw_arms, vec![vec![sym("blk-ref"), def_b, margs]])),
            None,
            None
        );
        xa_air_l_close_blk(sw_term, tail(kr))
    } else {
        let sorted = xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_runs(fx_items, None));
        let arr = xa_air_list_to_vec(sorted);
        xa_air_l_case_fx_emit_bst(vec![vec![int_b, 0, fx_cnt, true]], arr, head(kr), ab_map, def_b, tail(kr))
    }
}

/// Emit one condition check (`h.null?`, `h.eq`, or `h.equal`) for a fallback-chain `case` key item.
pub fn xa_air_l_case_emit_rem_test(it: Val, subj: Val, st: Val) -> Val {
    let kd = nth(0, it);
    let k = nth(1, it);
    if al_eq(kd, None) {
        xa_air_l_emit1("c", "b1", "h.null?", vec![vec![sym("var"), subj]], st)
    } else if al_eq(kd, true) {
        let r0 = xa_air_l_emit_t(st);
        xa_air_l_emit1(
            "c",
            "b1",
            "h.eq",
            vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
            tail(r0)
        )
    } else if al_eq(kd, sym("sym")) {
        let r0 = xa_air_l_emit_sym(k, st);
        xa_air_l_emit1(
            "c",
            "b1",
            "h.eq",
            vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
            tail(r0)
        )
    } else if al_eq(kd, sym("fix")) {
        let r0 = xa_air_l_emit_int(k, st);
        xa_air_l_emit1(
            "c",
            "b1",
            "h.eq",
            vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
            tail(r0)
        )
    } else {
        let r0 = xa_air_l_quote_eval(k, st);
        xa_air_l_emit1(
            "c",
            "b1",
            "h.equal",
            vec![vec![sym("var"), subj], vec![sym("var"), head(r0)]],
            tail(r0)
        )
    }
}

/// Emit the remaining linear chain over keys not handled by symbol PHF or fixnum dispatch, falling through to `def-b`.
pub fn xa_air_l_case_emit_rem_chain(items: Val, subj: Val, ab_map: Val, def_b: Val, st: Val) -> Val {
    let it = head(items);
    let rem = tail(items);
    let ab = xa_sb_get_val(nth(2, it), ab_map);
    let cr = xa_air_l_case_emit_rem_test(it, subj, st);
    if rem.is_none() {
        xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab, def_b, tail(cr)), tail(cr))
    } else {
        let br = xa_air_l_fresh_blk("csr_", tail(cr));
        let nb = head(br);
        let __th_1 = br;
        let __th_2 = tail(__th_1);
        let __th_3 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab, nb, tail(br)), __th_2);
        let __th_4 = xa_air_l_open_blk_mut(nb, None, None, __th_3);
        xa_air_l_case_emit_rem_chain(rem, subj, ab_map, def_b, __th_4)
    }
}

/// Lower each fast-path `case` arm block sequentially, finishing with the default block once all arms are emitted.
pub fn xa_air_l_step_sw_arm(arm_blks: Val, def_b: Val, def_body: Val, env: Val, in_tail: Val, want_mv: Val, jblk: Val, jcnt: Val, kstk: Val, st: Val) -> Val {
    if arm_blks.is_none() {
        let st1 = xa_air_l_open_blk_mut(def_b, None, None, st);
        if def_body.is_none() {
            let nr = xa_air_l_emit_nil(st1);
            xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
        } else {
            xa_air_l_eval_seq(def_body, env, in_tail, want_mv, cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st1)
        }
    } else {
        let arm = head(arm_blks);
        let ab = head(arm);
        let body = tail(arm);
        let rem = tail(arm_blks);
        let st1 = xa_air_l_open_blk_mut(ab, None, None, st);
        if body.is_none() {
            let nr = xa_air_l_emit_nil(st1);
            xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, cons(vec![sym("switch-after-arm"), rem, def_b, def_body, env, in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
        } else {
            xa_air_l_eval_seq(body, env, in_tail, want_mv, cons(vec![sym("switch-after-arm"), rem, def_b, def_body, env, in_tail, want_mv, jblk, jcnt], kstk), st1)
        }
    }
}

/// Lower a planned fast-path `case`: partition by scrutinee tag into symbol PHF, fixnum switch/BST, and remaining chain.
/// The symbol branch tests `h.is (kind symbol)`, so a constant scrutinee such as an inlined `nil` folds it away instead
/// of leaving the symbol name loads in a dead block that the AIR verifier rejects.
pub fn xa_air_l_emit_case_plan(subj: Val, plan: Val, env: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    let arms = nth(0, plan);
    let def_body = nth(1, plan);
    let sym_spec = nth(2, plan);
    let fx_spec = nth(3, plan);
    let rem_items = nth(4, plan);
    let has_sym = (!sym_spec.is_none());
    let has_fx = (!fx_spec.is_none());
    let has_rem = (!rem_items.is_none());
    let ar = xa_air_l_case_alloc_arms(arms, HashMap::new(), None, st);
    let ab_map = nth(0, ar);
    let arm_blks = nth(1, ar);
    let brd = xa_air_l_fresh_blk("csd_", nth(2, ar));
    let def_b = head(brd);
    let brj = xa_air_l_fresh_blk("csj_", tail(brd));
    let jblk = head(brj);
    let brn = if al_truthy(&(has_rem)) {
        xa_air_l_fresh_blk("csn_", tail(brj))
    } else {
        cons(def_b, tail(brj))
    };
    let next_b = head(brn);
    let brs = if al_truthy(&(has_sym)) {
        xa_air_l_fresh_blk("cssy_", tail(brn))
    } else {
        cons(None, tail(brn))
    };
    let sym_b = head(brs);
    let bri = if al_truthy(&(has_fx)) {
        xa_air_l_fresh_blk("csi_", tail(brs))
    } else {
        cons(None, tail(brs))
    };
    let int_b = head(bri);
    let st1 = tail(bri);
    let st2 = (if (al_truthy(&(has_sym)) && al_truthy(&(has_fx))) { {
        let brc = xa_air_l_fresh_blk("csci_", st1);
        let chk_b = head(brc);
        let wr = xa_air_l_emit1("csw", "i64", "l.val.bits", vec![vec![sym("var"), subj]], tail(brc));
        let tgr = xa_air_l_emit1(
            "cstg",
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let iss = xa_air_l_emit1(
            "cssm",
            "b1",
            "h.is",
            vec![vec![sym("imm-kind"), "symbol"], vec![sym("var"), subj]],
            tail(tgr)
        );
        let sa = xa_air_l_close_blk(xa_air_l_br_term(head(iss), sym_b, chk_b, tail(iss)), tail(iss));
        let sb = xa_air_l_symcase_emit(sym_b, subj, sym_spec, ab_map, def_b, sa);
        let sc = xa_air_l_open_blk_mut(chk_b, None, None, sb);
        let isf = xa_air_l_emit1("csfx", "b1", "l.eq", vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 0]], sc);
        let sd = xa_air_l_close_blk(xa_air_l_br_term(head(isf), int_b, next_b, tail(isf)), tail(isf));
        xa_air_l_case_fx_emit(int_b, subj, head(wr), fx_spec, ab_map, def_b, sd)
    } } else { (if al_truthy(&(has_sym)) { {
        let iss = xa_air_l_emit1(
            "cssm",
            "b1",
            "h.is",
            vec![vec![sym("imm-kind"), "symbol"], vec![sym("var"), subj]],
            st1
        );
        let sa = xa_air_l_close_blk(xa_air_l_br_term(head(iss), sym_b, next_b, tail(iss)), tail(iss));
        xa_air_l_symcase_emit(sym_b, subj, sym_spec, ab_map, def_b, sa)
    } } else { {
        let isf = xa_air_l_emit1(
            "csfx",
            "b1",
            "h.is",
            vec![vec![sym("imm-kind"), "fix"], vec![sym("var"), subj]],
            st1
        );
        let sa = xa_air_l_close_blk(xa_air_l_br_term(head(isf), int_b, next_b, tail(isf)), tail(isf));
        xa_air_l_case_fx_emit(int_b, subj, None, fx_spec, ab_map, def_b, sa)
    } }) });
    let st3 = if al_truthy(&(has_rem)) {
        xa_air_l_case_emit_rem_chain(rem_items, subj, ab_map, def_b, xa_air_l_open_blk_mut(next_b, None, None, st2))
    } else {
        st2
    };
    xa_air_l_step_sw_arm(arm_blks, def_b, def_body, env, in_tail, want_mv, jblk, 0, kstk, st3)
}

/// Test TC `sandbox` == 2, the Tier-1 mode in which AOT code runs for a host closure handed to `xa-jit-sandbox`;
/// no sandbox holds `ffi`, so foreign code must not run there. Returns `(b1-var . st)`.
pub fn xa_air_l_emit_sb2_test(st: Val) -> Val {
    let sr = xa_air_l_emit1(
        "sbm",
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        st
    );
    xa_air_l_emit1(
        "sbc",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(sr)], vec![sym("imm-i"), 2]],
        tail(sr)
    )
}

/// Emit the Tier-1 gate ahead of an `extern-c` call or an `ffi-callback` address: under a Tier-1 sandbox a cold block
/// traps "Capability violation" (trap kind `cap`). The normal path is one TC load, a compare and a not-taken branch;
/// returns the state positioned in the passing block.
pub fn xa_air_l_emit_ffi_sb_gate(st: Val) -> Val {
    let cr = xa_air_l_emit_sb2_test(st);
    let bt = xa_air_l_fresh_blk("sbt_", tail(cr));
    let bo = xa_air_l_fresh_blk("sbo_", tail(bt));
    let __th_1 = tail(bo);
    let __th_2 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cr), head(bt), head(bo)), __th_1);
    let __th_3 = xa_air_l_open_blk(head(bt), None, vec!["cold"], __th_2);
    let __th_4 = xa_air_l_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "cap"]], None, None), __th_3);
    xa_air_l_open_blk(head(bo), None, None, __th_4)
}

/// Under a Tier-1 sandbox, branch to block `b-tier1` (an inline FFI op's cold `call.rt` path, whose runtime entry gate
/// raises "Capability violation"); returns the state positioned in a fresh fall-through block.
pub fn xa_air_l_emit_sb2_br(b_tier1: Val, st: Val) -> Val {
    let cr = xa_air_l_emit_sb2_test(st);
    let bo = xa_air_l_fresh_blk("sbo_", tail(cr));
    let __th_1 = tail(bo);
    let __th_2 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cr), b_tier1, head(bo)), __th_1);
    xa_air_l_open_blk(head(bo), None, None, __th_2)
}

