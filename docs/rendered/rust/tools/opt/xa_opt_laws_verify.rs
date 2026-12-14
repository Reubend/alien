// [Alien pure view (rust) | 190 fns, 0 structs | 2 effectful]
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

/// Recursively compile each argument pattern of an operator application pattern.
pub fn xao_compile_pat_args(args: Val, vars: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        xao_compile_pat_args(tail(args), vars, cons(xao_compile_pat(head(args), vars), acc))
    }
}

/// Compile an S-expression rewrite pattern into tagged pvar, plit, and papp nodes.
pub fn xao_compile_pat(sexp: Val, vars: Val) -> Val {
    if (symbolp(sexp) && al_truthy(&(member(sexp, vars)))) {
        cons(sym("pvar"), sexp)
    } else if (!pairp(sexp)) {
        cons(sym("plit"), sexp)
    } else if (symbolp(head(sexp)) && al_eq(head(sexp), sym("quote"))) {
        cons(sym("plit"), sexp)
    } else if (symbolp(head(sexp)) && al_truthy(&(xao_proper_list_p(sexp)))) {
        vec![sym("papp"), head(sexp), xao_compile_pat_args(tail(sexp), vars, None)]
    } else {
        cons(sym("plit"), sexp)
    }
}

/// Collect pattern variables in left-to-right pre-order to detect reordering, duplication, or drops.
pub fn xao_pat_var_seq_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else {
        let p = head(stk);
        let rem = tail(stk);
        let tag = head(p);
        if al_eq(tag, sym("pvar")) {
            xao_pat_var_seq_loop(rem, cons(tail(p), acc))
        } else if al_eq(tag, sym("papp")) {
            xao_pat_var_seq_loop(xao_append_fast(nth(2, p), rem), acc)
        } else {
            xao_pat_var_seq_loop(rem, acc)
        }
    }
}

/// Return the ordered sequence of pattern variable occurrences in a compiled pattern.
pub fn xao_pat_var_seq(pat: Val) -> Val {
    xao_pat_var_seq_loop(vec![pat], None)
}

/// Count total nodes in a compiled pattern using an explicit stack.
pub fn xao_pat_size_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if al_eq(head(p), sym("papp")) {
            xao_pat_size_loop(xao_append_fast(nth(2, p), rem), al_wrap((acc + 1)))
        } else {
            xao_pat_size_loop(rem, al_wrap((acc + 1)))
        }
    }
}

/// Return the AST node size of a compiled pattern for tiered rewrite scheduling.
pub fn xao_pat_size(pat: Val) -> Val {
    xao_pat_size_loop(vec![pat], 0)
}

/// Deduplicate a list of symbols while preserving first-occurrence order.
pub fn xao_uniq_syms_loop(xs: XaoSymList, acc: XaoSymList) -> XaoSymList {
    if xs.is_none() {
        reverse(acc)
    } else {
        xao_uniq_syms_loop(tail(xs), xao_add_uniq_sym(head(xs), acc))
    }
}

/// Check that every required element appears in a list of available elements.
pub fn xao_all_in_list_p<A>(need: Vec<A>, have: Vec<A>) -> bool {
    if need.is_none() {
        true
    } else if al_truthy(&(member(head(need), have))) {
        xao_all_in_list_p(tail(need), have)
    } else {
        None
    }
}

/// Construct a compiled 11-slot rewrite law vector with explicit purity and type/totality guards.
pub fn xao_make_law_ex(name: Symbol, is_bidi: bool, vars: XaoSymList, lhs_sexp: Val, rhs_sexp: Val, fpure: XaoSymList, bpure: XaoSymList, fwd_reqs: XaoReqList, bwd_reqs: XaoReqList) -> Vec<Val> {
    let plhs = xao_compile_pat(lhs_sexp, vars);
    let prhs = xao_compile_pat(rhs_sexp, vars);
    let lseq = xao_pat_var_seq(plhs);
    let rseq = xao_pat_var_seq(prhs);
    let luniq = xao_uniq_syms_loop(lseq, None);
    let runiq = xao_uniq_syms_loop(rseq, None);
    let allv = xao_uniq_syms_loop(xao_append_fast(luniq, runiq), None);
    let lsz = xao_pat_size(plhs);
    let rsz = xao_pat_size(prhs);
    vec![name, is_bidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, fwd_reqs, bwd_reqs]
}

/// Build (var . total) guard requirements for every variable in `vars`.
pub fn xao_total_reqs_for_vars(vars: XaoSymList, acc: XaoReqList) -> XaoReqList {
    if vars.is_none() {
        reverse(acc)
    } else {
        xao_total_reqs_for_vars(tail(vars), cons(cons(head(vars), sym("total")), acc))
    }
}

/// Construct a custom rewrite law vector, requiring purity and totality for any variable reordered, dropped, or duplicated.
pub fn xao_make_law(name: Symbol, is_bidi: bool, vars: XaoSymList, lhs_sexp: Val, rhs_sexp: Val) -> Vec<Val> {
    let plhs = xao_compile_pat(lhs_sexp, vars);
    let prhs = xao_compile_pat(rhs_sexp, vars);
    let lseq = xao_pat_var_seq(plhs);
    let rseq = xao_pat_var_seq(prhs);
    let luniq = xao_uniq_syms_loop(lseq, None);
    let runiq = xao_uniq_syms_loop(rseq, None);
    let allv = xao_uniq_syms_loop(xao_append_fast(luniq, runiq), None);
    let same_seq = (lseq == rseq);
    let fpure = (if al_truthy(&(same_seq)) { None } else { allv });
    let bpure = (if al_truthy(&(same_seq)) { None } else { allv });
    let treqs = (if al_truthy(&(same_seq)) { None } else { xao_total_reqs_for_vars(allv, None) });
    let lsz = xao_pat_size(plhs);
    let rsz = xao_pat_size(prhs);
    vec![name, is_bidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, treqs, treqs]
}

/// Return the symbol name of a compiled rewrite law.
pub fn xao_law_name(law: Vec<Val>) -> Symbol {
    al_at(law, 0)
}

/// Return true if a compiled rewrite law is bidirectional.
pub fn xao_law_bidi(law: Vec<Val>) -> bool {
    al_at(law, 1)
}

/// Return the deduplicated pattern variable list of a compiled law.
pub fn xao_law_vars(law: Vec<Val>) -> XaoSymList {
    al_at(law, 2)
}

/// Return the compiled LHS pattern of a rewrite law.
pub fn xao_law_lhs(law: Vec<Val>) -> Val {
    al_at(law, 3)
}

/// Return the compiled RHS pattern of a rewrite law.
pub fn xao_law_rhs(law: Vec<Val>) -> Val {
    al_at(law, 4)
}

/// Return the list of pattern variables that must be pure for forward (LHS->RHS) application.
pub fn xao_law_fwd_pure(law: Vec<Val>) -> XaoSymList {
    al_at(law, 5)
}

/// Return the list of pattern variables that must be pure for backward (RHS->LHS) application.
pub fn xao_law_bwd_pure(law: Vec<Val>) -> XaoSymList {
    al_at(law, 6)
}

/// Return the compiled LHS pattern node size.
pub fn xao_law_lhs_sz(law: Vec<Val>) -> i64 {
    al_at(law, 7)
}

/// Return the compiled RHS pattern node size.
pub fn xao_law_rhs_sz(law: Vec<Val>) -> i64 {
    al_at(law, 8)
}

/// Return type/totality guard requirements for forward (LHS->RHS) law application.
pub fn xao_law_fwd_reqs(law: Vec<Val>) -> XaoReqList {
    if (law.len() >= 11) {
        al_at(law, 9)
    } else {
        None
    }
}

/// Return type/totality guard requirements for backward (RHS->LHS) law application.
pub fn xao_law_bwd_reqs(law: Vec<Val>) -> XaoReqList {
    al_vec_get_or(law, 10, None)
}

/// Reject unsafe rewrite directions with bare-variable LHS or unbound RHS variables.
pub fn xao_dir_safe_p(pat: Val, repl: Val) -> bool {
    if al_eq(head(pat), sym("pvar")) {
        None
    } else {
        let lv = xao_pat_var_seq(pat);
        let rv = xao_pat_var_seq(repl);
        xao_all_in_list_p(rv, lv)
    }
}

/// Insert compiled laws into a linear HAMT map keyed by law name.
pub fn xao_build_law_map_loop(laws: Vec<Vec<Val>>, m: XaoUniqLawMap) -> XaoUniqLawMap {
    if laws.is_none() {
        m
    } else {
        let law = head(laws);
        xao_build_law_map_loop(tail(laws), map_put(m, xao_law_name(law), law))
    }
}

/// Build a name-indexed lookup map of compiled rewrite laws for the proof verifier and cert emitter.
pub fn xao_build_law_map(laws: Vec<Vec<Val>>) -> XaoLawMap {
    xao_build_law_map_loop(laws, HashMap::new())
}

/// Parse and structurally validate one custom (law ...) or (bidi-law ...) S-expression.
pub fn xao_parse_law_form(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xao_list_len_eq(form, 5))))) {
        cons(None, concat("invalid law form (expected 5 elements): ", format_sexp(form)))
    } else {
        let hd = nth(0, form);
        let name = nth(1, form);
        let vars = nth(2, form);
        let lhs = nth(3, form);
        let rhs = nth(4, form);
        if (!(al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")))) {
            cons(None, concat("expected law or bidi-law, got: ", format_sexp(hd)))
        } else if (!symbolp(name)) {
            cons(None, concat("law name must be symbol: ", format_sexp(name)))
        } else if (!(al_truthy(&(xao_proper_list_p(vars))) && al_truthy(&(xao_all_symbols_p(vars))))) {
            cons(None, concat("law vars must be symbol list: ", format_sexp(vars)))
        } else {
            let is_bidi = al_eq(hd, sym("bidi-law"));
            let law = xao_make_law(name, is_bidi, vars, lhs, rhs);
            if (!(al_truthy(&(xao_dir_safe_p(xao_law_lhs(law), xao_law_rhs(law)))))) {
                cons(None, concat("unsafe law LHS->RHS (bare var or unbound RHS var): ", name.to_string()))
            } else if (al_truthy(&(is_bidi)) && (!(al_truthy(&(xao_dir_safe_p(xao_law_rhs(law), xao_law_lhs(law))))))) {
                cons(None, concat("unsafe bidi-law RHS->LHS: ", name.to_string()))
            } else {
                cons(true, law)
            }
        }
    }
}

/// Randomised differential sanity check for USER-SUPPLIED laws.  Both sides are evaluated
/// with the runtime's integer semantics: + - * are unbounded integers, fx+ fx- fx* wrap to the signed 61-bit
/// fixnum range exactly like the native fx ops, fxand/fxor/fxxor act on 61-bit values.  Variables are sampled
/// from 0, +-1, small values, powers of two up to 2^62 (and +-1 around them), values around the fixnum limits and
/// pseudo-random 61-bit integers.  A law whose sides are evaluable and ever differ is rejected.  Laws using any
/// operator or literal we cannot evaluate here are not checked (trusted; a per-law note is printed on stderr).
/// This is a sanity filter, NOT a proof.
/// Compute 2^k as an exact integer for 61-bit fixnum wraparound and differential law sampling.
pub fn xao_ls_pow2(k: Val) -> Val {
    if (k <= 0) {
        1
    } else if (k < 60) {
        al_wrap((1 << (k & 63)))
    } else if (k == 60) {
        1152921504606846976
    } else if (k == 61) {
        2305843009213693952
    } else if (k == 62) {
        4611686018427387904
    } else {
        (2 * xao_ls_pow2(al_wrap((k - 1))))
    }
}

/// Wrap an unbounded integer into Alien's signed 61-bit fixnum range for differential law testing.
pub fn xao_ls_fix_wrap(v: Val) -> Val {
    (al_mod((v + 1152921504606846976), 2305843009213693952) - 1152921504606846976)
}

/// Return true if an operator is a 61-bit wrapping/bitwise fixnum op handled by the law sanity checker.
pub fn xao_ls_fix_op_p(op: Val) -> Val {
    (
        al_eq(op, sym("fx+")) ||
        (
            al_eq(op, sym("fx-")) ||
            (
                al_eq(op, sym("fx*")) ||
                (al_eq(op, sym("fxand")) || (al_eq(op, sym("fxor")) || al_eq(op, sym("fxxor"))))
            )
        )
    )
}

/// Evaluate all argument patterns under a sampled integer environment, short-circuiting if unevaluable.
pub fn xao_ls_eval_args(args: Val, env: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let r = xao_ls_eval(head(args), env);
        if r.is_none() {
            None
        } else {
            xao_ls_eval_args(tail(args), env, cons(tail(r), acc))
        }
    }
}

/// Fold variadic unbounded +, -, or * across evaluated integer arguments in the law sanity checker.
pub fn xao_ls_fold(op: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if al_eq(op, sym("+")) {
        xao_ls_fold(op, tail(xs), (acc + head(xs)))
    } else if al_eq(op, sym("-")) {
        xao_ls_fold(op, tail(xs), (acc - head(xs)))
    } else if al_eq(op, sym("*")) {
        xao_ls_fold(op, tail(xs), (acc * head(xs)))
    } else {
        acc
    }
}

