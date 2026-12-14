// [Alien pure view (rust) | 216 fns, 0 structs | 6 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of strings (escaped chunks, formatted lines, exports, CLI argv, suite names).
pub type XaeStrList = Vec<String>;

/// List of symbols (builtin names, parameter lists, symbol key lists).
pub type XaeSymList = Vec<Symbol>;

/// Set of string keys (type params, alias DFS sets, module export/def sets, lexical shadow sets).
pub type XaeStrSet = HashMap<String, bool>;

/// String-to-string lookup table (module privacy maps).
pub type XaeStrMap = HashMap<String, String>;

/// String-to-integer lookup table (module type-arity maps, macro gensym ownership maps).
pub type XaeStrIntMap = HashMap<String, i64>;

/// Symbol-keyed table holding arbitrary evaluator values (global bindings, struct/type registry).
pub type XaeSymMap = HashMap<Symbol, Val>;

/// Pair of strings (module prefix and local name).
pub type XaeStrPair = (String, String);

/// Lexical environment association list mapping bound symbols to runtime values.
pub type XaeLenv = Vec<(Symbol, Val)>;

/// Token stream or iterative formatter work stack of tagged items (tag-code . payload).
pub type XaeTaggedList = Vec<(i64, Val)>;

/// Interpreted callable (closure, builtin, or future) represented as a 0-arg descriptor thunk.
pub type XaeCallable = Box<dyn Fn() -> Vec<Val>>;

/// Result pair from high-level try helpers: (ok-bool . value-or-error-msg).
pub type XaeTryRes = (bool, Val);

/// Polymorphic predicate function type used by higher-order list helpers.
pub type XaePred<A> = Box<dyn Fn(A) -> bool>;

/// Unforgeable marker tagging normal return values inside catch-return envelopes.
pub fn xae_ok_sentinel() -> Val {
    None
}

/// Unforgeable marker tagging (return-val ...) unwind envelopes inside catch-return.
pub fn xae_ret_sentinel() -> Val {
    None
}

/// Unforgeable marker tagging raised runtime errors across catch-return boundaries.
pub fn xae_err_sentinel() -> Val {
    None
}

/// Unforgeable cons-head marker distinguishing packed multi-values from ordinary lists.
pub fn xae_mv_sentinel() -> Val {
    None
}

/// Unforgeable cons-head marker tagging a lambda's single `-> T` return guard, distinct from (mv ...) slot guards.
pub fn xae_lam_ret_tag() -> Val {
    None
}

/// Unforgeable vector-slot-0 marker identifying interpreted future thunks.
pub fn xae_future_sentinel() -> Val {
    None
}

/// Unforgeable vector-slot-0 marker distinguishing genuine unboxed raw-struct instances from plain boxed vectors.
pub fn xae_raw_struct_tag() -> Val {
    None
}

/// Unforgeable vector-slot-0 marker distinguishing maps carrying NaN-containing keys from plain boxed vectors.
pub fn xae_nan_map_tag() -> Val {
    None
}

/// Wraps an inner struct vector (#(__struct_name f1 ... fn)) as a genuine unboxed raw-i64 or raw-f64 struct instance.
pub fn xae_make_raw_struct(rkind: Symbol, inner: Vec<Val>) -> Vec<Val> {
    vec![xae_raw_struct_tag, rkind, inner]
}

/// Recognizes genuine unboxed raw-struct instances without matching user-forged boxed vectors.
pub fn xae_raw_struct_p(v: Val) -> bool {
    (vecp(v) && ((v.len() == 3) && al_eq(al_at(v, 0), xae_raw_struct_tag)))
}

/// Returns the raw-struct kind ('raw-i64 or 'raw-f64) stored on a genuine raw-struct wrapper.
pub fn xae_raw_struct_rkind(v: Vec<Val>) -> Symbol {
    al_at(v, 1)
}

/// Returns the inner #(__struct_name f1 ... fn) payload vector of a genuine raw-struct wrapper.
pub fn xae_raw_struct_inner(v: Vec<Val>) -> Vec<Val> {
    al_at(v, 2)
}

/// Wraps a base host map and a non-empty list of (key . val) entries whose keys contain IEEE NaN.
pub fn xae_make_nan_map(base: HashMap<Val, Val>, nans: Vec<Val>) -> Vec<Val> {
    vec![xae_nan_map_tag, base, nans]
}

/// Recognizes wrapped maps carrying NaN-containing keys without matching user-forged boxed vectors.
pub fn xae_nan_map_p(v: Val) -> bool {
    (vecp(v) && ((v.len() == 3) && al_eq(al_at(v, 0), xae_nan_map_tag)))
}

/// Returns the non-NaN host map inside a wrapped nan-map.
pub fn xae_nan_map_base(v: Vec<Val>) -> HashMap<Val, Val> {
    al_at(v, 1)
}

/// Returns the (key . val) list of NaN-key entries inside a wrapped nan-map.
pub fn xae_nan_map_entries(v: Vec<Val>) -> Vec<Val> {
    al_at(v, 2)
}

/// Recognizes any user map value (native host map or wrapped nan-map).
pub fn xae_mapp(v: Val) -> bool {
    (if mapp(v) { true } else { xae_nan_map_p(v) })
}

/// Recognizes any user vector value (boxed vec or raw-struct wrapper, excluding wrapped nan-maps).
pub fn xae_vecp(v: Val) -> bool {
    (vecp(v) && (!al_truthy(&(xae_nan_map_p(v)))))
}

/// Recognizes a plain boxed vector (excluding raw-struct wrappers and wrapped nan-maps).
pub fn xae_plain_vec_p(v: Val) -> bool {
    (vecp(v) && ((!al_truthy(&(xae_raw_struct_p(v)))) && (!al_truthy(&(xae_nan_map_p(v))))))
}

/// Returns the total entry count of a native host map or wrapped nan-map.
pub fn xae_map_len_val(m: Val) -> i64 {
    if al_truthy(&(xae_nan_map_p(m))) {
        al_wrap((xae_nan_map_base(m).len() + xae_nan_map_entries(m).len()))
    } else {
        m.len()
    }
}

/// Returns the underlying payload vector for either a genuine raw-struct wrapper or a plain boxed vec.
pub fn xae_vec_unwrap(v: Vec<Val>) -> Vec<Val> {
    if al_truthy(&(xae_raw_struct_p(v))) {
        al_at(v, 2)
    } else {
        v
    }
}

/// Unwinds evaluation to the enclosing evaluator boundary with an error envelope.
pub fn xae_raise(msg: String) -> Val {
    return cons(xae_err_sentinel, msg);
}

/// Errors the compiled runtime reports WITHOUT a trailing newline (user (error ...) and parse-lisp errors): xa-try must return
/// exactly the same string as compiled code, so these are carried as #(nonl msg) and unwrapped at the boundaries.
pub fn xae_raise_nonl(msg: String) -> Val {
    return cons(xae_err_sentinel, vec![sym("nonl"), msg]);
}

/// Unwraps the raw error string from either a plain message or a #(nonl msg) wrapper.
pub fn xae_err_text(m: Val) -> Val {
    if vecp(m) {
        al_at(m, 1)
    } else {
        m
    }
}

/// Recognizes packed multi-value envelopes produced by (values ...) with 2+ results.
pub fn xae_mvp(v: Val) -> bool {
    (pairp(v) && al_eq(head(v), xae_mv_sentinel))
}

/// Truncates a multi-value envelope to its primary (first) value for single-value contexts.
pub fn xae_single(v: Val) -> Val {
    if (pairp(v) && al_eq(head(v), xae_mv_sentinel)) {
        al_list_head_or(tail(v), None)
    } else {
        v
    }
}

/// Checks whether an integer fits in Alien's signed 61-bit tagged fixnum range (O(1) tag check).
pub fn xae_fix61p(n: Val) -> Val {
    fixnump(n)
}

/// Inline single-value extraction macro avoiding function-call overhead on non-pair values.
// macro
pub fn xae_single_m(v: Val) -> Val {
    vec![sym("let"), vec![vec![sym("_v#"), v]], vec![sym("if"), vec![sym("and"), vec![sym("pairp"), sym("_v#")], vec![sym("eq"), vec![sym("car"), sym("_v#")], sym("xae-mv-sentinel")]], vec![sym("list-head-or"), vec![sym("cdr"), sym("_v#")], None], sym("_v#")]]
}

/// Inline recursion-depth cap check macro avoiding non-inlined helper calls on every expression.
// macro
pub fn xae_depth_limit_m(d: Val, genv: Val) -> Val {
    vec![sym("and"), vec![sym("fx>="), d, 2500], vec![sym("or"), vec![sym("fx>="), d, 12000], vec![sym("at"), genv, 4]]]
}

/// Wraps an arbitrary-precision integer modulo 2^61 into signed 61-bit fixnum range.
pub fn xae_to_fix61(n: Val) -> Val {
    if al_truthy(&(xae_fix61p(n))) {
        n
    } else {
        let m = al_mod(n, 2305843009213693952);
        if (m >= 1152921504606846976) {
            (m - 2305843009213693952)
        } else {
            m
        }
    }
}

