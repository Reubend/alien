// [Alien pure view (rust) | 54 fns, 0 structs | 0 effectful]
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

/// Every capability, outside any `!dyn` region: the context of top-level code, `--call`, actors and jit units.
pub fn xae_caps_all() -> i64 {
    767
}

/// Bit marking a `!dyn` trust region, in which calls keep the `!dyn` function's capabilities.
pub fn xae_caps_dyn_bit() -> i64 {
    256
}

/// Mask of one capability name without its `!` (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16, `actors`=32,
/// `jit`=64, `try`=128, `dyn`=256, `ffi`=512 and the composites), or -1 for a name it does not know.
pub fn xae_cap_name_mask(c: String) -> i64 {
    if (c == "io") {
        1
    } else if (c == "fs-ro") {
        2
    } else if (c == "fs-rw") {
        4
    } else if (c == "fs") {
        6
    } else if (c == "net") {
        8
    } else if (c == "exec") {
        16
    } else if (c == "actors") {
        32
    } else if (c == "jit") {
        64
    } else if (c == "try") {
        128
    } else if (c == "dyn") {
        256
    } else if (c == "ffi") {
        512
    } else if (c == "io+ffi") {
        513
    } else if (c == "io+fs-ro") {
        3
    } else if (c == "io+fs-rw") {
        5
    } else if (c == "pure") {
        0
    } else {
        -1
    }
}

/// Mask of one capability-clause symbol: a capability, or -1 for an effect variable, an unknown name or a non-symbol.
pub fn xae_cap_sym_mask(x: Val, effset: Val) -> i64 {
    if (!(symbolp(x) && (!x.is_none()) && al_truthy(&(xae_sym_bang_p(x))))) {
        -1
    } else {
        let s = string_downcase(x.to_string());
        if effset.contains_key(s) {
            -1
        } else {
            xae_cap_name_mask((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        }
    }
}

/// OR of the masks of a capability list, or -1 when any element is not a known capability.
pub fn xae_cap_list_mask(xs: Val, effset: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if (!pairp(xs)) {
        -1
    } else {
        let m = xae_cap_sym_mask(head(xs), effset);
        if (m < 0) {
            -1
        } else {
            xae_cap_list_mask(tail(xs), effset, (acc | m))
        }
    }
}

/// True when some parameter of a parameter list carries a type annotation.
pub fn xae_caps_typed_params_p(ps: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        true
    } else {
        xae_caps_typed_params_p(tail(ps))
    }
}

/// Capability mask of a capability clause (a `!cap` symbol or a list of them), or `typed`'s default when there is no
/// clause: 0 (pure) for typed code, -1 (keep the caller's context) for wholly untyped code. A clause naming an effect
/// variable or an unknown capability is -1.
pub fn xae_caps_spec_mask(spec: Val, effset: Val, typed: bool) -> i64 {
    if spec.is_none() {
        if al_truthy(&(typed)) {
            0
        } else {
            -1
        }
    } else if symbolp(spec) {
        xae_cap_sym_mask(spec, effset)
    } else {
        xae_cap_list_mask(spec, effset, 0)
    }
}

/// Capability clause at the head of a definition tail (after any `-> RetType`), or nil.
pub fn xae_caps_clause(after1: Val) -> Val {
    if (pairp(after1) &&
        pairp(tail(after1)) &&
        (al_truthy(&(xae_sym_bang_p(head(after1)))) ||
            (pairp(head(after1)) && al_truthy(&(xae_sym_bang_p(head(head(after1)))))))) {
        head(after1)
    } else {
        None
    }
}

/// Subset of header effect variables `effset` that actually appear in capability clause list `xs`.
pub fn xae_caps_spec_effset(xs: Val, effset: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        let s = string_downcase(head(xs).to_string());
        xae_caps_spec_effset(tail(xs), effset, (if effset.contains_key(s) { map_put(acc, s, true) } else { acc }))
    } else {
        xae_caps_spec_effset(tail(xs), effset, acc)
    }
}

/// Capability narrowing a `def` carries: its declared clause's mask, 0 (pure) for a typed or effect-polymorphic
/// definition without one, -1 (keep the caller's context) for a wholly untyped definition without one (gradual code,
/// which alien-eval runs without capability checks) or a clause naming an unknown capability. An effect-polymorphic
/// header yields `#(concrete-mask effect-param-indices)` restricted to the effect variables actually named in `spec`.
pub fn xae_caps_of_def(after1: Val, effset: Val, eps: Val, typed: bool, params: Val, wcons: Val) -> Val {
    let spec = xae_caps_clause(after1);
    if eps.is_none() {
        xae_caps_spec_mask(spec, HashMap::new(), typed)
    } else if spec.is_none() {
        0
    } else {
        let conc = xae_caps_concrete(spec, effset);
        let slist = (if pairp(spec) { spec } else { vec![spec] });
        let seff = xae_caps_spec_effset(slist, effset, HashMap::new());
        let idxs = xae_caps_eff_idxs(params, seff, 0, None);
        if (conc < 0) {
            -1
        } else if al_truthy(&(xae_caps_unbound_var_p(slist, params, seff))) {
            vec![conc, idxs, xae_t18b_caps_wspec(wcons, params, seff, None)]
        } else if idxs.is_none() {
            conc
        } else {
            vec![conc, idxs]
        }
    }
}

