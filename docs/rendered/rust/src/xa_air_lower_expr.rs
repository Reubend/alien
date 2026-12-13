// [Alien pure view (rust) | 164 fns, 0 structs | 0 effectful]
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

/// True when leading byte `c0` can begin a special form dispatched by `xa-air-l-eval-call`.
pub fn xa_air_l_special_c0_p(c0: Val) -> Val {
    (
        (c0 == 45) ||
        ((c0 >= 95) && ((c0 <= 119) && (((26174493 >> (al_wrap((c0 - 95)) & 63)) & 1) == 1)))
    )
}

/// Rewrite a closure call with more than 1030 arguments (past the register + 1024-qword call ABI) into
/// `(apply f (list a...))`, spelled with the shadow-proof `__xa_b_` builtin aliases.
pub fn xa_air_l_wide_call_form(fexpr: Val, args: Val) -> Val {
    vec![string_to_symbol("__xa_b_apply"), fexpr, cons(string_to_symbol("__xa_b_list"), args)]
}

/// Lower list expressions, sending special forms and ordinary calls through separate dispatchers.
pub fn xa_air_l_eval_call(expr: Val, env: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    let hd = head(expr);
    let args = tail(expr);
    let argc = xa_air_l_cw_plen(args, 0);
    if (argc < 0) {
        xa_air_l_cont(vec![sym("err"), "air-lower: improper list in call"], kstk, st)
    } else if (!symbolp(hd)) {
        if (argc > 1030) {
            xa_air_l_eval(xa_air_l_wide_call_form(hd, args), env, in_tail, want_mv, kstk, st)
        } else {
            xa_air_l_eval_args(cons(hd, args), env, sym("call-clo"), vec![in_tail, want_mv], kstk, st)
        }
    } else {
        let fn_sigs = xa_air_l_st_fnsigs(st);
        xa_air_l_eval_call_control(expr, hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)
    }
}

/// Lower literals, lambdas and internal forms before falling through to region/planned calls.
/// Preserves the original `expr` cons identity for `__xa_vec_lit` data-label deduplication.
pub fn xa_air_l_eval_call_literal(expr: Val, hd: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    if al_eq(hd, sym("quote")) {
        if (!(argc == 1)) {
            xa_air_l_cont(vec![sym("err"), "air-lower: quote expects 1 arg"], kstk, st)
        } else {
            let qr = xa_air_l_quote_eval(head(args), st);
            xa_air_l_return(vec![sym("ok"), head(qr)], in_tail, want_mv, kstk, tail(qr))
        }
    } else if (al_eq(hd, sym("__xa_vec_lit")) &&
        al_truthy(&({
            let hn = "__xa_vec_lit";
            (hn == "__xa_vec_lit")
        }))) {
        let r = xa_air_l_emit_vec_data_src(expr, xa_air_list_to_vec(args), st);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if al_eq(hd, sym("__xa_ffi_cb")) {
        xa_air_l_lower_ffi_cb(expr, in_tail, want_mv, kstk, st)
    } else if al_eq(hd, sym("__xa_uniq")) {
        if (argc < 2) {
            xa_air_l_cont(vec![sym("err"), "air-lower: malformed __xa_uniq"], kstk, st)
        } else if (al_truthy(&(in_tail)) ||
            (!(want_mv == 1)) ||
            (!stringp(head(args))) ||
            al_truthy(&(xa_cc_borrow_read_p(nth(1, args))))) {
            xa_air_l_eval(nth(1, args), env, in_tail, want_mv, kstk, st)
        } else {
            xa_air_l_eval(nth(1, args), env, None, 1, cons(vec![sym("uniq-mark"), head(args)], kstk), st)
        }
    } else if al_eq(hd, sym("lambda")) {
        if (argc < 2) {
            xa_air_l_cont(vec![sym("err"), "air-lower: lambda requires params and body"], kstk, st)
        } else {
            let lr = xa_air_l_lower_lambda(head(args), tail(args), env, st);
            if al_truthy(&(xa_air_err_p(head(lr)))) {
                xa_air_l_cont(vec![sym("err"), tail(head(lr))], kstk, tail(lr))
            } else {
                xa_air_l_return(vec![sym("ok"), tail(head(lr))], in_tail, want_mv, kstk, tail(lr))
            }
        }
    } else if al_eq(hd, sym("__xa_while")) {
        if (argc < 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: __xa_while requires condition"], kstk, st)
        } else {
            let brh = xa_air_l_fresh_blk("wh_", st);
            let hdr_b = head(brh);
            let brb = xa_air_l_fresh_blk("wb_", tail(brh));
            let body_b = head(brb);
            let brx = xa_air_l_fresh_blk("wx_", tail(brb));
            let exit_b = head(brx);
            let st1 = tail(brx);
            let __th_1 = st1;
            let __th_2 = xa_air_l_close_blk(xa_air_l_jump_term(hdr_b, None, st1), __th_1);
            let __th_3 = xa_air_l_open_blk_mut(hdr_b, None, vec!["loop-header"], __th_2);
            xa_air_l_eval_cond(
                head(args),
                env,
                body_b,
                exit_b,
                true,
                true,
                cons(vec![sym("while-after-cond"), body_b, exit_b, tail(args), env, in_tail, want_mv, hdr_b], kstk),
                __th_3
            )
        }
    } else if al_eq(hd, sym("__xa_setq")) {
        if (!((argc == 2) && symbolp(head(args)))) {
            xa_air_l_cont(vec![sym("err"), "air-lower: __xa_setq requires var and expr"], kstk, st)
        } else {
            let nm = symbol_to_string(head(args));
            let vh = xa_sb_get_val(nm, env);
            if (!(pairp(vh) && al_eq(head(vh), sym("mut")))) {
                xa_air_l_cont(vec![sym("err"), concat("air-lower: __xa_setq on non-mutable or unbound var ", nm)], kstk, st)
            } else {
                xa_air_l_eval(nth(1, args), env, None, 1, cons(vec![sym("setq-val"), nth(1, vh), in_tail, want_mv], kstk), st)
            }
        }
    } else if al_eq(hd, sym("__xa_raw_f64_struct")) {
        if (argc < 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: __xa_raw_f64_struct expects tag"], kstk, st)
        } else {
            xa_air_l_eval_args(
                tail(args),
                env,
                sym("raw-f64-struct"),
                vec![head(args), in_tail, want_mv],
                kstk,
                st
            )
        }
    } else if al_eq(hd, sym("__xa_raw_i64_struct")) {
        if (argc < 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: __xa_raw_i64_struct expects tag"], kstk, st)
        } else {
            xa_air_l_eval_args(
                tail(args),
                env,
                sym("raw-i64-struct"),
                vec![head(args), in_tail, want_mv],
                kstk,
                st
            )
        }
    } else if al_eq(hd, sym("__xa_raw_f64_ref")) {
        if (!(argc == 2)) {
            xa_air_l_cont(vec![sym("err"), "air-lower: __xa_raw_f64_ref expects 2 args"], kstk, st)
        } else {
            let idx_e = nth(1, args);
            let ci = (if (numberp(idx_e) && (idx_e >= 1) && (idx_e <= 6)) { idx_e } else { None });
            let knf = (if ci.is_none() { None } else { xa_air_l_known_raw_struct_nf(120, head(args), env, st) });
            let eval_list = (if ci.is_none() { args } else { vec![head(args)] });
            xa_air_l_eval_args(
                eval_list,
                env,
                sym("raw-f64-ref"),
                vec![ci, in_tail, want_mv, (numberp(knf) && (ci <= knf))],
                kstk,
                st
            )
        }
    } else if al_eq(hd, sym("__xa_raw_i64_ref")) {
        if (!(argc == 2)) {
            xa_air_l_cont(vec![sym("err"), "air-lower: __xa_raw_i64_ref expects 2 args"], kstk, st)
        } else {
            let idx_e = nth(1, args);
            let ci = (if (numberp(idx_e) && (idx_e >= 1) && (idx_e <= 6)) { idx_e } else { None });
            let knf = (if ci.is_none() { None } else { xa_air_l_known_raw_struct_nf(152, head(args), env, st) });
            let eval_list = (if ci.is_none() { args } else { vec![head(args)] });
            xa_air_l_eval_args(
                eval_list,
                env,
                sym("raw-i64-ref"),
                vec![ci, in_tail, want_mv, (numberp(knf) && (ci <= knf))],
                kstk,
                st
            )
        }
    } else if (al_eq(hd, sym("__xa_self_hdr")) && (argc == 1)) {
        xa_air_l_s1_open(head(args), env, in_tail, want_mv, kstk, st)
    } else if al_eq(hd, sym("__xa_lam_ret")) {
        let nr = xa_air_l_emit_nil(st);
        xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
    } else if al_eq(hd, sym("__xa_plain_vec_p")) {
        if (!(argc == 1)) {
            xa_air_l_cont(vec![sym("err"), "air-lower: __xa_plain_vec_p expects 1 arg"], kstk, st)
        } else {
            xa_air_l_eval(nth(0, args), env, None, 1, cons(vec![sym("plain-vec-p"), in_tail, want_mv], kstk), st)
        }
    } else if (al_eq(hd, sym("__xa_raw_f64_struct_p")) || al_eq(hd, sym("__xa_raw_i64_struct_p"))) {
        let sub = (if al_eq(hd, sym("__xa_raw_f64_struct_p")) { 120 } else { 152 });
        let hn = symbol_to_string(hd);
        if (!(argc == 3)) {
            xa_air_l_cont(vec![sym("err"), concat("air-lower: ", concat(hn, " expects 3 args"))], kstk, st)
        } else {
            let nf = nth(1, args);
            let tag_sym = xa_air_l_unwrap_tag_sym(nth(2, args));
            if ((!numberp(nf)) || f64p(nf) || (nf < 0) || (!(al_truthy(&(xa_air_l_fixnum_fits((nf + 1))))))) {
                xa_air_l_cont(vec![sym("err"), concat("air-lower: ", concat(hn, " expects valid field count"))], kstk, st)
            } else if (!symbolp(tag_sym)) {
                xa_air_l_cont(vec![sym("err"), concat("air-lower: ", concat(hn, " expects quoted symbol tag"))], kstk, st)
            } else {
                xa_air_l_eval(nth(0, args), env, None, 1, cons(vec![sym("raw-struct-p"), sub, nf, tag_sym, in_tail, want_mv], kstk), st)
            }
        }
    } else {
        xa_air_l_eval_call_region(hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)
    }
}

/// Lower lexical bindings, branches, sequencing and multiple-value forms via pointer-`eq` symbol dispatch.
pub fn xa_air_l_eval_call_control(expr: Val, hd: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    if al_eq(hd, sym("if")) {
        if ((argc < 2) || (argc > 3)) {
            xa_air_l_cont(vec![sym("err"), "air-lower: if expects 2 or 3 arguments"], kstk, st)
        } else {
            let tst = nth(0, args);
            let thn = nth(1, args);
            let els = (if (argc == 3) { nth(2, args) } else { None });
            let brt = xa_air_l_fresh_blk("thn_", st);
            let thn_b = head(brt);
            let bre = xa_air_l_fresh_blk("els_", tail(brt));
            let els_b = head(bre);
            let st1 = xa_air_opt_kb_sp_guard(tst, env, thn_b, tail(bre));
            let vg = xa_vlin_sv_if_guard(tst, env, fn_sigs, st1);
            xa_air_l_eval_cond(
                tst,
                env,
                thn_b,
                els_b,
                true,
                true,
                cons(vec![sym("if-after-test"), thn_b, els_b, thn, els, env, in_tail, want_mv, vg], kstk),
                st1
            )
        }
    } else if al_eq(hd, sym("let")) {
        if (argc < 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: let requires bindings"], kstk, st)
        } else if (!al_truthy(&(xa_air_proper_list_p(head(args))))) {
            xa_air_l_cont(vec![sym("err"), "air-lower: let bindings must be proper list"], kstk, st)
        } else {
            let cr = xa_air_l_check_let_binds(head(args), HashMap::new());
            if al_truthy(&(xa_air_err_p(cr))) {
                xa_air_l_cont(vec![sym("err"), tail(cr)], kstk, st)
            } else if head(args).is_none() {
                xa_air_l_eval_seq(tail(args), env, in_tail, want_mv, kstk, st)
            } else {
                let b0 = xa_air_l_let_bind_name(head(head(args)));
                xa_air_l_eval(nth(1, b0), env, None, 1, cons(
                    vec![sym("let-rhs"), head(b0), tail(head(args)), None, tail(args), env, in_tail, want_mv],
                    kstk
                ), st)
            }
        }
    } else if al_eq(hd, sym("let*")) {
        if (argc < 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: let* requires bindings"], kstk, st)
        } else if (!al_truthy(&(xa_air_proper_list_p(head(args))))) {
            xa_air_l_cont(vec![sym("err"), "air-lower: let* bindings must be proper list"], kstk, st)
        } else if head(args).is_none() {
            xa_air_l_eval_seq(tail(args), env, in_tail, want_mv, kstk, st)
        } else {
            let b0 = xa_air_l_let_bind_name(head(head(args)));
            if b0.is_none() {
                xa_air_l_cont(vec![sym("err"), "air-lower: malformed let* binding"], kstk, st)
            } else {
                let k1 = if xa_air_l_st_setqnames(st).is_none() {
                    kstk
                } else {
                    cons(vec![sym("restore-mkeys"), xa_air_l_st_mutkeys(st)], kstk)
                };
                xa_air_l_eval(nth(1, b0), env, None, 1, cons(vec![sym("letstar-rhs"), head(b0), tail(head(args)), tail(args), env, in_tail, want_mv], k1), st)
            }
        }
    } else if al_eq(hd, sym("cond")) {
        if args.is_none() {
            let nr = xa_air_l_emit_nil(st);
            xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        } else {
            let brj = xa_air_l_fresh_blk("cdj_", st);
            let jblk = head(brj);
            let st1 = tail(brj);
            xa_air_l_step_cond_clause(args, env, in_tail, want_mv, jblk, 0, kstk, st1)
        }
    } else if al_eq(hd, sym("and")) {
        if args.is_none() {
            let tr = xa_air_l_emit_t(st);
            xa_air_l_return(vec![sym("ok"), head(tr)], in_tail, want_mv, kstk, tail(tr))
        } else if tail(args).is_none() {
            xa_air_l_eval(head(args), env, in_tail, want_mv, kstk, st)
        } else {
            let brj = xa_air_l_fresh_blk("anj_", st);
            let jblk = head(brj);
            let st1 = tail(brj);
            xa_air_l_eval(head(args), env, None, 1, cons(vec![sym("and-next"), tail(args), env, in_tail, want_mv, jblk, 0], kstk), st1)
        }
    } else if al_eq(hd, sym("or")) {
        if args.is_none() {
            let nr = xa_air_l_emit_nil(st);
            xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        } else if tail(args).is_none() {
            xa_air_l_eval(head(args), env, in_tail, want_mv, kstk, st)
        } else {
            let brj = xa_air_l_fresh_blk("orj_", st);
            let jblk = head(brj);
            let st1 = tail(brj);
            xa_air_l_eval(head(args), env, None, 1, cons(vec![sym("or-next"), tail(args), env, in_tail, want_mv, jblk, 0], kstk), st1)
        }
    } else if al_eq(hd, sym("progn")) {
        xa_air_l_eval_seq(args, env, in_tail, want_mv, kstk, st)
    } else if al_eq(hd, sym("case")) {
        if (argc < 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: case expects subject"], kstk, st)
        } else {
            xa_air_l_eval(head(args), env, None, 1, cons(vec![sym("case-subj"), tail(args), env, in_tail, want_mv], kstk), st)
        }
    } else if al_eq(hd, sym("->>")) {
        if (argc < 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: ->> requires at least 1 argument"], kstk, st)
        } else {
            let vr = xa_air_l_validate_thread_steps(tail(args));
            if al_truthy(&(xa_air_err_p(vr))) {
                xa_air_l_cont(vec![sym("err"), tail(vr)], kstk, st)
            } else if tail(args).is_none() {
                xa_air_l_eval(head(args), env, in_tail, want_mv, kstk, st)
            } else {
                xa_air_l_eval(head(args), env, None, 1, cons(vec![sym("thread-step"), tail(args), env, in_tail, want_mv], kstk), st)
            }
        }
    } else if al_eq(hd, sym("values")) {
        if (argc > 8) {
            xa_air_l_cont(vec![sym("err"), "values: more than 8 return values not supported"], kstk, st)
        } else {
            xa_air_l_eval_args(args, env, sym("values"), vec![in_tail, want_mv], kstk, st)
        }
    } else if (al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) {
        if ((argc < 2) || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
            xa_air_l_cont(vec![sym("err"), "air-lower: mv-let requires var list and producer"], kstk, st)
        } else {
            let vars = head(args);
            let vr = xa_air_l_check_mv_vars(vars, HashMap::new());
            if al_truthy(&(xa_air_err_p(vr))) {
                xa_air_l_cont(vec![sym("err"), tail(vr)], kstk, st)
            } else {
                let nv = xa_list_len(vars);
                let prod = nth(1, args);
                let body = tail(tail(args));
                xa_air_l_eval(prod, env, None, (if (nv > 8) { 8 } else { (if (nv > 0) { nv } else { 1 }) }), cons(vec![sym("mvlet-prod"), vars, nv, body, env, in_tail, want_mv], kstk), st)
            }
        }
    } else {
        xa_air_l_eval_call_literal(expr, hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)
    }
}

/// Lower regions and nonlocal returns, preserving ordinary call precedence when no special form matches.
pub fn xa_air_l_eval_call_region(hd: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    if al_eq(hd, sym("with-arena")) {
        if args.is_none() {
            let nr = xa_air_l_emit_nil(st);
            xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        } else {
            let old_ad = xa_air_l_st_adepth(st);
            let st1 = xa_air_l_emit_0("h.arena.enter", None, st);
            let st2 = xa_air_l_st_set_adepth(st1, al_wrap((old_ad + 1)));
            let bmv = if al_truthy(&(in_tail)) {
                xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(st2))
            } else {
                want_mv
            };
            xa_air_l_eval_seq(
                args,
                env,
                None,
                bmv,
                cons(vec![sym("arena-end"), old_ad, in_tail, want_mv], kstk),
                st2
            )
        }
    } else if al_eq(hd, sym("catch-return")) {
        if args.is_none() {
            let nr = xa_air_l_emit_nil(st);
            xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        } else {
            let bmv = (if al_truthy(&(in_tail)) { xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(st)) } else { want_mv });
            if (bmv > 8) {
                xa_air_l_cont(vec![sym("err"), "air-lower: catch-return exceeds max 8 values"], kstk, st)
            } else {
                let brh = xa_air_l_fresh_blk("ch_", st);
                let hblk = head(brh);
                let brj = xa_air_l_fresh_blk("cj_", tail(brh));
                let jblk = head(brj);
                let st1 = tail(brj);
                let old_cs = xa_air_l_st_cstack(st1);
                let cur_ad = xa_air_l_st_adepth(st1);
                let catch_mkeys = xa_air_l_st_mutkeys(st1);
                let pre_mvals = xa_air_l_st_mutvals(st1);
                let st2 = xa_air_l_emit_0("h.catch.enter", vec![vec![sym("blk-ref"), hblk, None]], st1);
                let handler = (if (bmv > 1) { hblk } else { None });
                let st3 = xa_air_l_st_set_cstack(st2, cons(vec![jblk, cur_ad, bmv, catch_mkeys, handler], old_cs));
                xa_air_l_eval_seq(
                    args,
                    env,
                    None,
                    bmv,
                    cons(
                        vec![sym("catch-end"), hblk, jblk, bmv, old_cs, in_tail, want_mv, catch_mkeys, pre_mvals],
                        kstk
                    ),
                    st3
                )
            }
        }
    } else if al_eq(hd, sym("return-val")) {
        let cs = xa_air_l_st_cstack(st);
        if (argc > 1) {
            xa_air_l_cont(vec![sym("err"), "air-lower: return-val expects at most 1 arg"], kstk, st)
        } else if args.is_none() {
            let nr = xa_air_l_emit_nil(st);
            xa_air_l_cont(vec![sym("ok"), head(nr)], cons(vec![sym("ret-val-done")], kstk), tail(nr))
        } else if (!cs.is_none()) {
            let cmv = nth(2, head(cs));
            xa_air_l_eval(head(args), env, None, cmv, cons(vec![sym("ret-val-done")], kstk), st)
        } else {
            let rmv = xa_air_l_retcnt_capacity(xa_air_l_infer_expr_retcnt(head(args), env, cons(fn_sigs, true)));
            if (rmv > 8) {
                xa_air_l_cont(vec![sym("err"), "air-lower: return-val exceeds max 8 return values"], kstk, st)
            } else {
                xa_air_l_eval(head(args), env, None, rmv, cons(vec![sym("ret-val-done")], kstk), st)
            }
        }
    } else {
        xa_air_l_eval_call_planned(hd, symbol_to_string(hd), argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)
    }
}