/// Interpreted closures and builtins are represented as native 0-arg pure closures
/// returning a descriptor vector, so native functionp/vecp/pairp/mapp/pidp/eq/equal
/// all behave with 100% exact parity without tag collisions or escaping effects.
/// True when tail expression `e` cannot perform a tail call to a user closure (assuming hot builtins are unshadowed).
// local
fn xae_expr_no_tc_p(e: Val) -> bool {
    if (!pairp(e)) {
        true
    } else if (!symbolp(head(e))) {
        None
    } else {
        let __xar_case_k = head(e);
        if __xar_case_k == sym("+") || __xar_case_k == sym("-") || __xar_case_k == sym("*") || __xar_case_k == sym("=") || __xar_case_k == sym("<") || __xar_case_k == sym(">") || __xar_case_k == sym("<=") || __xar_case_k == sym(">=") || __xar_case_k == sym("fx+") || __xar_case_k == sym("fx-") || __xar_case_k == sym("fx*") || __xar_case_k == sym("fx=") || __xar_case_k == sym("fx<") || __xar_case_k == sym("fx>") || __xar_case_k == sym("fx<=") || __xar_case_k == sym("fx>=") || __xar_case_k == sym("f64+") || __xar_case_k == sym("f64-") || __xar_case_k == sym("cons") || __xar_case_k == sym("car") || __xar_case_k == sym("cdr") || __xar_case_k == sym("cadr") || __xar_case_k == sym("cddr") || __xar_case_k == sym("list") || __xar_case_k == sym("null") || __xar_case_k == sym("not") || __xar_case_k == sym("eq") || __xar_case_k == sym("equal") || __xar_case_k == sym("numberp") || __xar_case_k == sym("symbolp") || __xar_case_k == sym("pairp") || __xar_case_k == sym("stringp") || __xar_case_k == sym("quote") {
            true
        } else if __xar_case_k == sym("if") {
            if pairp(tail(e)) {
                if pairp(tail(tail(e))) {
                    if al_truthy(&(xae_expr_no_tc_p(head(tail(tail(e)))))) {
                        if tail(tail(tail(e))).is_none() {
                            true
                        } else {
                            if pairp(tail(tail(tail(e)))) {
                                if tail(tail(tail(tail(e)))).is_none() {
                                    xae_expr_no_tc_p(head(tail(tail(tail(e)))))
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
        } else {
            None
        }
    }
}

/// True when the last expression of implicit progn `body` cannot tail-call a user closure.
// local
fn xae_body_no_tc_p(body: Val) -> bool {
    if (!pairp(body)) {
        true
    } else if tail(body).is_none() {
        xae_expr_no_tc_p(head(body))
    } else {
        xae_body_no_tc_p(tail(body))
    }
}

/// Precomputes closure dispatch bitmask: bit0=has-contracts, bit1=has-ptypes, bit2=has-ret-type,
/// bit4=is-variadic, bit6=has-length-guards, bit7=body-no-tail-call (bit3=typed-lambda, bit5=shadows-hot-bi).
pub fn xae_clo_flags(reqs: Val, ens: Val, decs: Val, ptypes: Val, rt: Val, rest_idx: i64) -> i64 {
    let f0 = (if ((!reqs.is_none()) || (!ens.is_none()) || (!decs.is_none())) { 1 } else { 0 });
    let f1 = (if (!ptypes.is_none()) { (f0 | 2) } else { f0 });
    let has_rt = (
        (!rt.is_none()) &&
        ((rt == "any") || ((rt == "bool") || (!al_truthy(&(xae_pt_trivial_p(rt))))))
    );
    let f2 = (if al_truthy(&(has_rt)) { (f1 | 4) } else { f1 });
    let f3 = (if (rest_idx >= 0) { (f2 | 16) } else { f2 });
    if (((!ptypes.is_none()) || al_truthy(&(has_rt))) &&
        (al_truthy(&(xae_t21_sig_has_lin_p(ptypes, rt))) ||
            al_truthy(&(xae_t12_any_lenvar_p(ptypes))) ||
            al_truthy(&(xae_t12_lenvar_pt_p(rt))))) {
        (f3 | 64)
    } else {
        f3
    }
}

/// Checks whether any symbol in a parameter or variable list shadows a hot builtin eligible for direct dispatch.
// local
fn xae_any_hot_bi_p(xs: Val) -> bool {
    if pairp(xs) {
        if (symbolp(head(xs)) && al_truthy(&(xae_hot_bi_p(head(xs))))) {
            true
        } else {
            xae_any_hot_bi_p(tail(xs))
        }
    } else if symbolp(xs) {
        xae_hot_bi_p(xs)
    } else {
        None
    }
}

/// Checks whether any lexical binding prefix between `nlenv` and `stop` shadows a hot builtin.
// local
fn xae_lenv_has_hot_bi_p(nlenv: Val, stop: Val) -> bool {
    if (nlenv.is_none() || al_eq(nlenv, stop)) {
        None
    } else if (symbolp(head(head(nlenv))) && al_truthy(&(xae_hot_bi_p(head(head(nlenv)))))) {
        true
    } else {
        xae_lenv_has_hot_bi_p(tail(nlenv), stop)
    }
}

/// Marks `genv` slot 16 (`hot-redef`) when `sym` shadows a hot builtin so fast dispatch falls back cleanly.
// local
fn xae_genv_mark_hot_if(sym_2: Symbol, genv: Vec<Val>) -> Vec<Val> {
    if ((xae_genv_hot_redef(genv) == 0) && al_truthy(&(xae_hot_bi_p(sym_2)))) {
        map_put(genv, 16, 1)
    } else {
        genv
    }
}

/// Builds an interpreted closure carrying contracts, type guards, and optional &rest index in a uniform 14-slot vector
/// whose last slot is the declared capability mask the call narrows the capability context to (-1: no narrowing).
pub fn xae_make_clo_trc(params: Val, body: Val, lenv: XaeLenv, genv: Vec<Val>, name: Val, reqs: Val, ens: Val, decs: Val, ptypes: Val, rt: Val, rest_idx: i64, caps: Val) -> XaeCallable {
    let f0 = xae_clo_flags(reqs, ens, decs, ptypes, rt, rest_idx);
    let f1 = if (al_truthy(&(xae_any_hot_bi_p(params))) || al_truthy(&(xae_lenv_has_hot_bi_p(lenv, None)))) {
        (f0 | 32)
    } else {
        f0
    };
    let f2 = (if ((!((f1 & 4) == 0)) && al_truthy(&(xae_body_no_tc_p(body)))) { (f1 | 128) } else { f1 });
    let desc = vec![
        sym("xae-clo"),
        params,
        body,
        lenv,
        genv,
        name,
        reqs,
        ens,
        decs,
        ptypes,
        rt,
        f2,
        rest_idx,
        caps
    ];
    (|| {
        desc
    })
}

/// Builds an interpreted closure that keeps its caller's capability context (impl methods, accessors, wrappers).
pub fn xae_make_clo_tr(params: Val, body: Val, lenv: XaeLenv, genv: Vec<Val>, name: Val, reqs: Val, ens: Val, decs: Val, ptypes: Val, rt: Val, rest_idx: i64) -> XaeCallable {
    xae_make_clo_trc(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, rest_idx, -1)
}

/// Builds a non-variadic interpreted closure carrying contracts plus parameter/return runtime type guards.
pub fn xae_make_clo_t(params: Val, body: Val, lenv: XaeLenv, genv: Vec<Val>, name: Val, reqs: Val, ens: Val, decs: Val, ptypes: Val, rt: Val) -> XaeCallable {
    xae_make_clo_tr(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, -1)
}

/// Builds an anonymous `lambda` closure: flags bit 3 (8) marks a typed lambda, whose parameter guards fail with compiled
/// code's lambda-specific message (a def may itself be named |<lambda>|, so the name cannot tell them apart). A lambda
/// keeps the capability context of whoever calls it, as its latent effects are charged to that caller.
pub fn xae_make_lam_clo(params: Val, body: Val, lenv: XaeLenv, genv: Vec<Val>, ptypes: Val, rt: Val, rest_idx: i64) -> XaeCallable {
    let f0 = xae_clo_flags(None, None, None, ptypes, rt, rest_idx);
    let f1 = (if ptypes.is_none() { f0 } else { (f0 | 8) });
    let f2 = if (al_truthy(&(xae_any_hot_bi_p(params))) || al_truthy(&(xae_lenv_has_hot_bi_p(lenv, None)))) {
        (f1 | 32)
    } else {
        f1
    };
    let desc = vec![
        sym("xae-clo"),
        params,
        body,
        lenv,
        genv,
        "<lambda>",
        None,
        None,
        None,
        ptypes,
        rt,
        f2,
        rest_idx,
        -1
    ];
    (|| {
        desc
    })
}

/// Builds an interpreted closure with requires, ensures, and decreases contracts (no runtime type guards).
pub fn xae_make_clo_cd(params: Val, body: Val, lenv: XaeLenv, genv: Vec<Val>, name: Val, reqs: Val, ens: Val, decs: Val) -> XaeCallable {
    xae_make_clo_t(params, body, lenv, genv, name, reqs, ens, decs, None, None)
}

/// Builds an interpreted closure with requires/ensures contracts and no decreases or type guards.
pub fn xae_make_clo_c(params: Val, body: Val, lenv: XaeLenv, genv: Vec<Val>, name: Val, reqs: Val, ens: Val) -> XaeCallable {
    xae_make_clo_cd(params, body, lenv, genv, name, reqs, ens, None)
}

/// Builds a plain interpreted closure with no contracts or runtime type annotations.
pub fn xae_make_clo(params: Val, body: Val, lenv: XaeLenv, genv: Vec<Val>, name: Val) -> XaeCallable {
    xae_make_clo_c(params, body, lenv, genv, name, None, None)
}

/// Wraps a builtin name in a zero-arg descriptor closure for uniform functionp/eq parity.
pub fn xae_make_builtin(bname: Symbol) -> XaeCallable {
    let desc = vec![sym("xae-builtin"), bname];
    (|| {
        desc
    })
}

/// Wraps an unboxed raw-struct constructor descriptor so user code cannot forge raw struct instances via vec;
/// `reqs` carries the declared field invariants, checked under --check-contracts like any other requires clause.
pub fn xae_make_raw_ctor(params: Val, tag: Symbol, rkind: Symbol, ptypes: Val, genv: Vec<Val>, name: Val, reqs: Val) -> XaeCallable {
    let desc = vec![sym("xae-raw-ctor"), params, tag, rkind, ptypes, genv, name, reqs];
    (|| {
        desc
    })
}

/// Wraps a thunk closure and memoization id in a future descriptor closure.
pub fn xae_make_future_id(fid: i64, val: Val) -> XaeCallable {
    let desc = vec![xae_future_sentinel, val, fid];
    (|| {
        desc
    })
}

/// Wraps a restored or uncached thunk in a future descriptor closure with id -1.
pub fn xae_make_future(val: Val) -> XaeCallable {
    xae_make_future_id(-1, val)
}

/// Recognizes interpreted future objects without misclassifying ordinary closures.
pub fn xae_futurep(v: Val) -> bool {
    if al_truthy(&(functionp(v))) {
        {
            let desc = v();
            (vecp(desc) && ((desc.len() >= 2) && al_eq(al_at(desc, 0), xae_future_sentinel)))
        }
    } else {
        None
    }
}

/// genv slots: bindings, node, peers, crashed, child, structs, stash, env-id, depth, contracts,
/// pending return guards, future cache, barrier, try-depth, nest-try, arena-depth, hot-redef, map mode, capability context.
/// Reads the global symbol-to-value binding map from evaluator state.
// local
fn xae_genv_bindings(genv: Vec<Val>) -> XaeSymMap {
    al_at(genv, 0)
}

/// Reads the local distributed-actor node descriptor from evaluator state.
pub fn xae_genv_node(genv: Vec<Val>) -> Val {
    al_at(genv, 1)
}

/// Reads the map of connected remote actor peer nodes from evaluator state.
pub fn xae_genv_peers(genv: Vec<Val>) -> HashMap<Val, Val> {
    al_at(genv, 2)
}

/// Reads the set of child actor pids that reported internal crash tags.
pub fn xae_genv_crashed(genv: Vec<Val>) -> HashMap<Val, Val> {
    al_at(genv, 3)
}

/// Returns whether this evaluator instance runs inside a spawned child actor thread.
pub fn xae_genv_is_child(genv: Vec<Val>) -> bool {
    al_at(genv, 4)
}

/// Reads the struct/ADT descriptor and type-declaration registry from evaluator state.
pub fn xae_genv_structs(genv: Vec<Val>) -> XaeSymMap {
    al_at(genv, 5)
}

/// Reads the selective-receive mailbox stash of unmatched actor messages.
pub fn xae_genv_stash(genv: Vec<Val>) -> Vec<Val> {
    al_at(genv, 6)
}

/// Reads the unique environment identity used to detect cross-environment closure calls.
pub fn xae_genv_id(genv: Vec<Val>) -> Val {
    al_at(genv, 7)
}

/// Returns t iff genv is a sandboxed pure macro-expansion environment where effectful builtins are forbidden.
pub fn xae_genv_pure_p(genv: Vec<Val>) -> bool {
    let gid = xae_genv_id(genv);
    (pairp(gid) && al_eq(head(gid), sym("pure-env")))
}

/// Reads the current non-tail evaluation nesting depth for recursion-limit enforcement.
// local
fn xae_genv_depth(genv: Vec<Val>) -> i64 {
    al_at(genv, 8)
}

/// Reads whether --check-contracts runtime contract checking is enabled.
pub fn xae_genv_ctr(genv: Vec<Val>) -> bool {
    al_at(genv, 9)
}

/// Reads the (depth . pending-return-types) frame used for O(1)-stack typed tail calls.
pub fn xae_genv_chk(genv: Vec<Val>) -> Val {
    al_at(genv, 10)
}

/// Reads the (next-id . results-map) future memoization cache from evaluator state.
pub fn xae_genv_fcache(genv: Vec<Val>) -> Val {
    al_at(genv, 11)
}

/// 12: task barrier flag (t while evaluating a pmap/pmap-vec/pfold/force/par-let task body outside any catch-return of that body)
pub fn xae_genv_barrier(genv: Vec<Val>) -> bool {
    al_at(genv, 12)
}

/// Reads the current xa-try nesting depth from evaluator state (0 outside xa-try).
pub fn xae_genv_try_depth(genv: Vec<Val>) -> i64 {
    al_at(genv, 13)
}

/// Reads the cached native xa-try nestability probe result (0 unchecked, 1 nestable, -1 not nestable).
pub fn xae_genv_nest_try(genv: Vec<Val>) -> i64 {
    al_at(genv, 14)
}

/// Reads the active with-arena nesting depth (capped at 64 for compiled-runtime parity).
pub fn xae_genv_arena_depth(genv: Vec<Val>) -> i64 {
    al_at(genv, 15)
}

/// Returns non-zero once any hot pure builtin has been globally redefined, disabling direct fast paths.
// local
fn xae_genv_hot_redef(genv: Vec<Val>) -> i64 {
    al_at(genv, 16)
}

/// Only certified closed CLI programs may omit raw-wrapper reconciliation in native HAMT operations.
// local
fn xae_genv_plain_maps_p(genv: Vec<Val>) -> bool {
    al_eq(al_at(genv, 17), sym("plain-maps"))
}

/// Returns updated evaluator state with a replaced global binding map.
pub fn xae_genv_with_bindings(genv: Vec<Val>, nb: XaeSymMap) -> Vec<Val> {
    map_put(genv, 0, nb)
}

/// Returns updated evaluator state with a replaced local distributed node descriptor.
pub fn xae_genv_with_node(genv: Vec<Val>, nn: Val) -> Vec<Val> {
    map_put(genv, 1, nn)
}

/// Returns updated evaluator state with a replaced remote actor peer table.
pub fn xae_genv_with_peers(genv: Vec<Val>, np: HashMap<Val, Val>) -> Vec<Val> {
    map_put(genv, 2, np)
}

/// Returns updated evaluator state with a replaced crashed-child pid set.
pub fn xae_genv_with_crashed(genv: Vec<Val>, nc: HashMap<Val, Val>) -> Vec<Val> {
    map_put(genv, 3, nc)
}

/// Returns updated evaluator state with a replaced struct/ADT metadata registry.
pub fn xae_genv_with_structs(genv: Vec<Val>, ns: XaeSymMap) -> Vec<Val> {
    map_put(genv, 5, ns)
}

/// Returns updated evaluator state with a replaced selective-receive message stash.
pub fn xae_genv_with_stash(genv: Vec<Val>, nst: Vec<Val>) -> Vec<Val> {
    map_put(genv, 6, nst)
}

/// Returns updated evaluator state with a replaced non-tail recursion depth counter.
pub fn xae_genv_with_depth(genv: Vec<Val>, nd: i64) -> Vec<Val> {
    map_put(genv, 8, nd)
}

/// Returns updated evaluator state with contract-checking mode toggled.
pub fn xae_genv_with_ctr(genv: Vec<Val>, nc: bool) -> Vec<Val> {
    map_put(genv, 9, nc)
}

/// Returns updated evaluator state with a replaced pending typed-return check frame.
pub fn xae_genv_with_chk(genv: Vec<Val>, nck: Val) -> Vec<Val> {
    map_put(genv, 10, nck)
}

/// Returns updated evaluator state with a replaced future memoization cache.
pub fn xae_genv_with_fcache(genv: Vec<Val>, nfc: Val) -> Vec<Val> {
    map_put(genv, 11, nfc)
}

/// Returns updated evaluator state with the parallel-task catch-return barrier flag updated.
pub fn xae_genv_with_barrier(genv: Vec<Val>, nb: bool) -> Vec<Val> {
    map_put(genv, 12, nb)
}

/// Returns updated evaluator state with a replaced xa-try nesting depth.
pub fn xae_genv_with_try_depth(genv: Vec<Val>, td: i64) -> Vec<Val> {
    map_put(genv, 13, td)
}

/// Returns updated evaluator state with a replaced native xa-try nestability cache flag.
pub fn xae_genv_with_nest_try(genv: Vec<Val>, nt: i64) -> Vec<Val> {
    map_put(genv, 14, nt)
}

/// Returns updated evaluator state with the active with-arena nesting depth updated.
pub fn xae_genv_with_arena_depth(genv: Vec<Val>, nad: i64) -> Vec<Val> {
    map_put(genv, 15, nad)
}

/// Reads the running function's capability context (slot 18) without `vec-get-or` overhead.
pub fn xae_genv_caps(genv: Vec<Val>) -> i64 {
    if (genv.len() > 18) {
        al_at(genv, 18)
    } else {
        767
    }
}

/// Returns updated evaluator state with a replaced capability context.
pub fn xae_genv_with_caps(genv: Vec<Val>, c: i64) -> Vec<Val> {
    map_put(genv, 18, c)
}

/// Searches lexical bindings by symbol identity (4x unrolled to minimize loop calls on deeper frames).
pub fn xae_lenv_find<K, V>(sym_2: K, lenv: Vec<(K, V)>) -> Val {
    if lenv.is_none() {
        None
    } else {
        let e0 = head(lenv);
        let r1 = tail(lenv);
        if al_eq(head(e0), sym_2) {
            e0
        } else if r1.is_none() {
            None
        } else {
            let e1 = head(r1);
            let r2 = tail(r1);
            if al_eq(head(e1), sym_2) {
                e1
            } else if r2.is_none() {
                None
            } else {
                let e2 = head(r2);
                let r3 = tail(r2);
                if al_eq(head(e2), sym_2) {
                    e2
                } else if r3.is_none() {
                    None
                } else {
                    let e3 = head(r3);
                    if al_eq(head(e3), sym_2) {
                        e3
                    } else {
                        xae_lenv_find(sym_2, tail(r3))
                    }
                }
            }
        }
    }
}

/// Private missing-binding marker keeps bound nil distinct from an absent global.
pub fn xae_unbound_sentinel() -> Val {
    None
}

/// Rejects a trait method named outside call-head position. Wave-T9C resolves every trait call statically to its
/// impl helper, so the compiler has no dispatcher object to pass around and rejects the bare name; the evaluator's
/// internal dispatcher binding must not make a first-class trait method work here but not when compiled.
// local
fn xae_chk_not_trait_value(sym_2: Symbol, v: Val) -> Val {
    if al_eq(al_at(v(), 0), sym("xae-trait-disp")) {
        xae_raise(concat("Unbound variable: ", sym_2.to_string()))
    } else {
        v
    }
}

/// Resolves lexical and global bindings before falling back to the unbound t/nil constants and to the
/// `<fn>__xat_<type>` specialization names the monomorphizer's naming contract publishes.
// local
fn xae_env_lookup(sym_2: Symbol, lenv: XaeLenv, genv: Vec<Val>) -> Val {
    let ent = xae_lenv_find(sym_2, lenv);
    if al_truthy(&(ent)) {
        tail(ent)
    } else {
        let v = al_map_get_or(xae_genv_bindings(genv), sym_2, xae_unbound_sentinel);
        if (!(al_eq(v, xae_unbound_sentinel))) {
            v
        } else if al_eq(sym_2, true) {
            true
        } else if al_eq(sym_2, sym("nil")) {
            None
        } else {
            let spec = xae_xat_spec_lookup(sym_2, genv);
            if spec.is_none() {
                xae_raise(concat("Unbound symbol: ", sym_2.to_string()))
            } else {
                spec
            }
        }
    }
}

/// Returns t iff sym is one of the hot pure builtins eligible for unshadowed direct dispatch in xae-eval-special-d.
pub fn xae_hot_bi_p(sym_2: Symbol) -> bool {
    let __xar_case_k = sym_2;
    if __xar_case_k == sym("=") || __xar_case_k == sym("-") || __xar_case_k == sym("+") || __xar_case_k == sym("*") || __xar_case_k == sym("mod") || __xar_case_k == sym("<") || __xar_case_k == sym(">") || __xar_case_k == sym("<=") || __xar_case_k == sym(">=") || __xar_case_k == sym("cons") || __xar_case_k == sym("car") || __xar_case_k == sym("cdr") || __xar_case_k == sym("cadr") || __xar_case_k == sym("cddr") || __xar_case_k == sym("nth") || __xar_case_k == sym("list") || __xar_case_k == sym("apply") || __xar_case_k == sym("funcall") || __xar_case_k == sym("null") || __xar_case_k == sym("not") || __xar_case_k == sym("eq") || __xar_case_k == sym("equal") || __xar_case_k == sym("numberp") || __xar_case_k == sym("symbolp") || __xar_case_k == sym("pairp") || __xar_case_k == sym("stringp") || __xar_case_k == sym("map-get") || __xar_case_k == sym("get") || __xar_case_k == sym("map-put") || __xar_case_k == sym("fx+") || __xar_case_k == sym("fx-") || __xar_case_k == sym("fx*") || __xar_case_k == sym("fx=") || __xar_case_k == sym("fx<") || __xar_case_k == sym("fx>") || __xar_case_k == sym("fx<=") || __xar_case_k == sym("fx>=") || __xar_case_k == sym("f64+") || __xar_case_k == sym("f64-") || __xar_case_k == sym("byte") {
        true
    } else {
        None
    }
}

/// Inserts or overwrites a top-level symbol binding in the threaded global environment, invalidating hot-builtin fast paths if needed.
pub fn xae_env_define_global(sym_2: Symbol, val: Val, genv: Vec<Val>) -> Vec<Val> {
    let g1 = xae_genv_with_bindings(genv, map_put(xae_genv_bindings(genv), sym_2, val));
    if ((xae_genv_hot_redef(g1) == 0) && al_truthy(&(xae_hot_bi_p(sym_2)))) {
        map_put(g1, 16, 1)
    } else {
        g1
    }
}

/// Tests whether every element of a proper list satisfies a predicate (tail-recursive).
pub fn xae_list_all_p<A>(pred: XaePred<A>, xs: Vec<A>) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(pred(head(xs)))) {
        xae_list_all_p(pred, tail(xs))
    } else {
        None
    }
}

/// Tests whether any element of a proper list satisfies a predicate (tail-recursive).
pub fn xae_list_any_p<A>(pred: XaePred<A>, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        true
    } else {
        xae_list_any_p(pred, tail(xs))
    }
}

/// Maps a function over a proper list using an accumulator (tail-recursive).
pub fn xae_list_map_acc<A, B>(f: impl Fn(A) -> B, xs: Vec<A>, acc: Vec<B>) -> Vec<B> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xae_list_map_acc(f, tail(xs), cons(f(head(xs)), acc))
    }
}

/// Counts elements of a proper list tail-recursively, returning -1 on improper/dotted tails.
pub fn xae_proper_list_len_loop(xs: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xae_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    } else {
        -1
    }
}