/// True when a clause names an effect variable no parameter annotation mentions: one a Wave-T18 `:where` constraint
/// determines from the instance's effects (`(def (f a !e :where (Store a !e)) ...)`). The call then narrows to the
/// clause's concrete capabilities plus the effects of the instances the constraints select for the arguments
/// (`xae-t18b-caps-wspec-ub`), never to the caller's whole context.
pub fn xae_caps_unbound_var_p(xs: Val, params: Val, effset: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        effset.contains_key(string_downcase(head(xs).to_string())) &&
        (!(al_truthy(&(xae_caps_params_mention_p(params, string_downcase(head(xs).to_string()))))))) {
        true
    } else {
        xae_caps_unbound_var_p(tail(xs), params, effset)
    }
}

/// True when some parameter annotation mentions the effect variable named `v`.
pub fn xae_caps_params_mention_p(ps: Val, v: String) -> bool {
    if (!pairp(ps)) {
        None
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        al_truthy(&(xae_caps_mentions_p(vec![head(tail(head(ps)))], map_put(HashMap::new(), v, true))))) {
        true
    } else {
        xae_caps_params_mention_p(tail(ps), v)
    }
}

/// OR of the concrete capabilities of a clause, skipping its effect variables, or -1 for an unknown capability.
pub fn xae_caps_concrete(spec: Val, effset: Val) -> i64 {
    if spec.is_none() {
        0
    } else if symbolp(spec) {
        if effset.contains_key(string_downcase(spec.to_string())) {
            0
        } else {
            xae_cap_sym_mask(spec, effset)
        }
    } else {
        xae_caps_concrete_list(spec, effset, 0)
    }
}

/// Worker of `xae-caps-concrete` over a clause list.
pub fn xae_caps_concrete_list(xs: Val, effset: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if (!pairp(xs)) {
        -1
    } else if (symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        effset.contains_key(string_downcase(head(xs).to_string()))) {
        xae_caps_concrete_list(tail(xs), effset, acc)
    } else {
        let m = xae_cap_sym_mask(head(xs), effset);
        if (m < 0) {
            -1
        } else {
            xae_caps_concrete_list(tail(xs), effset, (acc | m))
        }
    }
}

/// Indices of the parameters whose annotation mentions one of the header's effect variables.
pub fn xae_caps_eff_idxs(ps: Val, effset: Val, i: i64, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        al_truthy(&(xae_caps_mentions_p(vec![head(tail(head(ps)))], effset)))) {
        xae_caps_eff_idxs(tail(ps), effset, al_wrap((i + 1)), cons(i, acc))
    } else {
        xae_caps_eff_idxs(tail(ps), effset, al_wrap((i + 1)), acc)
    }
}

/// True when a type expression mentions a name of `effset`.
pub fn xae_caps_mentions_p(stk: Val, effset: Val) -> bool {
    if (!pairp(stk)) {
        None
    } else if symbolp(head(stk)) {
        if ((!head(stk).is_none()) && effset.contains_key(string_downcase(head(stk).to_string()))) {
            true
        } else {
            xae_caps_mentions_p(tail(stk), effset)
        }
    } else if pairp(head(stk)) {
        xae_caps_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), effset)
    } else {
        xae_caps_mentions_p(tail(stk), effset)
    }
}

/// Effective capabilities of a context: `!fs-rw` implies `!fs-ro`, as in the compiler's `xa-cap-allowed-p` and
/// `xa-air-cap-allowed-p`.
pub fn xae_caps_eff(ctx: i64) -> i64 {
    if ((ctx & 4) == 0) {
        ctx
    } else {
        (ctx | 2)
    }
}

/// Context a call runs in: unchanged for a callee that does not narrow (-1) and inside a `!dyn` region (whose dynamic
/// calls run with the `!dyn` function's own capabilities, the documented trust boundary), else the intersection of the
/// caller's effective context with the callee's capabilities, marked as a `!dyn` region when the callee declares
/// `!dyn`. A definition whose own body uses an undeclared capability is refused statically
/// (`xae-t12c-chk-direct`), so a `!dyn` region only runs what reaches it through first-class values.
pub fn xae_caps_narrow(ctx: i64, c: i64) -> i64 {
    if (c < 0) {
        ctx
    } else if (!((ctx & xae_caps_dyn_bit()) == 0)) {
        ctx
    } else if (!((c & xae_caps_dyn_bit()) == 0)) {
        ((xae_caps_eff(ctx) & c) | xae_caps_dyn_bit())
    } else {
        (xae_caps_eff(ctx) & c)
    }
}