/// Plan and lower a non-special-form symbol-headed call (direct function, builtin, FBIP, or closure).
pub fn xa_air_l_eval_call_planned(hd: Val, hn: Val, argc: Val, args: Val, env: Val, fn_sigs: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    if ((argc > 1030) && (!al_truthy(&(xa_bi_alias_p(hn)))) && al_truthy(&(xa_sb_has_p(hn, env)))) {
        xa_air_l_eval(xa_air_l_wide_call_form(hd, args), env, in_tail, want_mv, kstk, st)
    } else if ((argc > 1031) &&
        ((hn == "__xa_b_funcall") ||
            ((hn == "funcall") && (xa_sb_has_p(hn, env)).is_none() && (xa_sb_has_p(hn, fn_sigs)).is_none()))) {
        xa_air_l_eval(xa_air_l_wide_call_form(head(args), tail(args)), env, in_tail, want_mv, kstk, st)
    } else {
        let pr = xa_air_l_plan_call_opts(hn, argc, args, env, fn_sigs, in_tail, want_mv, xa_air_l_pure_clo_ok_p(st));
        if al_truthy(&(xa_air_err_p(pr))) {
            xa_air_l_cont(vec![sym("err"), tail(pr)], kstk, st)
        } else {
            let plan = tail(pr);
            let tag = nth(0, plan);
            let data = nth(1, plan);
            if al_eq(tag, sym("call-clo-sym")) {
                xa_air_l_eval_args(cons(hd, args), env, sym("call-clo"), data, kstk, st)
            } else if (al_eq(tag, sym("prim-call-rt")) &&
                (nth(0, data) == "rt_b_funcall") &&
                pairp(args) &&
                symbolp(head(args)) &&
                (!head(args).is_none()) &&
                (!(al_eq(head(args), true))) &&
                al_truthy(&({
                    let fnm = symbol_to_string(head(args));
                    let sig = if (al_truthy(&(xa_bi_alias_p(fnm))) || al_truthy(&(xa_sb_has_p(fnm, env)))) {
                        None
                    } else {
                        xa_sb_get_val(fnm, fn_sigs)
                    };
                    ((!sig.is_none()) && (xa_list_len(tail(args)) == nth(0, sig)))
                }))) {
                let fnm = symbol_to_string(head(args));
                let sig = xa_sb_get_val(fnm, fn_sigs);
                xa_air_l_eval_args(
                    tail(args),
                    env,
                    sym("call-fn"),
                    vec![fnm, nth(1, sig), nth(2, sig), in_tail, want_mv, nth(3, sig), nth(4, sig)],
                    kstk,
                    st
                )
            } else if (al_eq(tag, sym("prim-call-rt")) &&
                (nth(0, data) == "rt_b_apply") &&
                al_truthy(&(in_tail)) &&
                al_truthy(&(xa_air_l_apply_spread_p(args, env, fn_sigs)))) {
                xa_air_l_eval(cons(string_to_symbol("__xa_b_funcall"), xa_air_l_apply_spread_args(args, None)), env, in_tail, want_mv, kstk, st)
            } else if (al_eq(tag, sym("prim-call-rt")) &&
                (nth(0, data) == "rt_b_apply") &&
                (argc == 2) &&
                al_truthy(&(xa_air_l_apply_vec_p("apply", args, env, st)))) {
                xa_air_l_eval_args(
                    tail(args),
                    env,
                    sym("prim-call-rt"),
                    vec!["rt_b_list_to_vec", None, in_tail, want_mv],
                    kstk,
                    st
                )
            } else if (al_eq(tag, sym("prim-call-rt")) &&
                (hn == "apply") &&
                al_truthy(&(in_tail)) &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xa_air_proper_list_p(args))) &&
                (xa_list_len(args) <= 7) &&
                (xa_air_l_st_adepth(st) == 0) &&
                xa_air_l_st_cstack(st).is_none() &&
                (al_truthy(&(xa_air_l_pure_clo_ok_p(st))) ||
                    (!((nth(1, data)).is_none())) ||
                    al_truthy(&(xa_air_l_direct_callee_sym_p(head(args), env, fn_sigs)))) &&
                al_truthy(&({
                    let tg = xa_air_l_tail_retguard_kind(st);
                    (tg.is_none() || stringp(tg))
                }))) {
                xa_air_l_eval(xa_air_l_apply_dispatch(args, env, fn_sigs), env, in_tail, want_mv, kstk, st)
            } else if (al_eq(tag, sym("prim-call-rt")) &&
                (nth(0, data) == "rt_b_f64") &&
                (argc == 1) &&
                al_truthy(&({
                    let a0 = head(args);
                    (if f64p(a0) { true } else { (if numberp(a0) { xa_air_l_fixnum_fits(a0) } else { None }) })
                }))) {
                let a0 = head(args);
                let r = xa_air_l_emit_f64((if f64p(a0) { a0 } else { f64(a0) }), st);
                xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            } else if (al_eq(tag, sym("prim-h")) &&
                ((nth(0, data) == "h.fx.shl") || (nth(0, data) == "h.fx.shr")) &&
                (argc == 2) &&
                numberp(nth(1, args)) &&
                (!(f64p(nth(1, args)))) &&
                (!(nth(1, args) == al_mod(nth(1, args), 64)))) {
                xa_air_l_eval_args(vec![head(args), al_mod(nth(1, args), 64)], env, tag, data, kstk, st)
            } else if (al_eq(tag, sym("prim-call-rt")) &&
                (nth(0, data) == "rt_b_reverse") &&
                (argc == 1) &&
                al_truthy(&(xa_air_l_fbip_var_p(0, head(args), env, st)))) {
                xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    vec!["rt_fbip_reverse", None, in_tail, want_mv],
                    kstk,
                    st
                )
            } else if (al_eq(tag, sym("prim-h")) &&
                (nth(0, data) == "h.map.put") &&
                (argc == 3) &&
                al_truthy(&(xa_air_l_fbip_var_p(1, head(args), env, st)))) {
                xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    vec!["rt_fbip_map_put", None, in_tail, want_mv],
                    kstk,
                    st
                )
            } else if ((argc == 1) &&
                ((al_eq(tag, sym("prim-h")) && (nth(0, data) == "h.vec.len")) ||
                    (al_eq(tag, sym("prim-call-rt")) && (nth(0, data) == "rt_b_len"))) &&
                numberp(xa_air_l_known_raw_struct_nf(104, head(args), env, st))) {
                let r = xa_air_l_emit_int(xa_air_l_known_raw_struct_nf(104, head(args), env, st), st);
                xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            } else if ((argc == 2) &&
                ((al_eq(tag, sym("prim-h")) && (nth(0, data) == "h.vec.ref")) ||
                    (al_eq(tag, sym("prim-call-rt")) && (nth(0, data) == "rt_b_at"))) &&
                numberp(nth(1, args)) &&
                (!(f64p(nth(1, args)))) &&
                al_truthy(&({
                    let kn = xa_air_l_known_raw_struct_nf(104, head(args), env, st);
                    let idx = nth(1, args);
                    let is_at = al_eq(tag, sym("prim-call-rt"));
                    if numberp(kn) {
                        if ((idx >= 0) && (idx < kn)) {
                            true
                        } else {
                            (if al_truthy(&(is_at)) { ((idx < 0) && ((kn + idx) >= 0)) } else { None })
                        }
                    } else {
                        None
                    }
                }))) {
                let kn = xa_air_l_known_raw_struct_nf(104, head(args), env, st);
                let idx = nth(1, args);
                let slot = (if (idx < 0) { al_wrap((kn + idx)) } else { idx });
                let vn = xa_sb_get_val(symbol_to_string(head(args)), env);
                let r = xa_air_l_emit1(
                    "tv",
                    "val",
                    "l.load",
                    vec![
                        vec![sym("imm-type"), "val"],
                        vec![sym("var"), vn],
                        vec![sym("imm-i"), al_wrap((11 + al_wrap((8 * slot))))]
                    ],
                    st
                );
                xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            } else if ((al_eq(tag, sym("prim-h")) || al_eq(tag, sym("prim-call-rt"))) &&
                ((argc == 3) ||
                    al_truthy(&(string_eq_at(xa_bi_name(hn), 0, "strbuf-"))) ||
                    (xa_air_l_ro_upd_idx(xa_bi_name(hn), argc) >= 0) ||
                    ((argc == 4) && (xa_bi_name(hn) == "u8-vec-fill")) ||
                    ((argc == 5) && (xa_bi_name(hn) == "u8-vec-copy-str-2d"))) &&
                (!((xa_air_l_fbip_upd_lbl(hn, args, env, st)).is_none()))) {
                xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    vec![
                        xa_air_l_fbip_upd_lbl(hn, args, env, st),
                        (if al_eq(tag, sym("prim-call-rt")) { nth(1, data) } else { None }),
                        in_tail,
                        want_mv
                    ],
                    kstk,
                    st
                )
            } else if (al_eq(tag, sym("prim-call-rt")) &&
                (nth(0, data) == "rt_b_send") &&
                (argc == 2) &&
                (!((xa_air_l_send_move_kind(nth(1, args), env, st)).is_none()))) {
                xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    vec![
                        "rt_b_send",
                        nth(1, data),
                        in_tail,
                        want_mv,
                        vec![vec!["send-move", xa_air_l_send_move_kind(nth(1, args), env, st)]]
                    ],
                    kstk,
                    st
                )
            } else {
                xa_air_l_eval_args(args, env, tag, data, kstk, st)
            }
        }
    }
}

/// Packed vector kind ("i64-vec" or "f64-vec") of a uniquely owned `send` message, else nil. Only stock-inert
/// metadata: the `send-move` attr it yields is read solely by the opt-in ACR pass (`rt_acr_send_move`).
pub fn xa_air_l_send_move_kind(e: Val, env: Val, st: Val) -> Val {
    let ub = xa_air_l_uniq_expr_base(e, env, st);
    if ((ub == "i64-vec") || (ub == "f64-vec")) {
        ub
    } else {
        None
    }
}

/// Test whether symbol expression `arg-expr` resolves in `env` to an unshadowed FBIP linear-ownership parameter
/// in slot `kind-idx` (0=rlin, 1=mlin) of the current function's FBIP table.
pub fn xa_air_l_fbip_var_p(kind_idx: Val, arg_expr: Val, env: Val, st: Val) -> Val {
    let fb = xa_air_l_st_fbip(st);
    if (fb.is_none() || (!symbolp(arg_expr))) {
        None
    } else {
        let fm = nth(kind_idx, fb);
        if fm.is_none() {
            None
        } else {
            let vh = xa_sb_get_val(symbol_to_string(arg_expr), env);
            (if stringp(vh) { xa_sb_has_p(vh, fm) } else { None })
        }
    }
}

/// Element `i` of a list, or nil past its end.
pub fn xa_air_l_nth_or_nil(xs: Val, i: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (i <= 0) {
        head(xs)
    } else {
        xa_air_l_nth_or_nil(tail(xs), al_wrap((i - 1)))
    }
}

/// The function's FBIP slot `(rlin-map mlin-map known-struct-map uniq-map uniq-pending uret-tbl)` with element `i`
/// replaced.
pub fn xa_air_l_st_set_fbip_at(st: Val, i: Val, v: Val) -> Val {
    let fb = xa_air_l_st_fbip(st);
    xa_air_l_st_set_fbip(
        st,
        vec![
            (if (i == 0) { v } else { xa_air_l_nth_or_nil(fb, 0) }),
            (if (i == 1) { v } else { xa_air_l_nth_or_nil(fb, 1) }),
            (if (i == 2) { v } else { xa_air_l_nth_or_nil(fb, 2) }),
            (if (i == 3) { v } else { xa_air_l_nth_or_nil(fb, 3) }),
            (if (i == 4) { v } else { xa_air_l_nth_or_nil(fb, 4) }),
            (if (i == 5) { v } else { xa_air_l_nth_or_nil(fb, 5) })
        ]
    )
}

/// Key of a uniquely owned binding: the variable name and the SSA value it is bound to (so an alias under another
/// name, or a rebinding, never inherits the ownership).
pub fn xa_air_l_uniq_key(nm: Val, v: Val) -> Val {
    concat(nm, concat(" ", v))
}

/// Record that the `__xa_uniq` (`!T` let initializer) result `v` owns a container of `base` at the current arena
/// depth; the binding that receives it (`xa-air-l-uniq-bind`) claims the ownership.
pub fn xa_air_l_uniq_pend(st: Val, v: Val, base: Val) -> Val {
    let pm = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 4);
    xa_air_l_st_set_fbip_at(st, 4, xa_sb_put(v, cons(base, xa_air_l_st_adepth(st)), (if pm.is_none() { HashMap::new() } else { pm })))
}

/// Track unique ownership through a lexical binding of `nm` to `v`, mirroring the `__u:` entries: binding a
/// pending `__xa_uniq` result makes `nm` its owner; any other binding of `nm` to `v` drops a stale ownership.
pub fn xa_air_l_uniq_bind(st: Val, nm: Val, v: Val) -> Val {
    let fb = xa_air_l_st_fbip(st);
    let um = xa_air_l_nth_or_nil(fb, 3);
    let pm = xa_air_l_nth_or_nil(fb, 4);
    if (!stringp(v)) {
        st
    } else if ((!pm.is_none()) && al_truthy(&(xa_sb_has_p(v, pm)))) {
        xa_air_l_st_set_fbip_at(xa_air_l_st_set_fbip_at(st, 4, map_del(pm, v)), 3, xa_sb_put(
            xa_air_l_uniq_key(nm, v),
            xa_sb_get_val(v, pm),
            (if um.is_none() { HashMap::new() } else { um })
        ))
    } else if ((!um.is_none()) && al_truthy(&(xa_sb_has_p(xa_air_l_uniq_key(nm, v), um)))) {
        xa_air_l_st_set_fbip_at(st, 3, map_del(um, xa_air_l_uniq_key(nm, v)))
    } else {
        st
    }
}

/// Carry the ownership facts of SSA value `v` bound to `sym` onto its flow refinement `nv` (the same object, which the
/// branch now binds to `sym` instead): `-O2` linear-ownership membership (slots 0 and 1) and a `!T` owner entry (slot 3),
/// so a guarded record parameter refined to kind `map` still updates in place.
pub fn xa_air_l_refine_own_copy(sym_2: Val, v: Val, nv: Val, st: Val) -> Val {
    let fb = xa_air_l_st_fbip(st);
    let rm = xa_air_l_nth_or_nil(fb, 0);
    let mm = xa_air_l_nth_or_nil(fb, 1);
    let um = xa_air_l_nth_or_nil(fb, 3);
    let uk = xa_air_l_uniq_key(sym_2, v);
    let st1 = if ((!rm.is_none()) && al_truthy(&(xa_sb_has_p(v, rm)))) {
        xa_air_l_st_set_fbip_at(st, 0, xa_sb_put(nv, true, rm))
    } else {
        st
    };
    let st2 = if ((!mm.is_none()) && al_truthy(&(xa_sb_has_p(v, mm)))) {
        xa_air_l_st_set_fbip_at(st1, 1, xa_sb_put(nv, true, mm))
    } else {
        st1
    };
    if ((!um.is_none()) && al_truthy(&(xa_sb_has_p(uk, um)))) {
        xa_air_l_st_set_fbip_at(st2, 3, xa_sb_put(xa_air_l_uniq_key(sym_2, nv), xa_sb_get_val(uk, um), um))
    } else {
        st2
    }
}

/// Container kind owned by the immutable variable `e` names in `env`, when it was created at the current arena depth.
pub fn xa_air_l_uniq_sym_base(e: Val, env: Val, st: Val) -> Val {
    let um = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 3);
    if (um.is_none() || (!symbolp(e)) || e.is_none() || al_eq(e, true)) {
        None
    } else {
        let nm = symbol_to_string(e);
        let vh = xa_sb_get_val(nm, env);
        let ent = (if stringp(vh) { xa_sb_get_val(xa_air_l_uniq_key(nm, vh), um) } else { None });
        if (pairp(ent) && (tail(ent) == xa_air_l_st_adepth(st))) {
            head(ent)
        } else {
            None
        }
    }
}

/// Builtins always allocating a fresh container (any even-arity `map` literal, as xa-uq-fresh-prod-type), mapped to its
/// kind, else nil.
pub fn xa_air_l_uniq_fresh_base(bn: Val, argc: Val) -> Val {
    if ((argc == 1) && (bn == "strbuf-new")) {
        "strbuf"
    } else if ((bn == "vec") || ((argc == 2) && (bn == "vec-make"))) {
        "vec"
    } else if (((bn == "make-map") && (argc == 0)) || ((bn == "map") && (al_mod(argc, 2) == 0))) {
        "map"
    } else if (((argc == 2) && ((bn == "i64-vec-make") || (bn == "ffi-read-i64-vec"))) ||
        ((argc == 1) && (bn == "i64-vec-from-list"))) {
        "i64-vec"
    } else if (((argc == 1) && (bn == "f64-vec-from-list")) ||
        ((argc == 2) &&
            ((bn == "f64-vec-make") ||
                (bn == "f64-vec-add") ||
                (bn == "f64-vec-mul") ||
                (bn == "f64-vec-scale") ||
                (bn == "ffi-read-f64-vec")))) {
        "f64-vec"
    } else if (((argc == 1) && (bn == "f32-vec-from-list")) ||
        ((argc == 2) && ((bn == "f32-vec-make") || (bn == "f32-vec-add") || (bn == "f32-vec-scale")))) {
        "f32-vec"
    } else if (((argc == 1) && (bn == "i32-vec-from-list")) ||
        ((argc == 2) && ((bn == "i32-vec-make") || (bn == "i32-vec-add")))) {
        "i32-vec"
    } else if (((argc == 1) && (bn == "u8-vec-from-list")) ||
        ((argc == 2) &&
            ((bn == "u8-vec-make") || (bn == "ffi-read-bytes") || (bn == "sys-fd-read-bytes")))) {
        "u8-vec"
    } else {
        None
    }
}

/// Index of the packed vector an in-place SIMD builtin updates and returns (the trailing out f64-vec of the f32
/// gather-dot builtins, the leading f64-vec of the f64 beam builtins and beam step, the leading i32-vec of the
/// diversity selection, the destination u8-vec of `u8-vec-blit-2d`), else -1.
pub fn xa_air_l_ro_upd_idx(bn: Val, argc: Val) -> Val {
    if ((argc == 8) && (bn == "f32-vec-dot-batch")) {
        7
    } else if ((argc == 9) && (bn == "ext-bytes-f32-dot-batch")) {
        8
    } else if ((argc == 4) && (bn == "ext-bytes-f32-beam-search")) {
        3
    } else if ((argc == 9) && (bn == "u8-vec-png-unfilter-row")) {
        2
    } else if (((argc == 8) && (bn == "u8-vec-byte-op")) ||
        ((argc == 6) && ((bn == "i32-vec-vp8l-xform") || (bn == "u8-vec-vp8-lpf")))) {
        1
    } else if (((argc == 8) &&
            ((bn == "u8-vec-blit-2d") ||
                (bn == "u8-vec-macc-u8") ||
                (bn == "u8-vec-resample-h") ||
                (bn == "u8-vec-resample-v16"))) ||
        ((argc == 7) &&
            ((bn == "u8-vec-deinterleave") ||
                (bn == "u8-vec-interleave") ||
                (bn == "secret-slot-aead-seal-into") ||
                (bn == "secret-slot-aead-open-into") ||
                (bn == "i32-vec-argon2-fill-block") ||
                (bn == "i64-vec-jpeg-fdct8x8"))) ||
        ((argc == 6) && ((bn == "u8-vec-lut256") || (bn == "u8-vec-swizzle4"))) ||
        ((argc == 5) && ((bn == "u8-vec-copy") || (bn == "i32-vec-jpeg-idct8x8")))) {
        0
    } else if ((argc == 7) && (bn == "f32-vec-dot-rows")) {
        6
    } else if ((argc == 6) && ((bn == "u8-vec-hamming-rows") || (bn == "u8-vec-adc-rows"))) {
        5
    } else if (((argc == 4) && (bn == "f64-beam-reset")) ||
        ((argc == 7) && (bn == "f64-beam-merge")) ||
        ((argc == 2) && (bn == "f64-beam-pop")) ||
        ((argc == 3) && (bn == "f64-beam-sort")) ||
        ((argc == 10) && (bn == "f32-vec-rng-select")) ||
        ((argc == 10) && (bn == "f32-beam-step")) ||
        ((argc == 10) && (bn == "f32-beam-search")) ||
        ((argc == 4) && ((bn == "i64-vec-ntt") || (bn == "i64-vec-pqmul") || (bn == "i64-vec-ecc")))) {
        0
    } else {
        -1
    }
}

/// Packed vector kind an xa-air-l-ro-upd-idx builtin updates: i32-vec for the diversity selection, i64-vec for
/// `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc`, u8-vec for `u8-vec-blit-2d` and `u8-vec-copy`, else f64-vec.
pub fn xa_air_l_ro_upd_base(bn: Val) -> Val {
    if ((bn == "f32-vec-rng-select") ||
        (bn == "u8-vec-resample-h") ||
        (bn == "i32-vec-argon2-fill-block") ||
        (bn == "i32-vec-vp8l-xform") ||
        (bn == "i32-vec-jpeg-idct8x8")) {
        "i32-vec"
    } else if ((bn == "u8-vec-blit-2d") ||
        (bn == "u8-vec-copy") ||
        (bn == "u8-vec-byte-op") ||
        (bn == "u8-vec-lut256") ||
        (bn == "u8-vec-swizzle4") ||
        (bn == "u8-vec-deinterleave") ||
        (bn == "u8-vec-interleave") ||
        (bn == "u8-vec-macc-u8") ||
        (bn == "u8-vec-resample-v16") ||
        (bn == "u8-vec-png-unfilter-row") ||
        (bn == "u8-vec-vp8-lpf") ||
        (bn == "secret-slot-aead-seal-into") ||
        (bn == "secret-slot-aead-open-into")) {
        "u8-vec"
    } else if ((bn == "i64-vec-ntt") ||
        (bn == "i64-vec-pqmul") ||
        (bn == "i64-vec-ecc") ||
        (bn == "i64-vec-jpeg-fdct8x8")) {
        "i64-vec"
    } else {
        "f64-vec"
    }
}

/// Argument index of the container an ownership-preserving update builtin returns, else -1.
pub fn xa_air_l_uniq_upd_idx(bn: Val, argc: Val) -> Val {
    if (al_truthy(&(xa_strbuf_update_p(bn, argc))) || ((argc == 1) && (bn == "strbuf-clear!"))) {
        0
    } else if ((argc == 3) && (bn == "f64-vec-axpy")) {
        2
    } else if (xa_air_l_ro_upd_idx(bn, argc) >= 0) {
        xa_air_l_ro_upd_idx(bn, argc)
    } else if ((argc == 3) &&
        ((bn == "put") ||
            (bn == "vec-set") ||
            (bn == "i64-vec-set") ||
            (bn == "f64-vec-set") ||
            (bn == "f32-vec-set") ||
            (bn == "i32-vec-set") ||
            (bn == "u8-vec-set") ||
            (bn == "u8-vec-set-u16") ||
            (bn == "u8-vec-set-u32") ||
            (bn == "u8-vec-set-u56") ||
            (bn == "u8-vec-copy-str") ||
            (bn == "map-put") ||
            (bn == "ffi-read-f64-vec-into!"))) {
        0
    } else if ((argc == 4) && (bn == "u8-vec-fill")) {
        0
    } else if ((argc == 5) && (bn == "u8-vec-copy-str-2d")) {
        0
    } else {
        -1
    }
}

/// Container kind of a uniquely owned value an expression yields: an owning variable, a `__xa_uniq` initializer, a
/// fresh-container builtin, a direct call of a `!T`-returning module function, an update chain on one, or an
/// `if`/`cond`/`case`/`progn`/`let`/`let*`/`mv-let` join (an ADT `match` expansion included) whose every value arm
/// yields that kind (the uniqueness checker's `ufresh` join, where each arm consumes its owner); else nil.
pub fn xa_air_l_uniq_expr_base(e: Val, env: Val, st: Val) -> Val {
    xa_air_l_uniq_walk(vec![cons(e, None)], None, env, st)
}