/// Verifies a value is a proper list and returns its length, raising a formatted error otherwise.
pub fn xae_check_proper_list(xs: Val, who: String) -> i64 {
    let n = xae_proper_list_len_loop(xs, 0);
    if (n < 0) {
        xae_raise(concat(who, ": expected proper list, got ", xae_format_sexp(xs)))
    } else {
        n
    }
}

/// Maps a runtime value to the compiler-parity type name used in error diagnostics.
pub fn xae_type_name(v: Val) -> String {
    if v.is_none() {
        "nil"
    } else if numberp(v) {
        "integer"
    } else if pairp(v) {
        "pair"
    } else if stringp(v) {
        "string"
    } else if symbolp(v) {
        "symbol"
    } else if al_truthy(&(xae_futurep(v))) {
        "object"
    } else if al_truthy(&(functionp(v))) {
        "function"
    } else if f64p(v) {
        "f64"
    } else if al_truthy(&(xae_nan_map_p(v))) {
        "map"
    } else if al_truthy(&(xae_raw_struct_p(v))) {
        "struct"
    } else if vecp(v) {
        "vec"
    } else if mapp(v) {
        "map"
    } else if al_truthy(&(slicep(v))) {
        "slice"
    } else if al_truthy(&(pidp(v))) {
        "pid"
    } else if i64_vecp(v) {
        "i64-vec"
    } else if f64_vecp(v) {
        "f64-vec"
    } else if f32_vecp(v) {
        "f32-vec"
    } else if i32_vecp(v) {
        "i32-vec"
    } else if u8_vecp(v) {
        "u8-vec"
    } else if al_truthy(&(strbufp(v))) {
        "strbuf"
    } else {
        "object"
    }
}

/// Normalizes anonymous lambda/future/empty names to "function" for arity mismatch messages.
pub fn xae_arity_display_name(fn_name: Val) -> String {
    if (fn_name.is_none() || (fn_name == "") || (fn_name == "<lambda>") || (fn_name == "<future>")) {
        "function"
    } else {
        fn_name
    }
}

/// Raises an exact-arity mismatch error matching the compiled runtime's diagnostic format.
pub fn xae_raise_arity(fn_name: Val, expected: i64, got: i64) -> Val {
    xae_raise(concat("Arity mismatch: ", xae_arity_display_name(fn_name), " expects ", expected.to_string(), (if (expected == 1) { " argument, got " } else { " arguments, got " }), got.to_string()))
}

/// Raises a minimum-arity mismatch error for variadic callables like funcall and apply.
pub fn xae_raise_arity_min(fn_name: Val, min_n: i64, got: i64) -> Val {
    xae_raise(concat("Arity mismatch: ", xae_arity_display_name(fn_name), " expects at least ", min_n.to_string(), (if (min_n == 1) { " argument, got " } else { " arguments, got " }), got.to_string()))
}

/// Tests whether a list has strictly more than a threshold number of pairs without scanning the full tail.
pub fn xae_len_gt_p(xs: Val, lim: i64) -> bool {
    if (lim <= 0) {
        pairp(xs)
    } else if pairp(xs) {
        xae_len_gt_p(tail(xs), al_wrap((lim - 1)))
    } else {
        None
    }
}

/// Enforces zero-argument arity for nullary builtins.
pub fn xae_arity0(args: Val, name: Val) -> Val {
    if args.is_none() {
        None
    } else {
        xae_raise_arity("function", 0, xae_proper_list_len_loop(args, 0))
    }
}

/// Enforces unary arity and extracts the single argument for 1-arg builtins.
pub fn xae_arity1(args: Val, name: Val) -> Val {
    if (pairp(args) && tail(args).is_none()) {
        head(args)
    } else {
        xae_raise_arity("function", 1, xae_proper_list_len_loop(args, 0))
    }
}

/// Enforces binary arity for 2-arg builtins.
pub fn xae_arity2(args: Val, name: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        args
    } else {
        xae_raise_arity("function", 2, xae_proper_list_len_loop(args, 0))
    }
}

/// Enforces ternary arity for 3-arg builtins.
pub fn xae_arity3(args: Val, name: Val) -> Val {
    if (pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        tail(tail(tail(args))).is_none()) {
        args
    } else {
        xae_raise_arity("function", 3, xae_proper_list_len_loop(args, 0))
    }
}

/// Enforces 4-argument arity for 4-arg builtins.
pub fn xae_arity4(args: Val, name: Val) -> Val {
    if (pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        pairp(tail(tail(tail(args)))) &&
        tail(tail(tail(tail(args)))).is_none()) {
        args
    } else {
        xae_raise_arity("function", 4, xae_proper_list_len_loop(args, 0))
    }
}

/// Validates that a builtin argument is an integer (fixnum or BigInt).
pub fn xae_expect_int(v: Val, name: Val) -> Val {
    if numberp(v) {
        v
    } else {
        xae_raise("Expected integer")
    }
}

/// Validates that an index argument is a 61-bit fixnum, rejecting BigInt indices for AOT parity.
pub fn xae_expect_idx(v: Val, name: Val) -> Val {
    if (numberp(v) && al_truthy(&(xae_fix61p(v)))) {
        v
    } else {
        xae_raise("Expected integer")
    }
}

/// Validates a vec, packed-vec or slice index: like compiled code, any non-fixnum (another type or a BigInt) is out of bounds.
pub fn xae_expect_cidx(v: Val, name: Val) -> Val {
    if (numberp(v) && al_truthy(&(xae_fix61p(v)))) {
        v
    } else {
        xae_raise("Index out of bounds")
    }
}

/// Validates that a value is an integer within signed 64-bit raw i64 range, raising overflow or type error.
pub fn xae_expect_i64(v: Val, name: Val) -> Val {
    if al_truthy(&(xae_fix64p(v))) {
        v
    } else if numberp(v) {
        xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
    } else {
        xae_raise(concat("Type error: expected i64, got ", xae_type_name(v)))
    }
}

/// Validates that a builtin argument is a string.
pub fn xae_expect_str(v: Val, name: Val) -> Val {
    if stringp(v) {
        v
    } else {
        xae_raise("Expected string")
    }
}

/// Validates that an argument is a vector, matching compiled runtime error messages per caller builtin.
pub fn xae_expect_vec(v: Val, name: Val) -> Val {
    if al_truthy(&(xae_vecp(v))) {
        v
    } else if ((name == "vec-ref") || (name == "vec-set")) {
        xae_raise(concat(name, " expects vec, got ", xae_type_name(v)))
    } else if (name == "vec-len") {
        xae_raise("Index out of bounds")
    } else if (name == "pmap-vec") {
        xae_raise("Runtime type error")
    } else {
        xae_raise("Expected vector")
    }
}

/// Validates that a builtin argument is a map.
pub fn xae_expect_map(v: Val, name: Val) -> Val {
    if al_truthy(&(xae_mapp(v))) {
        v
    } else {
        xae_raise("Expected map")
    }
}

/// Validates that a builtin argument is an actor pid.
pub fn xae_expect_pid(v: Val, name: Val) -> Val {
    if al_truthy(&(pidp(v))) {
        v
    } else {
        xae_raise("Expected pid")
    }
}

/// Validates that a builtin argument is a byte slice.
pub fn xae_expect_slice(v: Val, name: Val) -> Val {
    if al_truthy(&(slicep(v))) {
        v
    } else {
        xae_raise("Expected slice")
    }
}