/// True when a callee's capability narrowing `c` (an int, or an effect-polymorphic record) certainly keeps `ctx`.
pub fn xae_caps_keeps_p(ctx: i64, c: Val) -> bool {
    ((!vecp(c)) && (xae_caps_narrow(ctx, c) == ctx))
}

/// Narrowing of a call: an int stays itself; an effect-polymorphic record `#(concrete idxs)` becomes its concrete
/// capabilities plus the effect upper bounds of the arguments at `idxs`, or -1 when one of them is unknown.
pub fn xae_caps_resolve(c: Val, arg_vals: Val, genv: Val) -> i64 {
    if (!vecp(c)) {
        c
    } else if (c.len() > 2) {
        let u = xae_caps_resolve_idxs(al_at(c, 1), arg_vals, 0, genv, al_at(c, 0));
        if (u < 0) {
            (al_at(c, 0) | xae_t18b_caps_wspec_ub(al_at(c, 2), arg_vals, genv))
        } else {
            (u | xae_t18b_caps_wspec_ub(al_at(c, 2), arg_vals, genv))
        }
    } else {
        xae_caps_resolve_idxs(al_at(c, 1), arg_vals, 0, genv, al_at(c, 0))
    }
}

/// Worker of `xae-caps-resolve` over the effect-parameter indices.
pub fn xae_caps_resolve_idxs(idxs: Val, args: Val, i: i64, genv: Val, acc: i64) -> i64 {
    if idxs.is_none() {
        acc
    } else if (!pairp(args)) {
        -1
    } else if (i < head(idxs)) {
        xae_caps_resolve_idxs(idxs, tail(args), al_wrap((i + 1)), genv, acc)
    } else {
        let u = xae_caps_val_ub(head(args), genv);
        if (u < 0) {
            -1
        } else {
            xae_caps_resolve_idxs(tail(idxs), tail(args), al_wrap((i + 1)), genv, (acc | u))
        }
    }
}

/// Upper bound on the capabilities calling a function value can use, or -1 when unknown: a builtin's table entry, 0
/// for a constructor, a typed definition's declared capabilities, a lambda's direct effects (`xae-caps-lam-ub`).
pub fn xae_caps_val_ub(v: Val, genv: Val) -> i64 {
    if (!al_truthy(&(functionp(v)))) {
        -1
    } else {
        let desc = v();
        let k = al_at(desc, 0);
        if al_eq(k, sym("xae-builtin")) {
            xae_caps_bi_ub((al_at(desc, 1)).to_string())
        } else if al_eq(k, sym("xae-raw-ctor")) {
            0
        } else if (!(al_eq(k, sym("xae-clo")))) {
            -1
        } else {
            let c = al_vec_get_or(desc, 13, -1);
            if vecp(c) {
                -1
            } else if (c >= xae_caps_dyn_bit()) {
                if ((c & xae_caps_dyn_bit()) == 0) {
                    c
                } else {
                    -1
                }
            } else if (c >= 0) {
                c
            } else if (al_at(desc, 5) == "<lambda>") {
                xae_caps_lam_ub(desc, genv)
            } else {
                -1
            }
        }
    }
}

/// Capability mask a builtin's call needs, or -1 for `funcall` / `apply` (which run another function).
pub fn xae_caps_bi_ub(nm: String) -> i64 {
    if ((nm == "funcall") || (nm == "apply")) {
        -1
    } else {
        let cn = xae_bi_cap_name(nm);
        if cn.is_none() {
            0
        } else {
            xae_cap_name_mask(cn)
        }
    }
}

/// Upper bound on the capabilities a lambda's body uses directly, or -1 when it calls anything this scan cannot bound
/// (a local or captured function, an unmodeled form) or is larger than the scan budget.
pub fn xae_caps_lam_ub(desc: Val, genv: Val) -> i64 {
    xae_caps_scan(xae_caps_push_forms(al_at(desc, 2), xae_caps_param_names(al_at(desc, 1), None), None), al_at(desc, 3), genv, 0, 0)
}

/// Lowercase-insensitive names a parameter or binder list introduces.
pub fn xae_caps_param_names(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else if symbolp(head(ps)) {
        xae_caps_param_names(tail(ps), cons(head(ps), acc))
    } else if (pairp(head(ps)) && symbolp(head(head(ps)))) {
        xae_caps_param_names(tail(ps), cons(head(head(ps)), acc))
    } else {
        xae_caps_param_names(tail(ps), acc)
    }
}