/// `(apply vec ...)` calling the builtin `vec` (its `__xa_b_vec` alias, or a bare `vec` no binding or module function
/// shadows): rt_b_apply then always returns a freshly allocated vector, matching xa-uq-apply-vec-p.
pub fn xa_air_l_apply_vec_p(bn: Val, args: Val, env: Val, st: Val) -> Val {
    if (bn == "apply") {
        if pairp(args) {
            if pairp(tail(args)) {
                if symbolp(head(args)) {
                    if (!head(args).is_none()) {
                        {
                            let fnm = symbol_to_string(head(args));
                            (
                                (fnm == "__xa_b_vec") ||
                                (
                                    (fnm == "vec") &&
                                    (
                                        (!(al_truthy(&(xa_sb_has_p(fnm, env))))) &&
                                        (!(al_truthy(&(xa_sb_has_p(fnm, xa_air_l_st_fnsigs(st))))))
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

/// Container kind a direct call of module function `hn` returns uniquely: its declared `!T` return base in the
/// uniqueness table (FBIP slot 5), whose checker proved every result of that body an unaliased unique value, else nil.
pub fn xa_air_l_uniq_call_base(hn: Val, st: Val) -> Val {
    let ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 5);
    if ut.is_none() {
        None
    } else {
        let uhit = xa_uq_utbl_get(hn, ut);
        let ru = (if (pairp(uhit) && pairp(tail(uhit))) { tail(tail(uhit)) } else { None });
        if (stringp(ru) && al_truthy(&(xa_type_fbip_base_p(ru)))) {
            ru
        } else {
            None
        }
    }
}

/// Lambda lowering state `st-lam` given the enclosing function's uniqueness table, so a `!T`-returning call result
/// inside the closure body also updates in place (the closure's own ownership maps start empty).
pub fn xa_air_l_st_inherit_uret(st: Val, st_lam: Val) -> Val {
    let ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 5);
    let km = if al_truthy(&(xa_vlin_sv_notc_p(st))) {
        xa_sb_put(" ?notc", true, HashMap::new())
    } else {
        None
    };
    if (ut.is_none() && km.is_none()) {
        st_lam
    } else {
        xa_air_l_st_set_fbip(st_lam, vec![None, None, km, None, None, ut])
    }
}

/// In-place `rt_fbip_*` routine for an update on a uniquely owned container, else nil. A uniquely owned builder's
/// `strbuf-to-str` gets the consuming `rt_fbip_strbuf_to_str`, which xa-air-sbf-fn keeps only where the builder is
/// dead after the call.
pub fn xa_air_l_fbip_upd_lbl(hn: Val, args: Val, env: Val, st: Val) -> Val {
    let bn = xa_bi_name(hn);
    if (al_truthy(&(string_eq_at(bn, 0, "strbuf-"))) &&
        (al_truthy(&(xa_strbuf_update_p(bn, xa_list_len(args)))) ||
            (((bn == "strbuf-clear!") || (bn == "strbuf-to-str")) && (xa_list_len(args) == 1)))) {
        if (xa_air_l_uniq_expr_base(head(args), env, st) == "strbuf") {
            concat("rt_fbip", (&(nth(1, xa_builtin_info(bn)))[4..(nth(1, xa_builtin_info(bn))).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            None
        }
    } else if (bn == "put") {
        let ub = xa_air_l_uniq_expr_base(head(args), env, st);
        if (ub == "map") {
            "rt_fbip_map_put"
        } else if (ub == "i64-vec") {
            "rt_fbip_i64_vec_set"
        } else if (ub == "f64-vec") {
            "rt_fbip_f64_vec_set"
        } else if (ub == "f32-vec") {
            "rt_fbip_f32_vec_set"
        } else if (ub == "i32-vec") {
            "rt_fbip_i32_vec_set"
        } else if (ub == "u8-vec") {
            "rt_fbip_u8_vec_set"
        } else if (ub == "vec") {
            "rt_fbip_vec_set"
        } else {
            None
        }
    } else if (bn == "f64-vec-axpy") {
        if (xa_air_l_uniq_expr_base(nth(2, args), env, st)).is_none() {
            None
        } else {
            "rt_fbip_f64_vec_axpy"
        }
    } else if (xa_air_l_ro_upd_idx(bn, xa_list_len(args)) >= 0) {
        if (xa_air_l_uniq_expr_base(nth(xa_air_l_ro_upd_idx(bn, xa_list_len(args)), args), env, st) == xa_air_l_ro_upd_base(bn)) {
            concat("rt_fbip_", (&(nth(1, xa_builtin_info(bn)))[5..(nth(1, xa_builtin_info(bn))).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            None
        }
    } else if (bn == "u8-vec-copy-str") {
        if (xa_air_l_uniq_expr_base(head(args), env, st) == "u8-vec") {
            "rt_fbip_u8_vec_copy_str"
        } else {
            None
        }
    } else if (bn == "u8-vec-copy-str-2d") {
        if (xa_air_l_uniq_expr_base(head(args), env, st) == "u8-vec") {
            "rt_fbip_u8_vec_copy_str_2d"
        } else {
            None
        }
    } else if (bn == "u8-vec-fill") {
        if (xa_air_l_uniq_expr_base(head(args), env, st) == "u8-vec") {
            "rt_fbip_u8_vec_fill"
        } else {
            None
        }
    } else if ((bn == "u8-vec-set-u16") || (bn == "u8-vec-set-u32") || (bn == "u8-vec-set-u56")) {
        if (xa_air_l_uniq_expr_base(head(args), env, st) == "u8-vec") {
            concat("rt_fbip_", (&(nth(1, xa_builtin_info(bn)))[5..(nth(1, xa_builtin_info(bn))).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            None
        }
    } else if (bn == "ffi-read-f64-vec-into!") {
        if (xa_air_l_uniq_expr_base(head(args), env, st) == "f64-vec") {
            "rt_fbip_ffi_read_f64_vec_into"
        } else {
            None
        }
    } else if (!((bn == "vec-set") ||
        (bn == "i64-vec-set") ||
        (bn == "f64-vec-set") ||
        (bn == "f32-vec-set") ||
        (bn == "i32-vec-set") ||
        (bn == "u8-vec-set") ||
        (bn == "map-put"))) {
        None
    } else if (xa_air_l_uniq_expr_base(head(args), env, st)).is_none() {
        None
    } else if (bn == "vec-set") {
        "rt_fbip_vec_set"
    } else if (bn == "map-put") {
        "rt_fbip_map_put"
    } else {
        concat("rt_fbip_", concat((&bn[0..al_wrap((bn.len() - 8))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "_vec_set"))
    }
}

/// Map a list of certified FBIP parameter names through the function's entry environment into SSA-name lookup maps.
pub fn xa_air_l_fbip_bind_map(pnames: Val, env: Val, acc: Val) -> Val {
    if pnames.is_none() {
        acc
    } else {
        let vh = xa_sb_get_val(head(pnames), env);
        xa_air_l_fbip_bind_map(tail(pnames), env, (if stringp(vh) { xa_sb_put(vh, true, acc) } else { acc }))
    }
}

/// Collect certified FBIP linear-ownership parameter names `(rlin-names mlin-names)` for `fname` from `-O2` `lintbl`.
pub fn xa_air_l_cmod_fbip_pnames_loop(fname: Val, pnames: Val, cmod: Val, r_acc: Val, m_acc: Val) -> Val {
    if pnames.is_none() {
        if (r_acc.is_none() && m_acc.is_none()) {
            None
        } else {
            vec![r_acc, m_acc]
        }
    } else {
        let pn = head(pnames);
        xa_air_l_cmod_fbip_pnames_loop(fname, tail(pnames), cmod, (if al_truthy(&(xa_o2_param_rlin_p(fname, pn, cmod))) { cons(pn, r_acc) } else { r_acc }), (if al_truthy(&(xa_o2_param_mlin_p(fname, pn, cmod))) { cons(pn, m_acc) } else { m_acc }))
    }
}

/// Desugar of a tail (apply f p1..pk L) with runtime list L. f/p/L are evaluated once, in order.
/// Synthesize a numbered temporary symbol (`pfx + i`) used in tail `apply` desugaring.
pub fn xa_air_l_ap_sym(pfx: Val, i: Val) -> Val {
    string_to_symbol(concat(pfx, number_to_string(i)))
}

/// Generate a list of `n` numbered temporary parameter symbols for tail `apply` prefix arguments.
pub fn xa_air_l_ap_names(pfx: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_l_ap_names(pfx, al_wrap((i + 1)), n, cons(xa_air_l_ap_sym(pfx, i), acc))
    }
}

/// Pair temporary symbols with prefix argument expressions into `let*` binding forms.
pub fn xa_air_l_ap_binds(names: Val, exprs: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_air_l_ap_binds(tail(names), tail(exprs), cons(vec![head(names), head(exprs)], acc))
    }
}

/// (cdr^i lv)
/// Build nested `__xa_b_cdr` calls indexing the i-th tail of a runtime `apply` argument list.
pub fn xa_air_l_ap_tail_expr(lv: Val, i: Val) -> Val {
    if (i == 0) {
        lv
    } else {
        xa_air_l_ap_tail_expr(vec![string_to_symbol("__xa_b_cdr"), lv], al_wrap((i - 1)))
    }
}

/// Build `(__xa_b_car (cdr^i lv))` extraction forms for elements `0..n-1` of a runtime `apply` list.
pub fn xa_air_l_ap_elems(lv: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_l_ap_elems(lv, al_wrap((i + 1)), n, cons(vec![string_to_symbol("__xa_b_car"), xa_air_l_ap_tail_expr(lv, i)], acc))
    }
}

/// Build `(__xa_b_pairp (cdr^i lv))` guards verifying a runtime `apply` list has at least `n` cons cells.
pub fn xa_air_l_ap_pairs(lv: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_l_ap_pairs(lv, al_wrap((i + 1)), n, cons(vec![string_to_symbol("__xa_b_pairp"), xa_air_l_ap_tail_expr(lv, i)], acc))
    }
}

/// Construct one `cond` branch matching an exact `n`-element runtime list and tail-calling via `__xa_b_funcall`.
pub fn xa_air_l_ap_clause(fv: Val, pnames: Val, lv: Val, n: Val) -> Val {
    vec![
        cons(
            string_to_symbol("and"),
            append(
                xa_air_l_ap_pairs(lv, 0, n, None),
                vec![vec![string_to_symbol("__xa_b_null"), xa_air_l_ap_tail_expr(lv, n)]]
            )
        ),
        cons(
            string_to_symbol("__xa_b_funcall"),
            cons(fv, append(pnames, xa_air_l_ap_elems(lv, 0, n, None)))
        )
    ]
}

/// Generate `cond` dispatch clauses for runtime `apply` list lengths from `n` up to `max`.
pub fn xa_air_l_ap_clauses(fv: Val, pnames: Val, lv: Val, n: Val, max_2: Val, acc: Val) -> Val {
    if (n > max_2) {
        reverse(acc)
    } else {
        xa_air_l_ap_clauses(fv, pnames, lv, al_wrap((n + 1)), max_2, cons(xa_air_l_ap_clause(fv, pnames, lv, n), acc))
    }
}

/// Desugar a tail `(apply f p1..pk L)` into a `let*` + `cond` dispatching list lengths up to 6 total args
/// to guaranteed tail `__xa_b_funcall` calls.
pub fn xa_air_l_apply_dispatch(args: Val, env: Val, fn_sigs: Val) -> Val {
    let f = head(args);
    let k = al_wrap((xa_list_len(args) - 2));
    let ps = tail(reverse(tail(reverse(args))));
    let lexpr = head(reverse(args));
    let direct = xa_air_l_direct_callee_sym_p(f, env, fn_sigs);
    let fsym = string_to_symbol("__xa_ap_f");
    let fv = (if al_truthy(&(direct)) { f } else { fsym });
    let pnames = xa_air_l_ap_names("__xa_ap_a", 0, k, None);
    let lv = string_to_symbol("__xa_ap_l");
    let binds = append(
        (if al_truthy(&(direct)) { None } else { vec![vec![fsym, f]] }),
        append(xa_air_l_ap_binds(pnames, ps, None), vec![vec![lv, lexpr]])
    );
    let clauses = xa_air_l_ap_clauses(fv, pnames, lv, 0, al_wrap((6 - k)), None);
    let fallback = vec![1, cons(string_to_symbol("__xa_b_apply"), cons(fv, append(pnames, vec![lv])))];
    vec![
        string_to_symbol("let*"),
        binds,
        cons(string_to_symbol("cond"), append(clauses, vec![fallback]))
    ]
}

/// (apply f p... (list e...)) whose last argument is a literal (list ...) call of the builtin list
pub fn xa_air_l_apply_spread_p(args: Val, env: Val, fn_sigs: Val) -> Val {
    if pairp(args) {
        if pairp(tail(args)) {
            if al_truthy(&(xa_air_proper_list_p(args))) {
                {
                    let l = head(reverse(args));
                    if pairp(l) {
                        if al_truthy(&(xa_air_proper_list_p(l))) {
                            (
                                symbolp(head(l)) &&
                                (
                                    (symbol_to_string(head(l)) == "list") &&
                                    (
                                        (xa_sb_has_p("list", env)).is_none() &&
                                        (
                                            (xa_sb_has_p("list", fn_sigs)).is_none() &&
                                            (al_wrap((xa_list_len(args) + xa_list_len(tail(l)))) <= 1031)
                                        )
                                    )
                                )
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
}

/// Splice the trailing literal `(list ...)` elements directly into the preceding `apply` argument list.
pub fn xa_air_l_apply_spread_args(args: Val, acc: Val) -> Val {
    if tail(args).is_none() {
        append(reverse(acc), tail(head(args)))
    } else {
        xa_air_l_apply_spread_args(tail(args), cons(head(args), acc))
    }
}

/// Populate a `name -> retcnt` map by iterating over all keys of the module function signature table.
pub fn xa_air_l_fnsigs_retmap_keys(ks: Val, fn_sigs: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let k = head(ks);
        let sig = xa_sb_get_val(k, fn_sigs);
        xa_air_l_fnsigs_retmap_keys(tail(ks), fn_sigs, (if pairp(sig) { xa_sb_put(k, nth(1, sig), m) } else { m }))
    }
}

/// Project the module `fn-sigs` table down to a `name -> retcnt` map for return-arity inference.
pub fn xa_air_l_fnsigs_to_retmap(fn_sigs: Val) -> Val {
    xa_air_l_fnsigs_retmap_keys(map_keys(fn_sigs), fn_sigs, HashMap::new())
}

/// Check whether a symbol name denotes any recognized builtin or primitive (used for first-class builtin
/// closure references and purity checks).
pub fn xa_air_l_builtin_sym_p(hn: Val) -> Val {
    (
        (!xa_air_l_pred_kind(hn).is_none()) ||
        (
            (!xa_air_l_cmp_op(hn).is_none()) ||
            (
                (!xa_air_l_unary_h_op(hn).is_none()) ||
                (
                    (!xa_air_l_compound_pair_ops(hn).is_none()) ||
                    (
                        (!xa_air_l_binary_h_op(hn).is_none()) ||
                        (
                            (!xa_air_l_ternary_h_op(hn).is_none()) ||
                            (
                                (!xa_air_l_rt_builtin(hn).is_none()) ||
                                (
                                    (hn == "+") ||
                                    (
                                        (hn == "-") ||
                                        (
                                            (hn == "*") ||
                                            (
                                                (hn == "/") ||
                                                (
                                                    (hn == "fx-") ||
                                                    (
                                                        (hn == "list") ||
                                                        (
                                                            (hn == "vec") ||
                                                            (
                                                                (hn == "map") ||
                                                                (
                                                                    (hn == "cat") ||
                                                                    (
                                                                        (hn == "string-append") ||
                                                                        ((hn == "not") || ((hn == "null") || ((hn == "error") || (hn == "__xa_contract_fail"))))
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

/// Main AST expression lowering entry: emit constants, resolve variables/functions/builtins as values, or
/// dispatch list forms to `xa-air-l-eval-call`.
pub fn xa_air_l_eval(expr: Val, env: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    if expr.is_none() {
        let r = xa_air_l_emit_nil(st);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if (al_eq(expr, true) && (xa_sb_has_p("t", env)).is_none()) {
        let r = xa_air_l_emit_t(st);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if numberp(expr) {
        let r = xa_air_l_emit_int(expr, st);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if f64p(expr) {
        let r = xa_air_l_emit_f64(expr, st);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if stringp(expr) {
        let r = xa_air_l_emit_str_const(expr, st);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if vecp(expr) {
        let r = xa_air_l_emit_vec_data(expr, st);
        xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    } else if symbolp(expr) {
        let nm = symbol_to_string(expr);
        let is_alias = if (nm.len() > 0) {
            (if (al_at(nm, 0) == 95) { xa_bi_alias_p(nm) } else { None })
        } else {
            None
        };
        let vh = (if al_truthy(&(is_alias)) { None } else { xa_sb_get_val(nm, env) });
        if (!vh.is_none()) {
            xa_air_l_return(vec![sym("ok"), xa_air_l_lookup_var(vh, st)], in_tail, want_mv, kstk, st)
        } else {
            let bnm = (if al_truthy(&(is_alias)) { xa_bi_name(nm) } else { nm });
            let fh = (if al_truthy(&(is_alias)) { None } else { xa_sb_get_val(nm, xa_air_l_st_fnsigs(st)) });
            if (!fh.is_none()) {
                let fcaps = (if al_truthy(&(xa_air_v_dyn_thunk_p(nm))) { 0 } else { nth(2, fh) });
                let attrs = xa_air_l_caps_attrs(fcaps);
                let st0 = xa_air_l_st_add_cap(st, fcaps);
                let r = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", vec![vec![sym("imm-sym"), nm]], attrs, st0);
                xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            } else if (al_truthy(&(xa_air_l_builtin_sym_p(bnm))) && al_truthy(&(xa_air_l_inline_only_builtin_p(bnm)))) {
                let lr = xa_air_l_lower_lambda(
                    vec![sym("__xa_fp_x")],
                    vec![vec![string_to_symbol(concat("__xa_b_", bnm)), sym("__xa_fp_x")]],
                    None,
                    st
                );
                if al_truthy(&(xa_air_err_p(head(lr)))) {
                    xa_air_l_cont(vec![sym("err"), tail(head(lr))], kstk, tail(lr))
                } else {
                    xa_air_l_return(vec![sym("ok"), tail(head(lr))], in_tail, want_mv, kstk, tail(lr))
                }
            } else if (al_truthy(&(xa_air_l_builtin_sym_p(bnm))) &&
                (bnm == "ffi-ext-bytes-wrap") &&
                al_truthy(&(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st))))) {
                xa_air_l_cont(vec![sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"], kstk, st)
            } else if al_truthy(&(xa_air_l_builtin_sym_p(bnm))) {
                let bi = xa_air_l_rt_builtin(bnm);
                let cap0 = (if bi.is_none() { xa_op_required_cap(bnm) } else { nth(3, bi) });
                let cap = (if ((cap0 == "dyn") && al_truthy(&(xa_air_l_pure_clo_ok_p(st)))) { None } else { cap0 });
                let attrs = (if cap.is_none() { None } else { vec![vec!["cap", cap]] });
                let st0 = (if cap.is_none() { st } else { xa_air_l_st_add_cap(st, xa_air_cap_bit(cap)) });
                let r = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", vec![vec![sym("imm-sym"), nm]], attrs, st0);
                xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            } else if (nm == "t") {
                let r = xa_air_l_emit_t(st);
                xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            } else if (nm == "nil") {
                let r = xa_air_l_emit_nil(st);
                xa_air_l_return(vec![sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            } else {
                xa_air_l_cont(vec![sym("err"), concat("Unbound variable: ", nm)], kstk, st)
            }
        }
    } else if pairp(expr) {
        if xa_air_l_st_dbg(st).is_none() {
            xa_air_l_eval_call(expr, env, in_tail, want_mv, kstk, st)
        } else {
            xa_dws_l_eval_call(expr, env, in_tail, want_mv, kstk, st)
        }
    } else {
        xa_air_l_cont(vec![sym("err"), "air-lower: unsupported expression form"], kstk, st)
    }
}

/// Identify continuation frame tags that simply propagate an already-terminated (`term`) control-flow
/// result upward without emitting dead code.
pub fn xa_air_l_cont_term_pass_p(tag: Val) -> Val {
    (
        al_eq(tag, sym("seq")) ||
        (
            al_eq(tag, sym("args-next")) ||
            (
                al_eq(tag, sym("thread-step")) ||
                (
                    al_eq(tag, sym("let-rhs")) ||
                    (
                        al_eq(tag, sym("letstar-rhs")) ||
                        (
                            al_eq(tag, sym("mvlet-prod")) ||
                            (
                                al_eq(tag, sym("setq-val")) ||
                                (
                                    al_eq(tag, sym("cond-val")) ||
                                    (
                                        al_eq(tag, sym("cond-null")) ||
                                        (
                                            al_eq(tag, sym("cond-cmp-l")) ||
                                            (
                                                al_eq(tag, sym("cond-cmp-r")) ||
                                                (
                                                    al_eq(tag, sym("cond-is")) ||
                                                    (
                                                        al_eq(tag, sym("cond-plain-vec-p")) ||
                                                        (
                                                            al_eq(tag, sym("cond-raw-struct-p")) ||
                                                            (
                                                                al_eq(tag, sym("cond-seq")) ||
                                                                (
                                                                    al_eq(tag, sym("cond-env-exit")) ||
                                                                    (
                                                                        al_eq(tag, sym("cond-let-rhs")) ||
                                                                        (
                                                                            al_eq(tag, sym("cond-letstar-rhs")) ||
                                                                            (
                                                                                al_eq(tag, sym("case-subj")) ||
                                                                                (
                                                                                    al_eq(tag, sym("ret-val-done")) ||
                                                                                    (
                                                                                        al_eq(tag, sym("val-null")) ||
                                                                                        (
                                                                                            al_eq(tag, sym("val-is")) ||
                                                                                            (
                                                                                                al_eq(tag, sym("val-cmp")) ||
                                                                                                (
                                                                                                    al_eq(tag, sym("bin-with-val")) ||
                                                                                                    (
                                                                                                        al_eq(tag, sym("pair2")) ||
                                                                                                        (al_eq(tag, sym("plain-vec-p")) || al_eq(tag, sym("raw-struct-p")))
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

/// Lower `__xa_plain_vec_p`: return `t` iff `v` is a tag-5 boxed vector with subtag 104 (excluding raw structs
/// 120/152). The vec-family test uses `h.is` and the subtag read goes through an `h.refine (kind vec)` justified
/// by it, so the `-5` header offset stays inside a verified AIR-H kind window.
pub fn xa_air_l_emit_plain_vec_p(v: Val, in_tail: Val, want_mv: Val, rem: Val, st: Val) -> Val {
    let kr = xa_air_l_emit1("pvk", "b1", "h.is", vec![vec![sym("imm-kind"), "vec"], vec![sym("var"), v]], st);
    let bh = xa_air_l_fresh_blk("pvh_", tail(kr));
    let bok = xa_air_l_fresh_blk("pvo_", tail(bh));
    let bf = xa_air_l_fresh_blk("pvf_", tail(bok));
    let bj = xa_air_l_fresh_blk("pvj_", tail(bf));
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bh), head(bf), tail(bj)), tail(bj));
    let st2 = xa_air_l_open_blk_mut(head(bh), None, None, st1);
    let vvr = xa_air_l_emit1(
        "pvv",
        "val",
        "h.refine",
        vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", "vec"]]],
        st2
    );
    let hdr = xa_air_l_emit1(
        "pvhd",
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(vvr)], vec![sym("imm-i"), -5]],
        tail(vvr)
    );
    let subr = xa_air_l_emit1(
        "pvsb",
        "i64",
        "l.and",
        vec![vec![sym("var"), head(hdr)], vec![sym("imm-i"), 248]],
        tail(hdr)
    );
    let i104 = xa_air_l_emit1(
        "pv104",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 104]],
        tail(subr)
    );
    let st3 = xa_air_l_close_blk(xa_air_l_br_term(head(i104), head(bok), head(bf), tail(i104)), tail(i104));
    let st4 = xa_air_l_open_blk_mut(head(bok), None, None, st3);
    let tvr = xa_air_l_emit_t(st4);
    let st5 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), vec![head(tvr)], tail(tvr)), tail(tvr));
    let st6 = xa_air_l_open_blk_mut(head(bf), None, None, st5);
    let nvr = xa_air_l_emit_nil(st6);
    let st7 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), vec![head(nvr)], tail(nvr)), tail(nvr));
    let vr = xa_air_l_fresh_vals_loop("mr_", 1, st7, None);
    let pnames = head(vr);
    let jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None);
    let st8 = xa_air_l_open_blk_mut(head(bj), jparams, None, tail(vr));
    xa_air_l_return(vec![sym("ok"), head(pnames)], in_tail, want_mv, rem, st8)
}

/// Lower `__xa_raw_{f64,i64}_struct_p`: emit short-circuiting kind (`h.is`, foldable by facts), exact header size
/// (`8 * (nf + 2)` bytes, i.e. `nf + 1` slots) and slot-0 tag checks, reading the object directly; returns `t` or `nil`.
/// The header and slot reads go through an `h.refine` justified by the kind test just branched on, so their negative
/// and positive offsets stay in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint static kind.
pub fn xa_air_l_emit_raw_struct_p(v: Val, sub: Val, nf: Val, tag_sym: Val, in_tail: Val, want_mv: Val, rem: Val, st: Val) -> Val {
    let kind_str = (if (sub == 120) { "raw-f64-struct" } else { "raw-i64-struct" });
    let kr = xa_air_l_emit1("rk", "b1", "h.is", vec![vec![sym("imm-kind"), kind_str], vec![sym("var"), v]], st);
    let bl = xa_air_l_fresh_blk("rsl_", tail(kr));
    let bt = xa_air_l_fresh_blk("rst_", tail(bl));
    let bok = xa_air_l_fresh_blk("rso_", tail(bt));
    let bf = xa_air_l_fresh_blk("rsf_", tail(bok));
    let bj = xa_air_l_fresh_blk("rsj_", tail(bf));
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bl), head(bf), tail(bj)), tail(bj));
    let st2 = xa_air_l_open_blk_mut(head(bl), None, None, st1);
    let vvr = xa_air_l_emit1(
        "rsv",
        "val",
        "h.refine",
        vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", kind_str]]],
        st2
    );
    let sv = head(vvr);
    let hdr = xa_air_l_emit1(
        "rhd",
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), sv], vec![sym("imm-i"), -5]],
        tail(vvr)
    );
    let szr = xa_air_l_emit1(
        "rsz",
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(hdr)], vec![sym("imm-i"), 8]],
        tail(hdr)
    );
    let lck = xa_air_l_emit1(
        "rlk",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(szr)], vec![sym("imm-i"), al_wrap((8 * al_wrap((nf + 2))))]],
        tail(szr)
    );
    let st3 = xa_air_l_close_blk(xa_air_l_br_term(head(lck), head(bt), head(bf), tail(lck)), tail(lck));
    let st4 = xa_air_l_open_blk_mut(head(bt), None, None, st3);
    let t0r = xa_air_l_emit1(
        "rt0_",
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), sv], vec![sym("imm-i"), 3]],
        st4
    );
    let tgr = xa_air_l_quote_eval(tag_sym, tail(t0r));
    let tck = xa_air_l_emit1(
        "rtk",
        "b1",
        "h.eq",
        vec![vec![sym("var"), head(t0r)], vec![sym("var"), head(tgr)]],
        tail(tgr)
    );
    let st5 = xa_air_l_close_blk(xa_air_l_br_term(head(tck), head(bok), head(bf), tail(tck)), tail(tck));
    let st6 = xa_air_l_open_blk_mut(head(bok), None, None, st5);
    let tvr = xa_air_l_emit_t(st6);
    let st7 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), vec![head(tvr)], tail(tvr)), tail(tvr));
    let st8 = xa_air_l_open_blk_mut(head(bf), None, None, st7);
    let nvr = xa_air_l_emit_nil(st8);
    let st9 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), vec![head(nvr)], tail(nvr)), tail(nvr));
    let vr = xa_air_l_fresh_vals_loop("mr_", 1, st9, None);
    let pnames = head(vr);
    let jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None);
    let st10 = xa_air_l_open_blk_mut(head(bj), jparams, None, tail(vr));
    xa_air_l_return(vec![sym("ok"), head(pnames)], in_tail, want_mv, rem, st10)
}

/// Resume left-to-right argument evaluation, or emit the planned call once all values are available.
// local
fn xa_air_l_cont_args_next(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let todo = nth(1, fr);
    let env = nth(2, fr);
    let done = cons(nth(1, vres), nth(3, fr));
    let ctag = nth(4, fr);
    let cdata = nth(5, fr);
    let last_vs = nth(6, fr);
    if todo.is_none() {
        xa_air_opt_kb_sp_call(ctag, cdata, xa_append_fast(reverse(done), last_vs), env, rem, st)
    } else {
        xa_air_l_eval(head(todo), env, None, 1, cons(vec![sym("args-next"), tail(todo), env, done, ctag, cdata, last_vs], rem), st)
    }
}

/// Pass the previous result to the next pipeline step, preserving tail context only for the final step.
// local
fn xa_air_l_cont_thread_step(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let steps = nth(1, fr);
    let env = nth(2, fr);
    let in_tail = nth(3, fr);
    let want_mv = nth(4, fr);
    let step = head(steps);
    let rsteps = tail(steps);
    if rsteps.is_none() {
        xa_air_l_eval_thread_step(step, nth(1, vres), env, in_tail, want_mv, rem, st)
    } else {
        xa_air_l_eval_thread_step(
            step,
            nth(1, vres),
            env,
            None,
            1,
            cons(vec![sym("thread-step"), rsteps, env, in_tail, want_mv], rem),
            st
        )
    }
}

/// Collect parallel binding values before extending the environment and entering the body.
// local
fn xa_air_l_cont_let_rhs(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let nm = nth(1, fr);
    let todo = nth(2, fr);
    let done = cons(cons(nm, nth(1, vres)), nth(3, fr));
    let body = nth(4, fr);
    let env = nth(5, fr);
    let in_tail = nth(6, fr);
    let want_mv = nth(7, fr);
    if todo.is_none() {
        let old_mkeys = xa_air_l_st_mutkeys(st);
        let br = xa_air_l_bind_parallel_env_st(reverse(done), env, st);
        let nenv = head(br);
        let st1 = tail(br);
        let rem1 = if (xa_list_len(xa_air_l_st_mutkeys(st1)) == xa_list_len(old_mkeys)) {
            rem
        } else {
            cons(vec![sym("restore-mkeys"), old_mkeys], rem)
        };
        xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem1, st1)
    } else {
        let bn = xa_air_l_let_bind_name(head(todo));
        xa_air_l_eval(nth(1, bn), env, None, 1, cons(vec![sym("let-rhs"), head(bn), tail(todo), done, body, env, in_tail, want_mv], rem), st)
    }
}

/// Bind the latest value before evaluating the next sequential initializer or the body.
// local
fn xa_air_l_cont_letstar_rhs(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let nm = nth(1, fr);
    let todo = nth(2, fr);
    let body = nth(3, fr);
    let br = xa_air_l_bind_lex(nm, nth(1, vres), nth(4, fr), st);
    let nenv = head(br);
    let st1 = tail(br);
    let in_tail = nth(5, fr);
    let want_mv = nth(6, fr);
    if todo.is_none() {
        xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem, st1)
    } else {
        let bn = xa_air_l_let_bind_name(head(todo));
        if bn.is_none() {
            xa_air_l_cont(vec![sym("err"), "air-lower: malformed let* binding"], rem, st1)
        } else {
            xa_air_l_eval(nth(1, bn), nenv, None, 1, cons(vec![sym("letstar-rhs"), head(bn), tail(todo), body, nenv, in_tail, want_mv], rem), st1)
        }
    }
}

/// Bind the requested results of a multiple-value producer before lowering the body.
// local
fn xa_air_l_cont_mvlet_prod(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let vars = nth(1, fr);
    let nv = nth(2, fr);
    let body = nth(3, fr);
    let env = nth(4, fr);
    let in_tail = nth(5, fr);
    let want_mv = nth(6, fr);
    let pr = xa_air_l_res_to_vars(vres, nv, st);
    let old_mkeys = xa_air_l_st_mutkeys(tail(pr));
    let br = xa_air_l_bind_mv_env_st(vars, head(pr), env, tail(pr));
    let nenv = head(br);
    let st1 = tail(br);
    let rem1 = if (xa_list_len(xa_air_l_st_mutkeys(st1)) == xa_list_len(old_mkeys)) {
        rem
    } else {
        cons(vec![sym("restore-mkeys"), old_mkeys], rem)
    };
    xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem1, st1)
}

/// Record the assigned SSA value in the mutable environment and return it.
// local
fn xa_air_l_cont_setq_val(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let mkey = nth(1, fr);
    let in_tail = nth(2, fr);
    let want_mv = nth(3, fr);
    let v = nth(1, vres);
    let st1 = xa_air_l_st_set_mut(
        st,
        xa_air_l_st_mutkeys(st),
        xa_sb_put(mkey, v, xa_air_l_st_mutvals(st)),
        xa_air_l_st_mutid(st)
    );
    xa_air_l_return(vec![sym("ok"), v], in_tail, want_mv, rem, st1)
}

/// Lower the reachable loop body or exit after the condition has emitted its branches.
// local
fn xa_air_l_cont_while_after_cond(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    if al_eq(head(vres), sym("term")) {
        xa_air_l_cont(vres, rem, st)
    } else {
        let body_b = nth(1, fr);
        let exit_b = nth(2, fr);
        let body = nth(3, fr);
        let in_tail = nth(5, fr);
        let want_mv = nth(6, fr);
        let hdr_b = nth(7, fr);
        let rinfo = nth(1, vres);
        let ht = nth(2, vres);
        let hf = nth(3, vres);
        let tenv = nth(4, vres);
        let fenv = nth(5, vres);
        if al_truthy(&(ht)) {
            let st1 = xa_air_l_open_blk_mut(body_b, None, None, st);
            let ar = xa_air_l_apply_refine(body_b, rinfo, tenv, st1);
            xa_air_l_eval_seq(
                body,
                head(ar),
                None,
                1,
                cons(vec![sym("while-after-body"), hdr_b, exit_b, hf, in_tail, want_mv, fenv, rinfo], rem),
                tail(ar)
            )
        } else if al_truthy(&(hf)) {
            let st1 = xa_air_l_open_blk_mut(exit_b, None, None, st);
            let ar = xa_air_l_apply_refine(exit_b, rinfo, fenv, st1);
            let nr = xa_air_l_emit_nil(tail(ar));
            xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, rem, tail(nr))
        } else {
            xa_air_l_cont(vec![sym("term")], rem, st)
        }
    }
}

/// Close the loop back edge unless the body terminated, then open any reachable exit.
// local
fn xa_air_l_cont_while_after_body(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let hdr_b = nth(1, fr);
    let exit_b = nth(2, fr);
    let hf = nth(3, fr);
    let in_tail = nth(4, fr);
    let want_mv = nth(5, fr);
    let st1 = if al_eq(head(vres), sym("term")) {
        st
    } else {
        xa_air_l_close_blk(xa_air_l_jump_term(hdr_b, None, st), st)
    };
    if hf.is_none() {
        xa_air_l_cont(vec![sym("term")], rem, st1)
    } else {
        let st2 = xa_air_l_open_blk_mut(exit_b, None, None, st1);
        let nr = xa_air_l_emit_nil(st2);
        xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, rem, tail(nr))
    }
}

/// Test a value for truthiness and refine its kind on the true edge when justified.
// local
fn xa_air_l_cont_cond_val(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let tv = nth(1, vres);
    let tb = nth(1, fr);
    let fb = nth(2, fr);
    let env = nth(3, fr);
    let rsym = (if (xa_list_len(fr) > 4) { nth(4, fr) } else { None });
    let okind = (if (xa_list_len(fr) > 5) { nth(5, fr) } else { None });
    let rc = xa_air_l_emit1(
        "c",
        "b1",
        "h.null?",
        vec![vec![sym("var"), tv]],
        xa_air_opt_kb_sp_narrow(tv, tb, fb, st)
    );
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), fb, tb, tail(rc)), tail(rc));
    let rinfo = (if ((!rsym.is_none()) && (!okind.is_none())) { vec![tb, rsym, tv, okind] } else { None });
    xa_air_l_cont(vec![sym("cond-done"), rinfo, true, true, env, env], rem, st1)
}

/// Branch on nil and refine the non-nil value on the false edge when justified.
// local
fn xa_air_l_cont_cond_null(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let tv = nth(1, vres);
    let tb = nth(1, fr);
    let fb = nth(2, fr);
    let env = nth(3, fr);
    let rsym = (if (xa_list_len(fr) > 4) { nth(4, fr) } else { None });
    let okind = (if (xa_list_len(fr) > 5) { nth(5, fr) } else { None });
    let rc = xa_air_l_emit1(
        "c",
        "b1",
        "h.null?",
        vec![vec![sym("var"), tv]],
        xa_air_opt_kb_sp_narrow(tv, fb, tb, st)
    );
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), tb, fb, tail(rc)), tail(rc));
    let rinfo = (if ((!rsym.is_none()) && (!okind.is_none())) { vec![fb, rsym, tv, okind] } else { None });
    xa_air_l_cont(vec![sym("cond-done"), rinfo, true, true, env, env], rem, st1)
}

/// Branch on a verified vector header subtag and propagate the kind on the true edge.
// local
fn xa_air_l_cont_cond_plain_vec_p(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let ref_sym = nth(1, fr);
    let tb = nth(2, fr);
    let fb = nth(3, fr);
    let env = nth(4, fr);
    let va = nth(1, vres);
    let kr = xa_air_l_emit1("pvk", "b1", "h.is", vec![vec![sym("imm-kind"), "vec"], vec![sym("var"), va]], st);
    let bh = xa_air_l_fresh_blk("pvh_", tail(kr));
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bh), fb, tail(bh)), tail(bh));
    let st2 = xa_air_l_open_blk_mut(head(bh), None, None, st1);
    let vvr = xa_air_l_emit1(
        "pvv",
        "val",
        "h.refine",
        vec![vec![sym("var"), va], vec![sym("imm-fact"), vec!["kind", "vec"]]],
        st2
    );
    let hdr = xa_air_l_emit1(
        "pvhd",
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(vvr)], vec![sym("imm-i"), -5]],
        tail(vvr)
    );
    let subr = xa_air_l_emit1(
        "pvsb",
        "i64",
        "l.and",
        vec![vec![sym("var"), head(hdr)], vec![sym("imm-i"), 248]],
        tail(hdr)
    );
    let i104 = xa_air_l_emit1(
        "pv104",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 104]],
        tail(subr)
    );
    let st3 = xa_air_l_close_blk(xa_air_l_br_term(head(i104), tb, fb, tail(i104)), tail(i104));
    let rinfo = (if ref_sym.is_none() { None } else { vec![tb, ref_sym, va, "vec"] });
    xa_air_l_cont(vec![sym("cond-done"), rinfo, true, true, env, env], rem, st3)
}

/// Branch on the raw struct kind, size, and tag before publishing its true-edge refinement.
// local
fn xa_air_l_cont_cond_raw_struct_p(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let sub = nth(1, fr);
    let nf = nth(2, fr);
    let tag_sym = nth(3, fr);
    let ref_sym = nth(4, fr);
    let tb = nth(5, fr);
    let fb = nth(6, fr);
    let env = nth(7, fr);
    let va = nth(1, vres);
    let kind_str = (if (sub == 120) { "raw-f64-struct" } else { "raw-i64-struct" });
    let kr = xa_air_l_emit1("rk", "b1", "h.is", vec![vec![sym("imm-kind"), kind_str], vec![sym("var"), va]], st);
    let bl = xa_air_l_fresh_blk("rsl_", tail(kr));
    let bt = xa_air_l_fresh_blk("rst_", tail(bl));
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bl), fb, tail(bt)), tail(bt));
    let st2 = xa_air_l_open_blk_mut(head(bl), None, None, st1);
    let vvr = xa_air_l_emit1(
        "rsv",
        "val",
        "h.refine",
        vec![vec![sym("var"), va], vec![sym("imm-fact"), vec!["kind", kind_str]]],
        st2
    );
    let sv = head(vvr);
    let hdr = xa_air_l_emit1(
        "rhd",
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), sv], vec![sym("imm-i"), -5]],
        tail(vvr)
    );
    let szr = xa_air_l_emit1(
        "rsz",
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(hdr)], vec![sym("imm-i"), 8]],
        tail(hdr)
    );
    let lck = xa_air_l_emit1(
        "rlk",
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(szr)], vec![sym("imm-i"), al_wrap((8 * al_wrap((nf + 2))))]],
        tail(szr)
    );
    let st3 = xa_air_l_close_blk(xa_air_l_br_term(head(lck), head(bt), fb, tail(lck)), tail(lck));
    let st4 = xa_air_l_open_blk_mut(head(bt), None, None, st3);
    let t0r = xa_air_l_emit1(
        "rt0_",
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), sv], vec![sym("imm-i"), 3]],
        st4
    );
    let tgr = xa_air_l_quote_eval(tag_sym, tail(t0r));
    let tck = xa_air_l_emit1(
        "rtk",
        "b1",
        "h.eq",
        vec![vec![sym("var"), head(t0r)], vec![sym("var"), head(tgr)]],
        tail(tgr)
    );
    let st5 = xa_air_l_close_blk(xa_air_l_br_term(head(tck), tb, fb, tail(tck)), tail(tck));
    let rinfo = (if ref_sym.is_none() { None } else { vec![tb, ref_sym, va, kind_str] });
    xa_air_l_cont(vec![sym("cond-done"), rinfo, true, true, env, env], rem, st5)
}

/// Evaluate the right operand of a condition comparison with the left result saved in its frame.
// local
fn xa_air_l_cont_cond_cmp_l(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let cop = nth(1, fr);
    let e2 = nth(2, fr);
    let env = nth(3, fr);
    let tb = nth(4, fr);
    let fb = nth(5, fr);
    xa_air_l_eval(e2, env, None, 1, cons(vec![sym("cond-cmp-r"), cop, nth(1, vres), tb, fb, env], rem), st)
}

/// Emit the comparison and close its conditional branch once both operands are available.
// local
fn xa_air_l_cont_cond_cmp_r(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let cop = nth(1, fr);
    let v1 = nth(2, fr);
    let v2 = nth(1, vres);
    let tb = nth(3, fr);
    let fb = nth(4, fr);
    let env = nth(5, fr);
    let rc = xa_air_l_emit1("c", "b1", cop, vec![vec![sym("var"), v1], vec![sym("var"), v2]], st);
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), tb, fb, tail(rc)), tail(rc));
    xa_air_l_cont(vec![sym("cond-done"), None, true, true, env, env], rem, st1)
}

/// Emit a kind-test branch and propagate its true-edge refinement.
// local
fn xa_air_l_cont_cond_is(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let pk = nth(1, fr);
    let ref_sym = nth(2, fr);
    let tb = nth(3, fr);
    let fb = nth(4, fr);
    let env = nth(5, fr);
    let va = nth(1, vres);
    let rc = xa_air_l_emit1("c", "b1", "h.is", vec![vec![sym("imm-kind"), pk], vec![sym("var"), va]], st);
    let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), tb, fb, tail(rc)), tail(rc));
    let rinfo = (if ref_sym.is_none() { None } else { vec![tb, ref_sym, va, pk] });
    xa_air_l_cont(vec![sym("cond-done"), rinfo, true, true, env, env], rem, st1)
}

/// Lower the next test on the true edge while retaining previously reachable false edges.
// local
fn xa_air_l_cont_cond_and_next(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    if al_eq(head(vres), sym("term")) {
        xa_air_l_cont(vres, rem, st)
    } else if (nth(2, vres)).is_none() {
        xa_air_l_cont(vec![sym("cond-done"), None, None, nth(3, vres), nth(3, fr), nth(3, fr)], rem, st)
    } else {
        let nxt = nth(1, fr);
        let args = nth(2, fr);
        let env = nth(3, fr);
        let tb = nth(4, fr);
        let fb = nth(5, fr);
        let at = nth(6, fr);
        let af = nth(7, fr);
        let rinfo = nth(1, vres);
        let had_f = nth(3, vres);
        let st1 = xa_air_l_open_blk_mut(nxt, None, None, st);
        let ar = xa_air_l_apply_refine(nxt, rinfo, nth(4, vres), st1);
        let env1 = head(ar);
        let st2 = tail(ar);
        if tail(args).is_none() {
            xa_air_l_eval_cond(
                head(args),
                env1,
                tb,
                fb,
                at,
                None,
                cons(vec![sym("cond-join-hf"), had_f, env], rem),
                st2
            )
        } else {
            let br = xa_air_l_fresh_blk("and_", st2);
            let nxt2 = head(br);
            xa_air_l_eval_cond(
                head(args),
                env1,
                nxt2,
                fb,
                true,
                None,
                cons(
                    vec![sym("cond-and-next"), nxt2, tail(args), env1, tb, fb, at, af],
                    cons(vec![sym("cond-join-hf"), had_f, env], rem)
                ),
                tail(br)
            )
        }
    }
}

/// Lower the next test on the false edge while retaining previously reachable true edges.
// local
fn xa_air_l_cont_cond_or_next(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    if al_eq(head(vres), sym("term")) {
        xa_air_l_cont(vres, rem, st)
    } else if (nth(3, vres)).is_none() {
        xa_air_l_cont(vec![sym("cond-done"), None, nth(2, vres), None, nth(3, fr), nth(3, fr)], rem, st)
    } else {
        let nxt = nth(1, fr);
        let args = nth(2, fr);
        let env = nth(3, fr);
        let tb = nth(4, fr);
        let fb = nth(5, fr);
        let at = nth(6, fr);
        let af = nth(7, fr);
        let rinfo = nth(1, vres);
        let had_t = nth(2, vres);
        let st1 = xa_air_l_open_blk_mut(nxt, None, None, st);
        let ar = xa_air_l_apply_refine(nxt, rinfo, nth(5, vres), st1);
        let env1 = head(ar);
        let st2 = tail(ar);
        if tail(args).is_none() {
            xa_air_l_eval_cond(
                head(args),
                env1,
                tb,
                fb,
                None,
                af,
                cons(vec![sym("cond-join-ht"), had_t, env], rem),
                st2
            )
        } else {
            let br = xa_air_l_fresh_blk("or_", st2);
            let nxt2 = head(br);
            xa_air_l_eval_cond(
                head(args),
                env1,
                tb,
                nxt2,
                None,
                true,
                cons(
                    vec![sym("cond-or-next"), nxt2, tail(args), env1, tb, fb, at, af],
                    cons(vec![sym("cond-join-ht"), had_t, env], rem)
                ),
                tail(br)
            )
        }
    }
}

/// Merge the false-edge reachability from the preceding test, discarding branch-local bindings.
// local
fn xa_air_l_cont_cond_join_hf(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let had_f = nth(1, fr);
    let orig_env = nth(2, fr);
    if al_eq(head(vres), sym("term")) {
        if al_truthy(&(had_f)) {
            xa_air_l_cont(vec![sym("cond-done"), None, None, true, orig_env, orig_env], rem, st)
        } else {
            xa_air_l_cont(vres, rem, st)
        }
    } else {
        xa_air_l_cont(vec![
            sym("cond-done"),
            nth(1, vres),
            nth(2, vres),
            (if al_truthy(&(had_f)) { had_f } else { nth(3, vres) }),
            nth(4, vres),
            orig_env
        ], rem, st)
    }
}

/// Merge the true-edge reachability from the preceding test, discarding branch-local bindings.
// local
fn xa_air_l_cont_cond_join_ht(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let had_t = nth(1, fr);
    let orig_env = nth(2, fr);
    if al_eq(head(vres), sym("term")) {
        if al_truthy(&(had_t)) {
            xa_air_l_cont(vec![sym("cond-done"), None, true, None, orig_env, orig_env], rem, st)
        } else {
            xa_air_l_cont(vres, rem, st)
        }
    } else {
        xa_air_l_cont(vec![
            sym("cond-done"),
            nth(1, vres),
            (if al_truthy(&(had_t)) { had_t } else { nth(2, vres) }),
            nth(3, vres),
            orig_env,
            nth(5, vres)
        ], rem, st)
    }
}

/// Collect parallel initializers before evaluating a binding body in condition position.
// local
fn xa_air_l_cont_cond_let_rhs(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let todo = nth(2, fr);
    let done = cons(cons(nth(1, fr), nth(1, vres)), nth(3, fr));
    let env = nth(5, fr);
    if todo.is_none() {
        let br = xa_air_l_bind_parallel_env_st(reverse(done), env, st);
        xa_air_l_eval_cond_body(
            nth(4, fr),
            head(br),
            nth(6, fr),
            nth(7, fr),
            nth(8, fr),
            nth(9, fr),
            env,
            rem,
            tail(br)
        )
    } else {
        let bn = xa_air_l_let_bind_name(head(todo));
        xa_air_l_eval(nth(1, bn), env, None, 1, cons(
            vec![
                sym("cond-let-rhs"),
                head(bn),
                tail(todo),
                done,
                nth(4, fr),
                env,
                nth(6, fr),
                nth(7, fr),
                nth(8, fr),
                nth(9, fr)
            ],
            rem
        ), st)
    }
}

/// Extend the condition environment before the next sequential initializer or body test.
// local
fn xa_air_l_cont_cond_letstar_rhs(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let todo = nth(2, fr);
    let br = xa_air_l_bind_lex(nth(1, fr), nth(1, vres), nth(4, fr), st);
    let nenv = head(br);
    let st1 = tail(br);
    if todo.is_none() {
        xa_air_l_eval_cond_body(
            nth(3, fr),
            nenv,
            nth(5, fr),
            nth(6, fr),
            nth(7, fr),
            nth(8, fr),
            nth(9, fr),
            rem,
            st1
        )
    } else {
        let bn = xa_air_l_let_bind_name(head(todo));
        xa_air_l_eval(nth(1, bn), nenv, None, 1, cons(
            vec![
                sym("cond-letstar-rhs"),
                head(bn),
                tail(todo),
                nth(3, fr),
                nenv,
                nth(5, fr),
                nth(6, fr),
                nth(7, fr),
                nth(8, fr),
                nth(9, fr)
            ],
            rem
        ), st1)
    }
}

/// Enter the reachable if arms with their condition-edge refinements.
// local
fn xa_air_l_cont_if_after_test(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    if al_eq(head(vres), sym("term")) {
        xa_air_l_cont(vres, rem, st)
    } else {
        let thn_b = nth(1, fr);
        let els_b = nth(2, fr);
        let thn = nth(3, fr);
        let els = nth(4, fr);
        let in_tail = nth(6, fr);
        let want_mv = nth(7, fr);
        let rinfo = nth(1, vres);
        let ht = nth(2, vres);
        let hf = nth(3, vres);
        let tenv = nth(4, vres);
        let fenv = nth(5, vres);
        if (al_truthy(&(ht)) && al_truthy(&(hf))) {
            let st1 = xa_air_l_open_blk_mut(thn_b, None, None, st);
            let ar0 = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
            let ar = xa_vlin_sv_apply_if_guard(xa_air_l_nth_or_nil(fr, 8), head(ar0), tail(ar0));
            xa_air_l_eval(thn, head(ar), in_tail, want_mv, cons(vec![sym("if-after-then"), els_b, els, fenv, rinfo, in_tail, want_mv], rem), tail(ar))
        } else if al_truthy(&(ht)) {
            let st1 = xa_air_l_open_blk_mut(thn_b, None, None, st);
            let ar0 = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
            let ar = xa_vlin_sv_apply_if_guard(xa_air_l_nth_or_nil(fr, 8), head(ar0), tail(ar0));
            xa_air_l_eval(thn, head(ar), in_tail, want_mv, rem, tail(ar))
        } else if al_truthy(&(hf)) {
            let st1 = xa_air_l_open_blk_mut(els_b, None, None, st);
            let ar = xa_air_l_apply_refine(els_b, rinfo, fenv, st1);
            xa_air_l_eval(els, head(ar), in_tail, want_mv, rem, tail(ar))
        } else {
            xa_air_l_cont(vec![sym("term")], rem, st)
        }
    }
}

/// Save the then result if it needs a join, and lower the else arm.
// local
fn xa_air_l_cont_if_after_then(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let els_b = nth(1, fr);
    let els = nth(2, fr);
    let env = nth(3, fr);
    let rinfo = nth(4, fr);
    let in_tail = nth(5, fr);
    let want_mv = nth(6, fr);
    if (al_truthy(&(in_tail)) || al_eq(head(vres), sym("term"))) {
        let st1 = xa_air_l_open_blk_mut(els_b, None, None, st);
        let ar = xa_air_l_apply_refine(els_b, rinfo, env, st1);
        xa_air_l_eval(els, head(ar), in_tail, want_mv, cons(vec![sym("if-after-else"), None, None, want_mv], rem), tail(ar))
    } else {
        let brj = xa_air_l_fresh_blk("ifj_", st);
        let jblk = head(brj);
        let pr = xa_air_l_res_to_vars(vres, want_mv, tail(brj));
        let tvs = head(pr);
        let st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, tvs, vres, want_mv, tail(pr)), tail(pr));
        let st2 = xa_air_l_open_blk_mut(els_b, None, None, st1);
        let ar = xa_air_l_apply_refine(els_b, rinfo, env, st2);
        xa_air_l_eval(els, head(ar), None, want_mv, cons(vec![sym("if-after-else"), jblk, true, want_mv], rem), tail(ar))
    }
}