/// Validates that an argument is numeric (f64 or integer) with caller-specific type error parity.
pub fn xae_expect_f64num(v: Val, name: Val) -> Val {
    if (f64p(v) || numberp(v)) {
        v
    } else if ((name == "f64-vec-from-list") || (name == "f64-vec-set")) {
        xae_raise(concat("expected an f64 value, got ", xae_type_name(v)))
    } else {
        xae_raise("Expected integer")
    }
}

/// Validates that a proper list contains only strings.
pub fn xae_check_str_list(xs: Val, who: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xae_expect_str(head(xs), who);
        xae_check_str_list(tail(xs), who)
    } else {
        xae_raise(concat(who, " expects proper list of strings"))
    }
}

/// Validates string elements for >1030-arg string-append calls with compiler-parity diagnostics.
pub fn xae_check_str_list_long(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if stringp(head(xs)) {
            xae_check_str_list_long(tail(xs))
        } else {
            xae_raise(concat("string-append expects strings, got ", xae_type_name(head(xs))))
        }
    } else {
        xae_raise("Expected string")
    }
}

/// Validates that a proper list contains only symbols (used by export and macro forms).
pub fn xae_check_sym_list(xs: Val, who: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if symbolp(head(xs)) {
            xae_check_sym_list(tail(xs), who)
        } else {
            xae_raise(concat(who, " expects symbol, got ", xae_format_sexp(head(xs))))
        }
    } else {
        xae_raise(concat(who, " expects proper list of symbols"))
    }
}

/// Maps escapable ASCII control/quote/backslash byte codes to their Lisp string-literal escapes.
pub fn xae_esc_char(cc: i64, ch: String) -> String {
    match cc {
        92 => {
            "\\\\"
        }
        34 => {
            "\\\""
        }
        10 => {
            "\\n"
        }
        9 => {
            "\\t"
        }
        13 => {
            "\\r"
        }
        _ => {
            ch
        }
    }
}

/// Tail-recursively scans string bytes and wraps the escaped text in double quotes.
pub fn xae_esc_loop(s: String, idx: i64, lim: i64, acc: XaeStrList) -> String {
    if (idx >= lim) {
        bytes_concat(reverse(cons("\"", acc)))
    } else {
        let cc = al_at(s, idx);
        let rep = if ((cc == 92) || (cc == 34) || (cc == 10) || (cc == 9) || (cc == 13)) {
            xae_esc_char(cc, "")
        } else {
            string_ref(s, idx)
        };
        xae_esc_loop(s, al_wrap((idx + 1)), lim, cons(rep, acc))
    }
}

/// Formats a string as a double-quoted Lisp literal with standard backslash escapes.
pub fn xae_escape_str(s: String) -> String {
    xae_esc_loop(s, 0, s.len(), vec!["\""])
}

/// Recognizes 2-element (quote x) lists so the formatter prints them using shorthand 'x syntax.
pub fn xae_is_quote_form(v: Val) -> bool {
    (pairp(v) && (al_eq(head(v), sym("quote")) && (pairp(tail(v)) && tail(tail(v)).is_none())))
}

/// Splits a pair chain into reversed proper elements and its final tail (nil or dotted cdr).
pub fn xae_collect_list(cur: Val, acc: Vec<Val>) -> (Vec<Val>, Val) {
    if pairp(cur) {
        xae_collect_list(tail(cur), cons(head(cur), acc))
    } else {
        cons(acc, cur)
    }
}

/// Pushes reversed list elements separated by spaces onto the iterative formatter work stack.
pub fn xae_push_rev_elems(relems: Vec<Val>, stk: XaeTaggedList) -> XaeTaggedList {
    if relems.is_none() {
        stk
    } else {
        let s1 = cons(cons(1, head(relems)), stk);
        let nxt = tail(relems);
        if nxt.is_none() {
            s1
        } else {
            xae_push_rev_elems(nxt, cons(cons(0, " "), s1))
        }
    }
}

/// Pushes vector elements in index order separated by spaces onto the iterative formatter stack.
pub fn xae_push_vec_elems(v: Vec<Val>, idx: i64, stk: XaeTaggedList) -> XaeTaggedList {
    if (idx < 0) {
        stk
    } else {
        let s1 = cons(cons(1, al_at(v, idx)), stk);
        if (idx == 0) {
            s1
        } else {
            xae_push_vec_elems(v, al_wrap((idx - 1)), cons(cons(0, " "), s1))
        }
    }
}

/// Stack-driven iterative S-expression serializer matching native format-sexp plus #<fn>/#<future>.
pub fn xae_fmt_loop(stk: XaeTaggedList, out: XaeStrList) -> String {
    if stk.is_none() {
        bytes_concat(reverse(out))
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let tag = head(top);
        let item = tail(top);
        if (tag == 0) {
            xae_fmt_loop(rem, cons(item, out))
        } else if item.is_none() {
            xae_fmt_loop(rem, cons("nil", out))
        } else if symbolp(item) {
            xae_fmt_loop(rem, cons(xa_std_sym_repr(item.to_string()), out))
        } else if numberp(item) {
            xae_fmt_loop(rem, cons(item.to_string(), out))
        } else if stringp(item) {
            xae_fmt_loop(rem, cons(xae_escape_str(item), out))
        } else if al_truthy(&(xae_nan_map_p(item))) {
            xae_fmt_loop(rem, cons(concat("#<map:", xae_map_len_val(item).to_string(), ">"), out))
        } else if al_truthy(&(xae_raw_struct_p(item))) {
            let iv = xae_raw_struct_inner(item);
            let n = iv.len();
            let s1 = cons(cons(0, ")"), rem);
            let s2 = xae_push_vec_elems(iv, al_wrap((n - 1)), s1);
            xae_fmt_loop(s2, cons("#(", out))
        } else if vecp(item) {
            let n = item.len();
            let s1 = cons(cons(0, ")"), rem);
            let s2 = xae_push_vec_elems(item, al_wrap((n - 1)), s1);
            xae_fmt_loop(s2, cons("#(", out))
        } else if mapp(item) {
            xae_fmt_loop(rem, cons(concat("#<map:", item.len().to_string(), ">"), out))
        } else if al_truthy(&(pidp(item))) {
            xae_fmt_loop(rem, cons(format_sexp(item), out))
        } else if f64p(item) {
            xae_fmt_loop(rem, cons(item.to_string(), out))
        } else if (i64_vecp(item) || f64_vecp(item) || f32_vecp(item) || i32_vecp(item) || u8_vecp(item)) {
            xae_fmt_loop(rem, cons(format_sexp(item), out))
        } else if al_truthy(&(slicep(item))) {
            xae_fmt_loop(rem, cons(xae_escape_str(item.to_string()), out))
        } else if al_truthy(&(functionp(item))) {
            xae_fmt_loop(rem, cons((if al_truthy(&(xae_futurep(item))) { "#<future>" } else { "#<fn>" }), out))
        } else if pairp(item) {
            if al_truthy(&(xae_is_quote_form(item))) {
                xae_fmt_loop(cons(cons(1, head(tail(item))), rem), cons("'", out))
            } else {
                let col = xae_collect_list(item, None);
                let relems = head(col);
                let tail_2 = tail(col);
                let s1 = cons(cons(0, ")"), rem);
                let s2 = (if tail_2.is_none() { s1 } else { cons(cons(0, " . "), cons(cons(1, tail_2), s1)) });
                let s3 = xae_push_rev_elems(relems, s2);
                xae_fmt_loop(s3, cons("(", out))
            }
        } else {
            xae_fmt_loop(rem, cons("#<obj>", out))
        }
    }
}

/// Formats any Alien runtime value into its canonical S-expression string representation.
pub fn xae_format_sexp(val: Val) -> String {
    xae_fmt_loop(vec![cons(1, val)], None)
}

/// Tail-recursively builds an indentation string using 8-space chunks to minimize consing.
pub fn xae_spaces_loop(n: i64, acc: XaeStrList) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else if (n >= 8) {
        xae_spaces_loop(al_wrap((n - 8)), cons("        ", acc))
    } else {
        xae_spaces_loop(al_wrap((n - 1)), cons(" ", acc))
    }
}

/// Returns a string of n ASCII spaces for pretty-printer indentation.
pub fn xae_spaces(n: i64) -> String {
    xae_spaces_loop(n, None)
}

/// Formats a list of values with xae-format-sexp joined by a fixed separator string.
pub fn xae_fmt_list_sep(xs: Vec<Val>, sep: String, acc: XaeStrList) -> String {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = xae_format_sexp(head(xs));
        let nxt = tail(xs);
        if nxt.is_none() {
            bytes_concat(reverse(cons(s, acc)))
        } else {
            xae_fmt_list_sep(nxt, sep, cons(sep, cons(s, acc)))
        }
    }
}

/// Formats each sub-form with xae-format-pretty prefixed by a newline-plus-indent pad.
pub fn xae_fmt_pretty_items(xs: Vec<Val>, ind: i64, pad: String, acc: XaeStrList) -> String {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = concat(pad, xae_format_pretty(head(xs), ind));
        xae_fmt_pretty_items(tail(xs), ind, pad, cons(s, acc))
    }
}

/// 88-column pretty printer for def/let/par-let/if/progn forms matching native format-program.
pub fn xae_format_pretty(val: Val, ind: i64) -> String {
    if (pairp(val) &&
        (al_eq(head(val), sym("defun")) ||
            al_eq(head(val), sym("defun-local")) ||
            al_eq(head(val), sym("def")) ||
            al_eq(head(val), sym("def-")))) {
        let n = xae_proper_list_len_loop(val, 0);
        if (n >= 4) {
            let kw = head(val).to_string();
            let nm = xae_format_sexp(nth(1, val));
            let ps = nth(2, val);
            let pstr = xae_format_sexp(ps);
            let body = tail(tail(tail(val)));
            let hdr = concat("(", kw, " ", nm, " ", pstr);
            let flat = concat(hdr, " ", xae_fmt_list_sep(body, " ", None), ")");
            if (al_wrap((flat.len() + ind)) <= 88) {
                flat
            } else {
                let nind = al_wrap((ind + 2));
                let pad = concat("\n", xae_spaces(nind));
                concat(hdr, xae_fmt_pretty_items(body, nind, pad, None), ")")
            }
        } else {
            xae_format_sexp(val)
        }
    } else {
        let flat = xae_format_sexp(val);
        if ((al_wrap((flat.len() + ind)) <= 88) || (!pairp(val))) {
            flat
        } else {
            let n = xae_proper_list_len_loop(val, 0);
            if (n < 0) {
                flat
            } else {
                let hd = head(val);
                let nind = al_wrap((ind + 2));
                let pad = concat("\n", xae_spaces(nind));
                if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) && (n >= 3) && pairp(nth(1, val))) {
                    let kw = hd.to_string();
                    let bnds = nth(1, val);
                    let bindind = al_wrap((ind + (if al_eq(hd, sym("let")) { 6 } else { 10 })));
                    let bpad = concat("\n", xae_spaces(bindind));
                    let first_b = xae_format_pretty(head(bnds), bindind);
                    let rest_b = xae_fmt_pretty_items(tail(bnds), bindind, bpad, None);
                    let body = tail(tail(val));
                    concat("(", kw, " (", first_b, rest_b, ")", xae_fmt_pretty_items(body, nind, pad, None), ")")
                } else if (al_eq(hd, sym("if")) && ((n == 3) || (n == 4))) {
                    let tst = xae_format_pretty(nth(1, val), al_wrap((ind + 4)));
                    let thn = xae_format_pretty(nth(2, val), nind);
                    if (n == 4) {
                        concat("(if ", tst, pad, thn, pad, xae_format_pretty(nth(3, val), nind), ")")
                    } else {
                        concat("(if ", tst, pad, thn, ")")
                    }
                } else if (al_eq(hd, sym("progn")) && (n >= 2)) {
                    concat("(progn", xae_fmt_pretty_items(tail(val), nind, pad, None), ")")
                } else {
                    flat
                }
            }
        }
    }
}

/// Formats top-level forms separated by blank lines with a single trailing newline.
pub fn xae_format_program_loop(forms: Vec<Val>, acc: XaeStrList) -> String {
    if forms.is_none() {
        bytes_concat(reverse(cons("\n", acc)))
    } else {
        let s = xae_format_pretty(head(forms), 0);
        let nxt = tail(forms);
        if nxt.is_none() {
            xae_format_program_loop(nxt, cons(s, acc))
        } else {
            xae_format_program_loop(nxt, cons("\n\n", cons(s, acc)))
        }
    }
}

/// Pretty-prints a proper list of forms as a complete Alien source file; any other value raises "Expected pair" like
/// compiled code.
pub fn xae_format_program(forms: Val) -> String {
    if (xae_proper_list_len_loop(forms, 0) < 0) {
        xae_raise("Expected pair")
    } else if forms.is_none() {
        ""
    } else {
        xae_format_program_loop(forms, None)
    }
}

/// Finds the terminating newline of a comment without allocating a substring.
// local
fn xae_skip_comment(s: String, idx: i64, n: i64) -> i64 {
    let end = bytes_find_byte(s, idx, 10);
    if (end < 0) {
        n
    } else {
        end
    }
}

/// Translates backslash escape characters inside string and |symbol| literals.
pub fn xae_unesc_char(cc: i64, ch: String) -> String {
    match cc {
        110 => {
            "\n"
        }
        116 => {
            "\t"
        }
        114 => {
            "\r"
        }
        34 => {
            "\""
        }
        92 => {
            "\\"
        }
        _ => {
            ch
        }
    }
}