/// Pushes each form of a body as a `(form . locals)` scan item.
pub fn xae_caps_push_forms(fs: Val, locals: Val, rem: Val) -> Val {
    if (!pairp(fs)) {
        rem
    } else {
        xae_caps_push_forms(tail(fs), locals, cons(cons(head(fs), locals), rem))
    }
}

/// True when `h` names a local of the scan or a binding of the closure's captured environment.
pub fn xae_caps_local_p(h: Val, locals: Val, clenv: Val) -> bool {
    al_or(xae_memq(h, locals), || (!((xae_lenv_find(h, clenv)).is_none())))
}

/// Special forms the lambda scan reads through (their operands are expressions).
pub fn xae_caps_plain_form_p(s: String) -> bool {
    (
        (s == "if") ||
        (
            (s == "progn") ||
            (
                (s == "and") ||
                (
                    (s == "or") ||
                    (
                        (s == "values") ||
                        (
                            (s == "with-arena") ||
                            ((s == "catch-return") || ((s == "return-val") || ((s == "__xa_vec_lit") || (s == "future"))))
                        )
                    )
                )
            )
        )
    )
}

/// Worklist scan of a lambda body for `xae-caps-lam-ub` (budget 64 compound forms).
pub fn xae_caps_scan(stk: Val, clenv: Val, genv: Val, n: i64, acc: i64) -> i64 {
    if (!pairp(stk)) {
        acc
    } else if (n > 64) {
        -1
    } else {
        let e = head(head(stk));
        let locals = tail(head(stk));
        let rem = tail(stk);
        if (!pairp(e)) {
            xae_caps_scan(rem, clenv, genv, n, acc)
        } else if (!(symbolp(head(e)) && (!head(e).is_none()))) {
            -1
        } else if al_truthy(&(xae_caps_local_p(head(e), locals, clenv))) {
            -1
        } else {
            xae_caps_scan_form(head(e), string_downcase(head(e).to_string()), e, locals, rem, clenv, genv, n, acc)
        }
    }
}

/// One compound form of the lambda scan, by head.
pub fn xae_caps_scan_form(h: Val, s: String, e: Val, locals: Val, rem: Val, clenv: Val, genv: Val, n: i64, acc: i64) -> i64 {
    if (s == "quote") {
        xae_caps_scan(rem, clenv, genv, al_wrap((n + 1)), acc)
    } else if al_truthy(&(xae_caps_plain_form_p(s))) {
        xae_caps_scan(xae_caps_push_forms(tail(e), locals, rem), clenv, genv, al_wrap((n + 1)), acc)
    } else if (s == "cond") {
        xae_caps_scan(xae_caps_push_clauses(tail(e), locals, rem), clenv, genv, al_wrap((n + 1)), acc)
    } else if ((s == "lambda") && pairp(tail(e))) {
        xae_caps_scan(xae_caps_push_forms(xae_t12s_body(tail(tail(e))), xae_caps_param_names(head(tail(e)), locals), rem), clenv, genv, al_wrap((n + 1)), acc)
    } else if ((s == "let") && pairp(tail(e))) {
        let l2 = xae_caps_param_names(head(tail(e)), locals);
        xae_caps_scan(xae_caps_push_inits(head(tail(e)), locals, xae_caps_push_forms(tail(tail(e)), l2, rem)), clenv, genv, al_wrap((n + 1)), acc)
    } else if ((s == "let*") && pairp(tail(e))) {
        let pr = xae_caps_push_letstar_inits(head(tail(e)), locals, rem);
        xae_caps_scan(xae_caps_push_forms(tail(tail(e)), head(pr), tail(pr)), clenv, genv, al_wrap((n + 1)), acc)
    } else {
        let g = xae_genv_bindings(genv).get(h);
        let u = (if g.is_none() { -1 } else { (if (((s == "funcall") || (s == "apply")) && pairp(tail(e))) { xae_caps_callee_ub(head(tail(e)), locals, clenv, genv) } else { xae_caps_val_ub_flat(g) }) });
        if (u < 0) {
            -1
        } else {
            xae_caps_scan(xae_caps_push_forms((if ((s == "funcall") || (s == "apply")) { tail(tail(e)) } else { tail(e) }), locals, rem), clenv, genv, al_wrap((n + 1)), (acc | u))
        }
    }
}

/// Upper bound of a global function value without scanning further lambdas.
pub fn xae_caps_val_ub_flat(g: Val) -> i64 {
    if (al_truthy(&(functionp(g))) &&
        al_eq(al_at(g(), 0), sym("xae-clo")) &&
        (vecp(al_vec_get_or(g(), 13, -1)) || (al_vec_get_or(g(), 13, -1) < 0))) {
        -1
    } else {
        xae_caps_val_ub(g, None)
    }
}