/// Return the standalone else result or open the join for the reachable if results.
// local
fn xa_air_l_cont_if_after_else(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let jblk = nth(1, fr);
    let thn_joined = nth(2, fr);
    let want_mv = nth(3, fr);
    if thn_joined.is_none() {
        xa_air_l_cont(vres, rem, st)
    } else if al_eq(head(vres), sym("term")) {
        xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
    } else {
        let pr = xa_air_l_res_to_vars(vres, want_mv, st);
        let evs = head(pr);
        let st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, evs, vres, want_mv, tail(pr)), tail(pr));
        xa_air_l_open_join_return(jblk, want_mv, None, rem, st1)
    }
}

/// Lower a reachable cond body or proceed to the next clause using the false-edge refinement.
// local
fn xa_air_l_cont_cond_after_test(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    if al_eq(head(vres), sym("term")) {
        let in_tail = nth(6, fr);
        let want_mv = nth(7, fr);
        let jblk = nth(8, fr);
        let jcnt = nth(9, fr);
        if (in_tail.is_none() && (jcnt > 0)) {
            xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
        } else {
            xa_air_l_cont(vres, rem, st)
        }
    } else {
        let thn_b = nth(1, fr);
        let els_b = nth(2, fr);
        let body = nth(3, fr);
        let remcls = nth(4, fr);
        let in_tail = nth(6, fr);
        let want_mv = nth(7, fr);
        let jblk = nth(8, fr);
        let jcnt = nth(9, fr);
        let rinfo = nth(1, vres);
        let ht = nth(2, vres);
        let hf = nth(3, vres);
        let tenv = nth(4, vres);
        let fenv = nth(5, vres);
        if (al_truthy(&(ht)) && al_truthy(&(hf))) {
            let st1 = xa_air_l_open_blk_mut(thn_b, None, None, st);
            let ar = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
            xa_air_l_eval_seq(
                body,
                head(ar),
                in_tail,
                want_mv,
                cons(vec![sym("cond-after-body"), els_b, remcls, fenv, rinfo, in_tail, want_mv, jblk, jcnt], rem),
                tail(ar)
            )
        } else if al_truthy(&(ht)) {
            let st1 = xa_air_l_open_blk_mut(thn_b, None, None, st);
            let ar = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
            xa_air_l_eval_seq(
                body,
                head(ar),
                in_tail,
                want_mv,
                cons(vec![sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], rem),
                tail(ar)
            )
        } else if al_truthy(&(hf)) {
            let st1 = xa_air_l_open_blk_mut(els_b, None, None, st);
            let ar = xa_air_l_apply_refine(els_b, rinfo, fenv, st1);
            xa_air_l_step_cond_clause(remcls, head(ar), in_tail, want_mv, jblk, jcnt, rem, tail(ar))
        } else {
            xa_air_l_cont(vec![sym("term")], rem, st)
        }
    }
}