/// Scans a quoted string or |...| escaped symbol until its matching terminator, raising on EOF.
pub fn xae_scan_str(s: String, idx: i64, n: i64, seg_start: i64, acc: XaeStrList, term: i64) -> (i64, String) {
    if (idx >= n) {
        xae_raise((if (term == 34) { "Unterminated string literal" } else { "Unterminated |symbol|" }))
    } else {
        let cc = al_at(s, idx);
        if (cc == term) {
            let acc2 = if (idx > seg_start) {
                cons((&s[seg_start..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            cons(al_wrap((idx + 1)), bytes_concat(reverse(acc2)))
        } else if ((cc == 92) && (al_wrap((idx + 1)) < n)) {
            let acc2 = if (idx > seg_start) {
                cons((&s[seg_start..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            let ncc = al_at(s, al_wrap((idx + 1)));
            let rep = if ((ncc == 110) || (ncc == 116) || (ncc == 114) || (ncc == 34) || (ncc == 92)) {
                xae_unesc_char(ncc, "")
            } else {
                string_ref(s, al_wrap((idx + 1)))
            };
            xae_scan_str(s, al_wrap((idx + 2)), n, al_wrap((idx + 2)), cons(rep, acc2), term)
        } else {
            xae_scan_str(s, al_wrap((idx + 1)), n, seg_start, acc, term)
        }
    }
}

/// Token kinds: 1=LPAREN, 2=RPAREN, 3=QUOTE, 4=STR, 5=ATOM, 6=HASH_LPAREN, 7=QUASIQUOTE, 8=UNQUOTE, 9=UNQUOTE_SPLICING, 10=|SYMBOL|
/// Lexes complete input in reverse order so lexical errors still take precedence over structural errors.
// local
fn xae_tok_loop(s: String, start: i64, n: i64, acc: XaeTaggedList) -> XaeTaggedList {
    let idx = bytes_skip_ws(s, start);
    if (idx >= n) {
        acc
    } else {
        let cc = al_at(s, idx);
        let next = al_wrap((idx + 1));
        match cc {
            59 => {
                xae_tok_loop(s, xae_skip_comment(s, next, n), n, acc)
            }
            35 => {
                if ((next < n) && (al_at(s, next) == 40)) {
                    xae_tok_loop(s, al_wrap((next + 1)), n, cons(vec![6], acc))
                } else {
                    xae_tok_atom(s, idx, next, n, acc)
                }
            }
            40 => {
                xae_tok_loop(s, next, n, cons(vec![1], acc))
            }
            41 => {
                xae_tok_loop(s, next, n, cons(vec![2], acc))
            }
            39 => {
                xae_tok_loop(s, next, n, cons(vec![3], acc))
            }
            96 => {
                xae_tok_loop(s, next, n, cons(vec![7], acc))
            }
            44 => {
                if ((next < n) && (al_at(s, next) == 64)) {
                    xae_tok_loop(s, al_wrap((next + 1)), n, cons(vec![9], acc))
                } else {
                    xae_tok_loop(s, next, n, cons(vec![8], acc))
                }
            }
            34 => {
                let res = xae_scan_str(s, next, n, next, None, 34);
                xae_tok_loop(s, head(res), n, cons(cons(4, tail(res)), acc))
            }
            124 => {
                let res = xae_scan_str(s, next, n, next, None, 124);
                xae_tok_loop(s, head(res), n, cons(cons(10, tail(res)), acc))
            }
            _ => {
                xae_tok_atom(s, idx, next, n, acc)
            }
        }
    }
}

/// Scans the remaining bytes of a bare atom with the runtime reader's delimiter set.
// local
fn xae_tok_atom(s: String, idx: i64, next: i64, n: i64, acc: XaeTaggedList) -> XaeTaggedList {
    let end = bytes_scan_atom(s, next);
    xae_tok_loop(s, end, n, cons(cons(5, (&s[idx..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), acc))
}

/// Checks whether every byte in a string slice is an ASCII decimal digit.
pub fn xae_all_digits(s: String, idx: i64, n: i64) -> bool {
    if (idx >= n) {
        true
    } else {
        let cc = al_at(s, idx);
        if ((cc < 48) || (cc > 57)) {
            None
        } else {
            xae_all_digits(s, al_wrap((idx + 1)), n)
        }
    }
}

/// Recognizes optional-minus decimal integer literals for exact Fixnum/BigInt parsing.
pub fn xae_is_int_str(s: String) -> bool {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        let c0 = al_at(s, 0);
        if ((c0 == 45) && (n > 1)) {
            xae_all_digits(s, 1, n)
        } else {
            xae_all_digits(s, 0, n)
        }
    }
}

/// f64 literal token: [+-]? D+ ( "." D+ )? ( [eE] [+-]? D+ )? with a fraction or an exponent (1.5 -0.5 1e5 1.0e+22);
/// "1." ".5" "1e" "e5" "1.2.3" "0x1f" "a.b" stay symbols. Same grammar as the runtime reader / xa-std-fl-lit-p.
/// Advances past a run of ASCII decimal digits while matching the f64 literal grammar.
pub fn xae_fl_digits(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xae_fl_digits(s, (i + 1), n)
        } else {
            i
        }
    }
}

/// Parses an optional [eE][+-]?D+ float exponent suffix, returning -1 if the exponent has no digits.
pub fn xae_fl_exp_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && ((al_at(s, i) == 101) || (al_at(s, i) == 69))) {
        let j = if (((i + 1) < n) && ((al_at(s, (i + 1)) == 45) || (al_at(s, (i + 1)) == 43))) {
            (i + 2)
        } else {
            (i + 1)
        };
        let k = xae_fl_digits(s, j, n);
        if (k == j) {
            -1
        } else {
            k
        }
    } else {
        i
    }
}

/// Validates the runtime f64 literal grammar so invalid forms like 1. or .5 remain symbols.
pub fn xae_fl_lit_p(s: String) -> bool {
    let n = s.len();
    let c0 = (if (n > 0) { al_at(s, 0) } else { 0 });
    let i1 = (if ((c0 == 45) || (c0 == 43)) { 1 } else { 0 });
    let e1 = xae_fl_digits(s, i1, n);
    if (e1 == i1) {
        None
    } else {
        let dot = ((e1 < n) && (al_at(s, e1) == 46));
        let e2 = (if al_truthy(&(dot)) { xae_fl_digits(s, (e1 + 1), n) } else { e1 });
        if (al_truthy(&(dot)) && (e2 == (e1 + 1))) {
            None
        } else {
            let e3 = xae_fl_exp_end(s, e2, n);
            (if (e3 == n) { (if al_truthy(&(dot)) { dot } else { (e3 > e2) }) } else { None })
        }
    }
}

/// Classifies numbers only when the first byte can start one, without lowercasing ordinary symbols.
// local
fn xae_parse_atom(s: String) -> Val {
    let n = s.len();
    let cc = (if (n > 0) { al_at(s, 0) } else { 0 });
    if ((n == 1) && ((cc == 116) || (cc == 84))) {
        true
    } else if ((n == 3) && ((cc == 110) || (cc == 78)) && (string_downcase(s) == "nil")) {
        None
    } else if ((cc == 45) || (cc == 43) || ((cc >= 48) && (cc <= 57))) {
        if al_truthy(&(xae_is_int_str(s))) {
            (s as i64)
        } else if al_truthy(&(xae_fl_lit_p(s))) {
            f64(s)
        } else {
            string_to_symbol(s)
        }
    } else if ((n == 1) && (cc == 46)) {
        xae_dot_marker()
    } else {
        string_to_symbol(s)
    }
}

/// Applies stacked prefix reader macros (', `, ,, ,@) around a parsed datum from innermost outward.
pub fn xae_wrap_quotes(val: Val, qs: Vec<i64>) -> Val {
    if qs.is_none() {
        val
    } else {
        let q = head(qs);
        if (q == 7) {
            xae_wrap_quotes(vec![sym("quasiquote"), val], tail(qs))
        } else if (q == 8) {
            xae_wrap_quotes(vec![sym("unquote"), val], tail(qs))
        } else if (q == 9) {
            xae_wrap_quotes(vec![sym("unquote-splicing"), val], tail(qs))
        } else {
            xae_wrap_quotes(vec![sym("quote"), val], tail(qs))
        }
    }
}

/// A bare unescaped "." token is the dotted-pair marker (an f64 NaN: no token can produce one); the quoted tokens |.| and
/// (quote .) are ordinary symbols. A marker that is not the penultimate item of a list turns back into the symbol '.
pub fn xae_dot_marker() -> f64 {
    (f64(0) / f64(0))
}

/// Detects the NaN dotted-pair sentinel produced exclusively by an unescaped bare "." token.
pub fn xae_dot_p(x: Val) -> bool {
    (f64p(x) && (!(x == x)))
}

/// Converts a non-structural dotted-pair sentinel back into the ordinary symbol '.
pub fn xae_undot(x: Val) -> Val {
    if al_truthy(&(xae_dot_p(x))) {
        sym(".")
    } else {
        x
    }
}

/// Reverses accumulated frame elements while restoring any non-structural dot sentinels to symbols.
pub fn xae_fix_dots(ritems: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if ritems.is_none() {
        acc
    } else {
        xae_fix_dots(tail(ritems), cons(xae_undot(head(ritems)), acc))
    }
}

/// Reverses elements before a penultimate dot onto the dotted tail cdr.
pub fn xae_build_dotted_rev(ritems: Vec<Val>, acc: Val) -> Val {
    if ritems.is_none() {
        acc
    } else {
        xae_build_dotted_rev(tail(ritems), cons(xae_undot(head(ritems)), acc))
    }
}

/// Checks whether a reversed frame ends with the valid dotted-pair pattern (a ... . b).
pub fn xae_has_dot_penult(ritems: Vec<Val>) -> bool {
    if pairp(ritems) {
        if pairp(tail(ritems)) {
            (if pairp(tail(tail(ritems))) { xae_dot_p(head(tail(ritems))) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Finalizes a closed list or #(...) vector frame, rejecting dotted pairs inside vector literals.
pub fn xae_close_frame(fkind: i64, ritems: Vec<Val>) -> Val {
    if (fkind == 2) {
        if al_truthy(&(xae_has_dot_penult(ritems))) {
            xae_raise("Dotted pair syntax not allowed inside vector literal")
        } else {
            apply(vec, xae_fix_dots(ritems, None))
        }
    } else if al_truthy(&(xae_has_dot_penult(ritems))) {
        xae_build_dotted_rev(tail(tail(ritems)), xae_undot(head(ritems)))
    } else {
        xae_fix_dots(ritems, None)
    }
}

/// Wraps a completed datum in any pending prefix quotes and appends it to the active parser frame.
// local
fn xae_parse_attach(val: Val, stk: Vec<Vec<Val>>, kstk: Vec<i64>, qstk: Vec<Vec<i64>>, toks: XaeTaggedList) -> Vec<Val> {
    let qs = head(qstk);
    if qs.is_none() {
        xae_parse_loop(toks, cons(cons(val, head(stk)), tail(stk)), kstk, qstk)
    } else {
        let w = xae_wrap_quotes(xae_undot(val), qs);
        xae_parse_loop(toks, cons(cons(w, head(stk)), tail(stk)), kstk, cons(None, tail(qstk)))
    }
}

/// kstk kinds: 0=TOP, 1=LIST, 2=VEC
/// Iterative shift-reduce S-expression parser enforcing balanced frames, quotes, and dotted-pair rules.
// local
fn xae_parse_loop(toks: XaeTaggedList, stk: Vec<Vec<Val>>, kstk: Vec<i64>, qstk: Vec<Vec<i64>>) -> Vec<Val> {
    if toks.is_none() {
        if (pairp(tail(stk)) || (!head(qstk).is_none())) {
            xae_raise("Unclosed '(' or '#(' or dangling quote")
        } else {
            xae_fix_dots(head(stk), None)
        }
    } else {
        let tok = head(toks);
        let rem = tail(toks);
        let kind = head(tok);
        let val = tail(tok);
        match kind {
            3 => {
                xae_parse_loop(rem, stk, kstk, cons(cons(3, head(qstk)), tail(qstk)))
            }
            7 => {
                xae_parse_loop(rem, stk, kstk, cons(cons(7, head(qstk)), tail(qstk)))
            }
            8 => {
                xae_parse_loop(rem, stk, kstk, cons(cons(8, head(qstk)), tail(qstk)))
            }
            9 => {
                xae_parse_loop(rem, stk, kstk, cons(cons(9, head(qstk)), tail(qstk)))
            }
            1 => {
                xae_parse_loop(rem, cons(None, stk), cons(1, kstk), cons(None, qstk))
            }
            6 => {
                xae_parse_loop(rem, cons(None, stk), cons(2, kstk), cons(None, qstk))
            }
            2 => {
                if tail(stk).is_none() {
                    xae_raise("Unexpected ')'")
                } else if (!head(qstk).is_none()) {
                    xae_raise("Dangling quote before ')'")
                } else {
                    let closed = xae_close_frame(head(kstk), head(stk));
                    xae_parse_attach(closed, tail(stk), tail(kstk), tail(qstk), rem)
                }
            }
            4 => {
                xae_parse_attach(val, stk, kstk, qstk, rem)
            }
            10 => {
                xae_parse_attach(string_to_symbol(val), stk, kstk, qstk, rem)
            }
            _ => {
                xae_parse_attach(xae_parse_atom(val), stk, kstk, qstk, rem)
            }
        }
    }
}

/// Interns string and BigInt literals for eq parity while restoring the reversed tokens to source order.
// local
fn xae_intern_toks(toks: XaeTaggedList, m: HashMap<Val, Val>, acc: XaeTaggedList) -> XaeTaggedList {
    if toks.is_none() {
        acc
    } else {
        let tok = head(toks);
        let kind = head(tok);
        let val = tail(tok);
        if (kind == 4) {
            let hit = m.get(val);
            if hit.is_none() {
                xae_intern_toks(tail(toks), map_put(m, val, val), cons(tok, acc))
            } else {
                xae_intern_toks(tail(toks), m, cons(cons(4, hit), acc))
            }
        } else if ((kind == 5) && (val.len() >= 19) && al_truthy(&(xae_is_int_str(val)))) {
            let key = vec![sym("big"), val];
            let hit = m.get(key);
            let n = (if hit.is_none() { (val as i64) } else { hit });
            xae_intern_toks(tail(toks), (if hit.is_none() { map_put(m, key, n) } else { m }), cons(cons(4, n), acc))
        } else {
            xae_intern_toks(tail(toks), m, cons(tok, acc))
        }
    }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
pub fn xae_skip_shebang(s: String, n: i64) -> i64 {
    if ((n >= 2) && (al_at(s, 0) == 35) && (al_at(s, 1) == 33)) {
        let nl = xae_skip_comment(s, 2, n);
        if (nl < n) {
            al_wrap((nl + 1))
        } else {
            n
        }
    } else {
        0
    }
}

/// Pushes vector elements onto a worklist stack for the O(1)-stack interning scan.
// local
fn xae_intern_push_vec_raw(v: Vec<Val>, i: i64, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xae_intern_push_vec_raw(v, al_wrap((i - 1)), cons(al_at(v, i), stk))
    }
}

/// O(1)-stack fast-path check: true iff `stk` contains any string or BigInt literal that may need eq-interning.
// local
fn xae_intern_need_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if stringp(x) {
            true
        } else if pairp(x) {
            xae_intern_need_p(cons(head(x), cons(tail(x), rest)))
        } else if (numberp(x) && (!al_truthy(&(xae_fix61p(x))))) {
            true
        } else if vecp(x) {
            xae_intern_need_p(xae_intern_push_vec_raw(x, al_wrap((x.len() - 1)), rest))
        } else {
            xae_intern_need_p(rest)
        }
    }
}

/// Counts cons cells along the spine of a possibly improper list (O(1) stack).
// local
fn xae_intern_list_len(x: Val, n: i64) -> i64 {
    if pairp(x) {
        xae_intern_list_len(tail(x), al_wrap((n + 1)))
    } else {
        n
    }
}

/// Returns the terminating tail (nil or dotted atom) of a pair chain (O(1) stack).
// local
fn xae_intern_list_tail(x: Val) -> Val {
    if pairp(x) {
        xae_intern_list_tail(tail(x))
    } else {
        x
    }
}

/// Collects the spine elements of a possibly improper list in reverse order (O(1) stack).
// local
fn xae_intern_rev_spine(x: Val, acc: Val) -> Val {
    if pairp(x) {
        xae_intern_rev_spine(tail(x), cons(head(x), acc))
    } else {
        acc
    }
}

/// Pushes reversed list items as `(0 . item)` visit frames onto `stk` so they run in source order.
// local
fn xae_intern_push_rev(rxs: Val, stk: Val) -> Val {
    if rxs.is_none() {
        stk
    } else {
        xae_intern_push_rev(tail(rxs), cons(cons(0, head(rxs)), stk))
    }
}

/// Pushes vector elements `0..i` as `(0 . item)` visit frames onto `stk` so they run in source order.
// local
fn xae_intern_push_vec(v: Vec<Val>, i: i64, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xae_intern_push_vec(v, al_wrap((i - 1)), cons(cons(0, al_at(v, i)), stk))
    }
}

/// Pops `n` interned values from `vals` onto `acc` (nil or dotted tail), returning `(built . rest-vals)`.
// local
fn xae_intern_pop_n(n: i64, vals: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(acc, vals)
    } else {
        xae_intern_pop_n(al_wrap((n - 1)), tail(vals), cons(head(vals), acc))
    }
}

/// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (O(1) stack copy-on-write).
// local
fn xae_intern_same_p(a: Val, b: Val) -> bool {
    if al_eq(a, b) {
        true
    } else if (pairp(a) && pairp(b) && al_eq(head(a), head(b))) {
        xae_intern_same_p(tail(a), tail(b))
    } else {
        None
    }
}

/// True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq` (O(1) stack).
// local
fn xae_intern_vec_same_p(xs: Val, v: Vec<Val>, i: i64) -> bool {
    if xs.is_none() {
        true
    } else {
        if al_eq(head(xs), al_at(v, i)) {
            xae_intern_vec_same_p(tail(xs), v, al_wrap((i + 1)))
        } else {
            None
        }
    }
}

/// O(1)-stack iterative worklist interning strings and BigInts in source order with copy-on-write sharing.
// local
fn xae_intern_loop(stk: Val, vals: Val, m: HashMap<Val, Val>) -> Val {
    if stk.is_none() {
        (head(vals), m)
    } else {
        let fr = head(stk);
        let kind = head(fr);
        let x = tail(fr);
        let rest = tail(stk);
        if (kind == 0) {
            if (stringp(x) || (numberp(x) && (!al_truthy(&(xae_fix61p(x)))))) {
                let hit = al_map_get_or(m, x, None);
                if hit.is_none() {
                    xae_intern_loop(rest, cons(x, vals), map_put(m, x, x))
                } else {
                    xae_intern_loop(rest, cons(hit, vals), m)
                }
            } else if pairp(x) {
                let n = xae_intern_list_len(x, 0);
                let tl = xae_intern_list_tail(x);
                let rxs = xae_intern_rev_spine(x, None);
                let st1 = if tl.is_none() {
                    cons(cons(1, cons(n, x)), rest)
                } else {
                    cons(cons(0, tl), cons(cons(2, cons(n, x)), rest))
                };
                xae_intern_loop(xae_intern_push_rev(rxs, st1), vals, m)
            } else if vecp(x) {
                let n = x.len();
                xae_intern_loop(xae_intern_push_vec(x, al_wrap((n - 1)), cons(cons(3, cons(n, x)), rest)), vals, m)
            } else {
                xae_intern_loop(rest, cons(x, vals), m)
            }
        } else if (kind == 1) {
            let pr = xae_intern_pop_n(head(x), vals, None);
            xae_intern_loop(rest, cons(
                (if al_truthy(&(xae_intern_same_p(head(pr), tail(x)))) { tail(x) } else { head(pr) }),
                tail(pr)
            ), m)
        } else if (kind == 2) {
            let pr = xae_intern_pop_n(head(x), tail(vals), head(vals));
            xae_intern_loop(rest, cons(
                (if al_truthy(&(xae_intern_same_p(head(pr), tail(x)))) { tail(x) } else { head(pr) }),
                tail(pr)
            ), m)
        } else {
            let pr = xae_intern_pop_n(head(x), vals, None);
            xae_intern_loop(rest, cons(
                if al_truthy(&(xae_intern_vec_same_p(head(pr), tail(x), 0))) {
                    tail(x)
                } else {
                    apply(vec, head(pr))
                },
                tail(pr)
            ), m)
        }
    }
}

/// Interns string and BigInt literals across a parsed AST in source order for eq parity in O(1) call stack.
// local
fn xae_intern_ast(x: Val, m: HashMap<Val, Val>) -> Val {
    if al_truthy(&(xae_intern_need_p(vec![x]))) {
        xae_intern_loop(vec![cons(0, x)], None, m)
    } else {
        (x, m)
    }
}

/// Parses Alien source via the native builtin `try-parse-lisp` and interns string/BigInt literals for eq parity.
pub fn xae_parse_lisp(src: String) -> Vec<Val> {
    let r = try_parse_lisp(src);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        xae_raise(al_at(r, 1))
    } else {
        let forms = al_at(r, 1);
        if ((src.len() < 19) && (bytes_find_byte(src, 0, 34) < 0)) {
            forms
        } else {
            let (res, _m) = xae_intern_ast(forms, HashMap::new());
            res
        }
    }
}

/// Looks up key k by pointer identity (eq) in an association list, returning the matching pair or nil.
pub fn xae_assq(k: Val, xs: Vec<Val>) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(k, head(head(xs))) {
        head(xs)
    } else {
        xae_assq(k, tail(xs))
    }
}

/// Mixes one word into a running FNV-style hash, masked back into non-negative fixnum range.
// local
fn xae_hmix(h: i64, x: i64) -> i64 {
    (al_wrap(((h | x) * 1099511628211)) & 1152921504606846975)
}

/// Cheap O(1) shape code (type tag plus length or low payload bits) feeding the eq-identity table hash.
/// Alien exposes no pointer-address builtin, so bucketing uses this allocation-free shallow fingerprint.
// local
fn xae_shape_code(x: Val) -> i64 {
    if x.is_none() {
        1
    } else if f64p(x) {
        2
    } else if numberp(x) {
        if al_truthy(&(xae_fix61p(x))) {
            (3 | al_wrap(((x & 1048575) << 4)))
        } else {
            3
        }
    } else if stringp(x) {
        (4 | al_wrap(((x.len() & 1048575) << 4)))
    } else if symbolp(x) {
        5
    } else if pairp(x) {
        6
    } else if vecp(x) {
        (7 | al_wrap(((x.len() & 1048575) << 4)))
    } else if mapp(x) {
        (8 | al_wrap(((x.len() & 1048575) << 4)))
    } else {
        9
    }
}

/// Hashes a node from its own shape plus one nested level of child shapes, in constant time, so that
/// structurally distinct DAG nodes land in distinct buckets however many nodes were visited before them.
// local
fn xae_node_hash(x: Val) -> i64 {
    if pairp(x) {
        let a = head(x);
        let d = tail(x);
        xae_hmix(xae_hmix(xae_hmix(6, xae_shape_code(a)), xae_shape_code(d)), xae_hmix((if pairp(a) { xae_shape_code(head(a)) } else { 0 }), (if pairp(d) { xae_shape_code(head(d)) } else { 0 })))
    } else if vecp(x) {
        let n = x.len();
        xae_hmix(xae_hmix(7, n), xae_hmix((if (n > 0) { xae_shape_code(al_at(x, 0)) } else { 0 }), (if (n > 1) { xae_shape_code(al_at(x, 1)) } else { 0 })))
    } else if mapp(x) {
        xae_hmix(8, x.len())
    } else {
        xae_hmix(9, xae_shape_code(x))
    }
}

/// Fresh eq-identity table: a host map from O(1) node hashes to (count . entries) buckets. Replaces the old
/// flat 1024-entry seen/memo lists whose hard cap made DAGs behind >1024 earlier nodes blow up exponentially.
pub fn xae_eqt_new() -> HashMap<Val, Val> {
    HashMap::new()
}

/// Tests pointer-identity membership of node x in an eq-identity set table in O(1) bucket probes.
pub fn xae_eqt_has(tab: HashMap<Val, Val>, x: Val) -> bool {
    let b = al_map_get_or(tab, xae_node_hash(x), None);
    (if (!b.is_none()) { xae_memq(x, tail(b)) } else { None })
}

/// Adds node x to an eq-identity set table, never dropping an existing entry and capping one bucket at 64
/// so a long run of shape-identical (and therefore unshared) list cells cannot make probes quadratic.
pub fn xae_eqt_add(tab: HashMap<Val, Val>, x: Val) -> HashMap<Val, Val> {
    let h = xae_node_hash(x);
    let b = al_map_get_or(tab, h, None);
    if b.is_none() {
        map_put(tab, h, cons(1, vec![x]))
    } else if (head(b) >= 64) {
        tab
    } else {
        map_put(tab, h, cons(al_wrap((head(b) + 1)), cons(x, tail(b))))
    }
}

/// Looks up the memoized (node . value) entry for x by pointer identity in an eq-identity memo table, or nil.
pub fn xae_eqt_get(tab: HashMap<Val, Val>, x: Val) -> Val {
    let b = al_map_get_or(tab, xae_node_hash(x), None);
    if b.is_none() {
        None
    } else {
        xae_assq(x, tail(b))
    }
}

/// Records a (node . value) memo entry, never dropping an existing entry and capping one bucket at 64.
pub fn xae_eqt_put(tab: HashMap<Val, Val>, x: Val, v: Val) -> HashMap<Val, Val> {
    let h = xae_node_hash(x);
    let b = al_map_get_or(tab, h, None);
    if b.is_none() {
        map_put(tab, h, cons(1, vec![cons(x, v)]))
    } else if (head(b) >= 64) {
        tab
    } else {
        map_put(tab, h, cons(al_wrap((head(b) + 1)), cons(cons(x, v), tail(b))))
    }
}

/// Pushes vector elements onto an iterative work stack.
pub fn xae_push_vec_work<A>(v: Vec<A>, idx: i64, stk: Vec<A>) -> Vec<A> {
    if (idx < 0) {
        stk
    } else {
        xae_push_vec_work(v, al_wrap((idx - 1)), cons(al_at(v, idx), stk))
    }
}

/// Pushes map keys and values onto an iterative work stack.
pub fn xae_push_map_work<K, V>(m: HashMap<K, V>, ks: Vec<K>, stk: Vec<Val>) -> Vec<Val> {
    if ks.is_none() {
        stk
    } else {
        let k0 = head(ks);
        xae_push_map_work(m, tail(ks), cons(k0, cons(m.get(k0), stk)))
    }
}

/// Pushes keys and values from a (key . val) entry list onto an iterative work stack.
pub fn xae_push_entries_work(entries: Vec<Val>, stk: Vec<Val>) -> Vec<Val> {
    if entries.is_none() {
        stk
    } else {
        let e = head(entries);
        xae_push_entries_work(tail(entries), cons(head(e), cons(tail(e), stk)))
    }
}

/// Iteratively verifies that a value graph contains only pure immutable data (DAG-safe via an eq-identity table).
pub fn xae_pure_loop(stk: Vec<Val>, seen: HashMap<Val, Val>) -> bool {
    if stk.is_none() {
        true
    } else {
        let item = head(stk);
        let rem = tail(stk);
        if (item.is_none() ||
            numberp(item) ||
            stringp(item) ||
            symbolp(item) ||
            al_truthy(&(pidp(item))) ||
            f64p(item) ||
            al_truthy(&(slicep(item))) ||
            i64_vecp(item) ||
            f64_vecp(item) ||
            f32_vecp(item) ||
            i32_vecp(item) ||
            u8_vecp(item)) {
            xae_pure_loop(rem, seen)
        } else if al_truthy(&(xae_futurep(item))) {
            None
        } else if (pairp(item) || vecp(item) || mapp(item)) {
            if al_truthy(&(xae_eqt_has(seen, item))) {
                xae_pure_loop(rem, seen)
            } else {
                let ns = xae_eqt_add(seen, item);
                if pairp(item) {
                    xae_pure_loop(cons(head(item), cons(tail(item), rem)), ns)
                } else if al_truthy(&(xae_raw_struct_p(item))) {
                    xae_pure_loop(cons(xae_raw_struct_inner(item), rem), ns)
                } else if al_truthy(&(xae_nan_map_p(item))) {
                    let base = xae_nan_map_base(item);
                    let s1 = xae_push_entries_work(xae_nan_map_entries(item), rem);
                    let s2 = xae_push_map_work(base, map_keys(base), s1);
                    xae_pure_loop(s2, ns)
                } else if vecp(item) {
                    xae_pure_loop(xae_push_vec_work(item, al_wrap((item.len() - 1)), rem), ns)
                } else {
                    xae_pure_loop(xae_push_map_work(item, map_keys(item), rem), ns)
                }
            }
        } else {
            None
        }
    }
}

/// Returns true iff a value and all nested containers are pure immutable values safe to send across actors.
pub fn xae_is_pure_p(val: Val) -> bool {
    xae_pure_loop(vec![val], xae_eqt_new())
}

/// Enforces pure immutability for actor message sends and spawn args, raising a descriptive error on failure.
pub fn xae_check_pure(val: Val, who: String) -> Val {
    if al_truthy(&(xae_is_pure_p(val))) {
        val
    } else {
        xae_raise(concat(who, ": value is not pure immutable: ", xae_format_sexp(val)))
    }
}

/// Iteratively tests whether a value graph contains any raw-struct or nan-map wrapper (DAG-safe via an eq-identity table).
pub fn xae_wire_needs_pack_loop(stk: Vec<Val>, seen: HashMap<Val, Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let item = head(stk);
        let rem = tail(stk);
        if (al_truthy(&(xae_raw_struct_p(item))) || al_truthy(&(xae_nan_map_p(item)))) {
            true
        } else if (pairp(item) || vecp(item) || mapp(item)) {
            if al_truthy(&(xae_eqt_has(seen, item))) {
                xae_wire_needs_pack_loop(rem, seen)
            } else {
                let ns = xae_eqt_add(seen, item);
                if vecp(item) {
                    xae_wire_needs_pack_loop(xae_push_vec_work(item, al_wrap((item.len() - 1)), rem), ns)
                } else if pairp(item) {
                    xae_wire_needs_pack_loop(cons(head(item), cons(tail(item), rem)), ns)
                } else {
                    xae_wire_needs_pack_loop(xae_push_map_work(item, map_keys(item), rem), ns)
                }
            }
        } else {
            xae_wire_needs_pack_loop(rem, seen)
        }
    }
}

/// Checks whether an actor payload needs DAG wire packing (raw-structs, nan-maps, or top-level wire marker collision).
pub fn xae_wire_needs_pack_p(val: Val) -> bool {
    if (vecp(val) && (val.len() == 3) && al_eq(al_at(val, 0), sym("__xae_wire_dag"))) {
        true
    } else {
        xae_wire_needs_pack_loop(vec![val], xae_eqt_new())
    }
}

/// Pops n slots off the post-order output stack, returning them in original child order plus the rest of the stack.
pub fn xae_wp_take(n: i64, out: Vec<Val>, acc: Vec<Val>) -> Val {
    if (n <= 0) {
        (acc, out)
    } else {
        xae_wp_take(al_wrap((n - 1)), tail(out), cons(head(out), acc))
    }
}

/// Splits the first n slots off a child-order slot list, returning both halves in order.
pub fn xae_wp_split(n: i64, xs: Vec<Val>, acc: Vec<Val>) -> Val {
    if ((n <= 0) || xs.is_none()) {
        (reverse(acc), xs)
    } else {
        xae_wp_split(al_wrap((n - 1)), tail(xs), cons(head(xs), acc))
    }
}

/// Re-pairs a flat (k0 v0 k1 v1 ...) slot list into (k-slot . v-slot) wire entry pairs.
pub fn xae_wp_pair_slots(sls: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if (sls.is_none() || tail(sls).is_none()) {
        reverse(acc)
    } else {
        xae_wp_pair_slots(tail(tail(sls)), cons(cons(head(sls), head(tail(sls))), acc))
    }
}

/// Pushes visit frames for vector elements so element 0 is processed first.
pub fn xae_wp_push_vec(v: Vec<Val>, i: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i < 0) {
        stk
    } else {
        xae_wp_push_vec(v, al_wrap((i - 1)), cons(cons(sym("v"), al_at(v, i)), stk))
    }
}

/// Pushes key-then-value visit frames for a host map, taking keys reversed so they are processed in key order.
pub fn xae_wp_push_map(m: HashMap<Val, Val>, rks: Vec<Val>, stk: Vec<Val>) -> Vec<Val> {
    if rks.is_none() {
        stk
    } else {
        let k = head(rks);
        xae_wp_push_map(m, tail(rks), cons(cons(sym("v"), k), cons(cons(sym("v"), m.get(k)), stk)))
    }
}

/// Pushes key-then-value visit frames for reversed nan-map (key . val) entries, preserving entry order.
pub fn xae_wp_push_entries(rents: Vec<Val>, stk: Vec<Val>) -> Vec<Val> {
    if rents.is_none() {
        stk
    } else {
        let e = head(rents);
        xae_wp_push_entries(tail(rents), cons(cons(sym("v"), head(e)), cons(cons(sym("v"), tail(e)), stk)))
    }
}

/// Assembles one completed post-order pack frame's wire node from its children's slots on the output stack.
pub fn xae_wp_build(f: Vec<Val>, out: Vec<Val>) -> Val {
    let k = al_at(f, 0);
    if al_eq(k, sym("ep")) {
        let (sls, rest) = xae_wp_take(2, out, None);
        (vec![1, head(sls), head(tail(sls))], rest)
    } else if al_eq(k, sym("ev")) {
        let (sls, rest) = xae_wp_take(al_at(f, 2), out, None);
        (vec![2, sls], rest)
    } else if al_eq(k, sym("em")) {
        let (sls, rest) = xae_wp_take(al_wrap((al_at(f, 2) * 2)), out, None);
        (vec![3, xae_wp_pair_slots(sls, None)], rest)
    } else {
        let (sls, rest) = xae_wp_take(al_wrap((al_wrap((al_at(f, 2) + al_at(f, 3))) * 2)), out, None);
        let (bsl, nsl) = xae_wp_split(al_wrap((al_at(f, 2) * 2)), sls, None);
        (vec![4, xae_wp_pair_slots(bsl, None), xae_wp_pair_slots(nsl, None)], rest)
    }
}

/// Drives DAG wire packing from an explicit heap work stack of (v . value) visit frames and #(tag value ...)
/// post-order emit frames, so 50k-element lists pack with O(1) host call stack instead of recursing on cdr.
pub fn xae_wire_pack_loop(stk: Vec<Val>, out: Vec<Val>, memo: HashMap<Val, Val>, nodes: Vec<Val>, nid: i64) -> Val {
    if stk.is_none() {
        (head(out), memo, nodes, nid)
    } else {
        let f = head(stk);
        let rem = tail(stk);
        if pairp(f) {
            let val = tail(f);
            let contp = (pairp(val) || (vecp(val) || mapp(val)));
            let hit = (if al_truthy(&(contp)) { xae_eqt_get(memo, val) } else { None });
            if (!al_truthy(&(contp))) {
                xae_wire_pack_loop(rem, cons(cons(0, val), out), memo, nodes, nid)
            } else if (!hit.is_none()) {
                xae_wire_pack_loop(rem, cons(cons(1, tail(hit)), out), memo, nodes, nid)
            } else if al_truthy(&(xae_raw_struct_p(val))) {
                xae_wire_pack_loop(rem, cons(cons(1, nid), out), xae_eqt_put(memo, val, nid), cons(vec![0, xae_raw_struct_rkind(val), xae_raw_struct_inner(val)], nodes), al_wrap((nid + 1)))
            } else if al_truthy(&(xae_nan_map_p(val))) {
                let base = xae_nan_map_base(val);
                let bks = map_keys(base);
                let ents = xae_nan_map_entries(val);
                let s1 = xae_wp_push_entries(reverse(ents), cons(vec![sym("en"), val, bks.len(), ents.len()], rem));
                let s2 = xae_wp_push_map(base, reverse(bks), s1);
                xae_wire_pack_loop(s2, out, memo, nodes, nid)
            } else if vecp(val) {
                xae_wire_pack_loop(xae_wp_push_vec(val, al_wrap((val.len() - 1)), cons(vec![sym("ev"), val, val.len()], rem)), out, memo, nodes, nid)
            } else if pairp(val) {
                xae_wire_pack_loop(cons(cons(sym("v"), head(val)), cons(cons(sym("v"), tail(val)), cons(vec![sym("ep"), val], rem))), out, memo, nodes, nid)
            } else {
                let ks = map_keys(val);
                xae_wire_pack_loop(xae_wp_push_map(val, reverse(ks), cons(vec![sym("em"), val, ks.len()], rem)), out, memo, nodes, nid)
            }
        } else {
            let (nd, rest) = xae_wp_build(f, out);
            xae_wire_pack_loop(rem, cons(cons(1, nid), rest), xae_eqt_put(memo, al_at(f, 1), nid), cons(nd, nodes), al_wrap((nid + 1)))
        }
    }
}

/// Encodes a value into a post-order DAG node table, sharing eq-identical containers so deep DAGs stay O(N) on the wire.
pub fn xae_wire_pack_go(val: Val, memo: HashMap<Val, Val>, nodes: Vec<Val>, nid: i64) -> Val {
    xae_wire_pack_loop(vec![cons(sym("v"), val)], None, memo, nodes, nid)
}

/// Encodes raw-struct and nan-map payloads as a shared DAG table for actor transport with a zero-alloc fast path when absent.
pub fn xae_wire_pack(val: Val) -> Val {
    if al_truthy(&(xae_wire_needs_pack_p(val))) {
        let (root_sl, _m, nodes, _nid) = xae_wire_pack_go(val, xae_eqt_new(), None, 0);
        vec![sym("__xae_wire_dag"), root_sl, apply(vec, reverse(nodes))]
    } else {
        val
    }
}

/// Resolves a DAG wire slot (0 . literal) or (1 . node-id) against the unpacked node table.
pub fn xae_dag_resolve(sl: Val, tbl: HashMap<Val, Val>) -> Val {
    if (head(sl) == 0) {
        tail(sl)
    } else {
        tbl.get(tail(sl))
    }
}

/// Resolves a list of DAG wire slots into a proper list of unpacked element values.
pub fn xae_dag_resolve_list(sls: Vec<Val>, tbl: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if sls.is_none() {
        reverse(acc)
    } else {
        xae_dag_resolve_list(tail(sls), tbl, cons(xae_dag_resolve(head(sls), tbl), acc))
    }
}

/// Resolves a list of (k-slot . v-slot) pairs into a native host map.
pub fn xae_dag_resolve_map(kvs: Vec<Val>, tbl: HashMap<Val, Val>, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if kvs.is_none() {
        acc
    } else {
        let kv = head(kvs);
        xae_dag_resolve_map(tail(kvs), tbl, map_put(acc, xae_dag_resolve(head(kv), tbl), xae_dag_resolve(tail(kv), tbl)))
    }
}

/// Resolves a list of (k-slot . v-slot) pairs into a (key . val) entry list for a nan-map.
pub fn xae_dag_resolve_entries(kvs: Vec<Val>, tbl: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if kvs.is_none() {
        reverse(acc)
    } else {
        let kv = head(kvs);
        xae_dag_resolve_entries(tail(kvs), tbl, cons(cons(xae_dag_resolve(head(kv), tbl), xae_dag_resolve(tail(kv), tbl)), acc))
    }
}

/// Iteratively reconstructs a shared DAG from its bottom-up wire node table in O(N) steps without recursion.
pub fn xae_wire_unpack_dag_loop(nodes: Vec<Val>, i: i64, n: i64, tbl: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        tbl
    } else {
        let nd = al_at(nodes, i);
        let tag = al_at(nd, 0);
        let v = (if (tag == 0) { xae_make_raw_struct(al_at(nd, 1), al_at(nd, 2)) } else { (if (tag == 1) { cons(xae_dag_resolve(al_at(nd, 1), tbl), xae_dag_resolve(al_at(nd, 2), tbl)) } else { (if (tag == 2) { apply(vec, xae_dag_resolve_list(al_at(nd, 1), tbl, None)) } else { (if (tag == 3) { xae_dag_resolve_map(al_at(nd, 1), tbl, HashMap::new()) } else { xae_make_nan_map(xae_dag_resolve_map(al_at(nd, 1), tbl, HashMap::new()), xae_dag_resolve_entries(al_at(nd, 2), tbl, None)) }) }) }) });
        xae_wire_unpack_dag_loop(nodes, al_wrap((i + 1)), n, map_put(tbl, i, v))
    }
}

/// Decodes a wire-packed DAG payload back into live evaluator values with an O(1) root check when unpacked.
pub fn xae_wire_unpack(val: Val) -> Val {
    if (vecp(val) &&
        (val.len() == 3) &&
        al_eq(al_at(val, 0), sym("__xae_wire_dag")) &&
        vecp(al_at(val, 2))) {
        let nodes = al_at(val, 2);
        let tbl = xae_wire_unpack_dag_loop(nodes, 0, nodes.len(), HashMap::new());
        xae_dag_resolve(al_at(val, 1), tbl)
    } else {
        val
    }
}

/// Extracts the numeric node id from a formatted #<pid node.local> value.
pub fn xae_pid_node_id(pid: Pid) -> i64 {
    let s = format_sexp(pid);
    let dot = string_find(s, ".", 6);
    ((&s[6..dot] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
}

/// Extracts the numeric local actor id from a formatted #<pid node.local> value.
pub fn xae_pid_local_id(pid: Pid) -> i64 {
    let s = format_sexp(pid);
    let dot = string_find(s, ".", 6);
    let n = s.len();
    ((&s[al_wrap((dot + 1))..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
}

/// Serializes an interpreted closure descriptor and its captured lexical snapshot into a pure vector for spawn.
pub fn xae_snap_clo(desc: Vec<Val>, sub: XaeLenv) -> Vec<Val> {
    let rt0 = al_vec_get_or(desc, 10, None);
    let rt_wire = (if al_truthy(&(xae_lam_pt_p(rt0))) { cons(sym("__xae_wire_lamrt"), tail(rt0)) } else { rt0 });
    let is_lam = (!((al_vec_get_or(desc, 11, 0) & 8) == 0));
    vec![
        sym("sc"),
        al_at(desc, 1),
        al_at(desc, 2),
        sub,
        al_at(desc, 5),
        al_at(desc, 6),
        al_at(desc, 7),
        al_vec_get_or(desc, 9, None),
        rt_wire,
        is_lam,
        al_vec_get_or(desc, 12, -1),
        al_vec_get_or(desc, 13, -1)
    ]
}

/// Snapshots pure values, builtins, futures, and closures (up to bounded depth) from a lexical env for child actors.
pub fn xae_snap_lenv(lenv: XaeLenv, depth: i64, acc: XaeLenv) -> XaeLenv {
    if lenv.is_none() {
        reverse(acc)
    } else {
        let ent = head(lenv);
        let sym_2 = head(ent);
        let v = tail(ent);
        if al_truthy(&(xae_futurep(v))) {
            if (depth > 0) {
                let tdesc = (al_at(v(), 1))();
                let sub = xae_snap_lenv(al_at(tdesc, 3), al_wrap((depth - 1)), None);
                xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, vec![sym("sfut"), xae_snap_clo(tdesc, sub)]), acc))
            } else {
                xae_snap_lenv(tail(lenv), depth, acc)
            }
        } else if al_truthy(&(xae_is_pure_p(v))) {
            xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, vec![sym("sv"), xae_wire_pack(v)]), acc))
        } else if al_truthy(&(functionp(v))) {
            let desc = v();
            if al_eq(al_at(desc, 0), sym("xae-builtin")) {
                xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, vec![sym("sb"), al_at(desc, 1)]), acc))
            } else if al_eq(al_at(desc, 0), sym("xae-raw-ctor")) {
                xae_snap_lenv(tail(lenv), depth, cons(
                    cons(
                        sym_2,
                        vec![
                            sym("sraw"),
                            al_at(desc, 1),
                            al_at(desc, 2),
                            al_at(desc, 3),
                            al_at(desc, 4),
                            al_at(desc, 6),
                            al_at(desc, 7)
                        ]
                    ),
                    acc
                ))
            } else if al_eq(al_at(desc, 0), sym("xae-trait-disp")) {
                xae_snap_lenv(tail(lenv), depth, cons(
                    cons(sym_2, vec![sym("stdisp"), al_at(desc, 1), al_at(desc, 2), al_at(desc, 3), al_at(desc, 4)]),
                    acc
                ))
            } else if (al_eq(al_at(desc, 0), sym("xae-clo")) && (depth > 0)) {
                let sub = xae_snap_lenv(al_at(desc, 3), al_wrap((depth - 1)), None);
                xae_snap_lenv(tail(lenv), depth, cons(cons(sym_2, xae_snap_clo(desc, sub)), acc))
            } else {
                xae_snap_lenv(tail(lenv), depth, acc)
            }
        } else {
            xae_snap_lenv(tail(lenv), depth, acc)
        }
    }
}