/// Upper bound of the callee operand of `funcall` / `apply` in a lambda scan: a global function name, else unknown.
pub fn xae_caps_callee_ub(f: Val, locals: Val, clenv: Val, genv: Val) -> i64 {
    if (symbolp(f) && (!f.is_none()) && (!(al_truthy(&(xae_caps_local_p(f, locals, clenv)))))) {
        let g = xae_genv_bindings(genv).get(f);
        if g.is_none() {
            -1
        } else {
            xae_caps_val_ub_flat(g)
        }
    } else {
        -1
    }
}

/// Pushes the elements of every `cond` clause.
pub fn xae_caps_push_clauses(cls: Val, locals: Val, rem: Val) -> Val {
    if (!pairp(cls)) {
        rem
    } else {
        xae_caps_push_clauses(tail(cls), locals, (if pairp(head(cls)) { xae_caps_push_forms(head(cls), locals, rem) } else { rem }))
    }
}

/// Pushes every binding initializer of a `let` binding list.
pub fn xae_caps_push_inits(bnds: Val, locals: Val, rem: Val) -> Val {
    if (!pairp(bnds)) {
        rem
    } else {
        xae_caps_push_inits(tail(bnds), locals, if (pairp(head(bnds)) && pairp(tail(head(bnds)))) {
            cons(cons(head(tail(head(bnds))), locals), rem)
        } else {
            rem
        })
    }
}

/// Pushes `let*` binding initializers sequentially, each seeing only earlier bindings, returning `(final-locals . stk)`.
pub fn xae_caps_push_letstar_inits(bnds: Val, locals: Val, rem: Val) -> Val {
    if (!pairp(bnds)) {
        cons(locals, rem)
    } else {
        let b = head(bnds);
        let nrem = (if (pairp(b) && pairp(tail(b))) { cons(cons(head(tail(b)), locals), rem) } else { rem });
        let nl = xae_caps_param_names(vec![b], locals);
        xae_caps_push_letstar_inits(tail(bnds), nl, nrem)
    }
}

/// Capability a builtin requires, mirroring `xa-op-required-cap` in src/xa_comp_traits_prepass.aln (keep in sync), or
/// nil for a pure builtin.
pub fn xae_bi_cap_name(nm: String) -> Val {
    if (nm.len() < 4) {
        None
    } else if ((nm == "print") ||
        (nm == "print-err") ||
        (nm == "read-line") ||
        (nm == "cli-args") ||
        (nm == "sys-argv") ||
        (nm == "sys-time-ns") ||
        (nm == "sys-wall-seconds") ||
        (nm == "write-stdout")) {
        "io"
    } else if ((nm == "read-file") ||
        (nm == "mmap-file") ||
        (nm == "sys-stat") ||
        (nm == "sys-readdir") ||
        (nm == "sys-lstat") ||
        (nm == "sys-readlink") ||
        (nm == "sys-getcwd") ||
        (nm == "sys-random-bytes")) {
        "fs-ro"
    } else if ((nm == "write-file") ||
        (nm == "append-file") ||
        (nm == "bytes-write-file") ||
        (nm == "sys-mkdir") ||
        (nm == "sys-rename") ||
        (nm == "sys-unlink") ||
        (nm == "xa-write-elf-raw")) {
        "fs-rw"
    } else if ((nm == "spawn") ||
        (nm == "self") ||
        (nm == "send") ||
        (nm == "recv") ||
        (nm == "recv-timeout") ||
        (nm == "monitor") ||
        (nm == "pmap")) {
        "actors"
    } else if ((nm == "make-pid") || (nm == "node-listen") || (nm == "node-connect")) {
        "net"
    } else if ((nm == "sys-exec") ||
        (nm == "proc-spawn") ||
        (nm == "proc-write") ||
        (nm == "proc-read-line") ||
        (nm == "proc-wait")) {
        "exec"
    } else if (nm == "xa-try") {
        "try"
    } else if ((nm == "xa-jit-call") ||
        (nm == "xa-jit-sandbox") ||
        (nm == "xa-jit-sandbox-stats") ||
        (nm == "xa-jit-sandbox-isolated")) {
        "jit"
    } else {
        xae_bi_cap_name_2(nm)
    }
}