/// Send a non-tail clause result to the join, then lower the remaining cond clauses.
// local
fn xa_air_l_cont_cond_after_body(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let els_b = nth(1, fr);
    let remcls = nth(2, fr);
    let env = nth(3, fr);
    let rinfo = nth(4, fr);
    let in_tail = nth(5, fr);
    let want_mv = nth(6, fr);
    let jblk = nth(7, fr);
    let jcnt = nth(8, fr);
    if (al_truthy(&(in_tail)) || al_eq(head(vres), sym("term"))) {
        let st1 = xa_air_l_open_blk_mut(els_b, None, None, st);
        let ar = xa_air_l_apply_refine(els_b, rinfo, env, st1);
        xa_air_l_step_cond_clause(remcls, head(ar), in_tail, want_mv, jblk, jcnt, rem, tail(ar))
    } else {
        let pr = xa_air_l_res_to_vars(vres, want_mv, st);
        let st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), vres, want_mv, tail(pr)), tail(pr));
        let st2 = xa_air_l_open_blk_mut(els_b, None, None, st1);
        let ar = xa_air_l_apply_refine(els_b, rinfo, env, st2);
        xa_air_l_step_cond_clause(remcls, head(ar), None, want_mv, jblk, al_wrap((jcnt + 1)), rem, tail(ar))
    }
}

/// Return a successful single-test clause value or continue with the remaining clauses.
// local
fn xa_air_l_cont_cond_1test(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let remcls = nth(1, fr);
    let env = nth(2, fr);
    let in_tail = nth(3, fr);
    let want_mv = nth(4, fr);
    let jblk = nth(5, fr);
    let jcnt = nth(6, fr);
    if al_eq(head(vres), sym("term")) {
        if (in_tail.is_none() && (jcnt > 0)) {
            xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
        } else {
            xa_air_l_cont(vres, rem, st)
        }
    } else {
        let tv = nth(1, vres);
        let brh = xa_air_l_fresh_blk("ch1_", st);
        let hblk = head(brh);
        let brn = xa_air_l_fresh_blk("cn1_", tail(brh));
        let nblk = head(brn);
        let rc = xa_air_l_emit1("c", "b1", "h.null?", vec![vec![sym("var"), tv]], tail(brn));
        let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), nblk, hblk, tail(rc)), tail(rc));
        let st2 = xa_air_l_open_blk_mut(hblk, None, None, st1);
        if al_truthy(&(in_tail)) {
            let __th_1 = st2;
            let __th_2 = xa_air_l_finish_val(vec![sym("ok"), tv], true, want_mv, __th_1);
            let __th_3 = tail(__th_2);
            let __th_4 = xa_air_l_open_blk_mut(nblk, None, None, __th_3);
            xa_air_l_step_cond_clause(remcls, env, true, want_mv, jblk, jcnt, rem, __th_4)
        } else {
            let pr = xa_air_l_res_to_vars(vec![sym("ok"), tv], want_mv, st2);
            let __th_1 = xa_air_l_close_blk(
                xa_air_l_jump_result(jblk, head(pr), vec![sym("ok"), tv], want_mv, tail(pr)),
                tail(pr)
            );
            let __th_2 = xa_air_l_open_blk_mut(nblk, None, None, __th_1);
            xa_air_l_step_cond_clause(remcls, env, None, want_mv, jblk, al_wrap((jcnt + 1)), rem, __th_2)
        }
    }
}

/// Finish the last cond or case arm, opening the result join only when earlier arms reach it.
// local
fn xa_air_l_cont_arm_end(tag: Val, vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let in_tail = (if al_eq(tag, sym("cond-arm-end")) { nth(3, fr) } else { nth(1, fr) });
    let want_mv = (if al_eq(tag, sym("cond-arm-end")) { nth(4, fr) } else { nth(2, fr) });
    let jblk = (if al_eq(tag, sym("cond-arm-end")) { nth(5, fr) } else { nth(3, fr) });
    let jcnt = (if al_eq(tag, sym("cond-arm-end")) { nth(6, fr) } else { nth(4, fr) });
    let res = (if al_eq(tag, sym("cond-arm-end")) { nth(1, fr) } else { vres });
    if al_eq(head(res), sym("term")) {
        if (jcnt == 0) {
            xa_air_l_cont(res, rem, st)
        } else {
            xa_air_l_open_join_return(jblk, want_mv, in_tail, rem, st)
        }
    } else if (jcnt == 0) {
        xa_air_l_return(res, in_tail, want_mv, rem, st)
    } else {
        let pr = xa_air_l_res_to_vars(res, want_mv, st);
        let st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), res, want_mv, tail(pr)), tail(pr));
        xa_air_l_open_join_return(jblk, want_mv, in_tail, rem, st1)
    }
}

/// Choose a case dispatch plan after the scrutinee is available, falling back to the linear chain.
// local
fn xa_air_l_cont_case_subj(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let cls = nth(1, fr);
    let env = nth(2, fr);
    let in_tail = nth(3, fr);
    let want_mv = nth(4, fr);
    let subj = nth(1, vres);
    if cls.is_none() {
        let nr = xa_air_l_emit_nil(st);
        xa_air_l_return(vec![sym("ok"), head(nr)], in_tail, want_mv, rem, tail(nr))
    } else {
        let plan = xa_air_l_case_plan(cls);
        if (!plan.is_none()) {
            xa_air_l_emit_case_plan(subj, plan, env, in_tail, want_mv, rem, st)
        } else {
            let brj = xa_air_l_fresh_blk("csj_", st);
            xa_air_l_step_case_clause(cls, subj, env, in_tail, want_mv, head(brj), 0, rem, tail(brj))
        }
    }
}

/// Join a non-tail switch arm result and advance to the remaining arms.
// local
fn xa_air_l_cont_switch_after_arm(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let rem_arms = nth(1, fr);
    let def_b = nth(2, fr);
    let def_body = nth(3, fr);
    let env = nth(4, fr);
    let in_tail = nth(5, fr);
    let want_mv = nth(6, fr);
    let jblk = nth(7, fr);
    let jcnt = nth(8, fr);
    if (al_truthy(&(in_tail)) || al_eq(head(vres), sym("term"))) {
        xa_air_l_step_sw_arm(rem_arms, def_b, def_body, env, in_tail, want_mv, jblk, jcnt, rem, st)
    } else {
        let pr = xa_air_l_res_to_vars(vres, want_mv, st);
        let st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), vres, want_mv, tail(pr)), tail(pr));
        xa_air_l_step_sw_arm(
            rem_arms,
            def_b,
            def_body,
            env,
            None,
            want_mv,
            jblk,
            al_wrap((jcnt + 1)),
            rem,
            st1
        )
    }
}

/// Open the matching case body, supplying nil for a clause with no body.
// local
fn xa_air_l_cont_case_after_keys(fr: Val, rem: Val, st: Val) -> Val {
    let hit_b = nth(1, fr);
    let nxt_b = nth(2, fr);
    let body = nth(3, fr);
    let remcls = nth(4, fr);
    let subj = nth(5, fr);
    let env = nth(6, fr);
    let in_tail = nth(7, fr);
    let want_mv = nth(8, fr);
    let jblk = nth(9, fr);
    let jcnt = nth(10, fr);
    let st1 = xa_air_l_open_blk_mut(hit_b, None, None, st);
    if body.is_none() {
        let nr = xa_air_l_emit_nil(st1);
        xa_air_l_return(
            vec![sym("ok"), head(nr)],
            in_tail,
            want_mv,
            cons(vec![sym("case-after-body"), nxt_b, remcls, subj, env, in_tail, want_mv, jblk, jcnt], rem),
            tail(nr)
        )
    } else {
        xa_air_l_eval_seq(
            body,
            env,
            in_tail,
            want_mv,
            cons(vec![sym("case-after-body"), nxt_b, remcls, subj, env, in_tail, want_mv, jblk, jcnt], rem),
            st1
        )
    }
}

/// Join the completed case result if needed and lower the next clause.
// local
fn xa_air_l_cont_case_after_body(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let nxt_b = nth(1, fr);
    let remcls = nth(2, fr);
    let subj = nth(3, fr);
    let env = nth(4, fr);
    let in_tail = nth(5, fr);
    let want_mv = nth(6, fr);
    let jblk = nth(7, fr);
    let jcnt = nth(8, fr);
    if (al_truthy(&(in_tail)) || al_eq(head(vres), sym("term"))) {
        let st1 = xa_air_l_open_blk_mut(nxt_b, None, None, st);
        xa_air_l_step_case_clause(remcls, subj, env, in_tail, want_mv, jblk, jcnt, rem, st1)
    } else {
        let pr = xa_air_l_res_to_vars(vres, want_mv, st);
        let __th_1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), vres, want_mv, tail(pr)), tail(pr));
        let __th_2 = xa_air_l_open_blk_mut(nxt_b, None, None, __th_1);
        xa_air_l_step_case_clause(remcls, subj, env, None, want_mv, jblk, al_wrap((jcnt + 1)), rem, __th_2)
    }
}

/// Short-circuit on nil or continue lowering the remaining conjunction operands.
// local
fn xa_air_l_cont_and_next(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let todo = nth(1, fr);
    let env = nth(2, fr);
    let in_tail = nth(3, fr);
    let want_mv = nth(4, fr);
    let jblk = nth(5, fr);
    let jcnt = nth(6, fr);
    if al_eq(head(vres), sym("term")) {
        if (al_truthy(&(in_tail)) || (jcnt == 0)) {
            xa_air_l_cont(vres, rem, st)
        } else {
            xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
        }
    } else {
        let v = nth(1, vres);
        let rc = xa_air_l_emit1("c", "b1", "h.null?", vec![vec![sym("var"), v]], st);
        let brf = xa_air_l_fresh_blk("af_", tail(rc));
        let fblk = head(brf);
        let brn = xa_air_l_fresh_blk("an_", tail(brf));
        let nblk = head(brn);
        let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), fblk, nblk, tail(brn)), tail(brn));
        let st2 = xa_air_l_open_blk_mut(fblk, None, None, st1);
        if al_truthy(&(in_tail)) {
            let fr1 = xa_air_l_finish_val(vec![sym("ok"), v], true, want_mv, st2);
            let st3 = xa_air_l_open_blk_mut(nblk, None, None, tail(fr1));
            if tail(todo).is_none() {
                xa_air_l_eval(head(todo), env, true, want_mv, rem, st3)
            } else {
                xa_air_l_eval(head(todo), env, None, 1, cons(vec![sym("and-next"), tail(todo), env, true, want_mv, jblk, jcnt], rem), st3)
            }
        } else {
            let pr = xa_air_l_res_to_vars(vec![sym("ok"), v], want_mv, st2);
            let st3 = xa_air_l_close_blk(
                xa_air_l_jump_result(jblk, head(pr), vec![sym("ok"), v], want_mv, tail(pr)),
                tail(pr)
            );
            let st4 = xa_air_l_open_blk_mut(nblk, None, None, st3);
            if tail(todo).is_none() {
                xa_air_l_eval(head(todo), env, None, want_mv, cons(vec![sym("cond-def-end"), None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)
            } else {
                xa_air_l_eval(head(todo), env, None, 1, cons(vec![sym("and-next"), tail(todo), env, None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)
            }
        }
    }
}

/// Short-circuit on a non-nil value or continue lowering the remaining disjunction operands.
// local
fn xa_air_l_cont_or_next(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let todo = nth(1, fr);
    let env = nth(2, fr);
    let in_tail = nth(3, fr);
    let want_mv = nth(4, fr);
    let jblk = nth(5, fr);
    let jcnt = nth(6, fr);
    if al_eq(head(vres), sym("term")) {
        if (al_truthy(&(in_tail)) || (jcnt == 0)) {
            xa_air_l_cont(vres, rem, st)
        } else {
            xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
        }
    } else {
        let v = nth(1, vres);
        let rc = xa_air_l_emit1("c", "b1", "h.null?", vec![vec![sym("var"), v]], st);
        let brh = xa_air_l_fresh_blk("oh_", tail(rc));
        let hblk = head(brh);
        let brn = xa_air_l_fresh_blk("on_", tail(brh));
        let nblk = head(brn);
        let st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), nblk, hblk, tail(brn)), tail(brn));
        let st2 = xa_air_l_open_blk_mut(hblk, None, None, st1);
        if al_truthy(&(in_tail)) {
            let fr1 = xa_air_l_finish_val(vec![sym("ok"), v], true, want_mv, st2);
            let st3 = xa_air_l_open_blk_mut(nblk, None, None, tail(fr1));
            if tail(todo).is_none() {
                xa_air_l_eval(head(todo), env, true, want_mv, rem, st3)
            } else {
                xa_air_l_eval(head(todo), env, None, 1, cons(vec![sym("or-next"), tail(todo), env, true, want_mv, jblk, jcnt], rem), st3)
            }
        } else {
            let pr = xa_air_l_res_to_vars(vec![sym("ok"), v], want_mv, st2);
            let st3 = xa_air_l_close_blk(
                xa_air_l_jump_result(jblk, head(pr), vec![sym("ok"), v], want_mv, tail(pr)),
                tail(pr)
            );
            let st4 = xa_air_l_open_blk_mut(nblk, None, None, st3);
            if tail(todo).is_none() {
                xa_air_l_eval(head(todo), env, None, want_mv, cons(vec![sym("cond-def-end"), None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)
            } else {
                xa_air_l_eval(head(todo), env, None, 1, cons(vec![sym("or-next"), tail(todo), env, None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)
            }
        }
    }
}

/// Restore the enclosing arena depth and preserve results across the arena exit.
// local
fn xa_air_l_cont_arena_end(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let old_ad = nth(1, fr);
    let in_tail = nth(2, fr);
    let want_mv = nth(3, fr);
    let st1 = xa_air_l_st_set_adepth(st, old_ad);
    if al_eq(head(vres), sym("term")) {
        xa_air_l_cont(vres, rem, st1)
    } else {
        let vs = (if al_eq(head(vres), sym("ok")) { vec![nth(1, vres)] } else { nth(1, vres) });
        let nvs = xa_list_len(vs);
        if (nvs == 0) {
            let nr = xa_air_l_emit_nil(st1);
            let er = xa_air_l_emit1("ev", "val", "h.arena.exit", vec![vec![sym("var"), head(nr)]], tail(nr));
            xa_air_l_return(vec![sym("mv"), None], in_tail, want_mv, rem, tail(er))
        } else {
            let attrs = (if (nvs > 1) { vec![vec!["catch-result-count", xa_air_l_result_count(vres)]] } else { None });
            let er = xa_air_l_emit_mv("ev", nvs, "h.arena.exit", xa_air_l_map_vars(vs, None), attrs, st1);
            xa_air_l_return(
                if (nvs == 1) {
                    vec![sym("ok"), head(head(er))]
                } else {
                    vec![sym("mv"), head(er), None, "call"]
                },
                in_tail,
                want_mv,
                rem,
                tail(er)
            )
        }
    }
}

/// Restore the enclosing handler stack and join normal completion with the catch handler results.
// local
fn xa_air_l_cont_catch_end(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let hblk = nth(1, fr);
    let jblk = nth(2, fr);
    let bmv = nth(3, fr);
    let old_cs = nth(4, fr);
    let in_tail = nth(5, fr);
    let want_mv = nth(6, fr);
    let catch_mkeys = nth(7, fr);
    let pre_mvals = nth(8, fr);
    let st1 = xa_air_l_st_set_cstack(st, old_cs);
    let st2 = if al_eq(head(vres), sym("term")) {
        st1
    } else {
        {
            let pr = xa_air_l_res_to_vars(vres, bmv, st1);
            let handler = (if (bmv > 1) { hblk } else { None });
            let st_ex = xa_air_l_emit_catch_exit(handler, vres, tail(pr));
            let vargs = xa_air_l_map_vars(head(pr), None);
            let margs = if catch_mkeys.is_none() {
                None
            } else {
                xa_air_l_mut_blk_args_keys(catch_mkeys, xa_air_l_st_mutvals(st_ex), None)
            };
            let jargs = (if margs.is_none() { vargs } else { xa_append_fast(vargs, margs) });
            xa_air_l_close_blk(
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jblk, jargs]], None, None),
                st_ex
            )
        }
    };
    let hvr = xa_air_l_fresh_vals_loop("ch_", bmv, st2, None);
    let hpnames = head(hvr);
    let hparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(hpnames, None), None);
    let st3 = xa_air_l_open_blk(hblk, hparams, vec!["handler"], tail(hvr));
    let hvargs = xa_air_l_map_vars(hpnames, None);
    let hmargs = if catch_mkeys.is_none() {
        None
    } else {
        xa_air_l_mut_blk_args_keys(catch_mkeys, pre_mvals, None)
    };
    let hjargs = (if hmargs.is_none() { hvargs } else { xa_append_fast(hvargs, hmargs) });
    let st4 = xa_air_l_close_blk(
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jblk, hjargs]], None, None),
        st3
    );
    let st4m = xa_air_l_st_set_mut(st4, catch_mkeys, xa_air_l_st_mutvals(st4), xa_air_l_st_mutid(st4));
    let vr = xa_air_l_fresh_vals_loop("cr_", bmv, st4m, None);
    let pnames = head(vr);
    let jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None);
    let st5 = xa_air_l_open_blk_mut(jblk, jparams, None, tail(vr));
    xa_air_l_return(
        if (bmv == 1) {
            vec![sym("ok"), head(pnames)]
        } else {
            vec![sym("mv"), pnames, vec![vec!["catch-result-handler", hblk]], vec!["handler", hblk]]
        },
        in_tail,
        want_mv,
        rem,
        st5
    )
}

/// Unwind to a lexical catch join or emit a dynamic return to a caller's handler.
// local
fn xa_air_l_cont_ret_val_done(vres: Val, rem: Val, st: Val) -> Val {
    let cs = xa_air_l_st_cstack(st);
    if cs.is_none() {
        let vs = (if al_eq(head(vres), sym("ok")) { vec![nth(1, vres)] } else { nth(1, vres) });
        if (xa_list_len(vs) > 8) {
            xa_air_l_cont(vec![sym("err"), "air-lower: h.catch-ret exceeds max 8 return values"], rem, st)
        } else {
            let st1 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "h.catch-ret",
                    xa_air_l_map_vars(vs, None),
                    None,
                    (if (nth(3, vres)).is_none() { None } else { vec![vec!["catch-result-count", nth(3, vres)]] })
                ),
                st
            );
            xa_air_l_cont(vec![sym("term")], rem, st1)
        }
    } else {
        let cf = head(cs);
        let jblk = nth(0, cf);
        let catch_ad = nth(1, cf);
        let catch_mv = nth(2, cf);
        let catch_mkeys = nth(3, cf);
        let cur_ad = xa_air_l_st_adepth(st);
        let unwind_cnt = al_wrap((cur_ad - catch_ad));
        let pr = xa_air_l_res_to_vars(vres, catch_mv, st);
        let ur = xa_air_l_unwind_arenas_loop(unwind_cnt, head(pr), tail(pr));
        let st1 = xa_air_l_emit_catch_exit(nth(4, cf), vres, tail(ur));
        let vargs = xa_air_l_map_vars(head(ur), None);
        let margs = if catch_mkeys.is_none() {
            None
        } else {
            xa_air_l_mut_blk_args_keys(catch_mkeys, xa_air_l_st_mutvals(st1), None)
        };
        let jargs = (if margs.is_none() { vargs } else { xa_append_fast(vargs, margs) });
        let st2 = xa_air_l_close_blk(xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jblk, jargs]], None, None), st1);
        xa_air_l_cont(vec![sym("term")], rem, st2)
    }
}