/// Serializes a top-level builtin or closure value into a sendable snapshot vector for actor spawn.
pub fn xae_snap_fn(fn_: XaeCallable) -> Vec<Val> {
    let desc = fn_();
    if al_eq(al_at(desc, 0), sym("xae-builtin")) {
        vec![sym("sb"), al_at(desc, 1)]
    } else if al_eq(al_at(desc, 0), sym("xae-raw-ctor")) {
        vec![
            sym("sraw"),
            al_at(desc, 1),
            al_at(desc, 2),
            al_at(desc, 3),
            al_at(desc, 4),
            al_at(desc, 6),
            al_at(desc, 7)
        ]
    } else if al_eq(al_at(desc, 0), sym("xae-trait-disp")) {
        vec![sym("stdisp"), al_at(desc, 1), al_at(desc, 2), al_at(desc, 3), al_at(desc, 4)]
    } else {
        xae_snap_clo(desc, xae_snap_lenv(al_at(desc, 3), 4, None))
    }
}

/// Serializes non-default global bindings into pure snapshot entries transferable across OS-thread actors.
pub fn xae_snap_genv_loop(m: XaeSymMap, ks: XaeSymList, acc: XaeSymMap) -> XaeSymMap {
    if ks.is_none() {
        acc
    } else {
        let sym_2 = head(ks);
        let v = m.get(sym_2);
        if al_truthy(&(functionp(v))) {
            let desc = v();
            if al_eq(al_at(desc, 0), xae_future_sentinel) {
                xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, vec![sym("sfut"), xae_snap_fn(al_at(desc, 1))]))
            } else if al_eq(al_at(desc, 0), sym("xae-builtin")) {
                if al_eq(al_at(desc, 1), sym_2) {
                    xae_snap_genv_loop(m, tail(ks), acc)
                } else {
                    xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, vec![sym("sb"), al_at(desc, 1)]))
                }
            } else if al_eq(al_at(desc, 0), sym("xae-raw-ctor")) {
                xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, vec![
                    sym("sraw"),
                    al_at(desc, 1),
                    al_at(desc, 2),
                    al_at(desc, 3),
                    al_at(desc, 4),
                    al_at(desc, 6),
                    al_at(desc, 7)
                ]))
            } else if al_eq(al_at(desc, 0), sym("xae-trait-disp")) {
                xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, vec![sym("stdisp"), al_at(desc, 1), al_at(desc, 2), al_at(desc, 3), al_at(desc, 4)]))
            } else {
                let sub = xae_snap_lenv(al_at(desc, 3), 4, None);
                xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, xae_snap_clo(desc, sub)))
            }
        } else if al_truthy(&(xae_is_pure_p(v))) {
            xae_snap_genv_loop(m, tail(ks), map_put(acc, sym_2, vec![sym("sv"), xae_wire_pack(v)]))
        } else {
            xae_snap_genv_loop(m, tail(ks), acc)
        }
    }
}