/// Second half of `xae-bi-cap-name`: the prefix families (`ffi-`, `fd-`, `unix-`, `uring-`, `shm-ring-`) and the
/// raw-fd builtins.
pub fn xae_bi_cap_name_2(nm: String) -> Val {
    if (nm == "sys-fd-read-bytes") {
        "io+fs-ro"
    } else if (nm == "sys-fd-write-bytes") {
        "io+fs-rw"
    } else if ((nm == "sys-fd-read-ptr") || (nm == "sys-fd-read-exact-ptr") || (nm == "sys-fd-write-ptr")) {
        "io+ffi"
    } else if (al_truthy(&(xae_str_pfx_p(nm, "ffi-"))) &&
        (!(nm == "ffi-null-ptr")) &&
        (!(nm == "ffi-ptr-null?")) &&
        (!(nm == "ffi-callback"))) {
        "ffi"
    } else if ((nm == "fd-pread") ||
        (nm == "fd-pread-u8") ||
        (nm == "fd-size") ||
        al_truthy(&(xae_str_pfx_p(nm, "fd-mmap"))) ||
        (nm == "fd-munmap")) {
        "fs-ro"
    } else if al_truthy(&(xae_str_pfx_p(nm, "fd-"))) {
        "fs-rw"
    } else if (al_truthy(&(xae_str_pfx_p(nm, "unix-"))) || al_truthy(&(xae_str_pfx_p(nm, "shm-ring-")))) {
        "net"
    } else if ((nm == "uring-batch-pwrite-sync") || (nm == "uring-ring-pwrite-sync")) {
        "fs-rw"
    } else if al_truthy(&(xae_str_pfx_p(nm, "uring-"))) {
        "fs-ro"
    } else {
        None
    }
}

/// True for a raw-fd byte builtin call on a literal stdio fd (0, 1 or 2), which needs only `io`, as the compiler's
/// `xa-op-call-required-cap` reads it.
pub fn xae_bi_stdio_call_p(nm: String, args: Val) -> bool {
    (
        ((nm == "sys-fd-read-bytes") || (nm == "sys-fd-write-bytes")) &&
        (
            pairp(args) &&
            (numberp(head(args)) && ((!f64p(head(args))) && ((head(args) >= 0) && (head(args) <= 2))))
        )
    )
}

/// Raises the capability error when the running function's context does not allow builtin `bname`'s capability, so
/// the effect never runs; returns t otherwise. Pure builtins and an unrestricted context pass at once; `!fs-rw`
/// grants `!fs-ro` (`xae-caps-eff`).
pub fn xae_caps_check(bname: Val, args: Val, genv: Val) -> Val {
    let ctx = xae_caps_eff(xae_genv_caps(genv));
    if (ctx == xae_caps_all()) {
        true
    } else {
        let nm = bname.to_string();
        let cn = (if al_truthy(&(xae_bi_stdio_call_p(nm, args))) { "io" } else { xae_bi_cap_name(nm) });
        let m = (if cn.is_none() { 0 } else { xae_cap_name_mask(cn) });
        if ((m <= 0) || ((ctx & m) == m)) {
            true
        } else {
            xae_raise(concat("Capability error: ", nm, " requires !", cn, ", which the running function does not declare (functions are pure by default; an effect", " reached through a first-class value is charged to the function that runs it)"))
        }
    }
}

/// Display of a capability clause as the compiler prints it (`!dyn`, `(!actors !try)`).
pub fn xae_t12c_clause_disp(spec: Val) -> String {
    string_downcase(xae_format_sexp(spec))
}

/// Raises the compiler's capability diagnostic for a definition whose own body needs capability `cn`.
pub fn xae_t12c_fail(fname: String, cn: String, spec: Val) -> Val {
    xae_raise(
        if spec.is_none() {
            concat("Capability error in ", fname, ": requires !", cn, " (functions are pure by default; annotate !", cn, " if intended)")
        } else {
            concat("Capability error in ", fname, ": requires !", cn, " not in ", xae_t12c_clause_disp(spec))
        }
    )
}

/// First part of capability name `cn` (`io`, or the parts of a composite such as `io+fs-rw`) that effective mask
/// `m` does not grant, or nil when it grants every part.
pub fn xae_t12c_missing_part(cn: String, m: i64) -> Val {
    let parts = xae_t12e_cap_parts(cn, 0, 0, None);
    xae_t12c_missing_loop(parts, m)
}