/// Resume the top continuation frame without growing the host stack.
pub fn xa_air_l_cont(vres: Val, kstk: Val, st: Val) -> Val {
    if kstk.is_none() {
        cons(vres, st)
    } else if al_eq(head(vres), sym("err")) {
        cons(vres, st)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let tag = head(fr);
        if al_eq(tag, sym("dbg-src")) {
            xa_air_l_cont(vres, rem, xa_dws_l_restore(st, nth(1, fr)))
        } else if (al_eq(head(vres), sym("term")) && al_truthy(&(xa_air_l_cont_term_pass_p(tag)))) {
            xa_air_l_cont(vres, rem, st)
        } else if al_eq(tag, sym("restore-mkeys")) {
            let st1 = xa_air_l_st_set_mut(st, nth(1, fr), xa_air_l_st_mutvals(st), xa_air_l_st_mutid(st));
            xa_air_l_cont(vres, rem, st1)
        } else if al_eq(tag, sym("uniq-mark")) {
            xa_air_l_cont(vres, rem, if (al_eq(head(vres), sym("ok")) && stringp(nth(1, vres))) {
                xa_air_l_uniq_pend(st, nth(1, vres), nth(1, fr))
            } else {
                st
            })
        } else if al_eq(tag, sym("seq")) {
            xa_air_l_eval_seq(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), rem, st)
        } else if al_eq(tag, sym("args-next")) {
            xa_air_l_cont_args_next(vres, fr, rem, st)
        } else if al_eq(tag, sym("thread-step")) {
            xa_air_l_cont_thread_step(vres, fr, rem, st)
        } else if al_eq(tag, sym("let-rhs")) {
            xa_air_l_cont_let_rhs(vres, fr, rem, st)
        } else if al_eq(tag, sym("letstar-rhs")) {
            xa_air_l_cont_letstar_rhs(vres, fr, rem, st)
        } else if al_eq(tag, sym("mvlet-prod")) {
            xa_air_l_cont_mvlet_prod(vres, fr, rem, st)
        } else if al_eq(tag, sym("setq-val")) {
            xa_air_l_cont_setq_val(vres, fr, rem, st)
        } else if al_eq(tag, sym("while-after-cond")) {
            xa_air_l_cont_while_after_cond(vres, fr, rem, st)
        } else if al_eq(tag, sym("while-after-body")) {
            xa_air_l_cont_while_after_body(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-swap")) {
            if al_eq(head(vres), sym("term")) {
                xa_air_l_cont(vres, rem, st)
            } else {
                xa_air_l_cont(vec![sym("cond-done"), nth(1, vres), nth(3, vres), nth(2, vres), nth(5, vres), nth(4, vres)], rem, st)
            }
        } else if al_eq(tag, sym("cond-val")) {
            xa_air_l_cont_cond_val(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-null")) {
            xa_air_l_cont_cond_null(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-plain-vec-p")) {
            xa_air_l_cont_cond_plain_vec_p(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-raw-struct-p")) {
            xa_air_l_cont_cond_raw_struct_p(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-cmp-l")) {
            xa_air_l_cont_cond_cmp_l(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-cmp-r")) {
            xa_air_l_cont_cond_cmp_r(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-is")) {
            xa_air_l_cont_cond_is(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-and-next")) {
            xa_air_l_cont_cond_and_next(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-or-next")) {
            xa_air_l_cont_cond_or_next(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-join-hf")) {
            xa_air_l_cont_cond_join_hf(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-join-ht")) {
            xa_air_l_cont_cond_join_ht(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-seq")) {
            xa_air_l_eval_cond_body(
                nth(1, fr),
                nth(2, fr),
                nth(3, fr),
                nth(4, fr),
                nth(5, fr),
                nth(6, fr),
                nth(7, fr),
                rem,
                st
            )
        } else if al_eq(tag, sym("cond-env-exit")) {
            xa_air_l_cont(vec![sym("cond-done"), None, nth(2, vres), nth(3, vres), nth(1, fr), nth(1, fr)], rem, st)
        } else if al_eq(tag, sym("cond-let-rhs")) {
            xa_air_l_cont_cond_let_rhs(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-letstar-rhs")) {
            xa_air_l_cont_cond_letstar_rhs(vres, fr, rem, st)
        } else if al_eq(tag, sym("if-after-test")) {
            xa_air_l_cont_if_after_test(vres, fr, rem, st)
        } else if al_eq(tag, sym("if-after-then")) {
            xa_air_l_cont_if_after_then(vres, fr, rem, st)
        } else if al_eq(tag, sym("if-after-else")) {
            xa_air_l_cont_if_after_else(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-after-test")) {
            xa_air_l_cont_cond_after_test(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-after-body")) {
            xa_air_l_cont_cond_after_body(vres, fr, rem, st)
        } else if al_eq(tag, sym("cond-1test")) {
            xa_air_l_cont_cond_1test(vres, fr, rem, st)
        } else if (al_eq(tag, sym("cond-arm-end")) ||
            al_eq(tag, sym("cond-def-end")) ||
            al_eq(tag, sym("case-arm-end"))) {
            xa_air_l_cont_arm_end(tag, vres, fr, rem, st)
        } else if al_eq(tag, sym("case-subj")) {
            xa_air_l_cont_case_subj(vres, fr, rem, st)
        } else if al_eq(tag, sym("switch-after-arm")) {
            xa_air_l_cont_switch_after_arm(vres, fr, rem, st)
        } else if al_eq(tag, sym("case-after-keys")) {
            xa_air_l_cont_case_after_keys(fr, rem, st)
        } else if al_eq(tag, sym("case-after-body")) {
            xa_air_l_cont_case_after_body(vres, fr, rem, st)
        } else if al_eq(tag, sym("and-next")) {
            xa_air_l_cont_and_next(vres, fr, rem, st)
        } else if al_eq(tag, sym("or-next")) {
            xa_air_l_cont_or_next(vres, fr, rem, st)
        } else if al_eq(tag, sym("arena-end")) {
            xa_air_l_cont_arena_end(vres, fr, rem, st)
        } else if al_eq(tag, sym("catch-end")) {
            xa_air_l_cont_catch_end(vres, fr, rem, st)
        } else if al_eq(tag, sym("ret-val-done")) {
            xa_air_l_cont_ret_val_done(vres, rem, st)
        } else if al_eq(tag, sym("sp-call")) {
            xa_air_opt_kb_sp_call_done(vres, fr, rem, st)
        } else if al_eq(tag, sym("plain-vec-p")) {
            xa_air_l_emit_plain_vec_p(nth(1, vres), nth(1, fr), nth(2, fr), rem, st)
        } else if al_eq(tag, sym("raw-struct-p")) {
            xa_air_l_emit_raw_struct_p(nth(1, vres), nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, st)
        } else {
            xa_air_l_cont(vec![sym("err"), "air-lower: unknown continuation frame"], rem, st)
        }
    }
}

/// Upgrade `(name type)` destination specs into `(name type nil)` block-parameter triples with empty fact lists.
pub fn xa_air_l_params_add_nil_facts(dsts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        let d = head(dsts);
        xa_air_l_params_add_nil_facts(tail(dsts), cons(vec![nth(0, d), nth(1, d), None], acc))
    }
}

/// Register a basic block's SSA parameters into the function value table (`valtbl`) and definition-order
/// list (`valord`).
pub fn xa_air_l_reg_params_vt(params: Val, blk_id: Val, valtbl: Val, valord_rev: Val, vid: Val) -> Val {
    if params.is_none() {
        vec![valtbl, valord_rev, vid]
    } else {
        let p = head(params);
        let pname = nth(0, p);
        let pty = nth(1, p);
        let pfacts = nth(2, p);
        xa_air_l_reg_params_vt(tail(params), blk_id, map_put(valtbl, pname, vec![vid, pty, pfacts, blk_id, -1, "param"]), cons(pname, valord_rev), al_wrap((vid + 1)))
    }
}

/// Register an instruction's SSA destinations into the function value table and definition-order list.
pub fn xa_air_l_reg_dsts_vt(dsts: Val, op: Val, facts: Val, blk_id: Val, idx: Val, valtbl: Val, valord_rev: Val, vid: Val) -> Val {
    if dsts.is_none() {
        vec![valtbl, valord_rev, vid]
    } else {
        let d = head(dsts);
        let dname = nth(0, d);
        let dty = nth(1, d);
        xa_air_l_reg_dsts_vt(tail(dsts), op, facts, blk_id, idx, map_put(valtbl, dname, vec![vid, dty, facts, blk_id, idx, op]), cons(dname, valord_rev), al_wrap((vid + 1)))
    }
}

/// Iterate over a block's instruction vector to populate `valtbl` and `valord`, inlining the common 0-dst and
/// 1-dst cases directly without tuple allocation and walking the air-inst spine once for dsts, op and facts.
pub fn xa_air_l_reg_insts_vt(insts: Val, i: Val, n: Val, blk_id: Val, valtbl: Val, valord_rev: Val, vid: Val) -> Val {
    if (i >= n) {
        vec![valtbl, valord_rev, vid]
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        if dsts.is_none() {
            xa_air_l_reg_insts_vt(insts, al_wrap((i + 1)), n, blk_id, valtbl, valord_rev, vid)
        } else {
            let op = xa_air_inst_op(ins);
            let facts = xa_air_inst_facts(ins);
            if tail(dsts).is_none() {
                let d = head(dsts);
                let dname = head(d);
                xa_air_l_reg_insts_vt(insts, al_wrap((i + 1)), n, blk_id, map_put(valtbl, dname, vec![vid, head(tail(d)), facts, blk_id, i, op]), cons(dname, valord_rev), al_wrap((vid + 1)))
            } else {
                let st = xa_air_l_reg_dsts_vt(dsts, op, facts, blk_id, i, valtbl, valord_rev, vid);
                xa_air_l_reg_insts_vt(insts, al_wrap((i + 1)), n, blk_id, nth(0, st), nth(1, st), nth(2, st))
            }
        }
    }
}

/// Drain multi-destination instruction `dsts` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
// local
// !unique: valtbl: !map, blkidx: !map
fn xa_air_l_build_blks_md(raw_blks: Val, blk_id: i64, lh_tgt: Val, blk_acc: Val, cur_b: i64, insts: Val, i: i64, ni: i64, dsts: Val, iop: Val, ifacts: Val, valtbl: HashMap<Val, Val>, valord_rev: Val, vid: i64, blkidx: HashMap<Val, Val>) -> Val {
    if pairp(dsts) {
        let d = head(dsts);
        xa_air_l_build_blks_md(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, i, ni, tail(dsts), iop, ifacts, map_put(valtbl, head(d), vec![vid, head(tail(d)), ifacts, cur_b, al_wrap((i - 1)), iop]), cons(head(d), valord_rev), al_wrap((vid + 1)), blkidx)
    } else {
        xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, i, ni, valtbl, valord_rev, vid, blkidx)
    }
}

/// Drain block parameters `bparams` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
// local
// !unique: valtbl: !map, blkidx: !map
fn xa_air_l_build_blks_bp(raw_blks: Val, blk_id: i64, lh_tgt: Val, blk_acc: Val, bparams: Val, cur_b: i64, insts: Val, ni: i64, valtbl: HashMap<Val, Val>, valord_rev: Val, vid: i64, blkidx: HashMap<Val, Val>) -> Val {
    if pairp(bparams) {
        let p = head(bparams);
        xa_air_l_build_blks_bp(raw_blks, blk_id, lh_tgt, blk_acc, tail(bparams), cur_b, insts, ni, map_put(valtbl, head(p), vec![vid, head(tail(p)), nth(2, p), cur_b, -1, "param"]), cons(head(p), valord_rev), al_wrap((vid + 1)), blkidx)
    } else {
        xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, 0, ni, valtbl, valord_rev, vid, blkidx)
    }
}

/// Unified in-place `!map` builder for `xa-air-l-build-blks-loop`: 12-arg hot per-instruction loop (`(fx< i ni)` first)
/// with `bparams` and rare multi-dst split to sibling tail-recursive helpers to cut stack spills and branches.
// local
// !unique: valtbl: !map, blkidx: !map
fn xa_air_l_build_blks_u(raw_blks: Val, blk_id: i64, lh_tgt: Val, blk_acc: Val, cur_b: i64, insts: Val, i: i64, ni: i64, valtbl: HashMap<Val, Val>, valord_rev: Val, vid: i64, blkidx: HashMap<Val, Val>) -> Val {
    if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let isv = vecp(ins);
        let ds = (if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) });
        if ds.is_none() {
            xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, al_wrap((i + 1)), ni, valtbl, valord_rev, vid, blkidx)
        } else {
            let op = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
            let facts = (if al_truthy(&(isv)) { ins[4] } else { xa_air_inst_facts(ins) });
            let d0 = head(ds);
            if tail(ds).is_none() {
                xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, al_wrap((i + 1)), ni, map_put(valtbl, head(d0), vec![vid, head(tail(d0)), facts, cur_b, i, op]), cons(head(d0), valord_rev), al_wrap((vid + 1)), blkidx)
            } else {
                xa_air_l_build_blks_md(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, al_wrap((i + 1)), ni, ds, op, facts, valtbl, valord_rev, vid, blkidx)
            }
        }
    } else if raw_blks.is_none() {
        vec![reverse(blk_acc), valtbl, reverse(valord_rev), blkidx]
    } else {
        let rb = head(raw_blks);
        let r1 = (if pairp(rb) { tail(rb) } else { None });
        let r2 = (if pairp(r1) { tail(r1) } else { None });
        let r3 = (if pairp(r2) { tail(r2) } else { None });
        let r4 = (if pairp(r3) { tail(r3) } else { None });
        let bname = (if pairp(rb) { head(rb) } else { None });
        let bps = (if pairp(r1) { head(r1) } else { None });
        let insts_vec = xa_air_list_to_vec((if pairp(r2) { head(r2) } else { None }));
        let term = (if pairp(r3) { head(r3) } else { None });
        let battrs0 = head(r4);
        let battrs = if ((!lh_tgt.is_none()) && (bname == lh_tgt)) {
            cons("loop-header", battrs0)
        } else {
            battrs0
        };
        let blk = xa_air_mk_blk(blk_id, bname, bps, insts_vec, term, battrs);
        let nv = insts_vec.len();
        let bidx1: HashMap<Val, Val> = map_put(blkidx, bname, blk_id); // !unique
        if pairp(bps) {
            xa_air_l_build_blks_bp(tail(raw_blks), al_wrap((blk_id + 1)), lh_tgt, cons(blk, blk_acc), bps, blk_id, insts_vec, nv, valtbl, valord_rev, vid, bidx1)
        } else {
            xa_air_l_build_blks_u(tail(raw_blks), al_wrap((blk_id + 1)), lh_tgt, cons(blk, blk_acc), blk_id, insts_vec, 0, nv, valtbl, valord_rev, vid, bidx1)
        }
    }
}

/// Finalize raw lowered blocks into indexed AIR block records, attaching `loop-header` where needed and
/// building `valtbl`, `valord`, and `blkidx`.
pub fn xa_air_l_build_blks_loop(raw_blks: Val, blk_id: Val, loophdr: Val, self_tgt: Val, blk_acc: Val, valtbl: Val, valord_rev: Val, vid: Val, blkidx: Val) -> Val {
    xa_air_l_build_blks_u(raw_blks, blk_id, (if al_truthy(&(loophdr)) { self_tgt } else { None }), blk_acc, blk_id, None, 0, 0, if (valtbl.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(valtbl), valtbl, HashMap::new())
    }, valord_rev, vid, if (blkidx.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(blkidx), blkidx, HashMap::new())
    })
}

/// Populate an identity lexical environment and reserved-name set from a function's SSA parameter specs.
pub fn xa_air_l_seed_param_env(params: Val, env: Val, used: Val) -> Val {
    if params.is_none() {
        cons(env, used)
    } else {
        let nm = nth(0, head(params));
        xa_air_l_seed_param_env(tail(params), map_put(env, nm, nm), map_put(used, nm, true))
    }
}

/// Check whether a guard-kind list contains at least one non-nil runtime check.
pub fn xa_air_l_has_nonnil_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (!head(xs).is_none()) {
        true
    } else {
        xa_air_l_has_nonnil_p(tail(xs))
    }
}

/// Emit `h.check` instructions in the entry block for each typed parameter guard, passing checked SSA
/// values into `body_0`. A descriptor with no single AIR kind (the `int` union) lowers to the same
/// short-circuiting member chain a return guard uses, trapping `type` when no member accepts the value.
pub fn xa_air_l_emit_param_guards_loop(params: Val, pguards: Val, st: Val, arg_acc: Val) -> Val {
    if params.is_none() {
        cons(reverse(arg_acc), st)
    } else {
        let pnm = nth(0, head(params));
        let gk = xa_air_l_gk_expand(head(pguards));
        if gk.is_none() {
            xa_air_l_emit_param_guards_loop(tail(params), tail(pguards), st, cons(pnm, arg_acc))
        } else if stringp(gk) {
            let r = xa_air_l_emit1(
                concat(pnm, "_g"),
                "val",
                "h.check",
                vec![vec![sym("imm-kind"), gk], vec![sym("var"), pnm]],
                st
            );
            xa_air_l_emit_param_guards_loop(tail(params), tail(pguards), tail(r), cons(head(r), arg_acc))
        } else {
            let r = xa_air_l_emit_one_retguard_nonopt(pnm, gk, st);
            xa_air_l_emit_param_guards_loop(tail(params), tail(pguards), tail(r), cons(head(r), arg_acc))
        }
    }
}

/// Map original parameter names to post-guard `body_0` SSA parameter names and construct `body_0`'s
/// block-parameter specs.
pub fn xa_air_l_bind_body_params_loop(params: Val, bnames: Val, env: Val, bparams_acc: Val) -> Val {
    if params.is_none() {
        cons(env, reverse(bparams_acc))
    } else {
        let pnm = nth(0, head(params));
        let bnm = head(bnames);
        xa_air_l_bind_body_params_loop(tail(params), tail(bnames), xa_sb_put(pnm, bnm, env), cons(vec![bnm, "val", None], bparams_acc))
    }
}

/// True when some parameter carries an imported `f64` fact (a closed-world elided guard); such a function keeps a
/// separate `body_0` self-tail-call header so the loop-carried f64 stays an unboxable block parameter.
pub fn xa_air_l_params_have_facts_p(params: Val) -> Val {
    if params.is_none() {
        None
    } else if al_truthy(&(xa_air_v_in_list_p(vec!["kind", "f64"], nth(2, head(params))))) {
        true
    } else {
        xa_air_l_params_have_facts_p(tail(params))
    }
}

/// Copy each function parameter's imported facts (closed-world elided guards) onto the matching `body_0` parameter.
pub fn xa_air_l_copy_param_facts(bparams: Val, params: Val, acc: Val) -> Val {
    if bparams.is_none() {
        reverse(acc)
    } else {
        let bp = head(bparams);
        let pf = (if pairp(params) { nth(2, head(params)) } else { None });
        xa_air_l_copy_param_facts(tail(bparams), (if pairp(params) { tail(params) } else { None }), cons((if pf.is_none() { bp } else { vec![nth(0, bp), nth(1, bp), pf] }), acc))
    }
}

/// Parameter specs with each raw-`f64` position (per `ptys`) retyped `f64` (facts dropped: the value is raw).
pub fn xa_air_l_rcc_param_specs(params: Val, ptys: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let p = head(params);
        xa_air_l_rcc_param_specs(tail(params), (if pairp(ptys) { tail(ptys) } else { None }), cons((if (pairp(ptys) && (head(ptys) == "f64")) { vec![nth(0, p), "f64", None] } else { p }), acc))
    }
}

/// `body_0` parameter specs under the original `bp_*` names (the bound names differ for raw positions).
pub fn xa_air_l_rcc_bp_specs(bpnames: Val, bspecs: Val, acc: Val) -> Val {
    if bpnames.is_none() {
        reverse(acc)
    } else {
        xa_air_l_rcc_bp_specs(tail(bpnames), (if pairp(bspecs) { tail(bspecs) } else { None }), cons(vec![head(bpnames), "val", (if pairp(bspecs) { nth(2, head(bspecs)) } else { None })], acc))
    }
}

/// Names the body binds to `body_0` parameters: a fresh `pb_*` box name for each raw-`f64` position, else the
/// parameter itself. Returns `(names . st)`.
pub fn xa_air_l_rcc_box_names(bpnames: Val, ptys: Val, st: Val, acc: Val) -> Val {
    if bpnames.is_none() {
        cons(reverse(acc), st)
    } else if (pairp(ptys) && (head(ptys) == "f64")) {
        let r = xa_air_l_fresh_val("pb_", st);
        xa_air_l_rcc_box_names(tail(bpnames), tail(ptys), tail(r), cons(head(r), acc))
    } else {
        xa_air_l_rcc_box_names(tail(bpnames), (if pairp(ptys) { tail(ptys) } else { None }), st, cons(head(bpnames), acc))
    }
}

/// Box each raw-`f64` `body_0` parameter into its bound name at the top of `body_0` (a known boxed f64).
pub fn xa_air_l_rcc_emit_boxes(bpnames: Val, bxnames: Val, ptys: Val, st: Val) -> Val {
    if bpnames.is_none() {
        st
    } else if (pairp(ptys) && (head(ptys) == "f64")) {
        xa_air_l_rcc_emit_boxes(tail(bpnames), tail(bxnames), tail(ptys), xa_air_l_emit_inst(
            xa_air_mk_inst(
                vec![vec![head(bxnames), "val"]],
                "h.f64.box",
                vec![vec![sym("var"), head(bpnames)]],
                vec![vec!["kind", "f64"]],
                None,
                None
            ),
            st
        ))
    } else {
        xa_air_l_rcc_emit_boxes(tail(bpnames), tail(bxnames), (if pairp(ptys) { tail(ptys) } else { None }), st)
    }
}

/// Convert call arguments to a callee's representations: `h.f64.unbox` each raw-`f64` position. Returns
/// `(arg-operands . st)`.
pub fn xa_air_l_rcc_conv_args(vnames: Val, ptys: Val, st: Val, acc: Val) -> Val {
    if vnames.is_none() {
        cons(reverse(acc), st)
    } else if (pairp(ptys) && (head(ptys) == "f64")) {
        let r = xa_air_l_emit1("ua", "f64", "h.f64.unbox", vec![vec![sym("var"), head(vnames)]], st);
        xa_air_l_rcc_conv_args(tail(vnames), tail(ptys), tail(r), cons(vec![sym("var"), head(r)], acc))
    } else {
        xa_air_l_rcc_conv_args(tail(vnames), (if pairp(ptys) { tail(ptys) } else { None }), st, cons(vec![sym("var"), head(vnames)], acc))
    }
}

/// Return representation of the function being lowered ("f64" for a raw `f64` return, else "val").
pub fn xa_air_l_rcc_cur_rty(st: Val) -> Val {
    let rcc = xa_air_l_rcc_of(xa_air_l_st_fn(st), xa_air_l_st_fnsigs(st));
    if rcc.is_none() {
        "val"
    } else {
        tail(rcc)
    }
}

/// Populate reserved SSA parameter-name set using in-place `!map` without allocating an unused identity env map.
// local
// !unique: used: !map, -> !map
fn xa_air_l_seed_param_used(params: Val, used: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if params.is_none() {
        used
    } else {
        xa_air_l_seed_param_used(tail(params), map_put(used, head(head(params)), true))
    }
}

/// Lower one top-level function definition into a complete AIR-H function record, including parameter
/// guards, body lowering, and block finalization.
pub fn xa_air_l_lower_def(def_item: Val, st: Val) -> Val {
    let fname = nth(0, def_item);
    let params = nth(1, def_item);
    let retcnt = nth(2, def_item);
    let caps = nth(3, def_item);
    let body = nth(4, def_item);
    let is_main = nth(5, def_item);
    let pguards = nth(6, def_item);
    let rguards = nth(7, def_item);
    let raw_pnames = nth(9, def_item);
    let dlen = xa_list_len(def_item);
    let plen = xa_list_len(params);
    let fbip_pnames = (if (dlen > 10) { nth(10, def_item) } else { None });
    let kst = (if (dlen > 11) { nth(11, def_item) } else { None });
    if (plen > 1030) {
        cons(xa_air_err(concat("air-lower: Too many function parameters (max 1030) in ", fname)), st)
    } else if (retcnt > 8) {
        cons(xa_air_err("values: more than 8 return values not supported"), st)
    } else {
        let rcc = xa_air_l_rcc_of(fname, xa_air_l_st_fnsigs(st));
        let ptys = (if rcc.is_none() { None } else { head(rcc) });
        let raw_p = xa_air_l_rcc_any_f64_p(ptys);
        let eparams = (if al_truthy(&(raw_p)) { xa_air_l_rcc_param_specs(params, ptys, None) } else { params });
        let has_pguards = xa_air_l_has_nonnil_p(pguards);
        let use_body0 = if al_truthy(&(has_pguards)) {
            has_pguards
        } else {
            (if al_truthy(&(raw_p)) { raw_p } else { xa_air_l_params_have_facts_p(params) })
        };
        let self_tgt = (if al_truthy(&(use_body0)) { "body_0" } else { "entry" });
        let sqm = xa_air_l_st_fnsigs(st).get(0);
        let sqh = (if mapp(sqm) { xa_sb_get_val(fname, sqm) } else { None });
        let sq = (if al_eq(sqh, true) { None } else { (if (!sqh.is_none()) { sqh } else { xa_air_l_scan_setq_names(body) }) });
        let root = xa_air_l_dual_root(fname, xa_air_l_st_fnsigs(st));
        let s1 = xa_air_l_s1_plan(root, body, params, raw_pnames, ptys, sq, is_main);
        let used0 = xa_air_l_seed_param_used(params, HashMap::new());
        let st0 = xa_air_l_st_reset_fn(
            st,
            fname,
            plen,
            retcnt,
            used0,
            caps,
            rguards,
            self_tgt,
            (if al_truthy(&(has_pguards)) { pguards } else { None })
        );
        let st0b = xa_air_l_st_set_opts(st0, xa_air_l_st_pureclop(st0), is_main, sq, root);
        let st0a = (if (dlen > 13) { xa_air_l_st_set_dbg(st0b, nth(13, def_item)) } else { st0b });
        let st_ent = xa_air_l_open_blk("entry", eparams, None, st0a);
        let prep = if (!al_truthy(&(use_body0))) {
            {
                let eu = xa_air_l_seed_param_env_mut(params, raw_pnames, HashMap::new(), used0, st_ent);
                cons(nth(0, eu), nth(2, eu))
            }
        } else {
            {
                let gr = xa_air_l_emit_param_guards_loop(params, pguards, st_ent, None);
                let gvars = head(gr);
                let st1 = xa_air_l_close_blk(
                    xa_air_mk_term(
                        "jump",
                        vec![vec![sym("blk-ref"), "body_0", xa_air_l_map_vars(gvars, None)]],
                        None,
                        None
                    ),
                    tail(gr)
                );
                let bvr = xa_air_l_fresh_vals_loop("bp_", plen, st1, None);
                let bpnames = head(bvr);
                let bxr = if al_truthy(&(raw_p)) {
                    xa_air_l_rcc_box_names(bpnames, ptys, tail(bvr), None)
                } else {
                    cons(bpnames, tail(bvr))
                };
                let st2 = tail(bxr);
                let bb = xa_air_l_bind_body_params_mut(raw_pnames, head(bxr), HashMap::new(), None, st2);
                let bspecs = xa_air_l_copy_param_facts(nth(1, bb), params, None);
                let st3 = xa_air_l_open_blk(
                    "body_0",
                    if al_truthy(&(raw_p)) {
                        xa_air_l_rcc_param_specs(xa_air_l_rcc_bp_specs(bpnames, bspecs, None), ptys, None)
                    } else {
                        bspecs
                    },
                    None,
                    nth(2, bb)
                );
                let st4 = (if al_truthy(&(raw_p)) { xa_air_l_rcc_emit_boxes(bpnames, head(bxr), ptys, st3) } else { st3 });
                cons(nth(0, bb), st4)
            }
        };
        let st_body = if (fbip_pnames.is_none() && kst.is_none()) {
            tail(prep)
        } else {
            {
                let env0 = head(prep);
                let rm = if (nth(0, fbip_pnames)).is_none() {
                    None
                } else {
                    xa_air_l_fbip_bind_map(nth(0, fbip_pnames), env0, HashMap::new())
                };
                let mm = if (nth(1, fbip_pnames)).is_none() {
                    None
                } else {
                    xa_air_l_fbip_bind_map(nth(1, fbip_pnames), env0, HashMap::new())
                };
                let km = (if kst.is_none() { None } else { xa_air_l_known_struct_map(kst, env0, HashMap::new()) });
                let um = (if kst.is_none() { None } else { xa_air_l_uniq_param_map(kst, env0, HashMap::new()) });
                xa_air_l_st_set_fbip(tail(prep), vec![rm, mm, km, um, None, xa_air_l_nth_or_nil(fbip_pnames, 2)])
            }
        };
        let res = xa_air_l_eval_seq(
            (if s1.is_none() { body } else { head(s1) }),
            head(prep),
            true,
            xa_air_l_retcnt_capacity(retcnt),
            None,
            (if s1.is_none() { st_body } else { xa_air_l_st_set_self1(st_body, tail(s1)) })
        );
        let vres = head(res);
        let st2 = tail(res);
        if al_eq(head(vres), sym("err")) {
            cons(xa_air_err(nth(1, vres)), st2)
        } else {
            let raw_blks = xa_air_l_s1_mark_hdr(reverse(xa_air_l_st_fblks(st2)), xa_air_l_st_self1(st2));
            let bi = xa_air_l_build_blks_loop(raw_blks, 0, xa_air_l_st_loophdr(st2), self_tgt, None, HashMap::new(), None, 0, HashMap::new());
            let rets = if ((!rcc.is_none()) && (tail(rcc) == "f64")) {
                vec!["f64"]
            } else {
                xa_air_l_n_vals(xa_air_l_retcnt_capacity(retcnt), None)
            };
            let final_caps = (if al_truthy(&(is_main)) { xa_air_l_st_rcaps(st2) } else { caps });
            let fn_ = xa_air_mk_fn(
                fname,
                eparams,
                rets,
                0,
                final_caps,
                xa_air_list_to_vec(nth(0, bi)),
                nth(1, bi),
                nth(2, bi),
                nth(3, bi),
                xa_dws_l_attach_locals(
                    st2,
                    xa_air_w13b_def_attrs(fname, xa_air_l_st_fnsigs(st), xa_air_l_def_fn_attrs(def_item, retcnt))
                )
            );
            cons(xa_air_ok(fn_), st2)
        }
    }
}

/// Function attributes of a lowered definition: `var-results` for a callee-forwarded return arity, and `loop-opt`
/// (plus `no-loop-vec` for a `'no-vec` mark, `acr-preempt` under preemptive ACR) when `-O2` marked field 14.
pub fn xa_air_l_def_fn_attrs(def_item: Val, retcnt: Val) -> Val {
    let tag = (if (xa_list_len(def_item) > 14) { nth(14, def_item) } else { None });
    let fast = (pairp(tag) && al_eq(head(tag), sym("fp-contract-fast")));
    let lo1 = (if al_truthy(&(fast)) { tail(tag) } else { tag });
    let sz = (pairp(lo1) && al_eq(head(lo1), sym("size")));
    let lo = (if al_truthy(&(sz)) { tail(lo1) } else { lo1 });
    let a0 = (if al_eq(lo, sym("no-vec")) { vec!["loop-opt", "no-loop-vec"] } else { (if al_eq(lo, sym("acr-preempt")) { vec!["loop-opt", "acr-preempt"] } else { (if (!lo.is_none()) { vec!["loop-opt"] } else { None }) }) });
    let a1 = (if al_truthy(&(sz)) { cons("opt-size", a0) } else { a0 });
    let a = (if al_truthy(&(fast)) { cons("fp-contract-fast", a1) } else { a1 });
    if (retcnt < 0) {
        cons("var-results", a)
    } else {
        a
    }
}

/// Lower all top-level module definitions in order, appending any lifted lambda functions and finalized
/// module data entries.
pub fn xa_air_l_lower_defs_loop(defs: Val, st: Val, acc: Val) -> Val {
    if defs.is_none() {
        let lifted = reverse(xa_air_l_st_lifted(st));
        let all_fns = xa_append_fast(reverse(acc), lifted);
        xa_air_ok(cons(all_fns, reverse(xa_air_l_st_datarev(st))))
    } else {
        let r = xa_air_l_lower_def(head(defs), st);
        let fres = head(r);
        let st1 = tail(r);
        if al_truthy(&(xa_air_err_p(fres))) {
            fres
        } else {
            xa_air_l_lower_defs_loop(tail(defs), st1, cons(tail(fres), acc))
        }
    }
}

/// True for the failure arm every synthesized parameter guard ends in.
pub fn xa_air_l_s1_err_p(e: Val) -> Val {
    (e == vec![sym("__xa_b_error"), "Runtime type error\n"])
}

/// Push the initializer of each `(name init)` binding of a synthesized guard `let` onto worklist `stk`.
pub fn xa_air_l_s1_push_binds(bs: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else if (pairp(head(bs)) && pairp(tail(head(bs)))) {
        xa_air_l_s1_push_binds(tail(bs), cons(nth(1, head(bs)), stk))
    } else {
        xa_air_l_s1_push_binds(tail(bs), stk)
    }
}

/// True when every call head in the guard expressions of worklist `stk` is a synthesized guard operator (a
/// `xa-air-l-cmod-guard-reserved-names` entry other than `__xa_b_error`, or a unit record predicate `__xa_recg_*`), so the
/// guards are pure tests of their operands that may be skipped for unchanged operands.
pub fn xa_air_l_s1_pure_p(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else if (!pairp(head(stk))) {
        xa_air_l_s1_pure_p(tail(stk))
    } else {
        let e = head(stk);
        let hd = head(e);
        let hn = (if (symbolp(hd) && (!hd.is_none())) { symbol_to_string(hd) } else { "" });
        if (!al_truthy(&(xa_air_proper_list_p(e)))) {
            None
        } else if (hn == "quote") {
            xa_air_l_s1_pure_p(tail(stk))
        } else if (hn == "let") {
            if pairp(tail(e)) {
                xa_air_l_s1_pure_p(xa_air_l_s1_push_binds(nth(1, e), xa_append_fast(tail(tail(e)), tail(stk))))
            } else {
                None
            }
        } else if ((hn == "") || (hn == "__xa_b_error")) {
            None
        } else if (al_truthy(&(xa_air_l_cmod_in_str_list_p(hn, xa_air_l_cmod_guard_reserved_names()))) ||
            ((hn.len() > 10) &&
                ((&hn[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_recg_"))) {
            xa_air_l_s1_pure_p(xa_append_fast(tail(e), tail(stk)))
        } else {
            None
        }
    }
}

/// True when symbol `sym` occurs anywhere in the trees of worklist `stk`.
pub fn xa_air_l_s1_mentions_p(stk: Val, sym_2: Val) -> Val {
    if stk.is_none() {
        None
    } else if al_eq(head(stk), sym_2) {
        true
    } else if pairp(head(stk)) {
        xa_air_l_s1_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), sym_2)
    } else {
        xa_air_l_s1_mentions_p(tail(stk), sym_2)
    }
}

/// Peel the synthesized guard chain off a body form: `(guards-outermost-first . core)`.
pub fn xa_air_l_s1_peel(e: Val, acc: Val) -> Val {
    if (pairp(e) &&
        al_truthy(&(xa_air_proper_list_p(e))) &&
        (xa_list_len(e) == 4) &&
        al_eq(head(e), sym("if")) &&
        al_truthy(&(xa_air_l_s1_err_p(nth(3, e))))) {
        xa_air_l_s1_peel(nth(2, e), cons(nth(1, e), acc))
    } else {
        cons(reverse(acc), e)
    }
}

/// Rewrap guards (innermost first) around `core` exactly as the parameter guard synthesis nests them.
pub fn xa_air_l_s1_wrap(rgs: Val, core: Val) -> Val {
    if rgs.is_none() {
        core
    } else {
        xa_air_l_s1_wrap(tail(rgs), vec![sym("if"), head(rgs), core, vec![sym("__xa_b_error"), "Runtime type error\n"]])
    }
}

/// Per-parameter flags: the parameter's name occurs in some guard.
pub fn xa_air_l_s1_mask(names: Val, gs: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_air_l_s1_mask(tail(names), gs, cons(xa_air_l_s1_mentions_p(gs, string_to_symbol(head(names))), acc))
    }
}

/// Elements of `xs` at the positions `mask` leaves unset (`xs` may be shorter: missing elements read as nil).
pub fn xa_air_l_s1_pick(xs: Val, mask: Val, acc: Val) -> Val {
    if mask.is_none() {
        reverse(acc)
    } else if al_truthy(&(head(mask))) {
        xa_air_l_s1_pick((if pairp(xs) { tail(xs) } else { None }), tail(mask), acc)
    } else {
        xa_air_l_s1_pick((if pairp(xs) { tail(xs) } else { None }), tail(mask), cons((if pairp(xs) { head(xs) } else { None }), acc))
    }
}

/// Source names of a definition's parameters (the environment keys): the raw names when complete, else the SSA names.
pub fn xa_air_l_s1_names(params: Val, raw_pnames: Val) -> Val {
    if (pairp(raw_pnames) && (xa_list_len(raw_pnames) == xa_list_len(params))) {
        raw_pnames
    } else {
        xa_air_l_s1_col(params, 0, None)
    }
}

/// Column `i` of a list of parameter specs `(name type facts)` (nil where absent).
pub fn xa_air_l_s1_col(ps: Val, i: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_air_l_s1_col(tail(ps), i, cons(xa_air_l_nth_or_nil(head(ps), i), acc))
    }
}

/// Self-tail guard-bypass plan of a definition, or nil: `(new-body . plan)`, where the new body is the guard chain around
/// `(__xa_self_hdr core)` and the plan is `(self1 gmask names ptys pfacts label gvals used)` with the header label, the
/// guarded SSA values and the use flag filled in during lowering. Needs a single-form guarded body that mentions the
/// definition's name, pure guards, and no `__xa_setq` (no threaded mutable variables).
pub fn xa_air_l_s1_plan(fname: Val, body: Val, params: Val, raw_pnames: Val, ptys: Val, sq: Val, is_main: Val) -> Val {
    if (al_truthy(&(is_main)) ||
        (!(sq.is_none() || (sq.len() == 0))) ||
        (!pairp(body)) ||
        (!tail(body).is_none())) {
        None
    } else {
        let pc = xa_air_l_s1_peel(head(body), None);
        let gs = head(pc);
        let names = xa_air_l_s1_names(params, raw_pnames);
        let gmask = (if gs.is_none() { None } else { xa_air_l_s1_mask(names, gs, None) });
        if (gs.is_none() ||
            (!al_truthy(&(xa_air_l_has_nonnil_p(gmask)))) ||
            (!al_truthy(&(xa_air_l_s1_pure_p(gs)))) ||
            (!(al_truthy(&(xa_air_l_s1_mentions_p(vec![tail(pc)], string_to_symbol(fname))))))) {
            None
        } else {
            cons(
                vec![xa_air_l_s1_wrap(reverse(gs), vec![sym("__xa_self_hdr"), tail(pc)])],
                vec![sym("self1"), gmask, names, ptys, xa_air_l_s1_col(params, 2, None), None, None, None]
            )
        }
    }
}

/// SSA values the environment binds to `names`, or `'bad` when one is unbound or a mutable cell.
pub fn xa_air_l_s1_env_vals(names: Val, env: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let v = xa_sb_get_val(head(names), env);
        if stringp(v) {
            xa_air_l_s1_env_vals(tail(names), env, cons(v, acc))
        } else {
            sym("bad")
        }
    }
}

/// `s1_*` block parameter specs: raw `f64` positions typed `f64`, the others `val` with the parameter's imported facts.
pub fn xa_air_l_s1_specs(names: Val, ptys: Val, facts: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_air_l_s1_specs(tail(names), (if pairp(ptys) { tail(ptys) } else { None }), (if pairp(facts) { tail(facts) } else { None }), cons(
            if (pairp(ptys) && (head(ptys) == "f64")) {
                vec![head(names), "f64", None]
            } else {
                vec![head(names), "val", (if pairp(facts) { head(facts) } else { None })]
            },
            acc
        ))
    }
}