/// Bundles global bindings, node/peer state, struct metadata, and contract mode for spawning a child actor.
pub fn xae_snap_genv(genv: Vec<Val>) -> Vec<Val> {
    let m = xae_genv_bindings(genv);
    vec![
        xae_snap_genv_loop(m, map_keys(m), HashMap::new()),
        xae_genv_node(genv),
        xae_genv_peers(genv),
        xae_genv_structs(genv),
        xae_genv_ctr(genv),
        xae_genv_caps(genv)
    ]
}

/// Reconstructs a live lexical environment from a spawned actor's serialized closure snapshot.
pub fn xae_restore_lenv(entries: XaeLenv, genv: Vec<Val>, acc: XaeLenv) -> XaeLenv {
    if entries.is_none() {
        reverse(acc)
    } else {
        let ent = head(entries);
        let sym_2 = head(ent);
        let val = xae_restore_val(tail(ent), genv);
        xae_restore_lenv(tail(entries), genv, cons(cons(sym_2, val), acc))
    }
}

/// Materializes a serialized pure value, builtin, future, or closure snapshot inside a child actor's genv.
pub fn xae_restore_val(sval: Vec<Val>, genv: Vec<Val>) -> Val {
    let tag = al_at(sval, 0);
    if al_eq(tag, sym("sv")) {
        xae_wire_unpack(al_at(sval, 1))
    } else if al_eq(tag, sym("sfut")) {
        xae_make_future(xae_restore_val(al_at(sval, 1), genv))
    } else if al_eq(tag, sym("sb")) {
        xae_genv_bindings(genv).get(al_at(sval, 1))
    } else if al_eq(tag, sym("sraw")) {
        xae_make_raw_ctor(al_at(sval, 1), al_at(sval, 2), al_at(sval, 3), al_at(sval, 4), genv, al_at(sval, 5), al_vec_get_or(sval, 6, None))
    } else if al_eq(tag, sym("stdisp")) {
        xae_make_trait_disp(al_at(sval, 1), al_at(sval, 2), al_at(sval, 3), al_at(sval, 4))
    } else {
        let rlenv = xae_restore_lenv(al_at(sval, 3), genv, None);
        let reqs = al_vec_get_or(sval, 5, None);
        let ens = al_vec_get_or(sval, 6, None);
        let ptypes = al_vec_get_or(sval, 7, None);
        let rt_wire = al_vec_get_or(sval, 8, None);
        let rt = if (pairp(rt_wire) && al_eq(head(rt_wire), sym("__xae_wire_lamrt"))) {
            cons(xae_lam_ret_tag, tail(rt_wire))
        } else {
            rt_wire
        };
        let is_lam = al_vec_get_or(sval, 9, None);
        let rest_idx = al_vec_get_or(sval, 10, -1);
        if al_truthy(&(is_lam)) {
            xae_make_lam_clo(al_at(sval, 1), al_at(sval, 2), rlenv, genv, ptypes, rt, rest_idx)
        } else {
            xae_make_clo_trc(al_at(sval, 1), al_at(sval, 2), rlenv, genv, al_at(sval, 4), reqs, ens, None, ptypes, rt, rest_idx, al_vec_get_or(sval, 11, -1))
        }
    }
}