/// Apply exact integer or 61-bit wrapping fixnum semantics during differential custom-law testing.
pub fn xao_ls_apply(op: Val, vs: Val) -> Val {
    if vs.is_none() {
        None
    } else if ((al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*"))) && tail(vs).is_none()) {
        if al_eq(op, sym("-")) {
            cons(true, (0 - head(vs)))
        } else {
            cons(true, head(vs))
        }
    } else if (al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*"))) {
        cons(true, xao_ls_fold(op, tail(vs), head(vs)))
    } else if al_truthy(&(xao_ls_fix_op_p(op))) {
        if (pairp(tail(vs)) && tail(tail(vs)).is_none()) {
            let a = xao_ls_fix_wrap(head(vs));
            let b = xao_ls_fix_wrap(head(tail(vs)));
            cons(
                true,
                (if al_eq(op, sym("fx+")) { xao_ls_fix_wrap((a + b)) } else { (if al_eq(op, sym("fx-")) { xao_ls_fix_wrap((a - b)) } else { (if al_eq(op, sym("fx*")) { xao_ls_fix_wrap((a * b)) } else { (if al_eq(op, sym("fxand")) { (a & b) } else { (if al_eq(op, sym("fxor")) { (a | b) } else { (a ^ b) }) }) }) }) })
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// pat: compiled pattern; returns (cons t int) or nil when not evaluable
pub fn xao_ls_eval(pat: Val, env: Val) -> Val {
    let tag = head(pat);
    if al_eq(tag, sym("pvar")) {
        let v = env.get(tail(pat));
        if v.is_none() {
            None
        } else {
            cons(true, head(v))
        }
    } else if al_eq(tag, sym("plit")) {
        if al_truthy(&(xao_int_lit_p(tail(pat)))) {
            cons(true, tail(pat))
        } else {
            None
        }
    } else if al_eq(tag, sym("papp")) {
        let vs = xao_ls_eval_args(nth(2, pat), env, None);
        if (vs.is_none() && (!((nth(2, pat)).is_none()))) {
            None
        } else {
            xao_ls_apply(nth(1, pat), vs)
        }
    } else {
        None
    }
}

/// first thing in pat the evaluator cannot handle (operator name / literal text), or nil
pub fn xao_ls_unsupported_args(args: Val) -> Val {
    if args.is_none() {
        None
    } else {
        let r = xao_ls_unsupported(head(args));
        if al_truthy(&(r)) {
            r
        } else {
            xao_ls_unsupported_args(tail(args))
        }
    }
}

/// Return the first operator or non-integer literal in a pattern that the differential law checker cannot evaluate.
pub fn xao_ls_unsupported(pat: Val) -> Val {
    let tag = head(pat);
    if al_eq(tag, sym("pvar")) {
        None
    } else if al_eq(tag, sym("plit")) {
        if al_truthy(&(xao_int_lit_p(tail(pat)))) {
            None
        } else {
            format_sexp(tail(pat))
        }
    } else if al_eq(tag, sym("papp")) {
        let op = nth(1, pat);
        if (al_eq(op, sym("+")) ||
            al_eq(op, sym("-")) ||
            al_eq(op, sym("*")) ||
            al_truthy(&(xao_ls_fix_op_p(op)))) {
            xao_ls_unsupported_args(nth(2, pat))
        } else {
            op.to_string()
        }
    } else {
        "?"
    }
}

/// value pool for sampling: index -> integer
pub fn xao_ls_special(k: Val) -> Val {
    let m = al_mod(k, 12);
    if (m == 0) {
        0
    } else if (m == 1) {
        1
    } else if (m == 2) {
        -1
    } else if (m == 3) {
        1152921504606846975
    } else if (m == 4) {
        -1152921504606846976
    } else if (m == 5) {
        1152921504606846974
    } else if (m == 6) {
        -1152921504606846975
    } else if (m == 7) {
        2305843009213693952
    } else if (m == 8) {
        4611686018427387904
    } else if (m == 9) {
        2
    } else if (m == 10) {
        -2
    } else {
        1073741824
    }
}

/// Sample a single integer test value spanning small ints, fixnum boundaries, powers of two, and random 61-bit values.
pub fn xao_ls_sample(s2: Val, s3: Val) -> Val {
    let kind = al_mod(al_div(s2, 16), 5);
    let sel = al_mod(al_div(s2, 4096), 4096);
    if (kind == 0) {
        (al_mod(sel, 41) - 20)
    } else if (kind == 1) {
        xao_ls_special(sel)
    } else if (kind == 2) {
        let p = xao_ls_pow2(al_mod(sel, 63));
        let d = (al_mod(al_div(sel, 64), 3) - 1);
        let v = (p + d);
        if (al_mod(al_div(sel, 256), 2) == 0) {
            v
        } else {
            (0 - v)
        }
    } else if (kind == 3) {
        xao_ls_fix_wrap(((s3 * 1073741824) + s2))
    } else {
        (al_mod(sel, 9) - 4)
    }
}

/// Generate a deterministic pseudo-random integer assignment for all pattern variables of a custom law.
pub fn xao_ls_assign(vars: Val, seed: Val, env: Val) -> Val {
    if vars.is_none() {
        env
    } else {
        let s2 = al_mod(((seed * 1103515245) + 12345), 2147483648);
        let s3 = al_mod(((s2 * 1103515245) + 12345), 2147483648);
        let v = xao_ls_sample(s2, s3);
        xao_ls_assign(tail(vars), s3, map_put(env, head(vars), vec![v]))
    }
}

/// Run one differential trial comparing LHS and RHS values of a custom law (1=eq, -1=differ, 0=unevaluable).
pub fn xao_ls_trial(law: Val, i: Val) -> Val {
    let env = xao_ls_assign(xao_law_vars(law), (977 + (i * 7919)), HashMap::new());
    let l = xao_ls_eval(xao_law_lhs(law), env);
    let r = xao_ls_eval(xao_law_rhs(law), env);
    if (l.is_none() || r.is_none()) {
        0
    } else if (tail(l) == tail(r)) {
        1
    } else {
        -1
    }
}

/// returns nil when ok / not checkable, else an error string
pub fn xao_law_sanity_loop(law: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let r = xao_ls_trial(law, i);
        if (r == -1) {
            concat("custom law ", xao_law_name(law).to_string(), " rejected: its two sides differ on an integer assignment (randomised differential check)")
        } else if (r == 0) {
            None
        } else {
            xao_law_sanity_loop(law, al_wrap((i + 1)), n)
        }
    }
}

/// Run 512 randomized differential integer trials to reject blatantly unsound custom rewrite laws.
pub fn xao_law_sanity(law: Val) -> Val {
    xao_law_sanity_loop(law, 0, 512)
}

/// stderr note for a law the check cannot evaluate (it stays trusted)
// !caps: (!io !fs)
pub fn xao_law_unchecked_note(law: Val) -> Val {
    let u = {
        let a = xao_ls_unsupported(xao_law_lhs(law));
        if al_truthy(&(a)) {
            a
        } else {
            xao_ls_unsupported(xao_law_rhs(law))
        }
    };
    if u.is_none() {
        None
    } else {
        xao_write_stderr(concat("custom law ", xao_law_name(law).to_string(), ": not checked (uses unsupported operator ", u, "); trusted\n"))
    }
}

/// Parse custom law forms, rejecting built-in name collisions, reserved space-led names (the Wave-T15 literal-get
/// sentinel) and laws failing the differential sanity check.
pub fn xao_parse_law_forms_loop(forms: Vec<Val>, bmap: XaoSymSet, acc: Vec<Vec<Val>>) -> (bool, Val) {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else {
        xao_let_ok(
            law(xao_parse_law_form(head(forms)))(),
            {
                let lname = xao_law_name(law);
                if (al_eq(lname, sym("const-fold")) ||
                    bmap.contains_key(lname) ||
                    al_truthy(&(xao_t15_space_name_p(lname.to_string())))) {
                    cons(None, concat("custom law name collides with built-in law: ", lname.to_string()))
                } else {
                    let bad = xao_law_sanity(law);
                    if bad.is_none() {
                        xao_parse_law_forms_loop(tail(forms), bmap, cons(law, acc))
                    } else {
                        cons(None, bad)
                    }
                }
            }
        )
    }
}

/// Parse and sanity-check a list of custom law forms against the built-in law name table, rejecting improper/dotted lists.
pub fn xao_parse_law_forms(forms: Vec<Val>) -> (bool, Val) {
    let bad = xao_improper_code(forms);
    if (!bad.is_none()) {
        cons(None, concat("invalid law form (improper/dotted list not allowed): ", format_sexp(bad)))
    } else {
        xao_parse_law_forms_loop(forms, xao_builtin_law_names_map(), None)
    }
}

/// Read, parse, and sanity-check a custom --laws file.
// !caps: (!fs-ro !try)
pub fn xao_load_laws_file(path: String) -> (bool, Val) {
    if (!al_truthy(&(xao_mod_file_p(path)))) {
        cons(None, concat("laws file not found: ", path))
    } else {
        let rd = xa_try(
            (|| {
                read_file(path)
            })
        );
        if (!(al_eq(al_at(rd, 0), sym("ok")))) {
            cons(None, concat("cannot read file: ", path))
        } else {
            let pres = xao_parse_lisp(al_at(rd, 1));
            if head(pres).is_none() {
                cons(None, concat("failed to parse laws file ", path, ": ", tail(pres)))
            } else {
                xao_parse_law_forms(tail(pres))
            }
        }
    }
}

/// Emit the name-only view from the same declarations without expanding the law forms.
// macro
pub fn xao_law_suite_names(laws: Val) -> Val {
    if laws.is_none() {
        None
    } else {
        vec![sym("cons"), vec![sym("quote"), head(tail(head(laws)))], vec![sym("xao-law-suite-names"), unquote_splicing(tail(laws))]]
    }
}

/// Preserve the original law construction while deriving the name list from the same declarations.
// macro
pub fn xao_builtin_law_suite(bindings: Val, laws: Val) -> Val {
    vec![sym("progn"), vec![sym("def"), sym("xao-builtin-law-names"), None, vec![sym("xao-law-suite-names"), unquote_splicing(laws)]], vec![sym("def"), sym("xao-builtin-laws"), None, vec![sym("let"), bindings, vec![sym("list"), unquote_splicing(laws)]]]]
}

/// Return true if an operator supports constant folding in the e-graph and proof verifier: fixnum ops only, since the
/// compiler types generic + - * results as `any` and a folded i64 literal could expose a static type error.
pub fn xao_const_fold_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fx+") {
        true
    } else if __xar_case_k == sym("fx-") {
        true
    } else if __xar_case_k == sym("fx*") {
        true
    } else {
        None
    }
}

/// Folding to a boxed literal can change identity through constant pooling.
pub fn xao_fold_fixnum_result(r: Val) -> Val {
    if al_truthy(&(xao_fixnum_fits(r))) {
        cons(true, r)
    } else {
        cons(None, None)
    }
}

/// Evaluate a binary fixnum-op constant fold when both operands are integers and the result fits in a tagged fixnum
/// (generic + - * never fold: see xao-const-fold-op-p).
pub fn xao_eval_const_fold(op: Val, a: Val, b: Val) -> Val {
    if (!(al_truthy(&(xao_int_lit_p(a))) && al_truthy(&(xao_int_lit_p(b))))) {
        cons(None, None)
    } else {
        let __xar_case_k = op;
        if __xar_case_k == sym("fx+") {
            xao_fold_fx_bin(_plus_, a, b)
        } else if __xar_case_k == sym("fx-") {
            xao_fold_fx_bin(_wild, a, b)
        } else if __xar_case_k == sym("fx*") {
            xao_fold_fx_bin(_star_, a, b)
        } else {
            cons(None, None)
        }
    }
}

/// Generic + - * fold for the root exception and proof emission only (the compiler types generic arithmetic as `any`,
/// so a folded fixnum literal is safe only where the declared return type is i64).
pub fn xao_eval_generic_fold(op: Val, a: Val, b: Val) -> Val {
    if (!(al_truthy(&(xao_int_lit_p(a))) && al_truthy(&(xao_int_lit_p(b))))) {
        cons(None, None)
    } else {
        let __xar_case_k = op;
        if __xar_case_k == sym("+") {
            xao_fold_fixnum_result((a + b))
        } else if __xar_case_k == sym("-") {
            xao_fold_fixnum_result((a - b))
        } else if __xar_case_k == sym("*") {
            xao_fold_fixnum_result((a * b))
        } else {
            cons(None, None)
        }
    }
}

/// Match a list of compiled patterns pointwise against a list of S-expression arguments.
pub fn xao_match_sexp_list(pats: Val, exprs: Val, env: Val) -> Val {
    if (pats.is_none() && exprs.is_none()) {
        cons(true, env)
    } else if (pats.is_none() || exprs.is_none()) {
        None
    } else {
        let r1 = xao_match_sexp(head(pats), head(exprs), env);
        if r1.is_none() {
            None
        } else {
            xao_match_sexp_list(tail(pats), tail(exprs), tail(r1))
        }
    }
}

/// Match a compiled law pattern against a concrete S-expression for zero-trust proof step verification.
pub fn xao_match_sexp(pat: Val, expr: Val, env: Val) -> Val {
    let tag = head(pat);
    if al_eq(tag, sym("pvar")) {
        let v = tail(pat);
        if env.contains_key(v) {
            if (env.get(v) == expr) {
                cons(true, env)
            } else {
                None
            }
        } else {
            cons(true, map_put(env, v, expr))
        }
    } else if al_eq(tag, sym("plit")) {
        if (tail(pat) == expr) {
            cons(true, env)
        } else {
            None
        }
    } else if al_eq(tag, sym("papp")) {
        if (pairp(expr) &&
            symbolp(head(expr)) &&
            al_eq(head(expr), nth(1, pat)) &&
            al_truthy(&(xao_proper_list_p(tail(expr))))) {
            xao_match_sexp_list(nth(2, pat), tail(expr), env)
        } else {
            None
        }
    } else {
        None
    }
}

/// Instantiate a list of compiled argument patterns under a matched substitution environment.
pub fn xao_subst_sexp_list(pats: Val, env: Val, acc: Val) -> Val {
    if pats.is_none() {
        cons(true, reverse(acc))
    } else {
        xao_let_ok(
            (v(xao_subst_sexp(head(pats), env)))(),
            xao_subst_sexp_list(tail(pats), env, cons(v, acc))
        )
    }
}

/// Instantiate a compiled RHS pattern under a matched substitution environment to check a proof step.
pub fn xao_subst_sexp(pat: Val, env: Val) -> Val {
    let tag = head(pat);
    if al_eq(tag, sym("pvar")) {
        let v = tail(pat);
        if env.contains_key(v) {
            cons(true, env.get(v))
        } else {
            cons(None, None)
        }
    } else if al_eq(tag, sym("plit")) {
        cons(true, tail(pat))
    } else if al_eq(tag, sym("papp")) {
        xao_let_ok(
            (args(xao_subst_sexp_list(nth(2, pat), env, None)))(),
            cons(true, cons(nth(1, pat), args))
        )
    } else {
        cons(None, None)
    }
}

/// Return true if an expression is an exact integer literal (excluding f64 floats).
pub fn xao_int_lit_p(expr: Val) -> Val {
    (numberp(expr) && (!f64p(expr)))
}

/// Return true if a variable is statically known to hold a 61-bit fixnum.
pub fn xao_var_is_fix_p(s: Symbol, int_vars: XaoSymAnyMap) -> bool {
    let k = al_map_get_or(int_vars, s, None);
    (al_eq(k, sym("fix")) || al_eq(k, true))
}

/// Return true if a variable is statically known to hold an exact integer (fixnum, BigInt, or a declared `int`).
pub fn xao_var_is_int_p(s: Symbol, int_vars: XaoSymAnyMap) -> bool {
    let k = al_map_get_or(int_vars, s, None);
    (
        al_eq(k, sym("int")) ||
        (al_eq(k, sym("fix")) || (al_eq(k, sym("exact-int")) || al_eq(k, true)))
    )
}

/// Return true if a symbol carries a fail-closed `int`/`num` fact: a binder of declared static type `int` or `num`,
/// or the name of a callee or field accessor whose declared result type is one of them. An exact integer carries no
/// fix61 range and a `num` may be a float, so no fixnum-only rewrite may observe either.
pub fn xao_var_is_nonfix_typed_p(s: Symbol, int_vars: XaoSymAnyMap) -> bool {
    let k = al_map_get_or(int_vars, s, None);
    (
        al_eq(k, sym("exact-int")) ||
        (al_eq(k, sym("num")) || (al_eq(k, sym("ret-exact-int")) || al_eq(k, sym("ret-num"))))
    )
}

/// Return true if a symbol carries a `num` fact, as a binder of declared type `num` or as the name of a callee or
/// field accessor whose declared result type is `num`.
pub fn xao_var_is_num_typed_p(s: Symbol, int_vars: XaoSymAnyMap) -> bool {
    let k = al_map_get_or(int_vars, s, None);
    (al_eq(k, sym("num")) || al_eq(k, sym("ret-num")))
}

/// Return true if a variable is statically known to hold a proper list.
pub fn xao_var_is_list_p(s: Symbol, int_vars: XaoSymAnyMap) -> bool {
    xao_ivk_list_p(al_map_get_or(int_vars, s, None))
}

/// Return the final element of a non-empty proper list.
pub fn xao_last_elem<A>(xs: Vec<A>) -> A {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xao_last_elem(tail(xs))
    }
}

/// Return true if an operator is one of the 61-bit fixnum arithmetic or bitwise ops.
pub fn xao_fix_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fx+") {
        true
    } else if __xar_case_k == sym("fx-") {
        true
    } else if __xar_case_k == sym("fx*") {
        true
    } else if __xar_case_k == sym("fxand") {
        true
    } else if __xar_case_k == sym("fxor") {
        true
    } else if __xar_case_k == sym("fxxor") {
        true
    } else if __xar_case_k == sym("fxshl") {
        true
    } else if __xar_case_k == sym("fxshr") {
        true
    } else {
        None
    }
}

/// Return true if a unary operator always returns an integer when it does not trap.
pub fn xao_int_ret1_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("len") {
        true
    } else if __xar_case_k == sym("length") {
        true
    } else if __xar_case_k == sym("string-length") {
        true
    } else if __xar_case_k == sym("vec-len") {
        true
    } else if __xar_case_k == sym("map-len") {
        true
    } else if __xar_case_k == sym("char-code") {
        true
    } else {
        None
    }
}

/// Verify that every argument expression produces an exact integer result.
pub fn xao_int_expr_list_p(args: Val, shadow: Val, int_vars: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xao_int_result_p(head(args), shadow, int_vars))) {
        xao_int_expr_list_p(tail(args), shadow, int_vars)
    } else {
        None
    }
}