/// Carry the known-struct entries of SSA value `v` (`xa-air-l-known-struct-map`) onto `nv`.
pub fn xa_air_l_s1_km_copy(v: Val, nv: Val, st: Val) -> Val {
    let km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2);
    let hit = (if km.is_none() { None } else { xa_sb_get_val(v, km) });
    xa_vlin_sv_copy_vs(
        v,
        nv,
        xa_air_l_sacc_copy(
            v,
            nv,
            (if hit.is_none() { st } else { xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(nv, hit, km)) })
        )
    )
}

/// Carry every ownership and known-struct fact of the unguarded parameters' incoming values onto the header's values:
/// the header receives exactly the values `body_0` receives (the same calls feed both), so the facts hold there too.
pub fn xa_air_l_s1_own_copy(names: Val, olds: Val, news: Val, st: Val) -> Val {
    if (names.is_none() || olds.is_none() || news.is_none()) {
        st
    } else {
        xa_air_l_s1_own_copy(tail(names), tail(olds), tail(news), xa_air_l_s1_km_copy(head(olds), head(news), xa_air_l_refine_own_copy(head(names), head(olds), head(news), st)))
    }
}

/// Environment with each name rebound to its new SSA value.
pub fn xa_air_l_s1_rebind(names: Val, news: Val, env: Val) -> Val {
    if (names.is_none() || news.is_none()) {
        env
    } else {
        xa_air_l_s1_rebind(tail(names), tail(news), xa_sb_put(head(names), head(news), env))
    }
}

/// Lower the `(__xa_self_hdr core)` marker: jump to a fresh `s1_*` header taking the unguarded parameters (raw `f64` ones
/// unboxed, as `body_0` takes them), rebind those, record the guarded parameters' SSA values in the plan, and lower `core`
/// in tail position there. Without an installed plan, outside a constant-stack tail position, or for a second marker,
/// `core` lowers in place.
pub fn xa_air_l_s1_open(x: Val, env: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    let plan = xa_air_l_st_self1(st);
    let vals = (if plan.is_none() { sym("bad") } else { xa_air_l_s1_env_vals(nth(2, plan), env, None) });
    if (al_eq(vals, sym("bad")) ||
        (!al_truthy(&(in_tail))) ||
        (xa_air_l_st_adepth(st) > 0) ||
        (!xa_air_l_st_cstack(st).is_none()) ||
        (!((nth(5, plan)).is_none()))) {
        xa_air_l_eval(x, env, in_tail, want_mv, kstk, st)
    } else {
        let gm = nth(1, plan);
        let ngv = xa_air_l_s1_pick(vals, gm, None);
        let ngt = xa_air_l_s1_pick(nth(3, plan), gm, None);
        let ngn = xa_air_l_s1_pick(nth(2, plan), gm, None);
        let cr = xa_air_l_rcc_conv_args(ngv, ngt, st, None);
        let br = xa_air_l_fresh_blk("s1_", tail(cr));
        let st1 = xa_air_l_close_blk(
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), head(br), head(cr)]], None, None),
            tail(br)
        );
        let pr = xa_air_l_fresh_vals_loop("s1p_", xa_list_len(ngv), st1, None);
        let bxr = xa_air_l_rcc_box_names(head(pr), ngt, tail(pr), None);
        let st2 = xa_air_l_open_blk(
            head(br),
            xa_air_l_s1_specs(head(pr), ngt, xa_air_l_s1_pick(nth(4, plan), gm, None), None),
            None,
            tail(bxr)
        );
        let st3 = xa_air_l_s1_own_copy(ngn, ngv, head(bxr), xa_air_l_rcc_emit_boxes(head(pr), head(bxr), ngt, st2));
        let gvals = xa_air_l_s1_pick_set(vals, gm, None);
        xa_air_l_eval(x, xa_air_l_s1_rebind(ngn, head(bxr), env), in_tail, want_mv, kstk, xa_air_l_st_set_self1(
            st3,
            vec![sym("self1"), gm, nth(2, plan), nth(3, plan), nth(4, plan), head(br), gvals, None]
        ))
    }
}

/// Elements of `xs` at the positions `mask` sets, nil at the others.
pub fn xa_air_l_s1_pick_set(xs: Val, mask: Val, acc: Val) -> Val {
    if mask.is_none() {
        reverse(acc)
    } else {
        xa_air_l_s1_pick_set((if pairp(xs) { tail(xs) } else { None }), tail(mask), cons((if (al_truthy(&(head(mask))) && pairp(xs)) { head(xs) } else { None }), acc))
    }
}

/// True when the argument SSA names `vnames` repeat the recorded guarded values at every guarded position.
pub fn xa_air_l_s1_verbatim_p(vnames: Val, gvals: Val, mask: Val) -> Val {
    if mask.is_none() {
        true
    } else if (!pairp(vnames)) {
        None
    } else if (al_truthy(&(head(mask))) && (!(stringp(head(vnames)) && (head(vnames) == head(gvals))))) {
        None
    } else {
        xa_air_l_s1_verbatim_p(tail(vnames), (if pairp(gvals) { tail(gvals) } else { None }), tail(mask))
    }
}

/// Close a self tail call: a jump to the plan's `s1_*` header with only the unguarded (converted) arguments when every
/// guarded argument is the value that passed the guards, else the ordinary back edge to `self-tgt` with all arguments.
pub fn xa_air_l_s1_self_jump(vnames: Val, cvargs: Val, self_tgt: Val, st: Val) -> Val {
    let plan = xa_air_l_st_self1(st);
    if ((!plan.is_none()) &&
        stringp(nth(5, plan)) &&
        al_truthy(&(xa_air_l_s1_verbatim_p(vnames, nth(6, plan), nth(1, plan))))) {
        xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), nth(5, plan), xa_air_l_s1_pick(cvargs, nth(1, plan), None)]],
                None,
                None
            ),
            xa_air_l_st_set_self1(st, xa_append_fast(xa_air_l_cw_first_n(plan, 7, None), vec![true]))
        )
    } else {
        xa_air_l_close_blk(
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), self_tgt, cvargs]], None, None),
            xa_air_l_st_set_loophdr(st)
        )
    }
}

/// Raw blocks with `loop-header` added to the plan's `s1_*` header once some self tail call jumped to it.
pub fn xa_air_l_s1_mark_hdr(raw_blks: Val, plan: Val) -> Val {
    if (plan.is_none() || (!(al_truthy(&(nth(7, plan)))))) {
        raw_blks
    } else {
        xa_air_l_s1_mark_loop(raw_blks, nth(5, plan), None)
    }
}

/// Worker of `xa-air-l-s1-mark-hdr` over raw `(name params insts term attrs)` blocks.
pub fn xa_air_l_s1_mark_loop(bs: Val, nm: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let b = head(bs);
        xa_air_l_s1_mark_loop(tail(bs), nm, cons(
            if (nth(0, b) == nm) {
                vec![nth(0, b), nth(1, b), nth(2, b), nth(3, b), cons("loop-header", nth(4, b))]
            } else {
                b
            },
            acc
        ))
    }
}

/// Accumulate the local effect bitmask of one AIR op/terminator (including non-tail call trap bit 32 and
/// self-recursion divergence bit 64) and record intra-module callees.
/// Read the effect attribute once: `call.rt`/`tailcall.rt` honor an explicit override only when
/// `priv-p` is true, matching `xa-air-v-check-op-caps-eff`.
pub fn xa_air_l_op_local_eff(op: Val, args: Val, attrs: Val, fn_name: Val, fn_map: Val, priv_p: Val, acc_eff: Val, callees: Val) -> Val {
    let opstr = op.to_string();
    let info = xa_air_op_info(op);
    let op_eff = xa_air_v_op_eff(info);
    let ae = (if attrs.is_none() { cons(None, 0) } else { xa_air_v_attr_eff_mask(attrs, 0, None) });
    let attr_eff = tail(ae);
    let rg_attr = (if attrs.is_none() { None } else { xa_air_v_get_attr(attrs, "ret-guard") });
    let rg_trap = (if ((!rg_attr.is_none()) && (!(tail(rg_attr) == "any"))) { 32 } else { 0 });
    if al_truthy(&(xa_air_v_call_op_p(opstr))) {
        let cname = xa_air_v_callee_name(args);
        let is_nontail = ((opstr == "call") || (opstr == "call.u"));
        let call_trap = ((if al_truthy(&(is_nontail)) { 32 } else { 0 }) | rg_trap);
        let rec_div = (if (cname == fn_name) { 64 } else { 0 });
        let ch = (if cname.is_none() { None } else { xa_sb_has_p(cname, fn_map) });
        if ch.is_none() {
            cons((((acc_eff | op_eff) | attr_eff) | call_trap), callees)
        } else {
            cons((((acc_eff | attr_eff) | call_trap) | rec_div), cons(cname, callees))
        }
    } else if ((opstr == "call.rt") || (opstr == "tailcall.rt")) {
        let call_trap = ((if (opstr == "call.rt") { 32 } else { 0 }) | rg_trap);
        let use_eff = (if (al_truthy(&(priv_p)) && al_truthy(&(head(ae)))) { attr_eff } else { (op_eff | attr_eff) });
        cons(((acc_eff | use_eff) | call_trap), callees)
    } else if ((opstr == "call.clo") || (opstr == "h.mv.call")) {
        cons((((acc_eff | op_eff) | attr_eff) | 32), callees)
    } else {
        cons((((acc_eff | op_eff) | attr_eff) | rg_trap), callees)
    }
}

/// Scan a block's instruction vector to aggregate local effects and intra-module call targets.
pub fn xa_air_l_scan_insts_eff(insts: Val, i: Val, n: Val, fn_name: Val, fn_map: Val, priv_p: Val, eff: Val, callees: Val) -> Val {
    if (i >= n) {
        cons(eff, callees)
    } else {
        let ins = al_vec_ref(insts, i);
        let r = xa_air_l_op_local_eff(xa_air_inst_op(ins), xa_air_inst_args(ins), xa_air_inst_attrs(ins), fn_name, fn_map, priv_p, eff, callees);
        xa_air_l_scan_insts_eff(insts, al_wrap((i + 1)), n, fn_name, fn_map, priv_p, head(r), tail(r))
    }
}

/// Scan all blocks and terminators of a function to collect its local effect bitmask and intra-module callee list.
pub fn xa_air_l_scan_blks_eff(blocks: Val, b: Val, nb: Val, fn_name: Val, fn_map: Val, priv_p: Val, eff: Val, callees: Val) -> Val {
    if (b >= nb) {
        cons(eff, callees)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r1 = xa_air_l_scan_insts_eff(insts, 0, insts.len(), fn_name, fn_map, priv_p, eff, callees);
        let term = xa_air_blk_term(blk);
        let r2 = if term.is_none() {
            r1
        } else {
            xa_air_l_op_local_eff(xa_air_term_op(term), xa_air_term_args(term), xa_air_term_attrs(term), fn_name, fn_map, priv_p, head(r1), tail(r1))
        };
        xa_air_l_scan_blks_eff(blocks, al_wrap((b + 1)), nb, fn_name, fn_map, priv_p, head(r2), tail(r2))
    }
}

/// Extract successor block indices referenced by `blk-ref` and `sw-arm` operands of a block terminator.
pub fn xa_air_l_term_succs(args: Val, blkidx: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        if al_eq(tag, sym("blk-ref")) {
            let b = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx);
            xa_air_l_term_succs(tail(args), blkidx, (if b.is_none() { acc } else { cons(b, acc) }))
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = xa_air_v_op_arg2(a);
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
                let b = xa_sb_get_val(xa_air_v_op_arg1(bref), blkidx);
                xa_air_l_term_succs(tail(args), blkidx, (if b.is_none() { acc } else { cons(b, acc) }))
            } else {
                xa_air_l_term_succs(tail(args), blkidx, acc)
            }
        } else {
            xa_air_l_term_succs(tail(args), blkidx, acc)
        }
    }
}

/// Extract exceptional CFG successors from `h.catch.enter` instructions in a block.
/// It is the only instruction that carries the catch-entry flag used by the opcode table.
pub fn xa_air_l_catch_succs(insts: Val, i: Val, n: Val, blkidx: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let inst = al_vec_ref(insts, i);
        let op = xa_air_inst_op(inst);
        if ((if stringp(op) { op } else { op.to_string() }) == "h.catch.enter") {
            let args = xa_air_inst_args(inst);
            let a0 = (if pairp(args) { head(args) } else { None });
            let b = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("blk-ref"))) {
                xa_sb_get_val(xa_air_v_op_arg1(a0), blkidx)
            } else {
                None
            };
            xa_air_l_catch_succs(insts, al_wrap((i + 1)), n, blkidx, (if b.is_none() { acc } else { cons(b, acc) }))
        } else {
            xa_air_l_catch_succs(insts, al_wrap((i + 1)), n, blkidx, acc)
        }
    }
}