/// Populates a newly spawned child actor's global environment from the parent's binding snapshot.
pub fn xae_restore_genv_loop(snap_map: XaeSymMap, ks: XaeSymList, genv: Vec<Val>) -> Vec<Val> {
    if ks.is_none() {
        genv
    } else {
        let sym_2 = head(ks);
        let val = xae_restore_val(snap_map.get(sym_2), genv);
        let ng = xae_env_define_global(sym_2, val, genv);
        xae_restore_genv_loop(snap_map, tail(ks), ng)
    }
}

/// Top-level zero-capture entry point invoked by native OS-thread (spawn ...)
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_actor_entry(fn_snap: Val, args: Val, genv_snap: Val, spawner_pid: Val) -> Val {
    let cg0 = xae_make_env_ex(true);
    let cg1 = xae_genv_with_node(cg0, al_at(genv_snap, 1));
    let cg2 = xae_genv_with_peers(cg1, al_at(genv_snap, 2));
    let cg3 = xae_genv_with_structs(cg2, al_at(genv_snap, 3));
    let cg4 = xae_genv_with_caps(xae_genv_with_ctr(cg3, al_at(genv_snap, 4)), al_vec_get_or(genv_snap, 5, xae_caps_all()));
    let smap = al_at(genv_snap, 0);
    let cgenv = xae_restore_genv_loop(smap, map_keys(smap), cg4);
    let fn_ = xae_restore_val(fn_snap, cgenv);
    let uargs = xae_wire_unpack(args);
    let res = catch_return(|| {
        let (v, _ng) = xae_apply_tail(fn_, uargs, cgenv);
        cons(xae_ok_sentinel, v)
    });
    if (pairp(res) && al_eq(head(res), xae_ok_sentinel)) {
        None;
    } else {
        panic!("{}", "actor-crash");
    }
    None
}

/// Blocking mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
// !caps: !actors
pub fn xae_recv_raw_blocking(genv: Val) -> Val {
    (xae_wire_unpack(recv()), genv)
}

/// Timed mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
// !caps: !actors
pub fn xae_recv_raw_timeout(ms: Val, genv: Val) -> Val {
    let r = recv_timeout(ms);
    ((if r.is_none() { None } else { cons(head(r), xae_wire_unpack(tail(r))) }), genv)
}

/// Polls the actor mailbox until a monotonic nanosecond deadline (or indefinitely if negative) for recv-match.
// !caps: (!io !actors)
pub fn xae_recv_mbox_until(deadline: Val, genv: Val) -> Val {
    if (deadline < 0) {
        (cons(sym("ok"), xae_wire_unpack(recv())), genv)
    } else if (deadline == 0) {
        let r = recv_timeout(0);
        ((if r.is_none() { None } else { cons(head(r), xae_wire_unpack(tail(r))) }), genv)
    } else {
        let rem = (deadline - sys_time_ns());
        if (rem <= 0) {
            (None, genv)
        } else {
            let wms0 = al_div(rem, 1000000);
            let wms = (if (wms0 <= 0) { 1 } else { wms0 });
            let hit = recv_timeout(wms);
            if hit.is_none() {
                xae_recv_mbox_until(deadline, genv)
            } else {
                (cons(head(hit), xae_wire_unpack(tail(hit))), genv)
            }
        }
    }
}

/// Serves (recv) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps since a raw struct may arrive.
// !caps: !actors
pub fn xae_recv_loop(genv: Val) -> Val {
    xae_recv_raw_blocking((if al_eq(al_at(genv, 17), sym("plain-maps")) { map_put(genv, 17, None) } else { genv }))
}

/// Serves (recv-timeout) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps for actor messages.
// !caps: !actors
pub fn xae_recv_timeout_loop(ms: Val, genv: Val) -> Val {
    xae_recv_raw_timeout(ms, (if al_eq(al_at(genv, 17), sym("plain-maps")) { map_put(genv, 17, None) } else { genv }))
}