/// Worker of `xae-t12c-missing-part` over `!`-prefixed part names.
pub fn xae_t12c_missing_loop(ps: Val, m: i64) -> Val {
    if (!pairp(ps)) {
        None
    } else {
        let nm = (&head(ps)[1..head(ps).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let pm = xae_cap_name_mask(nm);
        if ((pm >= 0) && ((m & pm) == pm)) {
            xae_t12c_missing_loop(tail(ps), m)
        } else {
            nm
        }
    }
}

/// Capability an unshadowed call head needs (with the stdio raw-fd rule), or nil.
pub fn xae_t12c_head_cap(hn: String, args: Val, shadow: Val, cx: Val) -> Val {
    if (shadow.contains_key(hn) ||
        (al_map_get_or(xae_t12s_cx_counts(cx), hn, 0) > 0) ||
        xae_t12s_cx_sigs(cx).contains_key(hn)) {
        None
    } else if al_truthy(&(xae_bi_stdio_call_p(hn, args))) {
        "io"
    } else if (((hn == "funcall") || (hn == "apply")) &&
        pairp(args) &&
        symbolp(head(args)) &&
        (!head(args).is_none())) {
        xae_t12c_head_cap(string_downcase(head(args).to_string()), None, shadow, cx)
    } else {
        xae_bi_cap_name(hn)
    }
}

/// Scope extended with every name a binder list introduces.
pub fn xae_t12c_shadow_binders(bs: Val, shadow: Val) -> Val {
    if (!pairp(bs)) {
        shadow
    } else if al_truthy(&(xae_t12s_nm(head(bs)))) {
        xae_t12c_shadow_binders(tail(bs), map_put(shadow, xae_t12s_nm(head(bs)), true))
    } else if pairp(head(bs)) {
        xae_t12c_shadow_binders(tail(bs), xae_t12s_bind_all_syms(vec![head(head(bs))], shadow))
    } else {
        xae_t12c_shadow_binders(tail(bs), shadow)
    }
}

/// Pushes each form with scope `shadow` onto the direct-effect scan worklist.
pub fn xae_t12c_push(fs: Val, shadow: Val, rem: Val) -> Val {
    if (!pairp(fs)) {
        rem
    } else {
        xae_t12c_push(tail(fs), shadow, cons(cons(head(fs), shadow), rem))
    }
}

/// Pushes the bodies of `case` / `match` clauses (never `case` keys); `pat` binds each clause's pattern symbols.
pub fn xae_t12c_push_arms(cls: Val, shadow: Val, pat: bool, rem: Val) -> Val {
    if (!pairp(cls)) {
        rem
    } else {
        xae_t12c_push_arms(tail(cls), shadow, pat, if pairp(head(cls)) {
            xae_t12c_push(tail(head(cls)), (if al_truthy(&(pat)) { xae_t12s_bind_all_syms(vec![head(head(cls))], shadow) } else { shadow }), rem)
        } else {
            rem
        })
    }
}

/// Worklist scan of a definition body for the capabilities it needs directly (lambda bodies and `xa-try` thunks
/// included, as the compiler charges them to the enclosing definition); calls the checker `k` on each one.
pub fn xae_t12c_scan(stk: Val, cx: Val, fname: String, m: i64, spec: Val) -> Val {
    if (!pairp(stk)) {
        true
    } else {
        let e = head(head(stk));
        let sh = tail(head(stk));
        let rem = tail(stk);
        let hn = xae_t12s_hd(e);
        if (!pairp(e)) {
            xae_t12c_scan(rem, cx, fname, m, spec)
        } else if hn.is_none() {
            xae_t12c_scan(xae_t12c_push(e, sh, rem), cx, fname, m, spec)
        } else if sh.contains_key(hn) {
            xae_t12c_scan(xae_t12c_push(tail(e), sh, rem), cx, fname, m, spec)
        } else {
            xae_t12c_scan(xae_t12c_step(hn, e, sh, rem, cx, fname, m, spec), cx, fname, m, spec)
        }
    }
}

/// One form of `xae-t12c-scan`: returns the new worklist, raising on a capability the definition does not declare.
pub fn xae_t12c_step(hn: String, e: Val, sh: Val, rem: Val, cx: Val, fname: String, m: i64, spec: Val) -> Val {
    if (al_truthy(&(xae_t12s_opaque_p(hn))) ||
        al_truthy(&(xae_t12s_def_head_p(hn))) ||
        (hn == "requires") ||
        (hn == "ensures") ||
        (hn == "decreases")) {
        rem
    } else if ((hn == "lambda") && pairp(tail(e))) {
        xae_t12c_push(xae_t12s_body(tail(tail(e))), xae_t12c_shadow_binders(head(tail(e)), sh), rem)
    } else if (((hn == "let") || (hn == "par-let")) && pairp(tail(e))) {
        let s2 = xae_t12c_shadow_binders(head(tail(e)), sh);
        xae_t12c_push(tail(tail(e)), s2, xae_t12c_push(xae_t12c_inits(head(tail(e)), None), sh, rem))
    } else if ((hn == "let*") && pairp(tail(e))) {
        let pr = xae_t12c_push_letstar_inits(head(tail(e)), sh, rem);
        xae_t12c_push(tail(tail(e)), head(pr), tail(pr))
    } else if (((hn == "bind") || (hn == "mv-let")) && pairp(tail(e)) && pairp(tail(tail(e)))) {
        cons(
            cons(nth(2, e), sh),
            xae_t12c_push(tail(tail(tail(e))), xae_t12c_shadow_binders(head(tail(e)), sh), rem)
        )
    } else if ((hn == "case") && pairp(tail(e))) {
        cons(cons(head(tail(e)), sh), xae_t12c_push_arms(tail(tail(e)), sh, None, rem))
    } else if ((hn == "match") && pairp(tail(e))) {
        cons(cons(head(tail(e)), sh), xae_t12c_push_arms(tail(tail(e)), sh, true, rem))
    } else if (hn == "recv-match") {
        xae_t12c_push_arms(tail(e), sh, true, rem)
    } else {
        let cn = xae_t12c_head_cap(hn, tail(e), sh, cx);
        let miss = (if cn.is_none() { None } else { xae_t12c_missing_part(cn, m) });
        if miss.is_none() {
            xae_t12c_push(tail(e), sh, rem)
        } else {
            xae_t12c_fail(fname, miss, spec)
        }
    }
}

/// Initializer expressions of a binding list.
pub fn xae_t12c_inits(bnds: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        acc
    } else {
        xae_t12c_inits(tail(bnds), if (pairp(head(bnds)) && pairp(tail(head(bnds)))) {
            cons(head(tail(head(bnds))), acc)
        } else {
            acc
        })
    }
}

/// Pushes `let*` initializers sequentially so each initializer sees only earlier binders, returning `(final-sh . stk)`.
pub fn xae_t12c_push_letstar_inits(bnds: Val, sh: Val, rem: Val) -> Val {
    if (!pairp(bnds)) {
        cons(sh, rem)
    } else {
        let b = head(bnds);
        let nrem = (if (pairp(b) && pairp(tail(b))) { cons(cons(head(tail(b)), sh), rem) } else { rem });
        let nsh = xae_t12c_shadow_binders(vec![b], sh);
        xae_t12c_push_letstar_inits(tail(bnds), nsh, nrem)
    }
}

/// Static check of one definition's own body: a typed or capability-annotated definition that directly uses an
/// effectful builtin its clause does not grant (effect variables grant nothing concrete, `!dyn` grants no
/// capability, `!fs-rw` grants `!fs-ro`) is refused with the compiler's diagnostic. Wholly untyped definitions
/// without a clause (gradual code), names defined more than once and clauses naming unknown capabilities are skipped.
pub fn xae_t12c_chk_def(fname: String, params: Val, tail_2: Val, effset: Val, typed: bool, cx: Val) -> Val {
    let rest = xae_t12s_body(tail_2);
    let spec = xae_caps_clause(rest);
    let conc = xae_caps_concrete(spec, effset);
    if ((spec.is_none() && (!al_truthy(&(typed)))) ||
        (conc < 0) ||
        (al_map_get_or(xae_t12s_cx_counts(cx), string_downcase(fname), 0) > 1)) {
        true
    } else {
        xae_t12c_scan(xae_t12c_push((if spec.is_none() { rest } else { tail(rest) }), xae_t12c_shadow_binders(params, HashMap::new()), None), cx, fname, xae_caps_eff((conc & (xae_caps_all() ^ xae_caps_dyn_bit()))), spec)
    }
}

/// Static check of a concrete single-type `(impl (Trait Type) (def m ...) ...)`: each method's own body, named as
/// the compiler names the lowered method (`__xat_impl_<trait>_<type>_<m>`).
pub fn xae_t12c_chk_impl(args: Val, cx: Val) -> Val {
    let hdr = (if pairp(args) { head(args) } else { None });
    if (pairp(hdr) &&
        al_truthy(&(xae_t12s_nm(head(hdr)))) &&
        pairp(tail(hdr)) &&
        al_truthy(&(xae_t12s_nm(head(tail(hdr))))) &&
        tail(tail(hdr)).is_none()) {
        xae_t12c_chk_impl_defs(tail(args), concat("__xat_impl_", xae_t12s_nm(head(hdr)), "_", xae_t12s_nm(head(tail(hdr))), "_"), cx)
    } else {
        true
    }
}

/// Checks every `def` member of an impl body.
pub fn xae_t12c_chk_impl_defs(ds: Val, pfx: String, cx: Val) -> Val {
    if (!pairp(ds)) {
        true
    } else {
        let d = head(ds);
        if (al_truthy(&(xae_t12s_def_head_p(xae_t12s_hd(d)))) &&
            pairp(tail(d)) &&
            al_truthy(&(xae_t12s_nm(head(tail(d))))) &&
            pairp(tail(tail(d)))) {
            xae_t12c_chk_def(concat(pfx, xae_t12s_nm(head(tail(d)))), nth(2, d), tail(tail(tail(d))), HashMap::new(), true, cx);
        } else {
            true;
        }
        xae_t12c_chk_impl_defs(tail(ds), pfx, cx)
    }
}