/// Conservatively prove that an expression evaluates to an exact integer whenever it does not trap.
pub fn xao_int_result_p(expr: Val, shadow: Val, int_vars: Val) -> Val {
    if al_truthy(&(xao_int_lit_p(expr))) {
        true
    } else if symbolp(expr) {
        xao_var_is_int_p(expr, int_vars)
    } else if (pairp(expr) && symbolp(head(expr)) && al_truthy(&(xao_proper_list_p(expr)))) {
        let op = head(expr);
        let alen = xao_proper_list_len(tail(expr));
        if shadow.contains_key(op) {
            None
        } else if al_truthy(&(xao_fix_op_p(op))) {
            ((alen == 2) || (al_eq(op, sym("fx-")) && (alen == 1)))
        } else if al_truthy(&(xao_int_ret1_op_p(op))) {
            (alen == 1)
        } else if (al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*"))) {
            if ((alen == 2) || (al_eq(op, sym("-")) && (alen == 1))) {
                xao_int_expr_list_p(tail(expr), shadow, int_vars)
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

/// Conservatively prove that an expression evaluates to a 61-bit fixnum (safe for eq identity preservation).
pub fn xao_fix_result_p(expr: Val, shadow: Val, int_vars: Val) -> Val {
    if al_truthy(&(xao_int_lit_p(expr))) {
        xao_fixnum_fits(expr)
    } else if symbolp(expr) {
        xao_var_is_fix_p(expr, int_vars)
    } else if (pairp(expr) && symbolp(head(expr)) && al_truthy(&(xao_proper_list_p(expr)))) {
        let op = head(expr);
        let alen = xao_proper_list_len(tail(expr));
        if (!shadow.contains_key(op)) {
            if al_truthy(&(xao_fix_op_p(op))) {
                ((alen == 2) || (al_eq(op, sym("fx-")) && (alen == 1)))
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

/// Verify that every expression in a list is both total (trap-free) and produces a 61-bit fixnum.
pub fn xao_total_fix_list_p(args: Val, shadow: Val, int_vars: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xao_total_fix_p(head(args), shadow, int_vars))) {
        xao_total_fix_list_p(tail(args), shadow, int_vars)
    } else {
        None
    }
}

/// Prove that an expression evaluates without trapping to a 61-bit fixnum.
pub fn xao_total_fix_p(expr: Val, shadow: Val, int_vars: Val) -> Val {
    if al_truthy(&(xao_int_lit_p(expr))) {
        xao_fixnum_fits(expr)
    } else if symbolp(expr) {
        xao_var_is_fix_p(expr, int_vars)
    } else if (pairp(expr) && symbolp(head(expr)) && al_truthy(&(xao_proper_list_p(expr)))) {
        let op = head(expr);
        let args = tail(expr);
        if (shadow.contains_key(op) || (!al_truthy(&(xao_fix_op_p(op))))) {
            None
        } else {
            let alen = xao_proper_list_len(args);
            if ((alen == 2) || (al_eq(op, sym("fx-")) && (alen == 1))) {
                xao_total_fix_list_p(args, shadow, int_vars)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Verify that every expression in a list is both total (trap-free) and produces an exact integer.
pub fn xao_total_int_list_p(args: Val, shadow: Val, int_vars: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xao_total_int_p(head(args), shadow, int_vars))) {
        xao_total_int_list_p(tail(args), shadow, int_vars)
    } else {
        None
    }
}

/// Prove that an expression evaluates without trapping to an exact integer.
pub fn xao_total_int_p(expr: Val, shadow: Val, int_vars: Val) -> Val {
    if al_truthy(&(xao_int_lit_p(expr))) {
        true
    } else if symbolp(expr) {
        xao_var_is_int_p(expr, int_vars)
    } else if (pairp(expr) && symbolp(head(expr)) && al_truthy(&(xao_proper_list_p(expr)))) {
        let op = head(expr);
        let args = tail(expr);
        if shadow.contains_key(op) {
            None
        } else if (al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*"))) {
            let alen = xao_proper_list_len(args);
            if ((alen == 2) || (al_eq(op, sym("-")) && (alen == 1))) {
                xao_total_int_list_p(args, shadow, int_vars)
            } else {
                None
            }
        } else if al_truthy(&(xao_fix_op_p(op))) {
            let alen = xao_proper_list_len(args);
            if ((alen == 2) || (al_eq(op, sym("fx-")) && (alen == 1))) {
                xao_total_fix_list_p(args, shadow, int_vars)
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

/// Conservatively prove that an expression produces a proper list whenever it does not trap.
pub fn xao_list_result_p(expr: Val, shadow: Val, int_vars: Val) -> Val {
    if expr.is_none() {
        (!shadow.contains_key(sym("__xa_nil_sym")))
    } else if symbolp(expr) {
        xao_var_is_list_p(expr, int_vars)
    } else if (pairp(expr) && symbolp(head(expr)) && al_truthy(&(xao_proper_list_p(expr)))) {
        let op = head(expr);
        if al_eq(op, sym("quote")) {
            if al_truthy(&(xao_list_len_eq(expr, 2))) {
                xao_proper_list_p(head(tail(expr)))
            } else {
                None
            }
        } else if shadow.contains_key(op) {
            None
        } else if al_eq(op, sym("list")) {
            true
        } else if al_eq(op, sym("reverse")) {
            xao_list_len_eq(tail(expr), 1)
        } else if al_eq(op, sym("cons")) {
            if al_truthy(&(xao_list_len_eq(tail(expr), 2))) {
                xao_list_result_p(nth(2, expr), shadow, int_vars)
            } else {
                None
            }
        } else if al_eq(op, sym("append")) {
            let args = tail(expr);
            if args.is_none() {
                true
            } else {
                xao_list_result_p(xao_last_elem(args), shadow, int_vars)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true if a unary type/boolean predicate never traps on any Alien value.
pub fn xao_total_pred1_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("not") {
        true
    } else if __xar_case_k == sym("null") {
        true
    } else if __xar_case_k == sym("pairp") {
        true
    } else if __xar_case_k == sym("numberp") {
        true
    } else if __xar_case_k == sym("stringp") {
        true
    } else if __xar_case_k == sym("symbolp") {
        true
    } else if __xar_case_k == sym("vecp") {
        true
    } else if __xar_case_k == sym("mapp") {
        true
    } else if __xar_case_k == sym("pidp") {
        true
    } else if __xar_case_k == sym("f64p") {
        true
    } else if __xar_case_k == sym("f32-vecp") {
        true
    } else if __xar_case_k == sym("f64-vecp") {
        true
    } else if __xar_case_k == sym("i32-vecp") {
        true
    } else if __xar_case_k == sym("u8-vecp") {
        true
    } else {
        None
    }
}

/// Return true if an operator is a binary exact-integer comparison (<, >, <=, >=, =).
pub fn xao_total_cmp_int_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("<") {
        true
    } else if __xar_case_k == sym(">") {
        true
    } else if __xar_case_k == sym("<=") {
        true
    } else if __xar_case_k == sym(">=") {
        true
    } else if __xar_case_k == sym("=") {
        true
    } else {
        None
    }
}

/// Return true if an operator is a binary fixnum comparison (fx<, fx>, fx<=, fx>=, fx=).
pub fn xao_total_cmp_fix_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fx<") {
        true
    } else if __xar_case_k == sym("fx>") {
        true
    } else if __xar_case_k == sym("fx<=") {
        true
    } else if __xar_case_k == sym("fx>=") {
        true
    } else if __xar_case_k == sym("fx=") {
        true
    } else {
        None
    }
}

/// Verify that every expression in a list is guaranteed not to trap under type/effect context `tctx`.
pub fn xao_total_expr_list_ctx_p(args: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xao_total_expr_ctx_p(head(args), shadow, int_vars, tctx))) {
        xao_total_expr_list_ctx_p(tail(args), shadow, int_vars, tctx)
    } else {
        None
    }
}

/// Conservatively prove that an expression terminates without trapping and references only in-scope variables under `tctx`.
pub fn xao_total_expr_ctx_p(expr: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    if (!pairp(expr)) {
        if (symbolp(expr) && (!(al_eq(expr, true))) && (!expr.is_none())) {
            let ivk = al_map_get_or(int_vars, expr, None);
            (
                al_eq(al_map_get_or(shadow, expr, None), true) ||
                ((!ivk.is_none()) && (!al_truthy(&(xao_ivk_non_int_p(ivk)))))
            )
        } else {
            true
        }
    } else if (!(symbolp(head(expr)) && al_truthy(&(xao_proper_list_p(expr))))) {
        None
    } else {
        let op = head(expr);
        let args = tail(expr);
        if al_eq(op, sym("quote")) {
            xao_list_len_eq(args, 1)
        } else if al_eq(op, sym("if")) {
            let alen = xao_proper_list_len(args);
            if ((alen == 2) || (alen == 3)) {
                xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx)
            } else {
                None
            }
        } else if (al_eq(op, sym("and")) || al_eq(op, sym("or")) || al_eq(op, sym("progn"))) {
            xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx)
        } else if shadow.contains_key(op) {
            None
        } else {
            let alen = xao_proper_list_len(args);
            if al_truthy(&(xao_total_pred1_op_p(op))) {
                (if (alen == 1) { xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx) } else { None })
            } else if (al_eq(op, sym("eq")) || al_eq(op, sym("cons")) || al_eq(op, sym("append"))) {
                (if (alen == 2) { xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx) } else { None })
            } else if al_eq(op, sym("reverse")) {
                (if (alen == 1) { xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx) } else { None })
            } else if (al_eq(op, sym("list")) || al_eq(op, sym("vec"))) {
                xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx)
            } else if (al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*"))) {
                if ((alen == 2) || (al_eq(op, sym("-")) && (alen == 1))) {
                    xao_total_int_list_p(args, shadow, int_vars)
                } else {
                    None
                }
            } else if al_truthy(&(xao_total_cmp_int_op_p(op))) {
                (if (alen == 2) { xao_total_int_list_p(args, shadow, int_vars) } else { None })
            } else if al_truthy(&(xao_fix_op_p(op))) {
                if ((alen == 2) || (al_eq(op, sym("fx-")) && (alen == 1))) {
                    xao_total_fix_list_p(args, shadow, int_vars)
                } else {
                    None
                }
            } else if al_truthy(&(xao_total_cmp_fix_op_p(op))) {
                (if (alen == 2) { xao_total_fix_list_p(args, shadow, int_vars) } else { None })
            } else {
                None
            }
        }
    }
}

/// Conservatively prove that an expression terminates without trapping and references only in-scope variables (default empty type context).
pub fn xao_total_expr_p(expr: Val, shadow: Val, int_vars: Val) -> Val {
    xao_total_expr_ctx_p(expr, shadow, int_vars, None)
}

/// Dispatch a law's type/totality guard kind under type/effect context `tctx`.
pub fn xao_expr_satisfies_req_ctx_p(e: Val, kind: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    if al_eq(kind, sym("int")) {
        xao_int_result_p(e, shadow, int_vars)
    } else if al_eq(kind, sym("fix")) {
        xao_fix_result_p(e, shadow, int_vars)
    } else if al_eq(kind, sym("total-int")) {
        xao_total_int_p(e, shadow, int_vars)
    } else if al_eq(kind, sym("total-fix")) {
        xao_total_fix_p(e, shadow, int_vars)
    } else if al_eq(kind, sym("list")) {
        xao_list_result_p(e, shadow, int_vars)
    } else if al_eq(kind, sym("total")) {
        xao_total_expr_ctx_p(e, shadow, int_vars, tctx)
    } else {
        None
    }
}

/// Dispatch a law's type/totality guard kind (int, fix, total-int, total-fix, list, total) on an expression.
pub fn xao_expr_satisfies_req_p(e: Val, kind: Val, shadow: Val, int_vars: Val) -> Val {
    xao_expr_satisfies_req_ctx_p(e, kind, shadow, int_vars, None)
}

/// Return true if any pattern in a list references a lexically shadowed operator or literal symbol.
pub fn xao_pat_uses_shadow_list_p(pats: Val, shadow: Val) -> Val {
    if pats.is_none() {
        None
    } else if al_truthy(&(xao_pat_uses_shadow_p(head(pats), shadow))) {
        true
    } else {
        xao_pat_uses_shadow_list_p(tail(pats), shadow)
    }
}

/// Check whether a compiled law pattern mentions any shadowed operator, t, or nil binding.
pub fn xao_pat_uses_shadow_p(pat: Val, shadow: Val) -> Val {
    if (shadow.is_none() || (shadow.len() == 0)) {
        None
    } else {
        let tag = head(pat);
        if al_eq(tag, sym("papp")) {
            if shadow.contains_key(nth(1, pat)) {
                true
            } else {
                xao_pat_uses_shadow_list_p(nth(2, pat), shadow)
            }
        } else if al_eq(tag, sym("plit")) {
            let v = tail(pat);
            if v.is_none() {
                shadow.contains_key(sym("__xa_nil_sym"))
            } else if symbolp(v) {
                shadow.contains_key(v)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Verify that every matched variable requiring purity bound a pure expression under type/effect context `tctx`.
pub fn xao_check_env_pure_ctx(pvars: Val, env: Val, impure_fns: Val, shadow: Val, tctx: Val) -> Val {
    if pvars.is_none() {
        true
    } else {
        let v = head(pvars);
        if (!env.contains_key(v)) {
            None
        } else if al_truthy(&(xao_pure_expr_sh_ctx_p(env.get(v), shadow, impure_fns, tctx))) {
            xao_check_env_pure_ctx(tail(pvars), env, impure_fns, shadow, tctx)
        } else {
            None
        }
    }
}

/// Verify that every matched variable requiring purity bound a pure expression.
pub fn xao_check_env_pure(pvars: Val, env: Val, impure_fns: Val, shadow: Val) -> Val {
    xao_check_env_pure_ctx(pvars, env, impure_fns, shadow, None)
}

/// Verify that every matched variable satisfies its law's type and totality guard requirements under `tctx`.
pub fn xao_check_env_reqs_ctx(reqs: Val, env: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    if reqs.is_none() {
        true
    } else {
        let rq = head(reqs);
        let v = head(rq);
        let kind = tail(rq);
        if (!env.contains_key(v)) {
            None
        } else if al_truthy(&(xao_expr_satisfies_req_ctx_p(env.get(v), kind, shadow, int_vars, tctx))) {
            xao_check_env_reqs_ctx(tail(reqs), env, shadow, int_vars, tctx)
        } else {
            None
        }
    }
}

/// Verify that every matched variable satisfies its law's type and totality guard requirements.
pub fn xao_check_env_reqs(reqs: Val, env: Val, shadow: Val, int_vars: Val) -> Val {
    xao_check_env_reqs_ctx(reqs, env, shadow, int_vars, None)
}

/// Built-in laws whose result is statically narrower than the redex: the compiler types and/or forms, car/cdr of a
/// cons, (append nil x) and generic + - * results as `any`, while the result is a typed variable or literal, so the
/// rewrite could expose a static type error in typed or dead code.
pub fn xao_type_narrowing_law_p(rname: Val) -> bool {
    (
        al_eq(rname, sym("and-true")) ||
        (
            al_eq(rname, sym("and-false")) ||
            (
                al_eq(rname, sym("or-false")) ||
                (
                    al_eq(rname, sym("or-true")) ||
                    (
                        al_eq(rname, sym("append-nil-l")) ||
                        (
                            al_eq(rname, sym("car-cons")) ||
                            (
                                al_eq(rname, sym("cdr-cons")) ||
                                (
                                    al_eq(rname, sym("add-zero-r")) ||
                                    (
                                        al_eq(rname, sym("add-zero-l")) ||
                                        (
                                            al_eq(rname, sym("sub-zero-r")) ||
                                            (
                                                al_eq(rname, sym("sub-self")) ||
                                                (
                                                    al_eq(rname, sym("mul-one-r")) ||
                                                    (
                                                        al_eq(rname, sym("mul-one-l")) ||
                                                        (
                                                            al_eq(rname, sym("mul-zero-r")) ||
                                                            (
                                                                al_eq(rname, sym("mul-zero-l")) ||
                                                                (al_eq(rname, sym("add-sub-cancel")) || al_eq(rname, sym("sub-add-cancel")))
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

/// Static class the compiler certainly gives an if branch: fixnum literals, fixnum-kind variables (i64/int/fixnum
/// parameters, fixnum lets) and fixnum/length ops are i64, other literals have their own class; nil means unknown.
pub fn xao_branch_class(e: Val, shadow: Val, int_vars: XaoSymAnyMap) -> Val {
    if al_truthy(&(xao_int_lit_p(e))) {
        if al_truthy(&(xao_fixnum_fits(e))) {
            sym("i64")
        } else {
            sym("bigint")
        }
    } else if symbolp(e) {
        if al_eq(al_map_get_or(int_vars, e, None), sym("fix")) {
            sym("i64")
        } else {
            None
        }
    } else if numberp(e) {
        sym("f64")
    } else if stringp(e) {
        sym("str")
    } else if al_truthy(&(xao_fl_form_p(e))) {
        sym("f64")
    } else if (!(pairp(e) && symbolp(head(e)) && al_truthy(&(xao_proper_list_p(e))))) {
        None
    } else if al_eq(head(e), sym("quote")) {
        if (al_truthy(&(xao_list_len_eq(e, 2))) && symbolp(head(tail(e))) && (!head(tail(e)).is_none())) {
            sym("sym")
        } else {
            None
        }
    } else if shadow.contains_key(head(e)) {
        None
    } else if al_truthy(&(xao_fix_op_p(head(e)))) {
        if (al_truthy(&(xao_list_len_eq(e, 3))) ||
            (al_eq(head(e), sym("fx-")) && al_truthy(&(xao_list_len_eq(e, 2))))) {
            sym("i64")
        } else {
            None
        }
    } else if al_truthy(&(xao_int_ret1_op_p(head(e)))) {
        if al_truthy(&(xao_list_len_eq(e, 2))) {
            sym("i64")
        } else {
            None
        }
    } else {
        None
    }
}

/// An if-true/if-false rewrite keeps the static type only when both branches are equal or share a certain class
/// (the compiler types (if t a b) as the join of both branches, `any` when they differ).
pub fn xao_if_branches_same_class_p(a: Val, b: Val, shadow: Val, int_vars: XaoSymAnyMap) -> bool {
    if (a == b) {
        true
    } else {
        {
            let ca = xao_branch_class(a, shadow, int_vars);
            ((!ca.is_none()) && al_eq(ca, xao_branch_class(b, shadow, int_vars)))
        }
    }
}

/// Literal, quoted symbol or fixnum variable: statically valid and bound, so dropping it never hides an unbound name
/// or a bad call that made the original fail to compile.
pub fn xao_trivial_term_p(e: Val, shadow: Val, int_vars: XaoSymAnyMap) -> bool {
    if (!((xao_branch_class(e, shadow, int_vars)).is_none())) {
        (if (!pairp(e)) { true } else { al_or(xao_fl_form_p(e), || al_eq(head(e), sym("quote"))) })
    } else {
        None
    }
}

/// if-true/if-false: the kept and dropped branches must share a certain class (the compiler joins them) and the dropped
/// branch must be trivial, or both branches equal.
pub fn xao_if_drop_ok_p(kept: Val, dropped: Val, shadow: Val, int_vars: XaoSymAnyMap) -> bool {
    if (kept == dropped) {
        true
    } else {
        if al_truthy(&(xao_trivial_term_p(dropped, shadow, int_vars))) {
            xao_if_branches_same_class_p(kept, dropped, shadow, int_vars)
        } else {
            None
        }
    }
}

/// Root exception: at the root of a def body declaring a plain return type of class k, a narrowing rewrite whose result
/// certainly has class k passes the return check, and callers only see the declaration; car/cdr-cons drop trivially.
pub fn xao_root_narrow_ok_p(rname: Val, env: Val, res: Val, shadow: Val, int_vars: XaoSymAnyMap, k: Val) -> bool {
    if (!k.is_none()) {
        if al_eq(xao_branch_class(res, shadow, int_vars), k) {
            (if al_eq(rname, sym("car-cons")) { if env.contains_key(sym("b")) {
                xao_trivial_term_p(env.get(sym("b")), shadow, int_vars)
            } else {
                None
            } } else { (if al_eq(rname, sym("cdr-cons")) { if env.contains_key(sym("a")) {
                xao_trivial_term_p(env.get(sym("a")), shadow, int_vars)
            } else {
                None
            } } else { true }) })
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true if a built-in rewrite law is an i64/integer-specific algebraic rule.
pub fn xao_i64_law_p(rname: Val) -> bool {
    (
        al_eq(rname, sym("fxmul-2-r")) ||
        (
            al_eq(rname, sym("fxmul-4-r")) ||
            (
                al_eq(rname, sym("fxmul-8-r")) ||
                (
                    al_eq(rname, sym("fxmul-2-l")) ||
                    (
                        al_eq(rname, sym("fxmul-4-l")) ||
                        (
                            al_eq(rname, sym("fxmul-8-l")) ||
                            (
                                al_eq(rname, sym("fxadd-zero-r")) ||
                                (
                                    al_eq(rname, sym("fxadd-zero-l")) ||
                                    (
                                        al_eq(rname, sym("fxsub-zero-r")) ||
                                        (
                                            al_eq(rname, sym("fxsub-self")) ||
                                            (
                                                al_eq(rname, sym("fxadd-sub-cancel")) ||
                                                (
                                                    al_eq(rname, sym("fxsub-add-cancel")) ||
                                                    (
                                                        al_eq(rname, sym("fxmul-one-r")) ||
                                                        (
                                                            al_eq(rname, sym("fxmul-one-l")) ||
                                                            (
                                                                al_eq(rname, sym("fxmul-zero-r")) ||
                                                                (
                                                                    al_eq(rname, sym("fxmul-zero-l")) ||
                                                                    (
                                                                        al_eq(rname, sym("fxand-zero-r")) ||
                                                                        (
                                                                            al_eq(rname, sym("fxand-zero-l")) ||
                                                                            (
                                                                                al_eq(rname, sym("fxor-zero-r")) ||
                                                                                (
                                                                                    al_eq(rname, sym("fxor-zero-l")) ||
                                                                                    (
                                                                                        al_eq(rname, sym("fxxor-zero-r")) ||
                                                                                        (
                                                                                            al_eq(rname, sym("fxxor-zero-l")) ||
                                                                                            (
                                                                                                al_eq(rname, sym("fxxor-self")) ||
                                                                                                (
                                                                                                    al_eq(rname, sym("fxshl-zero")) ||
                                                                                                    (
                                                                                                        al_eq(rname, sym("fxshr-zero")) ||
                                                                                                        (
                                                                                                            al_eq(rname, sym("fxadd-comm")) ||
                                                                                                            (
                                                                                                                al_eq(rname, sym("fxadd-assoc")) ||
                                                                                                                (
                                                                                                                    al_eq(rname, sym("fxmul-comm")) ||
                                                                                                                    (
                                                                                                                        al_eq(rname, sym("fxmul-distrib")) ||
                                                                                                                        (
                                                                                                                            al_eq(rname, sym("add-zero-r")) ||
                                                                                                                            (
                                                                                                                                al_eq(rname, sym("add-zero-l")) ||
                                                                                                                                (
                                                                                                                                    al_eq(rname, sym("sub-zero-r")) ||
                                                                                                                                    (
                                                                                                                                        al_eq(rname, sym("sub-self")) ||
                                                                                                                                        (
                                                                                                                                            al_eq(rname, sym("mul-one-r")) ||
                                                                                                                                            (
                                                                                                                                                al_eq(rname, sym("mul-one-l")) ||
                                                                                                                                                (
                                                                                                                                                    al_eq(rname, sym("mul-zero-r")) ||
                                                                                                                                                    (
                                                                                                                                                        al_eq(rname, sym("mul-zero-l")) ||
                                                                                                                                                        (
                                                                                                                                                            al_eq(rname, sym("add-sub-cancel")) ||
                                                                                                                                                            (
                                                                                                                                                                al_eq(rname, sym("sub-add-cancel")) ||
                                                                                                                                                                (
                                                                                                                                                                    al_eq(rname, sym("add-comm")) ||
                                                                                                                                                                    (
                                                                                                                                                                        al_eq(rname, sym("add-assoc")) ||
                                                                                                                                                                        (al_eq(rname, sym("mul-comm")) || al_eq(rname, sym("mul-distrib")))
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
            )
        )
    )
}

/// Built-in laws that stay sound on a value whose declared static type is exact `int`: the exact ring rewrites over
/// Z and the structural, type-agnostic ones. Every other rewrite, the fixnum-only `fx` family and all custom laws
/// included, fails closed on an `int` or `num` operand instead of assuming 61-bit wrap-or-trap semantics.
pub fn xao_exact_int_safe_law_p(rname: Val) -> bool {
    (
        al_eq(rname, sym("add-comm")) ||
        (
            al_eq(rname, sym("add-assoc")) ||
            (
                al_eq(rname, sym("mul-comm")) ||
                (
                    al_eq(rname, sym("mul-distrib")) ||
                    (
                        al_eq(rname, sym("add-zero-r")) ||
                        (
                            al_eq(rname, sym("add-zero-l")) ||
                            (
                                al_eq(rname, sym("sub-zero-r")) ||
                                (
                                    al_eq(rname, sym("sub-self")) ||
                                    (
                                        al_eq(rname, sym("mul-one-r")) ||
                                        (
                                            al_eq(rname, sym("mul-one-l")) ||
                                            (
                                                al_eq(rname, sym("mul-zero-r")) ||
                                                (
                                                    al_eq(rname, sym("mul-zero-l")) ||
                                                    (
                                                        al_eq(rname, sym("add-sub-cancel")) ||
                                                        (
                                                            al_eq(rname, sym("sub-add-cancel")) ||
                                                            (
                                                                al_eq(rname, sym("if-true")) ||
                                                                (
                                                                    al_eq(rname, sym("if-false")) ||
                                                                    (
                                                                        al_eq(rname, sym("if-same")) ||
                                                                        (
                                                                            al_eq(rname, sym("and-true")) ||
                                                                            (
                                                                                al_eq(rname, sym("and-false")) ||
                                                                                (
                                                                                    al_eq(rname, sym("or-false")) ||
                                                                                    (
                                                                                        al_eq(rname, sym("or-true")) ||
                                                                                        (
                                                                                            al_eq(rname, sym("append-nil-l")) ||
                                                                                            (al_eq(rname, sym("car-cons")) || al_eq(rname, sym("cdr-cons")))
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

/// Unwrap nested `#(ty-in inner-ty inner-al)` scope wrappers so a substituted type argument resolves in its defining alias map.
// local
fn xao_unwrap_ty_env(ty: Val, al: Val) -> Val {
    if (vecp(ty) && (ty.len() == 3) && al_eq(al_at(ty, 0), sym("ty-in"))) {
        xao_unwrap_ty_env(al_at(ty, 1), al_at(ty, 2))
    } else {
        (ty, al)
    }
}

/// Bind every type parameter of a generic ADT/struct declaration to an opaque `#(ty-unknown)` sentinel so
/// declaration type parameters shadow same-named aliases and never trust unchecked generic type arguments.
// local
fn xao_bind_ty_unknown(tparams: Val, acc: Val) -> Val {
    if tparams.is_none() {
        acc
    } else {
        xao_bind_ty_unknown(tail(tparams), map_put(acc, head(tparams), vec![sym("ty-unknown")]))
    }
}

/// Bind generic type parameter names to `(vec 'ty-in arg-ty arg-al)` entries for positional instantiation.
// local
fn xao_bind_ty_subst(tparams: Val, args: Val, arg_al: Val, acc: Val) -> Val {
    if (tparams.is_none() || args.is_none()) {
        acc
    } else {
        xao_bind_ty_subst(tail(tparams), tail(args), arg_al, map_put(acc, head(tparams), vec![sym("ty-in"), head(args), arg_al]))
    }
}

/// Map `xao-subst-ty-vars` over a list of type argument expressions.
// local
fn xao_subst_ty_list(xs: Val, subst: Val, depth: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xao_subst_ty_list(tail(xs), subst, depth, cons(xao_subst_ty_vars(head(xs), subst, depth), acc))
    }
}

/// Substitute generic type parameters in a field or alias body type expression, preserving each argument's defining alias scope.
// local
fn xao_subst_ty_vars(ty: Val, subst: Val, depth: i64) -> Val {
    if (subst.is_none() || (depth >= 24)) {
        ty
    } else if (vecp(ty) &&
        (ty.len() >= 1) &&
        (al_eq(al_at(ty, 0), sym("ty-in")) || al_eq(al_at(ty, 0), sym("ty-unknown")))) {
        ty
    } else {
        let base = xao_decl_type_base(ty, 0);
        if al_truthy(&(xao_non_nil_sym_p(base))) {
            let s = string_downcase(base.to_string());
            if subst.contains_key(s) {
                subst.get(s)
            } else {
                base
            }
        } else if (pairp(base) && al_truthy(&(xao_proper_list_p(base)))) {
            if al_eq(head(base), sym("quote")) {
                base
            } else {
                cons(head(base), xao_subst_ty_list(tail(base), subst, al_wrap((depth + 1)), None))
            }
        } else {
            base
        }
    }
}

/// Resolve a type expression through `#(ty-in ...)` wrappers, Wave-T12 refinements, and `(type ...)` aliases (plain and generic)
/// until reaching a non-alias head, returning `(values resolved-ty resolved-al)` or `(values nil al)` on cycle/overflow.
// local
fn xao_resolve_type_head(ty: Val, al: Val, visiting: Val, depth: i64) -> Val {
    let (ty1, al1) = xao_unwrap_ty_env(ty, al);
    let base = xao_decl_type_base(ty1, 0);
    if (depth >= 24) {
        (None, al1)
    } else if al_truthy(&(xao_non_nil_sym_p(base))) {
        let s = string_downcase(base.to_string());
        if ((!al1.is_none()) && (!visiting.contains_key(s)) && al1.contains_key(s)) {
            let entry = al1.get(s);
            if (vecp(entry) && al_eq(al_at(entry, 0), sym("alias")) && (al_at(entry, 1)).is_none()) {
                let eal = (if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) { al_at(entry, 3) } else { al1 });
                xao_resolve_type_head(al_at(entry, 2), eal, map_put(visiting, s, true), al_wrap((depth + 1)))
            } else {
                (base, al1)
            }
        } else {
            (base, al1)
        }
    } else if (pairp(base) &&
        al_truthy(&(xao_proper_list_p(base))) &&
        al_truthy(&(xao_non_nil_sym_p(head(base))))) {
        let hs = string_downcase(head(base).to_string());
        let args = tail(base);
        if ((!al1.is_none()) && (!visiting.contains_key(hs)) && al1.contains_key(hs)) {
            let entry = al1.get(hs);
            if (vecp(entry) &&
                al_eq(al_at(entry, 0), sym("alias")) &&
                (!((al_at(entry, 1)).is_none())) &&
                (xao_proper_list_len(args) == xao_proper_list_len(al_at(entry, 1)))) {
                let subst = xao_bind_ty_subst(al_at(entry, 1), args, al1, HashMap::new());
                let eal = (if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) { al_at(entry, 3) } else { al1 });
                let inst = xao_subst_ty_vars(al_at(entry, 2), subst, 0);
                xao_resolve_type_head(inst, eal, map_put(visiting, hs, true), al_wrap((depth + 1)))
            } else {
                (base, al1)
            }
        } else {
            (base, al1)
        }
    } else {
        (base, al1)
    }
}

/// Return true if `ty` resolves through refinements and `(type ...)` aliases to the fixnum type `i64`/`fixnum`.
// local
fn xao_type_is_i64_p(ty: Val, al: Val) -> bool {
    let (rty, _ral) = xao_resolve_type_head(ty, al, HashMap::new(), 0);
    xao_i64_type_p(rty)
}

/// True when 1..6 field types all resolve to `i64`: the compiler stores such a monomorphic struct's fields as raw 64-bit
/// integers, so a field read may exceed the fix61 range and must be treated as an exact `int`.
pub fn xao_raw_i64_ftys_p(ftys: Vec<Val>, al: Val) -> bool {
    let n = xao_proper_list_len(ftys);
    (if (n >= 1) { (if (n <= 6) { xao_all_i64_tys_p(ftys, al) } else { None }) } else { None })
}

/// True when every type in the list resolves to `i64`.
// local
fn xao_all_i64_tys_p(ftys: Vec<Val>, al: Val) -> bool {
    if ftys.is_none() {
        true
    } else if al_truthy(&(xao_type_is_i64_p(head(ftys), al))) {
        xao_all_i64_tys_p(tail(ftys), al)
    } else {
        None
    }
}

/// One `int` type per field, the binder typing of a raw all-`i64` struct.
// local
fn xao_int_ftys(ftys: Vec<Val>, acc: Val) -> Vec<Val> {
    if ftys.is_none() {
        acc
    } else {
        xao_int_ftys(tail(ftys), cons(sym("int"), acc))
    }
}

/// Recognize built-in non-exact-int, non-num primitive and container type names that cannot hold a BigInt directly.
// local
fn xao_known_non_num_prim_p(s: String) -> bool {
    if (s == "str") {
        true
    } else {
        if (s == "string") {
            true
        } else {
            if (s == "bool") {
                true
            } else {
                if (s == "boolean") {
                    true
                } else {
                    if (s == "sym") {
                        true
                    } else {
                        if (s == "symbol") {
                            true
                        } else {
                            if (s == "f64") {
                                true
                            } else {
                                if (s == "float") {
                                    true
                                } else {
                                    if (s == "pid") {
                                        true
                                    } else {
                                        if (s == "slice") {
                                            true
                                        } else {
                                            if (s == "nil") {
                                                true
                                            } else {
                                                if (s == "fn") {
                                                    true
                                                } else {
                                                    if (s == "function") {
                                                        true
                                                    } else {
                                                        if (s == "vec") {
                                                            true
                                                        } else {
                                                            if (s == "!vec") {
                                                                true
                                                            } else {
                                                                if (s == "list") {
                                                                    true
                                                                } else {
                                                                    if (s == "pvec") {
                                                                        true
                                                                    } else {
                                                                        if (s == "map") {
                                                                            true
                                                                        } else {
                                                                            if (s == "!map") {
                                                                                true
                                                                            } else {
                                                                                if (s == "pair") {
                                                                                    true
                                                                                } else {
                                                                                    if (s == "tuple") {
                                                                                        true
                                                                                    } else {
                                                                                        if (s == "future") {
                                                                                            true
                                                                                        } else {
                                                                                            al_or(xao_typed_vec_ctor_p(s), || xao_uniq_typed_vec_ctor_p(s))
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

/// Scan members of an `(or ...)` union type for `int`/`num`/unknown taint, returning `'num`, `'exact-int`, or nil.
// local
fn xao_union_taint_loop(ms: Val, al: Val, visiting: Val, depth: i64, has_exact: bool, has_other: bool) -> Val {
    if ms.is_none() {
        if (!al_truthy(&(has_exact))) {
            None
        } else if al_truthy(&(has_other)) {
            sym("num")
        } else {
            sym("exact-int")
        }
    } else {
        let m = head(ms);
        let tk = xao_type_taint_kind(m, al, visiting, depth);
        if al_eq(tk, sym("num")) {
            sym("num")
        } else if al_eq(tk, sym("exact-int")) {
            xao_union_taint_loop(tail(ms), al, visiting, depth, true, has_other)
        } else {
            xao_union_taint_loop(tail(ms), al, visiting, depth, has_exact, (if al_truthy(&(has_other)) { has_other } else { (!(al_truthy(&(xao_type_is_i64_p(m, al))))) }))
        }
    }
}

/// Classify a type expression for fail-closed match-binder taint: `'exact-int` for `int`/`integer`, `'num` for `num`/`number`,
/// `any`, uninstantiated type params, or unknown/cyclic types, and nil only for proven fixnum or non-numeric types.
// local
fn xao_type_taint_kind(ty: Val, al: Val, visiting: Val, depth: i64) -> Val {
    let (ty1, al1) = xao_unwrap_ty_env(ty, al);
    let base = xao_decl_type_base(ty1, 0);
    if base.is_none() {
        None
    } else if (depth >= 24) {
        sym("num")
    } else if al_truthy(&(xao_non_nil_sym_p(base))) {
        let s = string_downcase(base.to_string());
        if al_truthy(&(xao_exact_int_type_p(base))) {
            sym("exact-int")
        } else if al_truthy(&(xao_num_type_p(base))) {
            sym("num")
        } else if al_truthy(&(xao_i64_type_p(base))) {
            None
        } else if ((s == "any") || (s == "val")) {
            sym("num")
        } else if al_truthy(&(xao_known_non_num_prim_p(s))) {
            None
        } else if ((!al1.is_none()) && al1.contains_key(s)) {
            if visiting.contains_key(s) {
                sym("num")
            } else {
                let entry = al1.get(s);
                if (vecp(entry) && al_eq(al_at(entry, 0), sym("alias")) && (al_at(entry, 1)).is_none()) {
                    let eal = (if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) { al_at(entry, 3) } else { al1 });
                    xao_type_taint_kind(al_at(entry, 2), eal, map_put(visiting, s, true), al_wrap((depth + 1)))
                } else if (vecp(entry) && al_eq(al_at(entry, 0), sym("nominal"))) {
                    None
                } else {
                    sym("num")
                }
            }
        } else {
            sym("num")
        }
    } else if (pairp(base) &&
        al_truthy(&(xao_proper_list_p(base))) &&
        al_truthy(&(xao_non_nil_sym_p(head(base))))) {
        let hs = string_downcase(head(base).to_string());
        let args = tail(base);
        if (hs == "quote") {
            None
        } else if (hs == "?") {
            if (al_truthy(&(xao_list_len_eq(args, 1))) &&
                (xao_type_taint_kind(head(args), al1, visiting, al_wrap((depth + 1)))).is_none()) {
                None
            } else {
                sym("num")
            }
        } else if (hs == "or") {
            if args.is_none() {
                sym("num")
            } else {
                xao_union_taint_loop(args, al1, visiting, al_wrap((depth + 1)), None, None)
            }
        } else if al_truthy(&(xao_known_non_num_prim_p(hs))) {
            None
        } else if ((!al1.is_none()) && al1.contains_key(hs)) {
            if visiting.contains_key(hs) {
                sym("num")
            } else {
                let entry = al1.get(hs);
                if (vecp(entry) &&
                    al_eq(al_at(entry, 0), sym("alias")) &&
                    (!((al_at(entry, 1)).is_none())) &&
                    (xao_proper_list_len(args) == xao_proper_list_len(al_at(entry, 1)))) {
                    let subst = xao_bind_ty_subst(al_at(entry, 1), args, al1, HashMap::new());
                    let eal = (if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) { al_at(entry, 3) } else { al1 });
                    let inst = xao_subst_ty_vars(al_at(entry, 2), subst, 0);
                    xao_type_taint_kind(inst, eal, map_put(visiting, hs, true), al_wrap((depth + 1)))
                } else if (vecp(entry) && al_eq(al_at(entry, 0), sym("nominal"))) {
                    None
                } else {
                    sym("num")
                }
            }
        } else {
            sym("num")
        }
    } else {
        sym("num")
    }
}

/// Infer the declared static type and its alias scope for a match scrutinee expression when known, else `(values nil aliases)`.
// local
fn xao_expr_static_type(e: Val, shadow: Val, iv: XaoSymAnyMap, aliases: Val) -> Val {
    if al_truthy(&(xao_int_lit_p(e))) {
        ((if al_truthy(&(xao_fixnum_fits(e))) { sym("i64") } else { sym("int") }), aliases)
    } else if symbolp(e) {
        let k = al_map_get_or(iv, e, None);
        if (al_eq(k, sym("fix")) || al_eq(k, true)) {
            (sym("i64"), aliases)
        } else if al_eq(k, sym("exact-int")) {
            (sym("int"), aliases)
        } else if al_eq(k, sym("num")) {
            (sym("num"), aliases)
        } else {
            let te = xao_ivk_type_env(k);
            if (!te.is_none()) {
                (head(te), tail(te))
            } else {
                (None, aliases)
            }
        }
    } else if (al_truthy(&(xao_fix_result_p(e, shadow, iv))) &&
        (!(al_truthy(&(xao_expr_has_nonfix_typed_p(e, iv)))))) {
        (sym("i64"), aliases)
    } else {
        (None, aliases)
    }
}

/// Join two match-binder type-env entries for the same variable (across `or`-pattern alternatives or repeated binders),
/// always preferring the stricter fail-closed taint.
// local
fn xao_pat_join_iv_entry(old: Val, new: Val) -> Val {
    if old.is_none() {
        new
    } else if (al_eq(old, sym("num")) || al_eq(new, sym("num"))) {
        sym("num")
    } else if (al_eq(old, sym("exact-int")) || al_eq(new, sym("exact-int"))) {
        if ((al_eq(old, sym("exact-int")) && (al_eq(new, sym("exact-int")) || al_eq(new, sym("clear")))) ||
            (al_eq(new, sym("exact-int")) && (al_eq(old, sym("exact-int")) || al_eq(old, sym("clear"))))) {
            sym("exact-int")
        } else {
            sym("num")
        }
    } else if (old == new) {
        old
    } else {
        sym("non-int")
    }
}

/// Record a joined type-env entry for a pattern variable symbol in `acc`.
// local
fn xao_pat_acc_put(acc: Val, v: Symbol, ent: Val) -> Val {
    map_put(acc, v, xao_pat_join_iv_entry(al_map_get_or(acc, v, None), ent))
}

/// Fail-closed helper marking every variable bound inside `pat` as `'num`.
// local
fn xao_pat_taint_vars_loop(vs: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        let v = head(vs);
        xao_pat_taint_vars_loop(tail(vs), (if symbolp(v) { xao_pat_acc_put(acc, v, sym("num")) } else { acc }))
    }
}

/// Mark every variable occurring in a subpattern as `'num` when constructor or arity resolution fails.
// local
fn xao_pat_taint_all_vars(pat: Val, acc: Val) -> Val {
    xao_pat_taint_vars_loop(xao_collect_match_subpat_vars(pat, None), acc)
}

/// Mark every variable occurring in a list of subpatterns as `'num`.
// local
fn xao_pat_taint_all_list(pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        xao_pat_taint_all_list(tail(pats), xao_pat_taint_all_vars(head(pats), acc))
    }
}

/// Compute the type-env entry for a bare pattern variable `v` given its expected type, top-level flag, and scrutinee kind.
// local
fn xao_pat_var_entry(exp_ty: Val, exp_al: Val, is_top: bool, scrut_k: Val) -> Val {
    if al_truthy(&(is_top)) {
        if (al_eq(scrut_k, sym("num")) || al_eq(scrut_k, sym("exact-int"))) {
            if exp_ty.is_none() {
                scrut_k
            } else {
                let tk = xao_type_taint_kind(exp_ty, exp_al, HashMap::new(), 0);
                if al_eq(tk, sym("num")) {
                    sym("num")
                } else {
                    scrut_k
                }
            }
        } else if (!exp_ty.is_none()) {
            let tk = xao_type_taint_kind(exp_ty, exp_al, HashMap::new(), 0);
            if (!tk.is_none()) {
                tk
            } else if al_truthy(&(xao_type_is_i64_p(exp_ty, exp_al))) {
                if scrut_k.is_none() {
                    sym("clear")
                } else {
                    sym("non-int")
                }
            } else {
                xao_mk_non_int_iv(exp_ty, exp_al)
            }
        } else {
            if scrut_k.is_none() {
                sym("clear")
            } else {
                scrut_k
            }
        }
    } else if exp_ty.is_none() {
        sym("num")
    } else {
        let tk = xao_type_taint_kind(exp_ty, exp_al, HashMap::new(), 0);
        if (!tk.is_none()) {
            tk
        } else if al_truthy(&(xao_type_is_i64_p(exp_ty, exp_al))) {
            sym("non-int")
        } else {
            xao_mk_non_int_iv(exp_ty, exp_al)
        }
    }
}

/// Walk every alternative of an `or`-pattern under the same expected type and join variable entries across branches.
// local
fn xao_pat_walk_or(alts: Val, exp_ty: Val, exp_al: Val, is_top: bool, scrut_k: Val, ctors: Val, aliases: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        xao_pat_walk_or(tail(alts), exp_ty, exp_al, is_top, scrut_k, ctors, aliases, xao_pat_walk(head(alts), exp_ty, exp_al, is_top, scrut_k, ctors, aliases, acc))
    }
}

/// Walk a list of subpatterns that all share one expected element type (for `list` and homogeneous `vec` patterns).
// local
fn xao_pat_walk_homog(pats: Val, elem_ty: Val, elem_al: Val, ctors: Val, aliases: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        xao_pat_walk_homog(tail(pats), elem_ty, elem_al, ctors, aliases, xao_pat_walk(head(pats), elem_ty, elem_al, None, None, ctors, aliases, acc))
    }
}

/// Walk positional subpatterns against parallel field/tuple type expressions under `subst` and `field-al`.
// local
fn xao_pat_walk_fields(pats: Val, ftys: Val, subst: Val, field_al: Val, ctors: Val, aliases: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        let fty = (if subst.is_none() { head(ftys) } else { xao_subst_ty_vars(head(ftys), subst, 0) });
        xao_pat_walk_fields(tail(pats), tail(ftys), subst, field_al, ctors, aliases, xao_pat_walk(head(pats), fty, field_al, None, None, ctors, aliases, acc))
    }
}

/// Walk a struct or ADT variant constructor pattern `(Ctor p1 ... pn)`: only concrete field types checked by the
/// constructor at runtime can be fixnum-safe; declaration type parameters shadow aliases and map to `#(ty-unknown)`,
/// and a raw all-`i64` struct binds every field as an exact `int` (its 64-bit slots exceed fix61).
// local
fn xao_pat_walk_ctor(hn: String, args: Val, ctors: Val, aliases: Val, acc: Val) -> Val {
    let ci = (if ctors.is_none() { None } else { al_map_get_or(ctors, hn, None) });
    if (ci.is_none() ||
        al_eq(ci, sym("ambiguous")) ||
        (!vecp(ci)) ||
        (!(xao_proper_list_len(args) == xao_proper_list_len(al_at(ci, 2))))) {
        xao_pat_taint_all_list(args, acc)
    } else {
        let tparams = al_at(ci, 1);
        let def_al = al_at(ci, 3);
        let ftys0 = al_at(ci, 2);
        let ftys = if (al_eq(al_at(ci, 4), true) &&
                tparams.is_none() &&
                al_truthy(&(xao_raw_i64_ftys_p(ftys0, def_al)))) {
            xao_int_ftys(ftys0, None)
        } else {
            ftys0
        };
        let subst = (if tparams.is_none() { None } else { xao_bind_ty_unknown(tparams, HashMap::new()) });
        xao_pat_walk_fields(args, ftys, subst, def_al, ctors, aliases, acc)
    }
}

/// Walk a `match` or `recv-match` pattern propagating runtime-checked field types top-down and collecting per-binder entries.
/// List/pair/vec elements are not range-checked at runtime, so `cons`/`list`/`vec` subpatterns walk with unknown element type.
// local
fn xao_pat_walk(pat: Val, exp_ty: Val, exp_al: Val, is_top: bool, scrut_k: Val, ctors: Val, aliases: Val, acc: Val) -> Val {
    if (pat.is_none() ||
        al_eq(pat, true) ||
        numberp(pat) ||
        stringp(pat) ||
        al_truthy(&(xao_fl_form_p(pat)))) {
        acc
    } else if symbolp(pat) {
        let low = string_downcase(pat.to_string());
        if ((low == "_") || (al_truthy(&(is_top)) && (low == "else"))) {
            acc
        } else if ((!ctors.is_none()) &&
            ctors.contains_key(low) &&
            al_truthy(&({
                let ci = ctors.get(low);
                (vecp(ci) && ((al_at(ci, 4)).is_none() && (al_at(ci, 2)).is_none()))
            }))) {
            acc
        } else {
            xao_pat_acc_put(acc, pat, xao_pat_var_entry(exp_ty, exp_al, is_top, scrut_k))
        }
    } else if (!(pairp(pat) && al_truthy(&(xao_proper_list_p(pat))) && symbolp(head(pat)))) {
        xao_pat_taint_all_vars(pat, acc)
    } else {
        let hn = string_downcase(head(pat).to_string());
        let args = tail(pat);
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            acc
        } else if (hn == ":") {
            xao_t18_pat_walk_ty(args, ctors, aliases, acc)
        } else if (hn == "record") {
            xao_t18_pat_walk_rec(args, ctors, aliases, acc)
        } else if (hn == "or") {
            xao_pat_walk_or(args, exp_ty, exp_al, is_top, scrut_k, ctors, aliases, acc)
        } else if (hn == "cons") {
            if (!(al_truthy(&(xao_list_len_eq(args, 2))))) {
                xao_pat_taint_all_list(args, acc)
            } else {
                xao_pat_walk_homog(args, None, None, ctors, aliases, acc)
            }
        } else if ((hn == "list") || (hn == "vec")) {
            xao_pat_walk_homog(args, None, None, ctors, aliases, acc)
        } else {
            xao_pat_walk_ctor(hn, args, ctors, aliases, acc)
        }
    }
}

/// Apply per-variable match-binder entries from `acc` onto `iv` (`'clear` drops any outer fact).
// local
fn xao_apply_pat_entries(ks: Vec<Val>, acc: Val, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    if ks.is_none() {
        iv
    } else {
        let v = head(ks);
        let ent = acc.get(v);
        xao_apply_pat_entries(tail(ks), acc, (if al_eq(ent, sym("clear")) { map_del(iv, v) } else { map_put(iv, v, ent) }))
    }
}

/// Update `iv` for one `match` or `recv-match` clause pattern using declared ADT/struct field types and fail-closed taint.
pub fn xao_match_clause_iv(pat: Val, scrut: Val, scrut_k: Val, shadow: Val, iv: XaoSymAnyMap, tctx: Val) -> XaoSymAnyMap {
    let aliases = xao_tctx_caller_aliases(tctx);
    let ctors = xao_tctx_ctors(tctx);
    let (scrut_ty, scrut_al) = if scrut.is_none() {
    (None, aliases)
} else {
    xao_expr_static_type(scrut, shadow, iv, aliases)
};
    let acc = xao_pat_walk(pat, scrut_ty, scrut_al, true, scrut_k, ctors, aliases, HashMap::new());
    xao_apply_pat_entries(map_keys(acc), acc, iv)
}

/// Push a list of expressions paired with a shared type environment `iv` onto the context-aware taint worklist.
// local
fn xao_taint_push_list(xs: Val, iv: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xao_taint_push_list(tail(xs), iv, cons(cons(head(xs), iv), stk))
    }
}

/// Push vector elements paired with `iv` onto the context-aware taint worklist.
// local
fn xao_taint_push_vec(v: Val, idx: i64, iv: Val, stk: Val) -> Val {
    if (idx < 0) {
        stk
    } else {
        xao_taint_push_vec(v, al_wrap((idx - 1)), iv, cons(cons(al_at(v, idx), iv), stk))
    }
}

/// Push `let`/`par-let` binding RHSes paired with outer `iv` onto the context-aware taint worklist.
// local
fn xao_taint_push_bind_rhses(bnds: Val, iv: Val, stk: Val) -> Val {
    if bnds.is_none() {
        stk
    } else {
        let b = head(bnds);
        xao_taint_push_bind_rhses(tail(bnds), iv, (if (pairp(b) && pairp(tail(b))) { cons(cons(head(tail(b)), iv), stk) } else { stk }))
    }
}

/// Push `match` or `recv-match` clause guards and bodies with each clause's pattern-bound `civ` onto the taint worklist.
// local
fn xao_taint_push_match_clauses(clauses: Val, scrut: Val, scrut_k: Val, recv: bool, shadow: Val, iv0: Val, tctx: Val, stk: Val) -> Val {
    if clauses.is_none() {
        stk
    } else {
        let cl = head(clauses);
        if (!(pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl)))) {
            xao_taint_push_match_clauses(tail(clauses), scrut, scrut_k, recv, shadow, iv0, tctx, cons(cons(cl, iv0), stk))
        } else if (al_truthy(&(recv)) &&
            pairp(head(cl)) &&
            symbolp(head(head(cl))) &&
            (string_downcase(head(head(cl)).to_string()) == ":after")) {
            let a0 = head(cl);
            let s1 = xao_taint_push_list(tail(cl), iv0, stk);
            let s2 = (if pairp(tail(a0)) { cons(cons(head(tail(a0)), iv0), s1) } else { s1 });
            xao_taint_push_match_clauses(tail(clauses), scrut, scrut_k, recv, shadow, iv0, tctx, s2)
        } else {
            let (pat, has_g, guard, body, _wkw) = xao_split_match_clause(cl);
            let civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv0, tctx);
            let civ1 = if al_truthy(&(has_g)) {
                xao_intvars_del_mut_syms(xao_collect_setq_vars(guard, None), civ)
            } else {
                civ
            };
            let s0 = xao_t18_taint_push_pat_dflts(pat, iv0, stk);
            let s1 = xao_taint_push_list(body, civ1, s0);
            let s2 = (if al_truthy(&(has_g)) { cons(cons(guard, civ), s1) } else { s1 });
            xao_taint_push_match_clauses(tail(clauses), scrut, scrut_k, recv, shadow, iv0, tctx, s2)
        }
    }
}

/// Step `let*` bindings sequentially for the context-aware taint scan, pushing each RHS under its prefix `iv` and body under the final `iv`.
// local
fn xao_taint_push_letstar(bnds: Val, body: Val, sh: Val, iv: Val, muts: Val, tctx: Val, stk: Val) -> Val {
    if bnds.is_none() {
        xao_taint_push_list(body, iv, stk)
    } else {
        let b = head(bnds);
        let vs = xao_bind_var_sym(b);
        let sh1 = (if vs.is_none() { sh } else { map_put(sh, vs, true) });
        let s1 = (if (pairp(b) && pairp(tail(b))) { cons(cons(head(tail(b)), iv), stk) } else { stk });
        let iv0 = if (pairp(b) && pairp(tail(b))) {
            xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(b)), None), iv)
        } else {
            iv
        };
        let iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(b, sh, iv0, tctx));
        xao_taint_push_letstar(tail(bnds), body, sh1, iv1, muts, tctx, s1)
    }
}

/// Context- and scope-aware scan for any `int` or `num` value inside an expression, tracking match pattern binders and
/// inner `let`/`let*` rebindings so `(fx* (match b ((Wrap v) v)) 8)` fails closed while shadowed fixnum lets stay untainted.
// local
fn xao_expr_has_kind_ctx_loop(stk: Vec<Val>, shadow: Val, tctx: Val, num_only: bool) -> bool {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let e = head(it);
        let iv = tail(it);
        let rem = tail(stk);
        if (pairp(e) && al_truthy(&(xao_proper_list_p(e))) && symbolp(head(e))) {
            let hd = head(e);
            if (al_eq(hd, sym("match")) &&
                (xao_proper_list_len(e) >= 2) &&
                al_truthy(&(xao_valid_match_clauses_p(tail(tail(e)))))) {
                let scrut = head(tail(e));
                let scrut_k = xao_scrutinee_pvar_kind_ctx(scrut, xao_expr_may_be_non_int_ctx_p(scrut, shadow, iv, tctx), shadow, iv, tctx);
                let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv);
                let s1 = xao_taint_push_match_clauses(tail(tail(e)), scrut, scrut_k, None, shadow, iv0, tctx, rem);
                xao_expr_has_kind_ctx_loop(cons(cons(scrut, iv), s1), shadow, tctx, num_only)
            } else if (al_eq(hd, sym("recv-match")) && (xao_proper_list_len(e) >= 1)) {
                xao_expr_has_kind_ctx_loop(xao_taint_push_match_clauses(tail(e), None, sym("num"), true, shadow, iv, tctx, rem), shadow, tctx, num_only)
            } else if (al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some"))) {
                xao_expr_has_kind_ctx_loop(xao_t18_taint_push_some(e, shadow, iv, tctx, rem), shadow, tctx, num_only)
            } else if (al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match"))) {
                xao_expr_has_kind_ctx_loop(xao_t18_taint_push_ifmatch(e, shadow, iv, tctx, rem), shadow, tctx, num_only)
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
                (xao_proper_list_len(e) >= 3) &&
                al_truthy(&(xao_proper_list_p(head(tail(e))))) &&
                al_truthy(&(xao_valid_let_binds_with_p(head(tail(e)), None, tctx)))) {
                let bnds = head(tail(e));
                let body = tail(tail(e));
                let muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None));
                let iv0 = xao_intvars_del_mut_syms(muts, iv);
                let (_bsh, biv0) = xao_let_update_envs_ctx(bnds, shadow, iv0, shadow, iv0, tctx);
                let biv = xao_intvars_del_mut_syms(muts, biv0);
                let s1 = xao_taint_push_list(body, biv, rem);
                let s2 = xao_taint_push_bind_rhses(bnds, iv0, s1);
                xao_expr_has_kind_ctx_loop(s2, shadow, tctx, num_only)
            } else if (al_eq(hd, sym("let*")) &&
                (xao_proper_list_len(e) >= 3) &&
                al_truthy(&(xao_proper_list_p(head(tail(e))))) &&
                al_truthy(&(xao_valid_let_binds_with_p(head(tail(e)), None, tctx)))) {
                let bnds = head(tail(e));
                let body = tail(tail(e));
                let muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None));
                let iv0 = xao_intvars_del_mut_syms(muts, iv);
                xao_expr_has_kind_ctx_loop(xao_taint_push_letstar(bnds, body, shadow, iv0, muts, tctx, rem), shadow, tctx, num_only)
            } else {
                xao_expr_has_kind_ctx_loop(cons(cons(head(e), iv), cons(cons(tail(e), iv), rem)), shadow, tctx, num_only)
            }
        } else if pairp(e) {
            xao_expr_has_kind_ctx_loop(cons(cons(head(e), iv), cons(cons(tail(e), iv), rem)), shadow, tctx, num_only)
        } else if vecp(e) {
            xao_expr_has_kind_ctx_loop(xao_taint_push_vec(e, al_wrap((e.len() - 1)), iv, rem), shadow, tctx, num_only)
        } else if (symbolp(e) &&
            (!e.is_none()) &&
            al_truthy(&(if al_truthy(&(num_only)) {
                xao_var_is_num_typed_p(e, iv)
            } else {
                xao_var_is_nonfix_typed_p(e, iv)
            }))) {
            true
        } else {
            xao_expr_has_kind_ctx_loop(rem, shadow, tctx, num_only)
        }
    }
}

/// Return true if an expression mentions any `int`/`num` value (including through nested match binders) under `shadow` and `tctx`.
pub fn xao_expr_has_nonfix_typed_ctx_p(e: Val, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    xao_expr_has_kind_ctx_loop(vec![cons(e, int_vars)], shadow, tctx, None)
}

/// Return true if an expression mentions any `num` value (including through nested match binders) under `shadow` and `tctx`.
pub fn xao_expr_has_num_typed_ctx_p(e: Val, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    xao_expr_has_kind_ctx_loop(vec![cons(e, int_vars)], shadow, tctx, true)
}

/// Return true if an expression mentions any value of declared static type `int`/`integer` or `num`/`number`.
pub fn xao_expr_has_nonfix_typed_p(e: Val, int_vars: XaoSymAnyMap) -> bool {
    xao_expr_has_nonfix_typed_ctx_p(e, HashMap::new(), int_vars, None)
}

/// Return true if an expression mentions any value of declared static type `num`/`number`.
pub fn xao_expr_has_num_typed_p(e: Val, int_vars: XaoSymAnyMap) -> bool {
    xao_expr_has_num_typed_ctx_p(e, HashMap::new(), int_vars, None)
}

/// Context-aware taint kind an expression forces on a binder capturing its value, including nested match expressions.
pub fn xao_expr_taint_kind_ctx(e: Val, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> Val {
    if (!(al_truthy(&(xao_expr_has_nonfix_typed_ctx_p(e, shadow, int_vars, tctx))))) {
        None
    } else if ((!(al_truthy(&(xao_expr_has_num_typed_ctx_p(e, shadow, int_vars, tctx))))) &&
        al_truthy(&(xao_int_result_p(e, shadow, int_vars)))) {
        sym("exact-int")
    } else {
        sym("num")
    }
}

/// Strictest fail-closed kind an expression forces on a binder that captures its value, so the `int`/`num` facts
/// of the operands survive every binding form instead of decaying into a plain integer or non-int fact: nil when no
/// `int` or `num` value is involved, `'exact-int` when no `num` value is involved and the expression provably
/// produces an exact integer, and `'num` otherwise.
pub fn xao_expr_taint_kind(e: Val, shadow: Val, int_vars: XaoSymAnyMap) -> Val {
    xao_expr_taint_kind_ctx(e, shadow, int_vars, None)
}

/// Context-aware scrutinee kind forcing `int`/`num` taint (including from nested match expressions) before `'non-int`.
pub fn xao_scrutinee_pvar_kind_ctx(e: Val, may_be_non_int: bool, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> Val {
    let tk = xao_expr_taint_kind_ctx(e, shadow, int_vars, tctx);
    if (!tk.is_none()) {
        tk
    } else if al_truthy(&(may_be_non_int)) {
        sym("non-int")
    } else {
        None
    }
}

/// Kind a scrutinee forces on every variable its match patterns bind: its `int`/`num` taint first (the strictest
/// fact), then `'non-int` when the scrutinee may be a non-integer, else no fact at all.
pub fn xao_scrutinee_pvar_kind(e: Val, may_be_non_int: bool, shadow: Val, int_vars: XaoSymAnyMap) -> Val {
    xao_scrutinee_pvar_kind_ctx(e, may_be_non_int, shadow, int_vars, None)
}

/// Record one type-environment kind for a list of binder symbols.
pub fn xao_intvars_put_syms(syms: Vec<Val>, k: Val, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    if syms.is_none() {
        iv
    } else {
        let s = head(syms);
        if symbolp(s) {
            xao_intvars_put_syms(tail(syms), k, map_put(iv, s, k))
        } else {
            xao_intvars_put_syms(tail(syms), k, iv)
        }
    }
}

/// Bind match pattern variables with the kind their scrutinee forces: no fact, `'non-int`, or the scrutinee's
/// fail-closed `int`/`num` taint, which a pattern variable must inherit so a fixnum rewrite cannot observe it.
pub fn xao_intvars_bind_pat_vars(pvars: Vec<Val>, k: Val, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    if k.is_none() {
        xao_intvars_del_syms(pvars, iv)
    } else if al_eq(k, sym("non-int")) {
        xao_intvars_mark_non_int_syms(pvars, iv)
    } else {
        xao_intvars_put_syms(pvars, k, iv)
    }
}

/// Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
pub fn xao_env_has_nonfix_typed_ctx_p(ks: Val, env: Val, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&(xao_expr_has_nonfix_typed_ctx_p(env.get(head(ks)), shadow, int_vars, tctx))) {
        true
    } else {
        xao_env_has_nonfix_typed_ctx_p(tail(ks), env, shadow, int_vars, tctx)
    }
}

/// Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value.
pub fn xao_env_has_nonfix_typed_p(ks: Val, env: Val, int_vars: XaoSymAnyMap) -> bool {
    xao_env_has_nonfix_typed_ctx_p(ks, env, HashMap::new(), int_vars, None)
}

/// Context-aware T11 guard blocking non-exact-int-safe laws when any matched operand mentions an `int` or `num` value.
pub fn xao_law_exact_int_blocked_ctx_p(rname: Val, ks: Val, env: Val, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    if (!al_truthy(&(xao_exact_int_safe_law_p(rname)))) {
        xao_env_has_nonfix_typed_ctx_p(ks, env, shadow, int_vars, tctx)
    } else {
        None
    }
}

/// Fail-closed T11 guard: a rewrite that is not certified sound over exact integers may not fire when any matched
/// operand mentions an `int` or `num` value, since neither carries the fix61 range those rewrites reason with.
pub fn xao_law_exact_int_blocked_p(rname: Val, ks: Val, env: Val, int_vars: XaoSymAnyMap) -> bool {
    xao_law_exact_int_blocked_ctx_p(rname, ks, env, HashMap::new(), int_vars, None)
}

/// Push a list of expressions paired with a shared `(sh, iv)` environment onto the non-int analysis worklist.
pub fn xao_push_ni_exprs(xs: Val, sh: Val, iv: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xao_push_ni_exprs(tail(xs), sh, iv, cons(vec![head(xs), sh, iv], stk))
    }
}

/// Push result-position cond clause tails onto the non-int worklist and report whether a catch-all clause was seen.
pub fn xao_push_ni_cond(clauses: Val, sh: Val, iv: Val, stk: Val, has_ca: Val) -> Val {
    if clauses.is_none() {
        cons(has_ca, stk)
    } else {
        let cl = head(clauses);
        if (!(pairp(cl) && al_truthy(&(xao_proper_list_p(cl))))) {
            cons(None, None)
        } else {
            let tst = head(cl);
            let ca = if al_truthy(&(has_ca)) {
                has_ca
            } else {
                if symbolp(tst) {
                    (if (!sh.contains_key(tst)) { xao_cond_marker_p(tst) } else { None })
                } else {
                    None
                }
            };
            xao_push_ni_cond(tail(clauses), sh, iv, cons(vec![xao_last_elem(cl), sh, iv], stk), ca)
        }
    }
}

/// Push result-position case clause tails onto the non-int worklist and report whether an else/t catch-all clause was seen.
pub fn xao_push_ni_case(clauses: Val, sh: Val, iv: Val, stk: Val, has_ca: Val) -> Val {
    if clauses.is_none() {
        cons(has_ca, stk)
    } else {
        let cl = head(clauses);
        if (!(pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl)))) {
            cons(None, None)
        } else {
            let ca = if al_truthy(&(has_ca)) {
                has_ca
            } else {
                (al_eq(head(cl), sym("else")) || al_eq(head(cl), true))
            };
            xao_push_ni_case(tail(clauses), sh, iv, cons(vec![xao_last_elem(tail(cl)), sh, iv], stk), ca)
        }
    }
}

/// Push result-position match clause tails onto the non-int worklist, binding pattern vars with field-aware taint and types.
pub fn xao_push_ni_match(clauses: Val, scrut: Val, sh: Val, iv: Val, scrut_k: Val, tctx: Val, stk: Val) -> Val {
    if clauses.is_none() {
        cons(true, stk)
    } else {
        let cl = head(clauses);
        if (!(pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl)))) {
            cons(None, None)
        } else {
            let (pat, _hg, _g, body, _wkw) = xao_split_match_clause(cl);
            if body.is_none() {
                cons(None, None)
            } else {
                let pvars = xao_collect_match_pat_vars(pat, None);
                let csh = xao_shadow_add_syms(pvars, sh);
                let civ = xao_match_clause_iv(pat, scrut, scrut_k, sh, iv, tctx);
                xao_push_ni_match(tail(clauses), scrut, sh, iv, scrut_k, tctx, cons(vec![xao_last_elem(body), csh, civ], stk))
            }
        }
    }
}

/// Propagate positional `'non-int` facts from `(values e1 ...)` into `bind`/`mv-let` binders, with declared `int`
/// and `num` binders taking their fail-closed kind and untyped binders inheriting their value's `int`/`num` taint.
pub fn xao_bind_mv_values_loop(vars: Val, vals: Val, shadow: Val, eval_iv: Val, target_iv: Val, tctx: Val) -> Val {
    if vars.is_none() {
        target_iv
    } else {
        let v = head(vars);
        let ps = xao_param_sym(v);
        let pt = xao_param_type(v);
        let al = xao_tctx_caller_aliases(tctx);
        let dk = xao_declared_type_kind_al(pt, al);
        let has_val = pairp(vals);
        let tk = if al_truthy(&(has_val)) {
            xao_expr_taint_kind_ctx(head(vals), shadow, eval_iv, tctx)
        } else {
            None
        };
        let nvals = (if al_truthy(&(has_val)) { tail(vals) } else { None });
        if ps.is_none() {
            xao_bind_mv_values_loop(tail(vars), nvals, shadow, eval_iv, target_iv, tctx)
        } else {
            let iv1 = (if (!dk.is_none()) { map_put(target_iv, ps, dk) } else { (if (!tk.is_none()) { map_put(target_iv, ps, tk) } else { (if al_truthy(&(xao_non_int_type_p(pt))) { map_put(target_iv, ps, xao_mk_non_int_iv(pt, al)) } else { (if (!al_truthy(&(has_val))) { map_put(target_iv, ps, sym("non-int")) } else { (if (symbolp(head(vals)) &&
                al_truthy(&(xao_ivk_non_int_p(al_map_get_or(eval_iv, head(vals), None))))) { map_put(target_iv, ps, eval_iv.get(head(vals))) } else { (if al_truthy(&(xao_expr_may_be_non_int_ctx_p(head(vals), shadow, eval_iv, tctx))) { map_put(target_iv, ps, sym("non-int")) } else { map_del(target_iv, ps) }) }) }) }) }) });
            xao_bind_mv_values_loop(tail(vars), nvals, shadow, eval_iv, iv1, tctx)
        }
    }
}

/// Propagate non-int status and the `int`/`num` taint of a single-expression `bind`/`mv-let` RHS into its binders,
/// with declared `int` and `num` binders keeping their own fail-closed kind.
pub fn xao_bind_mv_single_loop(vars: Val, rhs_ni: bool, rhs_tk: Val, target_iv: Val, aliases: Val) -> Val {
    if vars.is_none() {
        target_iv
    } else {
        let v = head(vars);
        let ps = xao_param_sym(v);
        let pt = xao_param_type(v);
        let dk = xao_declared_type_kind_al(pt, aliases);
        if ps.is_none() {
            xao_bind_mv_single_loop(tail(vars), rhs_ni, rhs_tk, target_iv, aliases)
        } else {
            let iv1 = (if (!dk.is_none()) { map_put(target_iv, ps, dk) } else { (if (!rhs_tk.is_none()) { map_put(target_iv, ps, rhs_tk) } else { (if al_truthy(&(xao_non_int_type_p(pt))) { map_put(target_iv, ps, xao_mk_non_int_iv(pt, aliases)) } else { (if al_truthy(&(rhs_ni)) { map_put(target_iv, ps, sym("non-int")) } else { map_del(target_iv, ps) }) }) }) });
            xao_bind_mv_single_loop(tail(vars), rhs_ni, rhs_tk, iv1, aliases)
        }
    }
}

/// Update `target-iv` for `bind`/`mv-let` binders, propagating union/pid/non-int status precisely from `(values ...)` or single-expr RHS.
pub fn xao_bind_update_mv_intvars(vars: Val, rhs: Val, shadow: Val, eval_iv: Val, target_iv: Val, tctx: Val) -> Val {
    if (pairp(rhs) &&
        al_truthy(&(xao_proper_list_p(rhs))) &&
        al_eq(head(rhs), sym("values")) &&
        (!shadow.contains_key(sym("values")))) {
        xao_bind_mv_values_loop(vars, tail(rhs), shadow, eval_iv, target_iv, tctx)
    } else {
        xao_bind_mv_single_loop(vars, xao_expr_may_be_non_int_ctx_p(rhs, shadow, eval_iv, tctx), xao_expr_taint_kind_ctx(rhs, shadow, eval_iv, tctx), target_iv, xao_tctx_caller_aliases(tctx))
    }
}

/// Conservative tail-recursive worklist checking whether an expression may evaluate to a non-integer value under type/effect context `tctx`.
pub fn xao_expr_may_be_non_int_loop_ctx(stk: Val, tctx: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let item = head(stk);
        let e = al_at(item, 0);
        let sh = al_at(item, 1);
        let iv = al_at(item, 2);
        let rem = tail(stk);
        if al_truthy(&(xao_int_lit_p(e))) {
            xao_expr_may_be_non_int_loop_ctx(rem, tctx)
        } else if (e.is_none() || al_eq(e, true) || stringp(e) || f64p(e) || al_truthy(&(xao_fl_form_p(e)))) {
            true
        } else if symbolp(e) {
            let k = al_map_get_or(iv, e, None);
            if (al_truthy(&(xao_ivk_non_int_p(k))) || al_truthy(&(xao_ivk_list_p(k))) || al_eq(k, sym("num"))) {
                true
            } else {
                xao_expr_may_be_non_int_loop_ctx(rem, tctx)
            }
        } else if (!(pairp(e) && al_truthy(&(xao_proper_list_p(e))) && symbolp(head(e)))) {
            true
        } else {
            let hd = head(e);
            let args = tail(e);
            if al_truthy(&(xao_int_result_p(e, sh, iv))) {
                xao_expr_may_be_non_int_loop_ctx(rem, tctx)
            } else if sh.contains_key(hd) {
                true
            } else if al_eq(hd, sym("if")) {
                if al_truthy(&(xao_list_len_eq(args, 3))) {
                    xao_expr_may_be_non_int_loop_ctx(cons(vec![head(tail(args)), sh, iv], cons(vec![nth(2, args), sh, iv], rem)), tctx)
                } else {
                    true
                }
            } else if (al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")) || al_eq(hd, sym("catch-return"))) {
                if pairp(args) {
                    xao_expr_may_be_non_int_loop_ctx(cons(vec![xao_last_elem(args), sh, iv], rem), tctx)
                } else {
                    true
                }
            } else if al_eq(hd, sym("or")) {
                if pairp(args) {
                    xao_expr_may_be_non_int_loop_ctx(xao_push_ni_exprs(args, sh, iv, rem), tctx)
                } else {
                    true
                }
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
                (xao_proper_list_len(e) >= 3) &&
                al_truthy(&(xao_proper_list_p(head(tail(e))))) &&
                al_truthy(&(xao_valid_let_binds_with_p(head(tail(e)), None, tctx)))) {
                let bnds = head(tail(e));
                let body = tail(tail(e));
                let muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None));
                let iv0 = xao_intvars_del_mut_syms(muts, iv);
                let (bsh, biv0) = xao_let_update_envs_ctx(bnds, sh, iv0, sh, iv0, tctx);
                let biv = xao_intvars_del_mut_syms(muts, biv0);
                xao_expr_may_be_non_int_loop_ctx(cons(vec![xao_last_elem(body), bsh, biv], rem), tctx)
            } else if (al_eq(hd, sym("let*")) &&
                (xao_proper_list_len(e) >= 3) &&
                al_truthy(&(xao_proper_list_p(head(tail(e))))) &&
                al_truthy(&(xao_valid_let_binds_with_p(head(tail(e)), None, tctx)))) {
                let bnds = head(tail(e));
                let body = tail(tail(e));
                let muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None));
                let iv0 = xao_intvars_del_mut_syms(muts, iv);
                let (bsh, biv) = xao_letstar_final_envs_ctx(bnds, sh, iv0, muts, tctx);
                xao_expr_may_be_non_int_loop_ctx(cons(vec![xao_last_elem(body), bsh, biv], rem), tctx)
            } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
                (xao_proper_list_len(e) >= 4) &&
                al_truthy(&(xao_proper_list_p(head(tail(e))))) &&
                al_truthy(&(xao_valid_typed_binders_with_p(head(tail(e)), tctx)))) {
                let vars = head(tail(e));
                let rhs = nth(2, e);
                let body = tail(tail(tail(e)));
                let bsh = xao_shadow_add_params(vars, sh);
                let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(rhs, None), iv);
                let biv = xao_bind_update_mv_intvars(vars, rhs, sh, iv, iv0, tctx);
                xao_expr_may_be_non_int_loop_ctx(cons(vec![xao_last_elem(body), bsh, biv], rem), tctx)
            } else if al_eq(hd, sym("cond")) {
                let r = xao_push_ni_cond(args, sh, iv, rem, None);
                if al_truthy(&(head(r))) {
                    xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                } else {
                    true
                }
            } else if (al_eq(hd, sym("case")) && pairp(args)) {
                let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(head(args), None), iv);
                let r = xao_push_ni_case(tail(args), sh, iv0, rem, None);
                if al_truthy(&(head(r))) {
                    xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                } else {
                    true
                }
            } else if (al_eq(hd, sym("match")) && pairp(args) && pairp(tail(args))) {
                let scrut = head(args);
                let scrut_k = xao_scrutinee_pvar_kind_ctx(scrut, xao_expr_may_be_non_int_ctx_p(scrut, sh, iv, tctx), sh, iv, tctx);
                let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv);
                let r = xao_push_ni_match(tail(args), scrut, sh, iv0, scrut_k, tctx, rem);
                if al_truthy(&(head(r))) {
                    xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                } else {
                    true
                }
            } else if (al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some"))) {
                let r = xao_t18_ni_push_some(e, sh, iv, tctx, rem);
                if al_truthy(&(head(r))) {
                    xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                } else {
                    true
                }
            } else if (al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match"))) {
                let r = xao_t18_ni_push_ifmatch(e, sh, iv, tctx, rem);
                if al_truthy(&(head(r))) {
                    xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                } else {
                    true
                }
            } else {
                true
            }
        }
    }
}

/// Return true if an expression may evaluate to a non-i64 value under type/effect context `tctx`.
pub fn xao_expr_may_be_non_int_ctx_p(e: Val, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    xao_expr_may_be_non_int_loop_ctx(vec![vec![e, shadow, int_vars]], tctx)
}

/// Return true if an expression may evaluate to a non-i64 value (default empty type context).
pub fn xao_expr_may_be_non_int_p(e: Val, shadow: Val, int_vars: XaoSymAnyMap) -> bool {
    xao_expr_may_be_non_int_loop_ctx(vec![vec![e, shadow, int_vars]], None)
}

/// Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
pub fn xao_env_has_non_int_ctx_p(ks: Val, env: Val, shadow: Val, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&(xao_expr_may_be_non_int_ctx_p(env.get(head(ks)), shadow, int_vars, tctx))) {
        true
    } else {
        xao_env_has_non_int_ctx_p(tail(ks), env, shadow, int_vars, tctx)
    }
}

/// Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow` and `int-vars`.
pub fn xao_env_has_non_int_p(ks: Val, env: Val, shadow: Val, int_vars: XaoSymAnyMap) -> bool {
    xao_env_has_non_int_ctx_p(ks, env, shadow, int_vars, None)
}

/// Static-type guard for one law instance under type/effect context `tctx`. The T11 exact-int gate runs first: an
/// `int` or `num` operand carries no fix61 range, so every rewrite outside the exact-integer-safe set fails closed.
pub fn xao_law_type_ok_k_ctx_p(rname: Val, env: Val, res: Val, shadow: Val, int_vars: XaoSymAnyMap, k: Val, tctx: Val) -> bool {
    if al_truthy(&(xao_law_exact_int_blocked_ctx_p(rname, map_keys(env), env, shadow, int_vars, tctx))) {
        None
    } else if (al_truthy(&(xao_i64_law_p(rname))) &&
        al_truthy(&(xao_env_has_non_int_ctx_p(map_keys(env), env, shadow, int_vars, tctx)))) {
        None
    } else if al_eq(k, sym("untyped")) {
        true
    } else if al_truthy(&(xao_type_narrowing_law_p(rname))) {
        xao_root_narrow_ok_p(rname, env, res, shadow, int_vars, k)
    } else if al_eq(rname, sym("if-true")) {
        if env.contains_key(sym("a")) {
            if env.contains_key(sym("b")) {
                xao_if_drop_ok_p(env.get(sym("a")), env.get(sym("b")), shadow, int_vars)
            } else {
                None
            }
        } else {
            None
        }
    } else if al_eq(rname, sym("if-false")) {
        if env.contains_key(sym("a")) {
            if env.contains_key(sym("b")) {
                xao_if_drop_ok_p(env.get(sym("b")), env.get(sym("a")), shadow, int_vars)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        true
    }
}

/// Static-type guard for one law instance (default empty type context).
pub fn xao_law_type_ok_k_p(rname: Val, env: Val, res: Val, shadow: Val, int_vars: XaoSymAnyMap, k: Val) -> bool {
    xao_law_type_ok_k_ctx_p(rname, env, res, shadow, int_vars, k, None)
}

/// Independently verify a single root-level rewrite step (const-fold or forward/backward law) with full guards.
pub fn xao_verify_root_step(sub_from: Val, sub_to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val) -> Val {
    xao_verify_root_step_k_ctx(sub_from, sub_to, rule_name, dir, law_map, impure_fns, shadow, int_vars, None, None)
}

/// Root step verifier under type mode `k` and effect/alias context `tctx`.
pub fn xao_verify_root_step_k_ctx(sub_from: Val, sub_to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, k: Val, tctx: Val) -> Val {
    if al_eq(rule_name, sym("const-fold")) {
        if (al_eq(dir, sym("fwd")) &&
            pairp(sub_from) &&
            al_truthy(&(xao_list_len_eq(sub_from, 3))) &&
            symbolp(head(sub_from)) &&
            (!shadow.contains_key(head(sub_from)))) {
            let ev0 = xao_eval_const_fold(nth(0, sub_from), nth(1, sub_from), nth(2, sub_from));
            let ev = if (al_truthy(&(head(ev0))) || (!(al_eq(k, sym("i64")) || al_eq(k, sym("untyped"))))) {
                ev0
            } else {
                xao_eval_generic_fold(nth(0, sub_from), nth(1, sub_from), nth(2, sub_from))
            };
            (if al_truthy(&(head(ev))) { (numberp(sub_to) && (tail(ev) == sub_to)) } else { None })
        } else {
            None
        }
    } else if (!law_map.contains_key(rule_name)) {
        None
    } else {
        let law = law_map.get(rule_name);
        if (al_truthy(&(xao_pat_uses_shadow_p(xao_law_lhs(law), shadow))) ||
            al_truthy(&(xao_pat_uses_shadow_p(xao_law_rhs(law), shadow)))) {
            None
        } else if al_eq(dir, sym("fwd")) {
            let m = xao_match_sexp(xao_law_lhs(law), sub_from, HashMap::new());
            if m.is_none() {
                None
            } else {
                let env = tail(m);
                if (!(al_truthy(&(xao_check_env_pure_ctx(xao_law_fwd_pure(law), env, impure_fns, shadow, tctx))) &&
                    al_truthy(&(xao_check_env_reqs_ctx(xao_law_fwd_reqs(law), env, shadow, int_vars, tctx))) &&
                    al_truthy(&(xao_law_type_ok_k_ctx_p(rule_name, env, sub_to, shadow, int_vars, k, tctx))))) {
                    None
                } else {
                    let inst = xao_subst_sexp(xao_law_rhs(law), env);
                    (if al_truthy(&(head(inst))) { (tail(inst) == sub_to) } else { None })
                }
            }
        } else if (al_eq(dir, sym("bwd")) && al_truthy(&(xao_law_bidi(law)))) {
            let m = xao_match_sexp(xao_law_rhs(law), sub_from, HashMap::new());
            if m.is_none() {
                None
            } else {
                let env = tail(m);
                if (!(al_truthy(&(xao_check_env_pure_ctx(xao_law_bwd_pure(law), env, impure_fns, shadow, tctx))) &&
                    al_truthy(&(xao_check_env_reqs_ctx(xao_law_bwd_reqs(law), env, shadow, int_vars, tctx))) &&
                    al_truthy(&(xao_law_type_ok_k_ctx_p(rule_name, env, sub_to, shadow, int_vars, k, tctx))))) {
                    None
                } else {
                    let inst = xao_subst_sexp(xao_law_lhs(law), env);
                    (if al_truthy(&(head(inst))) { (tail(inst) == sub_to) } else { None })
                }
            }
        } else {
            None
        }
    }
}

/// Root step verifier under type mode k (see xao-law-type-ok-k-p) without extra effect/alias context.
pub fn xao_verify_root_step_k(sub_from: Val, sub_to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, k: Val) -> Val {
    xao_verify_root_step_k_ctx(sub_from, sub_to, rule_name, dir, law_map, impure_fns, shadow, int_vars, k, None)
}

/// Find exact single differing pair in two equal-length lists; returns (nil) if 0 or >1 diffs,
/// or (cons t (cons a b)) if exactly 1 diff.
pub fn xao_find_single_diff_loop(xs: Val, ys: Val, found: Val) -> Val {
    if (xs.is_none() && ys.is_none()) {
        if found.is_none() {
            None
        } else {
            cons(true, found)
        }
    } else if ((!pairp(xs)) || (!pairp(ys))) {
        None
    } else if (head(xs) == head(ys)) {
        xao_find_single_diff_loop(tail(xs), tail(ys), found)
    } else if (!found.is_none()) {
        None
    } else {
        xao_find_single_diff_loop(tail(xs), tail(ys), cons(head(xs), head(ys)))
    }
}

/// Find the unique differing binding RHS between two structurally identical let binding lists.
pub fn xao_find_single_bind_diff(b1: Val, b2: Val, found: Val) -> Val {
    if (b1.is_none() && b2.is_none()) {
        if found.is_none() {
            None
        } else {
            cons(true, found)
        }
    } else if ((!pairp(b1)) || (!pairp(b2))) {
        None
    } else {
        let p1 = head(b1);
        let p2 = head(b2);
        if (!(pairp(p1) &&
            pairp(p2) &&
            al_truthy(&(xao_list_len_eq(p1, 2))) &&
            al_truthy(&(xao_list_len_eq(p2, 2))) &&
            (head(p1) == head(p2)))) {
            None
        } else if (head(tail(p1)) == head(tail(p2))) {
            xao_find_single_bind_diff(tail(b1), tail(b2), found)
        } else if (!found.is_none()) {
            None
        } else {
            xao_find_single_bind_diff(tail(b1), tail(b2), cons(head(tail(p1)), head(tail(p2))))
        }
    }
}

/// Infer fix/int/list/non-int type knowledge for a binding under `tctx`, respecting declared non-int annotations and RHS non-int propagation.
/// A declared `int` or `num` binder keeps its fail-closed kind, and an untyped binder inherits the `int`/`num` taint
/// of its RHS, so neither can be refined into a fixnum fact by the shape of the right-hand side.
pub fn xao_bind_update_intvars_into_ctx(b: Val, shadow: Val, eval_iv: Val, target_iv: Val, tctx: Val) -> Val {
    let vs = xao_bind_var_sym(b);
    if vs.is_none() {
        target_iv
    } else {
        let has_rhs = (if pairp(b) { xao_list_len_eq(b, 2) } else { None });
        let bt = xao_bind_var_type(b);
        let al = xao_tctx_caller_aliases(tctx);
        let dk = xao_declared_type_kind_al(bt, al);
        let tk = if al_truthy(&(has_rhs)) {
            xao_expr_taint_kind_ctx(head(tail(b)), shadow, eval_iv, tctx)
        } else {
            None
        };
        if (!dk.is_none()) {
            map_put(target_iv, vs, dk)
        } else if al_truthy(&(xao_non_int_type_p(bt))) {
            if (al_truthy(&(has_rhs)) &&
                al_truthy(&(xao_list_type_p(bt))) &&
                al_truthy(&(xao_list_result_p(head(tail(b)), shadow, eval_iv)))) {
                map_put(target_iv, vs, xao_mk_list_iv(bt, al))
            } else {
                map_put(target_iv, vs, xao_mk_non_int_iv(bt, al))
            }
        } else if (!tk.is_none()) {
            map_put(target_iv, vs, tk)
        } else if (al_truthy(&(has_rhs)) && al_truthy(&(xao_fix_result_p(head(tail(b)), shadow, eval_iv)))) {
            map_put(target_iv, vs, sym("fix"))
        } else if (al_truthy(&(has_rhs)) && al_truthy(&(xao_int_result_p(head(tail(b)), shadow, eval_iv)))) {
            map_put(target_iv, vs, sym("int"))
        } else if (al_truthy(&(has_rhs)) && al_truthy(&(xao_list_result_p(head(tail(b)), shadow, eval_iv)))) {
            if (symbolp(head(tail(b))) &&
                al_truthy(&(xao_ivk_list_p(al_map_get_or(eval_iv, head(tail(b)), None))))) {
                map_put(target_iv, vs, eval_iv.get(head(tail(b))))
            } else {
                map_put(target_iv, vs, sym("list"))
            }
        } else if (al_truthy(&(has_rhs)) &&
            symbolp(head(tail(b))) &&
            al_truthy(&(xao_ivk_non_int_p(al_map_get_or(eval_iv, head(tail(b)), None))))) {
            map_put(target_iv, vs, eval_iv.get(head(tail(b))))
        } else if (al_truthy(&(has_rhs)) &&
            al_truthy(&(xao_expr_may_be_non_int_ctx_p(head(tail(b)), shadow, eval_iv, tctx)))) {
            map_put(target_iv, vs, sym("non-int"))
        } else {
            map_del(target_iv, vs)
        }
    }
}

/// Infer fix/int/list/non-int type knowledge for a binding without extra effect/alias context.
pub fn xao_bind_update_intvars_into(b: Val, shadow: Val, eval_iv: Val, target_iv: Val) -> Val {
    xao_bind_update_intvars_into_ctx(b, shadow, eval_iv, target_iv, None)
}

/// Update an integer/list type environment in place from one let* binding under `tctx`.
pub fn xao_bind_update_intvars_ctx(b: Val, shadow: Val, iv: Val, tctx: Val) -> Val {
    xao_bind_update_intvars_into_ctx(b, shadow, iv, iv, tctx)
}

/// Update an integer/list type environment in place from one let* binding.
pub fn xao_bind_update_intvars(b: Val, shadow: Val, iv: Val) -> Val {
    xao_bind_update_intvars_into_ctx(b, shadow, iv, iv, None)
}

/// Extend shadow and type environments for a parallel let/par-let body under `tctx`.
pub fn xao_let_update_envs_ctx(binds: Val, shadow: Val, iv: Val, bsh: Val, biv: Val, tctx: Val) -> Val {
    if binds.is_none() {
        (bsh, biv)
    } else {
        let b = head(binds);
        let vs = xao_bind_var_sym(b);
        if vs.is_none() {
            xao_let_update_envs_ctx(tail(binds), shadow, iv, bsh, biv, tctx)
        } else {
            xao_let_update_envs_ctx(tail(binds), shadow, iv, map_put(bsh, vs, true), xao_bind_update_intvars_into_ctx(b, shadow, iv, biv, tctx), tctx)
        }
    }
}

/// Extend shadow and type environments for a parallel let/par-let body using the outer evaluation scope.
pub fn xao_let_update_envs(binds: Val, shadow: Val, iv: Val, bsh: Val, biv: Val) -> Val {
    xao_let_update_envs_ctx(binds, shadow, iv, bsh, biv, None)
}

/// Advance shadow and type environments through sequential let* bindings up to a target binding.
pub fn xao_letstar_step_envs(binds: Val, target_b: Val, shadow: Val, iv: Val) -> Val {
    if binds.is_none() {
        (shadow, iv)
    } else {
        let b = head(binds);
        let vs = xao_bind_var_sym(b);
        if (b == target_b) {
            (shadow, iv)
        } else {
            let sh1 = (if vs.is_none() { shadow } else { map_put(shadow, vs, true) });
            let iv1 = xao_bind_update_intvars(b, shadow, iv);
            xao_letstar_step_envs(tail(binds), target_b, sh1, iv1)
        }
    }
}

/// Find the single differing expression in two lists while invalidating type facts for preceding setq mutations.
pub fn xao_find_single_diff_prefix(xs: Val, ys: Val, iv: Val, found: Val) -> Val {
    if (xs.is_none() && ys.is_none()) {
        if found.is_none() {
            None
        } else {
            cons(true, found)
        }
    } else if ((!pairp(xs)) || (!pairp(ys))) {
        None
    } else if (head(xs) == head(ys)) {
        let iv1 = if found.is_none() {
            xao_intvars_del_mut_syms(xao_collect_setq_vars(head(xs), None), iv)
        } else {
            iv
        };
        xao_find_single_diff_prefix(tail(xs), tail(ys), iv1, found)
    } else if (!found.is_none()) {
        None
    } else {
        xao_find_single_diff_prefix(tail(xs), tail(ys), iv, vec![head(xs), head(ys), iv])
    }
}

/// Find the single differing binding RHS while invalidating type facts for earlier binding setqs.
pub fn xao_find_single_bind_diff_iv(b1: Val, b2: Val, iv: Val, found: Val) -> Val {
    if (b1.is_none() && b2.is_none()) {
        if found.is_none() {
            None
        } else {
            cons(true, found)
        }
    } else if ((!pairp(b1)) || (!pairp(b2))) {
        None
    } else {
        let p1 = head(b1);
        let p2 = head(b2);
        if (!(pairp(p1) &&
            pairp(p2) &&
            al_truthy(&(xao_list_len_eq(p1, 2))) &&
            al_truthy(&(xao_list_len_eq(p2, 2))) &&
            (head(p1) == head(p2)))) {
            None
        } else if (head(tail(p1)) == head(tail(p2))) {
            let iv1 = if found.is_none() {
                xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(p1)), None), iv)
            } else {
                iv
            };
            xao_find_single_bind_diff_iv(tail(b1), tail(b2), iv1, found)
        } else if (!found.is_none()) {
            None
        } else {
            xao_find_single_bind_diff_iv(tail(b1), tail(b2), iv, vec![head(tail(p1)), head(tail(p2)), iv])
        }
    }
}

/// Find the single differing let* binding RHS while tracking sequential shadowing, setq invalidation, and `tctx`.
pub fn xao_find_letstar_bind_diff_ctx(b1: Val, b2: Val, shadow: Val, iv: Val, muts: Val, found: Val, tctx: Val) -> Val {
    if (b1.is_none() && b2.is_none()) {
        if found.is_none() {
            None
        } else {
            cons(true, found)
        }
    } else if ((!pairp(b1)) || (!pairp(b2))) {
        None
    } else {
        let p1 = head(b1);
        let p2 = head(b2);
        if (!(pairp(p1) &&
            pairp(p2) &&
            al_truthy(&(xao_list_len_eq(p1, 2))) &&
            al_truthy(&(xao_list_len_eq(p2, 2))) &&
            (head(p1) == head(p2)))) {
            None
        } else if (head(tail(p1)) == head(tail(p2))) {
            let vs = xao_bind_var_sym(p1);
            let sh1 = (if vs.is_none() { shadow } else { map_put(shadow, vs, true) });
            let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(p1)), None), iv);
            let iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(p1, shadow, iv0, tctx));
            xao_find_letstar_bind_diff_ctx(tail(b1), tail(b2), sh1, iv1, muts, found, tctx)
        } else if (!found.is_none()) {
            None
        } else {
            let rec = vec![head(tail(p1)), head(tail(p2)), shadow, iv];
            xao_find_letstar_bind_diff_ctx(tail(b1), tail(b2), shadow, iv, muts, rec, tctx)
        }
    }
}

/// Find the single differing let* binding RHS without extra effect/alias context.
pub fn xao_find_letstar_bind_diff(b1: Val, b2: Val, shadow: Val, iv: Val, muts: Val, found: Val) -> Val {
    xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv, muts, found, None)
}

/// Compute the shadow and type environments active in a let* body after all sequential bindings under `tctx`.
pub fn xao_letstar_final_envs_ctx(binds: Val, shadow: Val, iv: Val, muts: Val, tctx: Val) -> Val {
    if binds.is_none() {
        (shadow, iv)
    } else {
        let b = head(binds);
        let vs = xao_bind_var_sym(b);
        let sh1 = (if vs.is_none() { shadow } else { map_put(shadow, vs, true) });
        let iv0 = if (pairp(b) && pairp(tail(b))) {
            xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(b)), None), iv)
        } else {
            iv
        };
        let iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(b, shadow, iv0, tctx));
        xao_letstar_final_envs_ctx(tail(binds), sh1, iv1, muts, tctx)
    }
}

/// Compute the shadow and type environments active in a let* body after all sequential bindings.
pub fn xao_letstar_final_envs(binds: Val, shadow: Val, iv: Val, muts: Val) -> Val {
    xao_letstar_final_envs_ctx(binds, shadow, iv, muts, None)
}

/// Collect all variables mutated by setq inside the RHS expressions of a binding list.
pub fn xao_binds_rhs_setq_syms(binds: Val, acc: Val) -> Val {
    if binds.is_none() {
        acc
    } else {
        let b = head(binds);
        if (pairp(b) && pairp(tail(b))) {
            xao_binds_rhs_setq_syms(tail(binds), xao_collect_setq_vars(head(tail(b)), acc))
        } else {
            xao_binds_rhs_setq_syms(tail(binds), acc)
        }
    }
}

/// Congruence step under let/par-let: either the bindings are unchanged and one body form differs (verified
/// under the parallel-binding envs) or the body is unchanged and exactly one binding RHS differs.
pub fn xao_vstep_let(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    let b1 = head(tail(from));
    let b2 = head(tail(to));
    let body1 = tail(tail(from));
    let body2 = tail(tail(to));
    if (b1 == b2) {
        if (!(al_truthy(&(xao_proper_list_p(b1))) &&
            al_truthy(&(xao_valid_let_binds_with_p(b1, None, tctx))))) {
            None
        } else {
            let muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None));
            let iv0 = xao_intvars_del_mut_syms(muts, int_vars);
            let (bsh, biv0) = xao_let_update_envs_ctx(b1, shadow, iv0, shadow, iv0, tctx);
            let biv = xao_intvars_del_mut_syms(muts, biv0);
            let d = xao_find_single_diff_prefix(body1, body2, biv, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, bsh, al_at(rec, 2), tctx)
                }
            } else {
                None
            }
        }
    } else if (body1 == body2) {
        if (!(al_truthy(&(xao_proper_list_p(b1))) &&
            al_truthy(&(xao_valid_let_binds_with_p(b1, None, tctx))))) {
            None
        } else {
            let muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None));
            let iv0 = xao_intvars_del_mut_syms(muts, int_vars);
            let d = xao_find_single_bind_diff_iv(b1, b2, iv0, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Congruence step under let*: one body form differs under the final sequential envs, or exactly one
/// binding RHS differs under the envs of the bindings before it.
pub fn xao_vstep_letstar(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    let b1 = head(tail(from));
    let b2 = head(tail(to));
    let body1 = tail(tail(from));
    let body2 = tail(tail(to));
    if (b1 == b2) {
        if (!(al_truthy(&(xao_proper_list_p(b1))) &&
            al_truthy(&(xao_valid_let_binds_with_p(b1, None, tctx))))) {
            None
        } else {
            let muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None));
            let iv0 = xao_intvars_del_mut_syms(muts, int_vars);
            let (bsh, biv) = xao_letstar_final_envs_ctx(b1, shadow, iv0, muts, tctx);
            let d = xao_find_single_diff_prefix(body1, body2, biv, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, bsh, al_at(rec, 2), tctx)
                }
            } else {
                None
            }
        }
    } else if (body1 == body2) {
        if (!(al_truthy(&(xao_proper_list_p(b1))) &&
            al_truthy(&(xao_valid_let_binds_with_p(b1, None, tctx))))) {
            None
        } else {
            let muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None));
            let iv0 = xao_intvars_del_mut_syms(muts, int_vars);
            let d = xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv0, muts, None, tctx);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, al_at(rec, 2), al_at(rec, 3), tctx)
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Congruence step under lambda: params and return prefix must match, and one body form differs under the
/// param-shadowed envs.
pub fn xao_vstep_lambda(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    if (!((xao_proper_list_len(from) >= 3) &&
        al_truthy(&(xao_list_len_eq(from, xao_proper_list_len(to)))))) {
        None
    } else {
        let (ok1, ps1, rpre1, body1) = xao_split_lambda_parts_with(from, tctx);
        let (ok2, ps2, rpre2, body2) = xao_split_lambda_parts_with(to, tctx);
        if (!(al_truthy(&(ok1)) && al_truthy(&(ok2)) && (ps1 == ps2) && (rpre1 == rpre2))) {
            None
        } else {
            let psh = xao_shadow_add_params(ps1, shadow);
            let muts = xao_collect_setq_vars_list(body1, None);
            let piv = xao_intvars_del_mut_syms(
                muts,
                xao_intvars_update_binder_params_al(ps1, int_vars, xao_tctx_caller_aliases(tctx))
            );
            let d = xao_find_single_diff_prefix(body1, body2, piv, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, psh, al_at(rec, 2), tctx)
                }
            } else {
                None
            }
        }
    }
}

/// Congruence step under mv-let/bind: identical valid binders, then either the RHS differs or one body form
/// differs under the binder-shadowed envs.
pub fn xao_vstep_mv_bind(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    if (!((xao_proper_list_len(from) >= 4) &&
        al_truthy(&(xao_list_len_eq(from, xao_proper_list_len(to)))) &&
        (head(tail(from)) == head(tail(to))) &&
        al_truthy(&(xao_proper_list_p(head(tail(from))))) &&
        al_truthy(&(xao_valid_typed_binders_with_p(head(tail(from)), tctx))))) {
        None
    } else {
        let rhs1 = nth(2, from);
        let rhs2 = nth(2, to);
        let body1 = tail(tail(tail(from)));
        let body2 = tail(tail(tail(to)));
        if (body1 == body2) {
            xao_verify_one_step_ctx_eff(rhs1, rhs2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if (rhs1 == rhs2) {
            let bsh = xao_shadow_add_params(head(tail(from)), shadow);
            let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(rhs1, None), int_vars);
            let biv = xao_bind_update_mv_intvars(head(tail(from)), rhs1, shadow, int_vars, iv0, tctx);
            let d = xao_find_single_diff_prefix(body1, body2, biv, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, bsh, al_at(rec, 2), tctx)
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Congruence step under case: either the scrutinee differs, or one clause with the same keys differs in
/// exactly one body form.
pub fn xao_vstep_case(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    let s1 = head(tail(from));
    let s2 = head(tail(to));
    let cs1 = tail(tail(from));
    let cs2 = tail(tail(to));
    if (cs1 == cs2) {
        xao_verify_one_step_ctx_eff(s1, s2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
    } else if (s1 == s2) {
        let d = xao_find_single_diff_loop(cs1, cs2, None);
        if d.is_none() {
            None
        } else {
            let c1 = head(tail(d));
            let c2 = tail(tail(d));
            if (!(pairp(c1) &&
                pairp(c2) &&
                al_truthy(&(xao_proper_list_p(c1))) &&
                al_truthy(&(xao_proper_list_p(c2))) &&
                pairp(tail(c1)) &&
                pairp(tail(c2)) &&
                (head(c1) == head(c2)))) {
                None
            } else {
                let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars);
                let db = xao_find_single_diff_prefix(tail(c1), tail(c2), iv0, None);
                if (!db.is_none()) {
                    {
                        let rec = tail(db);
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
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

/// Congruence step under match/recv-match: the scrutinee differs, an :after clause differs in its timeout or
/// body, or one same-pattern clause body differs under its pattern-bound envs (a :when guard never changes).
pub fn xao_vstep_match(hd: Val, from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    let is_m = al_eq(hd, sym("match"));
    let s1 = (if al_truthy(&(is_m)) { head(tail(from)) } else { None });
    let s2 = (if al_truthy(&(is_m)) { head(tail(to)) } else { None });
    let cs1 = (if al_truthy(&(is_m)) { tail(tail(from)) } else { tail(from) });
    let cs2 = (if al_truthy(&(is_m)) { tail(tail(to)) } else { tail(to) });
    if (al_truthy(&(is_m)) && (cs1 == cs2)) {
        xao_verify_one_step_ctx_eff(s1, s2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
    } else if ((!al_truthy(&(is_m))) || (s1 == s2)) {
        let d = xao_find_single_diff_loop(cs1, cs2, None);
        if d.is_none() {
            None
        } else {
            let c1 = head(tail(d));
            let c2 = tail(tail(d));
            if (!(pairp(c1) &&
                pairp(c2) &&
                al_truthy(&(xao_proper_list_p(c1))) &&
                al_truthy(&(xao_proper_list_p(c2))) &&
                pairp(tail(c1)) &&
                pairp(tail(c2)))) {
                None
            } else if ((!al_truthy(&(is_m))) &&
                pairp(head(c1)) &&
                pairp(head(c2)) &&
                symbolp(head(head(c1))) &&
                (string_downcase(head(head(c1)).to_string()) == ":after") &&
                (head(head(c1)) == head(head(c2)))) {
                let a1 = head(c1);
                let a2 = head(c2);
                if ((tail(c1) == tail(c2)) &&
                    pairp(tail(a1)) &&
                    pairp(tail(a2)) &&
                    (tail(tail(a1)) == tail(tail(a2)))) {
                    xao_verify_one_step_ctx_eff(head(tail(a1)), head(tail(a2)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
                } else if (a1 == a2) {
                    let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(tail(a1), None), int_vars);
                    let db = xao_find_single_diff_prefix(tail(c1), tail(c2), iv0, None);
                    if (!db.is_none()) {
                        {
                            let rec = tail(db);
                            xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if (!(head(c1) == head(c2))) {
                if (tail(c1) == tail(c2)) {
                    {
                        let iv0 = if al_truthy(&(is_m)) {
                            xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars)
                        } else {
                            int_vars
                        };
                        xao_t18_vstep_pat(head(c1), head(c2), rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
                    }
                } else {
                    None
                }
            } else {
                let pvars = xao_collect_match_pat_vars(head(c1), None);
                let csh = xao_shadow_add_syms(pvars, shadow);
                let scrut_ni = if (!al_truthy(&(is_m))) {
                    true
                } else {
                    xao_expr_may_be_non_int_ctx_p(s1, shadow, int_vars, tctx)
                };
                let iv0 = if al_truthy(&(is_m)) {
                    xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars)
                } else {
                    int_vars
                };
                let scrut_k = if al_truthy(&(is_m)) {
                    xao_scrutinee_pvar_kind_ctx(s1, scrut_ni, shadow, int_vars, tctx)
                } else {
                    sym("num")
                };
                let civ = xao_match_clause_iv(head(c1), (if al_truthy(&(is_m)) { s1 } else { None }), scrut_k, shadow, iv0, tctx);
                let db = xao_find_single_diff_prefix(tail(c1), tail(c2), civ, None);
                if (!db.is_none()) {
                    if (!(pairp(al_at(tail(db), 0)) &&
                            symbolp(head(al_at(tail(db), 0))) &&
                            (string_downcase((head(al_at(tail(db), 0))).to_string()) == ":when"))) {
                        {
                            let rec = tail(db);
                            xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, csh, al_at(rec, 2), tctx)
                        }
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

/// Congruence step under cond: exactly one same-length clause differs in one position, never in an else/t
/// test.
pub fn xao_vstep_cond(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    let d = xao_find_single_diff_prefix(tail(from), tail(to), int_vars, None);
    if d.is_none() {
        None
    } else {
        let drec = tail(d);
        let c1 = al_at(drec, 0);
        let c2 = al_at(drec, 1);
        let iv0 = al_at(drec, 2);
        if (!(pairp(c1) &&
            pairp(c2) &&
            al_truthy(&(xao_proper_list_p(c1))) &&
            al_truthy(&(xao_proper_list_p(c2))) &&
            al_truthy(&(xao_list_len_eq(c1, xao_proper_list_len(c2)))))) {
            None
        } else {
            let dc = xao_find_single_diff_prefix(c1, c2, iv0, None);
            if dc.is_none() {
                None
            } else {
                let crec = tail(dc);
                if ((al_at(crec, 0) == head(c1)) && (al_eq(head(c1), sym("else")) || al_eq(head(c1), true))) {
                    None
                } else {
                    xao_verify_one_step_ctx_eff(al_at(crec, 0), al_at(crec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(crec, 2), tctx)
                }
            }
        }
    }
}

/// Zero-trust congruence step verifier locating the single rewritten subterm across scoping, control forms, and effect/alias context `tctx`.
pub fn xao_verify_one_step_ctx_eff(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> Val {
    if (from == to) {
        None
    } else if al_truthy(&(xao_verify_root_step_k_ctx(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, None, tctx))) {
        true
    } else if (!(pairp(from) &&
        pairp(to) &&
        al_truthy(&(xao_proper_list_p(from))) &&
        al_truthy(&(xao_proper_list_p(to))) &&
        symbolp(head(from)) &&
        al_eq(head(from), head(to)))) {
        None
    } else {
        let hd = head(from);
        if al_eq(hd, sym("quote")) {
            None
        } else if al_eq(hd, sym("defvar")) {
            None
        } else if al_eq(hd, sym("->>")) {
            None
        } else if (al_eq(hd, sym("future")) &&
            al_truthy(&(xao_list_len_eq(from, 2))) &&
            al_truthy(&(xao_list_len_eq(to, 2)))) {
            xao_verify_one_step_ctx_eff(head(tail(from)), head(tail(to)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
            (xao_proper_list_len(from) >= 3) &&
            al_truthy(&(xao_list_len_eq(from, xao_proper_list_len(to))))) {
            xao_vstep_let(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if (al_eq(hd, sym("let*")) &&
            (xao_proper_list_len(from) >= 3) &&
            al_truthy(&(xao_list_len_eq(from, xao_proper_list_len(to))))) {
            xao_vstep_letstar(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if al_eq(hd, sym("lambda")) {
            xao_vstep_lambda(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if (al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) {
            xao_vstep_mv_bind(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if (al_eq(hd, sym("case")) &&
            (xao_proper_list_len(from) >= 2) &&
            al_truthy(&(xao_list_len_eq(from, xao_proper_list_len(to))))) {
            xao_vstep_case(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if ((al_eq(hd, sym("match")) || al_eq(hd, sym("recv-match"))) &&
            (xao_proper_list_len(from) >= (if al_eq(hd, sym("match")) { 2 } else { 1 })) &&
            al_truthy(&(xao_list_len_eq(from, xao_proper_list_len(to))))) {
            xao_vstep_match(hd, from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if (al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some"))) {
            xao_t18_vstep_some(hd, from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if (al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match"))) {
            xao_t18_vstep_ifmatch(hd, from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if (al_eq(hd, sym("cond")) && al_truthy(&(xao_list_len_eq(from, xao_proper_list_len(to))))) {
            xao_vstep_cond(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if al_eq(hd, sym("while")) {
            let iv_w = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(tail(from), None), int_vars);
            let d = xao_find_single_diff_loop(tail(from), tail(to), None);
            if (!d.is_none()) {
                xao_verify_one_step_ctx_eff(head(tail(d)), tail(tail(d)), rule_name, dir, law_map, impure_fns, shadow, iv_w, tctx)
            } else {
                None
            }
        } else if (al_eq(hd, sym("setq")) &&
            al_truthy(&(xao_list_len_eq(from, 3))) &&
            al_truthy(&(xao_list_len_eq(to, 3))) &&
            (head(tail(from)) == head(tail(to)))) {
            xao_verify_one_step_ctx_eff(nth(2, from), nth(2, to), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else {
            let d = xao_find_single_diff_prefix(tail(from), tail(to), int_vars, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
                }
            } else {
                None
            }
        }
    }
}

/// Zero-trust congruence step verifier without extra effect/alias context.
pub fn xao_verify_one_step_ctx(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val) -> Val {
    xao_verify_one_step_ctx_eff(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, None)
}

/// Verify a single equational rewrite step under empty lexical shadow and type environments.
pub fn xao_verify_one_step(from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val) -> Val {
    xao_verify_one_step_ctx_eff(from, to, rule_name, dir, law_map, impure_fns, HashMap::new(), HashMap::new(), None)
}

/// Replay and verify a sequential chain of proof steps from source expression to target expression.
pub fn xao_verify_chain_loop(cur: Val, target: Val, steps: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val) -> Val {
    xao_verify_chain_loop_k_ctx(cur, target, steps, law_map, impure_fns, shadow, int_vars, None, None)
}

/// Chain verifier for a def body root of declared class `k` under effect/alias context `tctx`.
pub fn xao_verify_chain_loop_k_ctx(cur: Val, target: Val, steps: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, k: Val, tctx: Val) -> Val {
    if steps.is_none() {
        (cur == target)
    } else {
        let st = head(steps);
        let sfrom = nth(0, st);
        let sto = nth(1, st);
        let srule = nth(2, st);
        let sdir = nth(3, st);
        if (!(cur == sfrom)) {
            None
        } else if (!(al_truthy(&(xao_verify_one_step_ctx_eff(sfrom, sto, srule, sdir, law_map, impure_fns, shadow, int_vars, tctx))) ||
            ((!k.is_none()) &&
                al_truthy(&(xao_verify_root_step_k_ctx(sfrom, sto, srule, sdir, law_map, impure_fns, shadow, int_vars, k, tctx)))))) {
            None
        } else {
            xao_verify_chain_loop_k_ctx(sto, target, tail(steps), law_map, impure_fns, shadow, int_vars, k, tctx)
        }
    }
}

/// Chain verifier for a def body root of declared class k without extra effect/alias context.
pub fn xao_verify_chain_loop_k(cur: Val, target: Val, steps: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, k: Val) -> Val {
    xao_verify_chain_loop_k_ctx(cur, target, steps, law_map, impure_fns, shadow, int_vars, k, None)
}

/// Independently verify an entire e-graph proof certificate under a lexical shadow and type context.
pub fn xao_verify_rewrite_ctx(orig_expr: Val, opt_expr: Val, proof_steps: Val, laws: Val, impure_fns: Val, shadow: Val, int_vars: Val) -> Val {
    if proof_steps.is_none() {
        (orig_expr == opt_expr)
    } else {
        let law_map = xao_build_law_map(laws);
        xao_verify_chain_loop(orig_expr, opt_expr, proof_steps, law_map, impure_fns, shadow, int_vars)
    }
}

/// Independently verify an equational proof certificate with an interprocedural impure-function map.
pub fn xao_verify_rewrite_with(orig_expr: Val, opt_expr: Val, proof_steps: Val, laws: Val, impure_fns: Val) -> Val {
    xao_verify_rewrite_ctx(orig_expr, opt_expr, proof_steps, laws, impure_fns, HashMap::new(), HashMap::new())
}

/// Independently verify an equational proof certificate under default empty environments.
pub fn xao_verify_rewrite(orig_expr: Val, opt_expr: Val, proof_steps: Val, laws: Val) -> Val {
    xao_verify_rewrite_ctx(orig_expr, opt_expr, proof_steps, laws, None, HashMap::new(), HashMap::new())
}

/// Independently re-check a literal-get rewrite of one expression (`o` rewritten to `n`) by a parallel walk: equal
/// subtrees pass, a node the law fires on must map to the rewrite of its selected value, opaque forms must be
/// untouched, and every other node must keep its head and arity with each subform re-checked under the binders it
/// sees. Any mismatch rejects the whole rewrite of the def.
pub fn xao_litget_verify(o: Val, n: Val, shadow: Val, int_vars: Val, impure_fns: Val) -> bool {
    if (o == n) {
        true
    } else if (!(pairp(o) && al_truthy(&(xao_proper_list_p(o))))) {
        None
    } else if al_truthy(&(xao_t15_lg_opaque_head_p(head(o)))) {
        None
    } else {
        let v = if symbolp(head(o)) {
            xao_t15_litget_step(o, shadow, int_vars, impure_fns)
        } else {
            sym("none")
        };
        if (!(al_eq(v, sym("none")))) {
            xao_litget_verify(v, n, shadow, int_vars, impure_fns)
        } else {
            if pairp(n) {
                if al_truthy(&(xao_proper_list_p(n))) {
                    if (head(o) == head(n)) {
                        if (xao_proper_list_len(o) == xao_proper_list_len(n)) {
                            xao_litget_verify_list(tail(o), tail(n), xao_t15_form_shadow(o, shadow), xao_t15_form_iv(o, int_vars), impure_fns)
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
    }
}

/// Pairwise xao-litget-verify over two equal-length lists of forms.
pub fn xao_litget_verify_list(os: Val, ns: Val, shadow: Val, int_vars: Val, impure_fns: Val) -> bool {
    if (os.is_none() && ns.is_none()) {
        true
    } else if (!(pairp(os) && pairp(ns))) {
        None
    } else if al_truthy(&(xao_litget_verify(head(os), head(ns), shadow, int_vars, impure_fns))) {
        xao_litget_verify_list(tail(os), tail(ns), shadow, int_vars, impure_fns)
    } else {
        None
    }
}

pub fn al_toplevel() {
    xao_builtin_law_suite((rx_fix(vec![cons(sym("x"), sym("fix"))]))(
        rx_tint(vec![cons(sym("x"), sym("total-int"))]),
        rx_tfix(vec![cons(sym("x"), sym("total-fix"))]),
        rxy_fix_int(vec![cons(sym("x"), sym("fix")), cons(sym("y"), sym("total-int"))]),
        rxy_tint(vec![cons(sym("x"), sym("total-int")), cons(sym("y"), sym("total-int"))]),
        rxy_fix(vec![cons(sym("x"), sym("fix")), cons(sym("y"), sym("total-fix"))]),
        rxy_tfix(vec![cons(sym("x"), sym("total-fix")), cons(sym("y"), sym("total-fix"))]),
        rxyz_tint(
            vec![
                cons(sym("x"), sym("total-int")),
                cons(sym("y"), sym("total-int")),
                cons(sym("z"), sym("total-int"))
            ]
        ),
        rxyz_tfix(
            vec![
                cons(sym("x"), sym("total-fix")),
                cons(sym("y"), sym("total-fix")),
                cons(sym("z"), sym("total-fix"))
            ]
        ),
        rc_total(vec![cons(sym("c"), sym("total"))]),
        rxs_total(vec![cons(sym("xs"), sym("total"))]),
        rab_total(vec![cons(sym("a"), sym("total")), cons(sym("b"), sym("total"))])
    ), xao_def_law(add_zero_r, None, x(), (x + 0), x, None, None, rx_fix), xao_def_law(add_zero_l, None, x(), (0 + x), x, None, None, rx_fix), xao_def_law(sub_zero_r, None, x(), (x - 0), x, None, None, rx_fix), xao_def_law(sub_self, None, x(), (x - x), 0, x(), None, rx_tint), xao_def_law(mul_one_r, None, x(), (x * 1), x, None, None, rx_fix), xao_def_law(mul_one_l, None, x(), (1 * x), x, None, None, rx_fix), xao_def_law(mul_zero_r, None, x(), (x * 0), 0, x(), None, rx_tint), xao_def_law(mul_zero_l, None, x(), (0 * x), 0, x(), None, rx_tint), xao_def_law(add_sub_cancel, None, x(y), ((x - y) + y), x, y(), None, rxy_fix_int), xao_def_law(sub_add_cancel, None, x(y), ((x + y) - y), x, y(), None, rxy_fix_int), xao_def_law(fxadd_zero_r, None, x(), al_wrap((x + 0)), x, None, None, rx_fix), xao_def_law(fxadd_zero_l, None, x(), al_wrap((0 + x)), x, None, None, rx_fix), xao_def_law(fxsub_zero_r, None, x(), al_wrap((x - 0)), x, None, None, rx_fix), xao_def_law(fxsub_self, None, x(), al_wrap((x - x)), 0, x(), None, rx_tfix), xao_def_law(fxadd_sub_cancel, None, x(y), al_wrap((al_wrap((x - y)) + y)), x, y(), None, rxy_fix), xao_def_law(fxsub_add_cancel, None, x(y), al_wrap((al_wrap((x + y)) - y)), x, y(), None, rxy_fix), xao_def_law(fxmul_one_r, None, x(), al_wrap((x * 1)), x, None, None, rx_fix), xao_def_law(fxmul_one_l, None, x(), al_wrap((1 * x)), x, None, None, rx_fix), xao_def_law(fxmul_zero_r, None, x(), al_wrap((x * 0)), 0, x(), None, rx_tfix), xao_def_law(fxmul_zero_l, None, x(), al_wrap((0 * x)), 0, x(), None, rx_tfix), xao_def_law(fxmul_2_r, None, x(), al_wrap((x * 2)), al_wrap((x << 1))), xao_def_law(fxmul_4_r, None, x(), al_wrap((x * 4)), al_wrap((x << 2))), xao_def_law(fxmul_8_r, None, x(), al_wrap((x * 8)), al_wrap((x << 3))), xao_def_law(fxmul_2_l, None, x(), al_wrap((2 * x)), al_wrap((x << 1))), xao_def_law(fxmul_4_l, None, x(), al_wrap((4 * x)), al_wrap((x << 2))), xao_def_law(fxmul_8_l, None, x(), al_wrap((8 * x)), al_wrap((x << 3))), xao_def_law(fxand_zero_r, None, x(), (x & 0), 0, x(), None, rx_tfix), xao_def_law(fxand_zero_l, None, x(), (0 & x), 0, x(), None, rx_tfix), xao_def_law(fxor_zero_r, None, x(), (x | 0), x, None, None, rx_fix), xao_def_law(fxor_zero_l, None, x(), (0 | x), x, None, None, rx_fix), xao_def_law(fxxor_zero_r, None, x(), (x ^ 0), x, None, None, rx_fix), xao_def_law(fxxor_zero_l, None, x(), (0 ^ x), x, None, None, rx_fix), xao_def_law(fxxor_self, None, x(), (x ^ x), 0, x(), None, rx_tfix), xao_def_law(fxshl_zero, None, x(), al_wrap((x << 0)), x, None, None, rx_fix), xao_def_law(fxshr_zero, None, x(), (x >> 0), x, None, None, rx_fix), xao_def_law(add_comm, true, x(y), (x + y), (y + x), x(y), x(y), rxy_tint, rxy_tint), xao_def_law(
        add_assoc,
        true,
        x(y, z),
        ((x + y) + z),
        (x + (y + z)),
        x(y, z),
        x(y, z),
        rxyz_tint,
        rxyz_tint
    ), xao_def_law(mul_comm, true, x(y), (x * y), (y * x), x(y), x(y), rxy_tint, rxy_tint), xao_def_law(
        mul_distrib,
        true,
        x(y, z),
        (x * (y + z)),
        ((x * y) + (x * z)),
        x(y, z),
        x(y, z),
        rxyz_tint,
        rxyz_tint
    ), xao_def_law(
        fxadd_comm,
        true,
        x(y),
        al_wrap((x + y)),
        al_wrap((y + x)),
        x(y),
        x(y),
        rxy_tfix,
        rxy_tfix
    ), xao_def_law(
        fxadd_assoc,
        true,
        x(y, z),
        al_wrap((al_wrap((x + y)) + z)),
        al_wrap((x + al_wrap((y + z)))),
        x(y, z),
        x(y, z),
        rxyz_tfix,
        rxyz_tfix
    ), xao_def_law(
        fxmul_comm,
        true,
        x(y),
        al_wrap((x * y)),
        al_wrap((y * x)),
        x(y),
        x(y),
        rxy_tfix,
        rxy_tfix
    ), xao_def_law(
        fxmul_distrib,
        true,
        x(y, z),
        al_wrap((x * al_wrap((y + z)))),
        al_wrap((al_wrap((x * y)) + al_wrap((x * z)))),
        x(y, z),
        x(y, z),
        rxyz_tfix,
        rxyz_tfix
    ), xao_def_law(if_true, None, a(b), (if true { a } else { b }), a), xao_def_law(if_false, None, a(b), (if al_truthy(&(None)) { a } else { b }), b), xao_def_law(if_same, None, c(a), (if al_truthy(&(c)) { a } else { a }), a, c(a), None, rc_total), xao_def_law(and_true, None, x(), (if true { x } else { None }), x), xao_def_law(and_false, None, x(), (if al_truthy(&(None)) { x } else { None }), None), xao_def_law(or_false, None, x(), (if al_truthy(&(None)) { None } else { x }), x), xao_def_law(or_true, None, x(), (if true { true } else { x }), true), xao_def_law(append_nil_l, None, xs(), append(None, xs), xs, None, None, rxs_total), xao_def_law(car_cons, None, a(b), head(cons(a, b)), a, b(), None, rab_total), xao_def_law(cdr_cons, None, a(b), tail(cons(a, b)), b, a(), None, rab_total));
}