/// Collect all CFG successor block indices of a block from both `h.catch.enter` handlers and its terminator.
pub fn xa_air_l_blk_succs(blk: Val, blkidx: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let term = xa_air_blk_term(blk);
    let acc0 = xa_air_l_catch_succs(insts, 0, insts.len(), blkidx, None);
    if term.is_none() {
        acc0
    } else {
        xa_air_l_term_succs(xa_air_term_args(term), blkidx, acc0)
    }
}

/// Iterative DFS over a function's CFG detecting any cycle/back-edge (which implies potential divergence).
pub fn xa_air_l_has_back_edge_dfs(stk: Val, vis: Val, on_stk: Val, blocks: Val, blkidx: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let top = head(stk);
        let b = head(top);
        let rem = tail(top);
        if rem.is_none() {
            xa_air_l_has_back_edge_dfs(tail(stk), vis, map_del(on_stk, b), blocks, blkidx)
        } else {
            let s = head(rem);
            let nstk = cons(cons(b, tail(rem)), tail(stk));
            if al_truthy(&(xa_sb_has_p(s, on_stk))) {
                true
            } else if (xa_sb_has_p(s, vis)).is_none() {
                xa_air_l_has_back_edge_dfs(cons(cons(s, xa_air_l_blk_succs(al_vec_ref(blocks, s), blkidx)), nstk), xa_sb_put(s, true, vis), xa_sb_put(s, true, on_stk), blocks, blkidx)
            } else {
                xa_air_l_has_back_edge_dfs(nstk, vis, on_stk, blocks, blkidx)
            }
        }
    }
}

/// Test whether a function's CFG reachable from block 0 contains a loop back-edge.
pub fn xa_air_l_has_back_edge_fast_p(blocks: Val, blkidx: Val) -> Val {
    let s0 = xa_air_l_blk_succs(blocks[0], blkidx);
    if s0.is_none() {
        None
    } else {
        xa_air_l_has_back_edge_dfs(vec![cons(0, s0)], xa_sb_put(0, true, HashMap::new()), xa_sb_put(0, true, HashMap::new()), blocks, blkidx)
    }
}

/// Compute `(fn-name local-eff callees)` for one AIR function, adding divergence bit 64 when its CFG has
/// a back-edge.
pub fn xa_air_l_fn_local_info(fn_: Val, fn_map: Val, priv_p: Val) -> Val {
    let fname = xa_air_fn_name(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let r = xa_air_l_scan_blks_eff(blocks, 0, nb, fname, fn_map, priv_p, 0, None);
    let leff0 = head(r);
    let loop_div = (if ((nb <= 0) || (!((leff0 & 64) == 0))) { 0 } else { (if al_truthy(&(xa_air_l_has_back_edge_fast_p(blocks, blkidx))) { 64 } else { 0 }) });
    vec![fname, (leff0 | loop_div), tail(r)]
}

/// Index all AIR functions in a module by name for intra-module call lookup during effect analysis.
pub fn xa_air_l_build_fn_map(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let fn_ = head(fns);
        xa_air_l_build_fn_map(tail(fns), xa_sb_put(xa_air_fn_name(fn_), fn_, m))
    }
}

/// Compute local effect masks and callee lists for every function in the module.
pub fn xa_air_l_collect_local_infos(fns: Val, fn_map: Val, priv_p: Val, info_acc: Val) -> Val {
    if fns.is_none() {
        reverse(info_acc)
    } else {
        xa_air_l_collect_local_infos(tail(fns), fn_map, priv_p, cons(xa_air_l_fn_local_info(head(fns), fn_map, priv_p), info_acc))
    }
}

/// Split per-function local info records into separate `name -> local-eff` and call-graph adjacency maps.
pub fn xa_air_l_build_leff_adj(infos: Val, leff_m: Val, adj_m: Val) -> Val {
    if infos.is_none() {
        cons(leff_m, adj_m)
    } else {
        let info = head(infos);
        xa_air_l_build_leff_adj(tail(infos), xa_sb_put(nth(0, info), nth(1, info), leff_m), xa_sb_put(nth(0, info), nth(2, info), adj_m))
    }
}

/// Linear membership test for a string in a callee list (used to detect direct self-recursion cycles).
pub fn xa_air_l_has_str_p(xs: XaAirLStrList, target: String) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == target) {
        true
    } else {
        xa_air_l_has_str_p(tail(xs), target)
    }
}

/// Pop nodes off Tarjan's SCC stack down to the component root and remove them from the on-stack set.
pub fn xa_air_l_tarjan_pop_scc(scc_stk: XaAirLStrList, on_scc: XaAirLStrSet, root: String, scc_acc: XaAirLStrList) -> Vec<Val> {
    if scc_stk.is_none() {
        vec![scc_acc, None, on_scc]
    } else {
        let x = head(scc_stk);
        let rem_stk = tail(scc_stk);
        let on1 = map_del(on_scc, x);
        let acc1 = cons(x, scc_acc);
        if (x == root) {
            vec![acc1, rem_stk, on1]
        } else {
            xa_air_l_tarjan_pop_scc(rem_stk, on1, root, acc1)
        }
    }
}

/// Bitwise-OR the already-solved effect summaries of all outgoing callees from a node in an SCC.
pub fn xa_air_l_scc_callees_eff(callees: XaAirLStrList, eff_m: XaAirLEffMap, acc: i64) -> i64 {
    if callees.is_none() {
        acc
    } else {
        let e = xa_sb_get_val(head(callees), eff_m);
        xa_air_l_scc_callees_eff(tail(callees), eff_m, (if e.is_none() { acc } else { (acc | e) }))
    }
}

/// Compute the combined effect bitmask for an entire strongly connected component from its local effects
/// and outgoing callee summaries.
pub fn xa_air_l_scc_compute_eff(nodes: Val, leff_m: Val, adj_m: Val, eff_m: Val, acc: Val) -> Val {
    if nodes.is_none() {
        acc
    } else {
        let u = head(nodes);
        let le = xa_sb_get_val(u, leff_m);
        let ah = xa_sb_get(u, adj_m);
        let acc1 = (if le.is_none() { acc } else { (acc | le) });
        let acc2 = (if ah.is_none() { acc1 } else { xa_air_l_scc_callees_eff(tail(ah), eff_m, acc1) });
        xa_air_l_scc_compute_eff(tail(nodes), leff_m, adj_m, eff_m, acc2)
    }
}

/// Record the solved SCC effect summary for every function belonging to the component.
pub fn xa_air_l_scc_store_eff(nodes: Val, scc_eff: Val, eff_m: Val) -> Val {
    if nodes.is_none() {
        eff_m
    } else {
        xa_air_l_scc_store_eff(tail(nodes), scc_eff, xa_sb_put(head(nodes), scc_eff, eff_m))
    }
}

/// Iterative Tarjan's SCC traversal over the call graph, solving effect summaries bottom-up and marking
/// cyclic SCCs with divergence bit 64.
pub fn xa_air_l_tarjan_dfs(dfs_stk: Val, leff_m: Val, adj_m: Val, idx_m: Val, low_m: Val, next_idx: Val, scc_stk: Val, on_scc: Val, eff_m: Val) -> Val {
    if dfs_stk.is_none() {
        vec![idx_m, low_m, next_idx, scc_stk, on_scc, eff_m]
    } else {
        let top = head(dfs_stk);
        let u = nth(0, top);
        let rem = nth(1, top);
        if pairp(rem) {
            let v = head(rem);
            let dfs1 = cons(vec![u, tail(rem)], tail(dfs_stk));
            let v_idx = xa_sb_get_val(v, idx_m);
            if v_idx.is_none() {
                let ah = xa_sb_get(v, adj_m);
                let vc = (if ah.is_none() { None } else { tail(ah) });
                xa_air_l_tarjan_dfs(cons(vec![v, vc], dfs1), leff_m, adj_m, xa_sb_put(v, next_idx, idx_m), xa_sb_put(v, next_idx, low_m), al_wrap((next_idx + 1)), cons(v, scc_stk), xa_sb_put(v, true, on_scc), eff_m)
            } else if al_truthy(&(xa_sb_has_p(v, on_scc))) {
                let u_low = xa_sb_get_val(u, low_m);
                let low1 = (if (v_idx < u_low) { xa_sb_put(u, v_idx, low_m) } else { low_m });
                xa_air_l_tarjan_dfs(dfs1, leff_m, adj_m, idx_m, low1, next_idx, scc_stk, on_scc, eff_m)
            } else {
                xa_air_l_tarjan_dfs(dfs1, leff_m, adj_m, idx_m, low_m, next_idx, scc_stk, on_scc, eff_m)
            }
        } else {
            let rem_dfs = tail(dfs_stk);
            let u_idx = xa_sb_get_val(u, idx_m);
            let u_low = xa_sb_get_val(u, low_m);
            let low1 = if pairp(rem_dfs) {
                {
                    let p = nth(0, head(rem_dfs));
                    let p_low = xa_sb_get_val(p, low_m);
                    if (u_low < p_low) {
                        xa_sb_put(p, u_low, low_m)
                    } else {
                        low_m
                    }
                }
            } else {
                low_m
            };
            if (!(u_low == u_idx)) {
                xa_air_l_tarjan_dfs(rem_dfs, leff_m, adj_m, idx_m, low1, next_idx, scc_stk, on_scc, eff_m)
            } else {
                let pr = xa_air_l_tarjan_pop_scc(scc_stk, on_scc, u, None);
                let nodes = nth(0, pr);
                let scc_stk1 = nth(1, pr);
                let on_scc1 = nth(2, pr);
                let cyc_p = if pairp(tail(nodes)) {
                    true
                } else {
                    {
                        let ah = xa_sb_get(u, adj_m);
                        (if (!ah.is_none()) { xa_air_l_has_str_p(tail(ah), u) } else { None })
                    }
                };
                let base_eff = (if al_truthy(&(cyc_p)) { 64 } else { 0 });
                let scc_eff = xa_air_l_scc_compute_eff(nodes, leff_m, adj_m, eff_m, base_eff);
                let eff_m1 = xa_air_l_scc_store_eff(nodes, scc_eff, eff_m);
                xa_air_l_tarjan_dfs(rem_dfs, leff_m, adj_m, idx_m, low1, next_idx, scc_stk1, on_scc1, eff_m1)
            }
        }
    }
}

/// Drive Tarjan's SCC effect propagation across all unvisited functions in the module.
pub fn xa_air_l_tarjan_outer(infos: Val, leff_m: Val, adj_m: Val, idx_m: Val, low_m: Val, next_idx: Val, scc_stk: Val, on_scc: Val, eff_m: Val) -> Val {
    if infos.is_none() {
        eff_m
    } else {
        let u = nth(0, head(infos));
        if al_truthy(&(xa_sb_has_p(u, idx_m))) {
            xa_air_l_tarjan_outer(tail(infos), leff_m, adj_m, idx_m, low_m, next_idx, scc_stk, on_scc, eff_m)
        } else {
            let ah = xa_sb_get(u, adj_m);
            let uc = (if ah.is_none() { None } else { tail(ah) });
            let st = xa_air_l_tarjan_dfs(vec![vec![u, uc]], leff_m, adj_m, xa_sb_put(u, next_idx, idx_m), xa_sb_put(u, next_idx, low_m), al_wrap((next_idx + 1)), cons(u, scc_stk), xa_sb_put(u, true, on_scc), eff_m);
            xa_air_l_tarjan_outer(tail(infos), leff_m, adj_m, nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), nth(5, st))
        }
    }
}

/// Rebuild each AIR function record with its converged interprocedural effect summary bitmask.
pub fn xa_air_l_apply_effs(fns: Val, eff_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let fname = xa_air_fn_name(fn_);
        let eff = xa_sb_get_val(fname, eff_m);
        let nfn = xa_air_mk_fn(
            fname,
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            eff,
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            xa_air_fn_attrs(fn_)
        );
        xa_air_l_apply_effs(tail(fns), eff_m, cons(nfn, acc))
    }
}

/// Run the call-graph SCC effect summary fixpoint pass with explicit privilege flag (`priv-p`).
pub fn xa_air_l_fix_effects_opts(fns: Val, priv_p: Val) -> Val {
    let fns0 = (if al_truthy(&(priv_p)) { fns } else { xa_air_rt_r5_split_fns(fns) });
    let fn_map = xa_air_l_build_fn_map(fns0, HashMap::new());
    let infos = xa_air_l_collect_local_infos(fns0, fn_map, priv_p, None);
    let maps = xa_air_l_build_leff_adj(infos, HashMap::new(), HashMap::new());
    let eff_m = xa_air_l_tarjan_outer(infos, head(maps), tail(maps), HashMap::new(), HashMap::new(), 0, None, HashMap::new(), HashMap::new());
    xa_air_l_apply_effs(fns0, eff_m, None)
}

/// Run the call-graph SCC effect summary fixpoint pass (unprivileged default) and attach effect masks to all functions.
pub fn xa_air_l_fix_effects(fns: Val) -> Val {
    xa_air_l_fix_effects_opts(fns, None)
}

/// Marshal one evaluated Alien `val` argument into its raw C-ABI AIR scalar for `call.ext`.
pub fn xa_air_l_ext_marshal_one(v: Val, ty: Val, st: Val) -> Val {
    if (ty == "i64") {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_i64"], vec![sym("var"), v]],
            st
        )
    } else if ((ty == "u64") || (ty == "c-ptr")) {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_u64"], vec![sym("var"), v]],
            st
        )
    } else if (ty == "i32") {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_i32"], vec![sym("var"), v]],
            st
        )
    } else if (ty == "u32") {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_u32"], vec![sym("var"), v]],
            st
        )
    } else if (ty == "f64") {
        xa_air_l_emit1(
            "fa",
            "f64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_f64"], vec![sym("var"), v]],
            st
        )
    } else if (ty == "f32") {
        xa_air_l_emit1(
            "fa",
            "f32",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_f32"], vec![sym("var"), v]],
            st
        )
    } else if (ty == "bool") {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_bool"], vec![sym("var"), v]],
            st
        )
    } else if (ty == "c-str") {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_cstr_buf"], vec![sym("var"), v]],
            st
        )
    } else if al_truthy(&(xa_ffi_c_fn_ty_p(ty))) {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_u64"], vec![sym("var"), v]],
            st
        )
    } else {
        xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_val_to_i64"], vec![sym("var"), v]],
            st
        )
    }
}

/// Lower a canonical `(__xa_ffi_cb "afn" "names" "sig")` form, behind the Tier-1 gate, to the address of its static C-ABI
/// trampoline label (`l.sym.addr`, privileged) boxed as a `c-ptr` value; the label comes from the module callback table.
pub fn xa_air_l_lower_ffi_cb(expr: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    if (!al_truthy(&(xa_ffi_cb_canon_p(expr)))) {
        xa_air_l_cont(vec![sym("err"), "air-lower: malformed internal ffi-callback form"], kstk, st)
    } else {
        let cb = xa_ffi_cb_decode(expr);
        let lbl = xa_air_l_st_datatbl(st).get(concat("CB:", xa_ffi_cb_sig_key(nth(1, cb), nth(2, cb), nth(3, cb))));
        if (!stringp(lbl)) {
            xa_air_l_cont(vec![sym("err"), concat("air-lower: ffi-callback trampoline label not registered for ", nth(1, cb))], kstk, st)
        } else {
            let st0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(st, 512));
            let ra = xa_air_l_emit1_attrs(
                "cba",
                "i64",
                "l.sym.addr",
                vec![vec![sym("imm-sym"), lbl]],
                vec![vec!["cap", "ffi"]],
                st0
            );
            let rv = xa_air_l_emit1(
                "cbv",
                "val",
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_ffi_u64_to_val"], vec![sym("var"), head(ra)]],
                tail(ra)
            );
            xa_air_l_return(vec![sym("ok"), head(rv)], in_tail, want_mv, kstk, tail(rv))
        }
    }
}

/// Seed a lowering data table with `"CB:<sig-key>" -> "__alien_cb_<N>_<fn>"` entries from a callback key map.
pub fn xa_air_l_seed_cb_tbl(ks: Val, cb_map: Val, tbl: Val) -> Val {
    if ks.is_none() {
        tbl
    } else {
        xa_air_l_seed_cb_tbl(tail(ks), cb_map, map_put(tbl, concat("CB:", head(ks)), cb_map.get(head(ks))))
    }
}

/// Build the initial lowering data table holding the module's callback labels (empty map when there are none).
pub fn xa_air_l_cb_data_tbl(cb_map: Val) -> Val {
    if (cb_map.is_none() || (cb_map.len() == 0)) {
        HashMap::new()
    } else {
        xa_air_l_seed_cb_tbl(map_keys(cb_map), cb_map, HashMap::new())
    }
}

/// Tail-recursively marshal all evaluated Alien arguments of an `extern-c` call into raw AIR operands, counting `c-str` args.
pub fn xa_air_l_ext_marshal_args(vnames: Val, params: Val, acc: Val, cstr_cnt: Val, st: Val) -> Val {
    if (vnames.is_none() || params.is_none()) {
        vec![reverse(acc), cstr_cnt, st]
    } else {
        let ty = tail(head(params));
        let r = xa_air_l_ext_marshal_one(head(vnames), ty, st);
        let nc = (if (ty == "c-str") { al_wrap((cstr_cnt + 1)) } else { cstr_cnt });
        xa_air_l_ext_marshal_args(tail(vnames), tail(params), cons(vec![sym("var"), head(r)], acc), nc, tail(r))
    }
}

/// Emit the `call.ext` instruction with raw return type matching `rty` (or 0 dsts for `"void"`).
pub fn xa_air_l_ext_emit_call(rty: Val, cargs: Val, attrs: Val, st: Val) -> Val {
    if (rty == "void") {
        cons(None, xa_air_l_emit_inst(xa_air_mk_inst(None, "call.ext", cargs, None, None, attrs), st))
    } else if (rty == "f64") {
        xa_air_l_emit1_attrs("er", "f64", "call.ext", cargs, attrs, st)
    } else if (rty == "f32") {
        xa_air_l_emit1_attrs("er", "f32", "call.ext", cargs, attrs, st)
    } else {
        xa_air_l_emit1_attrs("er", "i64", "call.ext", cargs, attrs, st)
    }
}

/// Emit `cnt` calls to `rt_ffi_cleanup_pop_one` to unwind temporary `c-str` argument buffers after `call.ext`.
pub fn xa_air_l_ext_emit_cleanups(cnt: Val, st: Val) -> Val {
    if (cnt <= 0) {
        st
    } else {
        xa_air_l_ext_emit_cleanups(al_wrap((cnt - 1)), xa_air_l_emit_0("call.rt", vec![vec![sym("imm-sym"), "rt_ffi_cleanup_pop_one"]], st))
    }
}

/// Unmarshal the raw C-ABI return value of `call.ext` back into a tagged Alien `val` (a C `bool` keeps only its
/// ABI-defined low byte, so garbage above bit 7 in x0/rax never reads as true).
pub fn xa_air_l_ext_unmarshal_ret(rty: Val, raw_v: Val, st: Val) -> Val {
    if (rty == "void") {
        xa_air_l_emit_nil(st)
    } else if (rty == "i64") {
        xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_i64_to_val"], vec![sym("var"), raw_v]],
            st
        )
    } else if ((rty == "u64") || (rty == "c-ptr")) {
        xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_u64_to_val"], vec![sym("var"), raw_v]],
            st
        )
    } else if (rty == "i32") {
        let r1 = xa_air_l_emit1("s1", "i64", "l.shl", vec![vec![sym("var"), raw_v], vec![sym("imm-i"), 32]], st);
        let r2 = xa_air_l_emit1(
            "s2",
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(r1)], vec![sym("imm-i"), 32]],
            tail(r1)
        );
        xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_i64_to_val"], vec![sym("var"), head(r2)]],
            tail(r2)
        )
    } else if (rty == "u32") {
        let r1 = xa_air_l_emit1(
            "u1",
            "i64",
            "l.and",
            vec![vec![sym("var"), raw_v], vec![sym("imm-i"), 4294967295]],
            st
        );
        xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_u64_to_val"], vec![sym("var"), head(r1)]],
            tail(r1)
        )
    } else if (rty == "f64") {
        xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_box_f64"], vec![sym("var"), raw_v]],
            st
        )
    } else if (rty == "f32") {
        let r1 = xa_air_l_emit1("fd", "f64", "l.cvt.f64.f32", vec![vec![sym("var"), raw_v]], st);
        xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_box_f64"], vec![sym("var"), head(r1)]],
            tail(r1)
        )
    } else if (rty == "bool") {
        let r1 = xa_air_l_emit1("b8", "i64", "l.and", vec![vec![sym("var"), raw_v], vec![sym("imm-i"), 255]], st);
        xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_ffi_bool_to_val"], vec![sym("var"), head(r1)]],
            tail(r1)
        )
    } else {
        xa_air_l_emit_nil(st)
    }
}

/// Test whether any signature entry in `fn-sigs` represents an `(extern-c ...)` declaration.
pub fn xa_air_l_has_extern_c_sigs_loop(ks: Val, fn_sigs: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let sig = xa_sb_get_val(head(ks), fn_sigs);
        if (pairp(sig) && (xa_list_len(sig) > 6) && al_eq(nth(6, sig), sym("extern-c"))) {
            true
        } else {
            xa_air_l_has_extern_c_sigs_loop(tail(ks), fn_sigs)
        }
    }
}

/// Return true when `fn-sigs` contains at least one `(extern-c ...)` declaration.
pub fn xa_air_l_has_extern_c_sigs_p(fn_sigs: Val) -> Val {
    if fn_sigs.is_none() {
        None
    } else {
        xa_air_l_has_extern_c_sigs_loop(map_keys(fn_sigs), fn_sigs)
    }
}

/// Seed `fn-sigs` with `(extern-c ...)` declarations collected on `cmod`.
pub fn xa_air_l_cmod_add_externs(exts: Val, fn_sigs: Val) -> Val {
    if exts.is_none() {
        fn_sigs
    } else {
        let d = head(exts);
        let anm = xa_ffi_ext_alien_name(d);
        let csym = xa_ffi_ext_c_sym(d);
        let ps = xa_ffi_ext_params(d);
        let rty = xa_ffi_ext_ret(d);
        xa_air_l_cmod_add_externs(tail(exts), xa_sb_put(
            anm,
            vec![xa_ffi_list_len(ps), 1, 512, None, None, None, sym("extern-c"), csym, ps, rty],
            fn_sigs
        ))
    }
}

/// Lower a module's top-level S-expression forms into an AIR-H module, supporting custom entry name,
/// pure-closure flag, and external function signatures.
pub fn xa_air_lower_mod_forms_ext(mod_name: Val, forms0: Val, top_fn_name: Val, pure_clo_verified: Val, ext_sigs: Val) -> Val {
    let mn = {
        let s = xa_air_ident_str(mod_name);
        if stringp(s) {
            s
        } else {
            "module"
        }
    };
    let tfn = (if top_fn_name.is_none() { "xa_main" } else { (if (stringp(top_fn_name) && (top_fn_name.len() > 0)) { top_fn_name } else { {
        let ts = xa_air_ident_str(top_fn_name);
        if stringp(ts) {
            ts
        } else {
            "xa_main"
        }
    } }) });
    if (!al_truthy(&(xa_air_proper_list_p(forms0)))) {
        xa_air_err("air-lower: forms must be a proper list")
    } else {
        let forms = head(xa_ffi_cb_rewrite_body(forms0));
        let cb_map = tail(xa_ffi_collect_callbacks_forms(forms));
        let sr = xa_air_l_scan_top_loop(
            forms,
            (if ext_sigs.is_none() { HashMap::new() } else { ext_sigs }),
            None,
            None,
            tfn
        );
        if al_truthy(&(xa_air_err_p(sr))) {
            sr
        } else {
            let fn_sigs = nth(0, tail(sr));
            let defs = nth(1, tail(sr));
            let has_ext = al_or(xa_air_l_has_extern_c_sigs_p(fn_sigs), || (cb_map.len() > 0));
            let st0 = xa_air_l_mk_st(fn_sigs, xa_air_l_cb_data_tbl(cb_map), None, 0);
            let st0a = xa_air_l_st_set_opts(st0, pure_clo_verified, None, None, tfn);
            let lr = xa_air_l_lower_defs_loop(defs, st0a, None);
            if al_truthy(&(xa_air_err_p(lr))) {
                lr
            } else {
                let fns0 = head(tail(lr));
                let data = tail(tail(lr));
                let fns = xa_air_l_fix_effects_opts(fns0, None);
                let mattrs = vec!["target-independent"];
                xa_air_ok(xa_air_mk_mod(mn, data, fns, mattrs))
            }
        }
    }
}

/// Internal wrapper forwarding module-form lowering with no external signatures.
pub fn xa_air_l_lower_mod_forms_opts(mod_name: Val, forms: Val, top_fn_name: Val, pure_clo_verified: Val) -> Val {
    xa_air_lower_mod_forms_ext(mod_name, forms, top_fn_name, pure_clo_verified, None)
}

